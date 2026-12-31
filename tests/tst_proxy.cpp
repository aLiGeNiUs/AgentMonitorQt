#include <QtTest>

#include <QEventLoop>
#include <QSignalSpy>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>
#include <memory>

#include "LlmProxyServer.hpp"

namespace {

QByteArray httpRequest(const QByteArray& method, const QByteArray& path,
                       const QByteArray& body = QByteArray()) {
    QByteArray req = method + " " + path + " HTTP/1.1\r\nHost: 127.0.0.1\r\n";
    if (method == "POST" || !body.isEmpty()) {
        req += "Content-Type: application/json\r\n";
        req += "Content-Length: " + QByteArray::number(body.size()) + "\r\n";
    }
    req += "\r\n";
    req += body;
    return req;
}

QByteArray sendRaw(quint16 port, const QByteArray& raw) {
    QTcpSocket sock;
    QByteArray response;
    QEventLoop loop;
    QObject::connect(&sock, &QTcpSocket::connected, &sock, [&]() {
        sock.write(raw);
        sock.flush();
    });
    QObject::connect(&sock, &QTcpSocket::readyRead, &sock, [&]() { response += sock.readAll(); });
    QObject::connect(&sock, &QTcpSocket::disconnected, &loop, &QEventLoop::quit);
    QTimer::singleShot(5000, &loop, &QEventLoop::quit);
    sock.connectToHost(QHostAddress::LocalHost, port);
    loop.exec();
    response += sock.readAll();
    return response;
}

class FakeUpstream : public QObject {
    Q_OBJECT

public:
    struct CapturedRequest {
        QByteArray method;
        QByteArray target;
        QByteArray headers;
        QByteArray body;
    };

    FakeUpstream() {
        connect(&server_, &QTcpServer::newConnection, this, &FakeUpstream::onConnection);
    }

    bool listen() { return server_.listen(QHostAddress::LocalHost, 0); }
    QString baseUrl() const { return QStringLiteral("http://127.0.0.1:%1").arg(server_.serverPort()); }

    QList<CapturedRequest> received;
    QByteArray responseBody = R"({"ok":true})";
    QByteArray responseContentType = "application/json";
    int responseStatus = 200;

private:
    QTcpServer server_;

    void onConnection() {
        while (auto* socket = server_.nextPendingConnection()) {
            auto buffer = std::make_shared<QByteArray>();
            auto responded = std::make_shared<bool>(false);

            connect(socket, &QTcpSocket::readyRead, this, [this, socket, buffer, responded]() {
                if (*responded) return;
                buffer->append(socket->readAll());

                const qsizetype headerEnd = buffer->indexOf("\r\n\r\n");
                if (headerEnd == -1) return;

                const QByteArray headers = buffer->left(headerEnd);
                qint64 contentLen = 0;
                for (const QByteArray& rawLine : headers.split('\n')) {
                    const QByteArray line = rawLine.trimmed();
                    const qsizetype colon = line.indexOf(':');
                    if (colon == -1) continue;
                    if (line.left(colon).trimmed().toLower() == "content-length") {
                        contentLen = line.mid(colon + 1).trimmed().toLongLong();
                    }
                }
                if (buffer->size() < headerEnd + 4 + contentLen) return;

                *responded = true;

                const QList<QByteArray> reqLine = headers.left(headers.indexOf('\n')).trimmed().split(' ');
                CapturedRequest req;
                req.method = reqLine.value(0);
                req.target = reqLine.value(1);
                req.headers = headers;
                req.body = buffer->mid(headerEnd + 4, contentLen);
                received.append(req);

                socket->write("HTTP/1.1 " + QByteArray::number(responseStatus) + " X\r\n"
                              "Content-Type: " + responseContentType + "\r\n"
                              "Content-Length: " + QByteArray::number(responseBody.size()) + "\r\n"
                              "Connection: close\r\n\r\n" + responseBody);
                socket->flush();
                socket->disconnectFromHost();
            });
            connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);
        }
    }
};

} // namespace

class TestProxy : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void unknownBackendReturns404();
    void forwardsStreamingResponseAndInjectsApiKey();
    void upstreamErrorStatusIsPropagated();
    void redactsSecretsInStorageButNotUpstream();
    void loopGuardBlocksRepeatedRequests();
    void loopGuardWarnsWithoutBlocking();
    void budgetGuardBlocksAfterRequestLimit();
    void budgetGuardBlocksAfterTokenLimit();
    void replayServesStoredTraceWithoutUpstream();
    void replayReturns404WhenNoTraces();
    void chunkedRequestBodyIsDecoded();
    void expectContinueGetsInterimResponse();
    void invalidContentLengthRejected();
    void oversizedBodyRejected();
    void dotDotTargetRejected();
    void oversizedHeadersRejected();
    void agentIdHeaderOverridesPath();

private:
    QTemporaryDir dir_;
    QString dbPath_;
};

void TestProxy::initTestCase() {
    QVERIFY(dir_.isValid());
    dbPath_ = dir_.filePath("proxy_test.db");
}

void TestProxy::unknownBackendReturns404() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    proxy.setDefaultBackend("missing");
    QVERIFY(proxy.start(0, dbPath_));

    const QByteArray resp = sendRaw(proxy.serverPort(),
                                    httpRequest("GET", "/agent/a/unknown/v1/models"));
    QVERIFY2(resp.startsWith("HTTP/1.1 404 Not Found\r\n"), resp.constData());
    QVERIFY(resp.endsWith("Unknown backend"));
    QVERIFY(upstream.received.isEmpty());
}

void TestProxy::forwardsStreamingResponseAndInjectsApiKey() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());
    upstream.responseContentType = "text/event-stream";
    upstream.responseBody =
        "data: {\"choices\":[{\"delta\":{\"content\":\"Hel\"}}]}\n\n"
        "data: {\"choices\":[{\"delta\":{\"content\":\"lo\"}}],\"usage\":{\"prompt_tokens\":7,\"completion_tokens\":3}}\n\n"
        "data: [DONE]\n\n";

    LlmProxyServer proxy;
    proxy.addBackend("openai", upstream.baseUrl(), "sk-test-key-123");
    QVERIFY(proxy.start(0, dbPath_));
    QSignalSpy savedSpy(&proxy, &LlmProxyServer::traceSaved);
    QSignalSpy capturedSpy(&proxy, &LlmProxyServer::traceCaptured);

    const QByteArray reqBody = R"({"model":"gpt-test","messages":[{"role":"user","content":"ping"}]})";
    const QByteArray resp = sendRaw(
        proxy.serverPort(), httpRequest("POST", "/agent/coder/openai/v1/chat/completions", reqBody));

    QVERIFY2(resp.startsWith("HTTP/1.1 200 OK\r\n"), resp.constData());
    QVERIFY(resp.contains("text/event-stream"));
    QVERIFY(resp.contains("transfer-encoding: chunked") || resp.contains("Transfer-Encoding: chunked"));
    QVERIFY(resp.contains("\"Hel\""));
    QVERIFY(resp.contains("[DONE]"));
    QVERIFY(resp.endsWith("0\r\n\r\n"));

    QCOMPARE(upstream.received.size(), 1);
    const auto& up = upstream.received.first();
    QCOMPARE(up.method, QByteArray("POST"));
    QCOMPARE(up.target, QByteArray("/v1/chat/completions"));
    QVERIFY2(up.headers.toLower().contains("authorization: bearer sk-test-key-123"), up.headers.constData());
    QCOMPARE(up.body, reqBody);

    if (savedSpy.isEmpty()) QVERIFY(savedSpy.wait(2000));
    const qint64 traceId = savedSpy.takeFirst().at(0).toLongLong();

    const QString connName = "tst_proxy_check";
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
        db.setDatabaseName(dbPath_);
        QVERIFY(db.open());
        QSqlQuery q(db);
        q.prepare("SELECT agent_id, backend, model, status_code, prompt_tokens, completion_tokens, "
                  "response_text FROM llm_traces WHERE id = ?");
        q.addBindValue(traceId);
        QVERIFY(q.exec());
        QVERIFY(q.next());
        QCOMPARE(q.value(0).toString(), QStringLiteral("coder"));
        QCOMPARE(q.value(1).toString(), QStringLiteral("openai"));
        QCOMPARE(q.value(2).toString(), QStringLiteral("gpt-test"));
        QCOMPARE(q.value(3).toInt(), 200);
        QCOMPARE(q.value(4).toInt(), 7);
        QCOMPARE(q.value(5).toInt(), 3);
        QCOMPARE(q.value(6).toString(), QStringLiteral("Hello"));
        db.close();
    }
    QSqlDatabase::removeDatabase(connName);

    QVERIFY(capturedSpy.count() >= 2);
}

void TestProxy::upstreamErrorStatusIsPropagated() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());
    upstream.responseStatus = 500;
    upstream.responseBody = R"({"error":"boom"})";

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    QVERIFY(proxy.start(0, dbPath_));

    const QByteArray resp = sendRaw(
        proxy.serverPort(),
        httpRequest("POST", "/agent/erra/ollama/api/chat", R"({"model":"m","messages":[]})"));
    QVERIFY2(resp.startsWith("HTTP/1.1 500 Internal Server Error\r\n"), resp.constData());
    QVERIFY(resp.contains("boom"));
}

void TestProxy::redactsSecretsInStorageButNotUpstream() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());
    const QByteArray secret = "sk-proj-abcdefghijklmnopqrstuvwx1234";
    upstream.responseBody =
        "{\"choices\":[{\"message\":{\"content\":\"echo " + secret + "\"}}]}";

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    QVERIFY(proxy.start(0, dbPath_));
    QSignalSpy savedSpy(&proxy, &LlmProxyServer::traceSaved);
    QSignalSpy capturedSpy(&proxy, &LlmProxyServer::traceCaptured);

    const QByteArray reqBody =
        "{\"model\":\"redact-model\",\"messages\":[{\"role\":\"user\",\"content\":\"my key is " + secret + "\"}]}";
    const QByteArray resp = sendRaw(
        proxy.serverPort(), httpRequest("POST", "/agent/redteam/ollama/api/chat", reqBody));
    QVERIFY2(resp.startsWith("HTTP/1.1 200 OK\r\n"), resp.constData());

    QCOMPARE(upstream.received.size(), 1);
    QVERIFY(upstream.received.first().body.contains(secret));

    if (savedSpy.isEmpty()) QVERIFY(savedSpy.wait(2000));
    const qint64 traceId = savedSpy.takeFirst().at(0).toLongLong();

    const QString connName = "tst_proxy_check";
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
        db.setDatabaseName(dbPath_);
        QVERIFY(db.open());
        QSqlQuery q(db);
        q.prepare("SELECT request_json, response_text, raw_response FROM llm_traces WHERE id = ?");
        q.addBindValue(traceId);
        QVERIFY(q.exec());
        QVERIFY(q.next());
        for (int col = 0; col < 3; ++col) {
            const QString value = q.value(col).toString();
            QVERIFY2(!value.contains(secret), qPrintable(value));
            QVERIFY2(value.contains("[REDACTED_API_KEY]"), qPrintable(value));
        }

        QSqlQuery sf(db);
        sf.prepare("SELECT rule_id, snippet FROM secret_findings WHERE trace_id = ?");
        sf.addBindValue(traceId);
        QVERIFY2(sf.exec(), qPrintable(sf.lastError().text()));
        QVERIFY(sf.next());
        QCOMPARE(sf.value(0).toString(), QStringLiteral("secrets.openai-api-key"));
        const QString snippet = sf.value(1).toString();
        QVERIFY2(!snippet.contains(secret), qPrintable(snippet));
        QVERIFY2(snippet.contains("[REDACTED_API_KEY]"), qPrintable(snippet));
        db.close();
    }
    QSqlDatabase::removeDatabase(connName);

    for (int i = 0; i < capturedSpy.count(); ++i) {
        QVERIFY(!capturedSpy.at(i).at(3).toString().contains(secret));
    }
}

void TestProxy::loopGuardBlocksRepeatedRequests() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    proxy.configureSecurity(true, 2, 60, true);
    QVERIFY(proxy.start(0, dbPath_));
    QSignalSpy loopSpy(&proxy, &LlmProxyServer::loopDetected);

    const QByteArray reqBody = R"({"model":"loop-model","messages":[{"role":"user","content":"again"}]})";
    const QByteArray req = httpRequest("POST", "/agent/looper/ollama/api/chat", reqBody);

    const QByteArray first = sendRaw(proxy.serverPort(), req);
    QVERIFY2(first.startsWith("HTTP/1.1 200 OK\r\n"), first.constData());

    const QByteArray second = sendRaw(proxy.serverPort(), req);
    QVERIFY2(second.startsWith("HTTP/1.1 429 Too Many Requests\r\n"), second.constData());
    QVERIFY(second.contains("loop_detected"));

    QCOMPARE(upstream.received.size(), 1);
    QCOMPARE(loopSpy.count(), 1);
    QCOMPARE(loopSpy.at(0).at(0).toString(), QStringLiteral("looper"));
    QCOMPARE(loopSpy.at(0).at(1).toInt(), 2);
    QCOMPARE(loopSpy.at(0).at(2).toBool(), true);
}

void TestProxy::loopGuardWarnsWithoutBlocking() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    proxy.configureSecurity(true, 2, 60, false);
    QVERIFY(proxy.start(0, dbPath_));
    QSignalSpy loopSpy(&proxy, &LlmProxyServer::loopDetected);

    const QByteArray reqBody = R"({"model":"warn-model","messages":[{"role":"user","content":"again"}]})";
    const QByteArray req = httpRequest("POST", "/agent/warner/ollama/api/chat", reqBody);

    QVERIFY(sendRaw(proxy.serverPort(), req).startsWith("HTTP/1.1 200 OK\r\n"));
    QVERIFY(sendRaw(proxy.serverPort(), req).startsWith("HTTP/1.1 200 OK\r\n"));

    QCOMPARE(upstream.received.size(), 2);
    QCOMPARE(loopSpy.count(), 1);
    QCOMPARE(loopSpy.at(0).at(2).toBool(), false);
}

void TestProxy::budgetGuardBlocksAfterRequestLimit() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());
    upstream.responseBody = R"({"choices":[],"usage":{"prompt_tokens":10,"completion_tokens":5}})";

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    proxy.configureBudget(true, 2, 0, 60);
    QVERIFY(proxy.start(0, dir_.filePath("budget_req.db")));
    QSignalSpy budgetSpy(&proxy, &LlmProxyServer::budgetExceeded);

    const QByteArray req = httpRequest(
        "POST", "/agent/spender/ollama/api/chat",
        R"({"model":"m","messages":[{"role":"user","content":"hi"}]})");

    QVERIFY2(sendRaw(proxy.serverPort(), req).startsWith("HTTP/1.1 200 OK\r\n"), "first request should pass");
    QVERIFY2(sendRaw(proxy.serverPort(), req).startsWith("HTTP/1.1 200 OK\r\n"), "second request should pass");

    const QByteArray third = sendRaw(proxy.serverPort(), req);
    QVERIFY2(third.startsWith("HTTP/1.1 429 Too Many Requests\r\n"), third.constData());
    QVERIFY(third.contains("budget_exceeded"));

    QCOMPARE(upstream.received.size(), 2);
    QCOMPARE(budgetSpy.count(), 1);
    QCOMPARE(budgetSpy.at(0).at(0).toString(), QStringLiteral("spender"));
    QCOMPARE(budgetSpy.at(0).at(1).toInt(), 2);
}

void TestProxy::budgetGuardBlocksAfterTokenLimit() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());
    upstream.responseBody = R"({"choices":[],"usage":{"prompt_tokens":10,"completion_tokens":5}})";

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    proxy.configureBudget(true, 0, 10, 60);
    QVERIFY(proxy.start(0, dir_.filePath("budget_tok.db")));
    QSignalSpy budgetSpy(&proxy, &LlmProxyServer::budgetExceeded);

    const QByteArray req = httpRequest(
        "POST", "/agent/tokenizer/ollama/api/chat",
        R"({"model":"m","messages":[{"role":"user","content":"hi"}]})");

    QVERIFY2(sendRaw(proxy.serverPort(), req).startsWith("HTTP/1.1 200 OK\r\n"), "first request should pass");
    const QByteArray second = sendRaw(proxy.serverPort(), req);
    QVERIFY2(second.startsWith("HTTP/1.1 429 Too Many Requests\r\n"), second.constData());
    QVERIFY(second.contains("budget_exceeded"));

    QCOMPARE(upstream.received.size(), 1);
    QCOMPARE(budgetSpy.count(), 1);
}

void TestProxy::replayServesStoredTraceWithoutUpstream() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());
    upstream.responseBody = R"({"id":"chatcmpl-1","choices":[{"message":{"content":"stored answer"}}]})";

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    QVERIFY(proxy.start(0, dir_.filePath("replay.db")));
    QSignalSpy savedSpy(&proxy, &LlmProxyServer::traceSaved);

    const QByteArray reqBody = R"({"model":"rep-model","messages":[{"role":"user","content":"seed"}]})";
    const QByteArray seedResp = sendRaw(
        proxy.serverPort(), httpRequest("POST", "/agent/replayer/ollama/api/chat", reqBody));
    QVERIFY2(seedResp.startsWith("HTTP/1.1 200 OK\r\n"), seedResp.constData());
    if (savedSpy.isEmpty()) QVERIFY(savedSpy.wait(2000));
    savedSpy.clear();
    QCOMPARE(upstream.received.size(), 1);

    const QByteArray replayResp = sendRaw(
        proxy.serverPort(), httpRequest("POST", "/agent/replayer/replay/api/chat", reqBody));
    QVERIFY2(replayResp.startsWith("HTTP/1.1 200 OK\r\n"), replayResp.constData());
    QVERIFY(replayResp.contains("stored answer"));
    QCOMPARE(upstream.received.size(), 1);
}

void TestProxy::replayReturns404WhenNoTraces() {
    LlmProxyServer proxy;
    QVERIFY(proxy.start(0, dir_.filePath("replay_empty.db")));

    const QByteArray resp = sendRaw(
        proxy.serverPort(),
        httpRequest("POST", "/agent/nobody/replay/api/chat", R"({"model":"x","messages":[]})"));
    QVERIFY2(resp.startsWith("HTTP/1.1 404 Not Found\r\n"), resp.constData());
    QVERIFY(resp.contains("replay_not_found"));
}

void TestProxy::chunkedRequestBodyIsDecoded() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    QVERIFY(proxy.start(0, dbPath_));

    const QByteArray fullBody =
        R"({"model":"chunky","messages":[{"role":"user","content":"split across chunks"}]})";
    const int mid = fullBody.size() / 2;
    auto chunk = [](const QByteArray& b) {
        return QByteArray::number(b.size(), 16) + "\r\n" + b + "\r\n";
    };
    const QByteArray chunked = chunk(fullBody.left(mid)) + chunk(fullBody.mid(mid)) + "0\r\n\r\n";

    const QByteArray req = "POST /agent/chunker/ollama/v1/chat HTTP/1.1\r\n"
                           "Host: 127.0.0.1\r\n"
                           "Content-Type: application/json\r\n"
                           "Transfer-Encoding: chunked\r\n\r\n" + chunked;

    const QByteArray resp = sendRaw(proxy.serverPort(), req);
    QVERIFY2(resp.startsWith("HTTP/1.1 200 OK\r\n"), resp.constData());

    QCOMPARE(upstream.received.size(), 1);
    const auto& up = upstream.received.first();
    QCOMPARE(up.body, fullBody);
    QVERIFY(!up.headers.toLower().contains("transfer-encoding"));
    QVERIFY(!up.headers.toLower().contains("chunked"));
}

void TestProxy::expectContinueGetsInterimResponse() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    QVERIFY(proxy.start(0, dbPath_));

    QTcpSocket sock;
    sock.connectToHost(QHostAddress::LocalHost, proxy.serverPort());
    QTRY_COMPARE_WITH_TIMEOUT(sock.state(), QAbstractSocket::ConnectedState, 3000);

    const QByteArray body = R"({"model":"expect-model","messages":[]})";
    sock.write("POST /agent/exp/ollama/v1/chat HTTP/1.1\r\n"
               "Host: 127.0.0.1\r\n"
               "Expect: 100-continue\r\n"
               "Content-Type: application/json\r\n"
               "Content-Length: " + QByteArray::number(body.size()) + "\r\n\r\n");
    sock.flush();

    QByteArray interim;
    QTRY_VERIFY_WITH_TIMEOUT(([&]() {
        interim += sock.readAll();
        return interim.contains("\r\n\r\n");
    })(), 3000);
    QCOMPARE(interim, QByteArray("HTTP/1.1 100 Continue\r\n\r\n"));

    sock.write(body);
    sock.flush();

    QByteArray finalResp = interim;
    QTRY_VERIFY_WITH_TIMEOUT(([&]() {
        finalResp += sock.readAll();
        return sock.state() == QAbstractSocket::UnconnectedState;
    })(), 3000);
    finalResp += sock.readAll();

    QVERIFY2(finalResp.startsWith("HTTP/1.1 100 Continue\r\n\r\nHTTP/1.1 200 OK\r\n"), finalResp.constData());
    QCOMPARE(upstream.received.size(), 1);
    QCOMPARE(upstream.received.first().body, body);
}

void TestProxy::invalidContentLengthRejected() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    QVERIFY(proxy.start(0, dbPath_));

    const QByteArray resp = sendRaw(proxy.serverPort(),
                                    "POST /agent/a/ollama/v1/chat HTTP/1.1\r\n"
                                    "Host: 127.0.0.1\r\n"
                                    "Content-Length: abc\r\n\r\n");
    QVERIFY2(resp.startsWith("HTTP/1.1 400 Bad Request\r\n"), resp.constData());
    QVERIFY(upstream.received.isEmpty());
}

void TestProxy::oversizedBodyRejected() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    proxy.setMaxRequestBodyBytes(1024);
    QVERIFY(proxy.start(0, dbPath_));

    const QByteArray bigBody(2048, 'a');
    const QByteArray resp = sendRaw(proxy.serverPort(),
                                    httpRequest("POST", "/agent/big/ollama/v1/chat", bigBody));
    QVERIFY2(resp.startsWith("HTTP/1.1 413 Payload Too Large\r\n"), resp.constData());
    QVERIFY(upstream.received.isEmpty());

    const QByteArray tiny = sendRaw(proxy.serverPort(),
                                    httpRequest("POST", "/agent/big/ollama/v1/chat", R"({"ok":1})"));
    QVERIFY2(tiny.startsWith("HTTP/1.1 200 OK\r\n"), tiny.constData());
    QCOMPARE(upstream.received.size(), 1);
}

void TestProxy::dotDotTargetRejected() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    QVERIFY(proxy.start(0, dbPath_));

    const QByteArray resp1 = sendRaw(
        proxy.serverPort(), httpRequest("GET", "/agent/a/ollama/../../admin"));
    QVERIFY2(resp1.startsWith("HTTP/1.1 400 Bad Request\r\n"), resp1.constData());

    const QByteArray resp2 = sendRaw(
        proxy.serverPort(), httpRequest("GET", "/agent/a/ollama/%2e%2e/%2e%2e/admin"));
    QVERIFY2(resp2.startsWith("HTTP/1.1 400 Bad Request\r\n"), resp2.constData());

    QVERIFY(upstream.received.isEmpty());
}

void TestProxy::oversizedHeadersRejected() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    QVERIFY(proxy.start(0, dbPath_));

    const QByteArray resp = sendRaw(
        proxy.serverPort(),
        "GET /agent/a/ollama/v1/models HTTP/1.1\r\nHost: 127.0.0.1\r\nX-Big: " +
            QByteArray(70 * 1024, 'a') + "\r\n\r\n");
    QVERIFY2(resp.startsWith("HTTP/1.1 431 Request Header Fields Too Large\r\n"), resp.constData());
    QVERIFY(upstream.received.isEmpty());
}

void TestProxy::agentIdHeaderOverridesPath() {
    FakeUpstream upstream;
    QVERIFY(upstream.listen());

    LlmProxyServer proxy;
    proxy.addBackend("ollama", upstream.baseUrl());
    QVERIFY(proxy.start(0, dbPath_));
    QSignalSpy savedSpy(&proxy, &LlmProxyServer::traceSaved);

    const QByteArray body = R"({"model":"ha","messages":[]})";
    const QByteArray resp = sendRaw(
        proxy.serverPort(),
        "POST /agent/path-agent/ollama/api/chat HTTP/1.1\r\n"
        "Host: 127.0.0.1\r\n"
        "X-Agent-Id: header-agent\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: " + QByteArray::number(body.size()) + "\r\n\r\n" + body);
    QVERIFY2(resp.startsWith("HTTP/1.1 200 OK\r\n"), resp.constData());

    if (savedSpy.isEmpty()) QVERIFY(savedSpy.wait(2000));
    QCOMPARE(savedSpy.takeFirst().at(1).toString(), QStringLiteral("header-agent"));

    QCOMPARE(upstream.received.size(), 1);
    QVERIFY(!upstream.received.first().headers.toLower().contains("x-agent-id"));
}

QTEST_GUILESS_MAIN(TestProxy)
#include "tst_proxy.moc"
