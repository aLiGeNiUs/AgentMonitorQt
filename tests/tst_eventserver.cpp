#include <QtTest>

#include <QEventLoop>
#include <QSignalSpy>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>

#include "EventServer.hpp"

Q_DECLARE_METATYPE(RemoteAgentInfo)

namespace {

QByteArray rawRequest(const QByteArray& method, const QByteArray& path,
                      const QByteArray& body = QByteArray(),
                      const QList<QPair<QByteArray, QByteArray>>& headers = {}) {
    QByteArray req = method + " " + path + " HTTP/1.1\r\nHost: 127.0.0.1\r\n";
    for (const auto& h : headers) {
        req += h.first + ": " + h.second + "\r\n";
    }
    if (method == "POST" || !body.isEmpty()) {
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

} // namespace

class TestEventServer : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void healthRequiresNoAuth();
    void heartbeatWithoutTokenIsRejected();
    void heartbeatWithWrongTokenIsRejected();
    void heartbeatWithValidTokenEmitsSignal();
    void bearerTokenIsAccepted();
    void eventIsStoredAndEmitted();
    void invalidJsonIsRejected();
    void unknownPathReturns404();
    void oversizedBodyIsRejected();
    void invalidContentLengthIsRejected();
    void emptyTokenAllowsHeartbeat();

private:
    QTemporaryDir dir_;
    QString dbPath_;
};

void TestEventServer::initTestCase() {
    QVERIFY(dir_.isValid());
    dbPath_ = dir_.filePath("events_test.db");
    qRegisterMetaType<RemoteAgentInfo>("RemoteAgentInfo");
}

void TestEventServer::healthRequiresNoAuth() {
    EventServer server;
    server.setAuthToken("secret-token");
    QVERIFY(server.start(0, dbPath_));

    const QByteArray resp = sendRaw(server.serverPort(), rawRequest("GET", "/health"));
    QVERIFY2(resp.startsWith("HTTP/1.1 200 OK\r\n"), resp.constData());
    QVERIFY(resp.contains("\"status\":\"ok\""));
}

void TestEventServer::heartbeatWithoutTokenIsRejected() {
    EventServer server;
    server.setAuthToken("secret-token");
    QVERIFY(server.start(0, dbPath_));

    const QByteArray resp = sendRaw(server.serverPort(),
                                    rawRequest("POST", "/heartbeat", R"({"agent_id":"x"})"));
    QVERIFY2(resp.startsWith("HTTP/1.1 401 Unauthorized\r\n"), resp.constData());
}

void TestEventServer::heartbeatWithWrongTokenIsRejected() {
    EventServer server;
    server.setAuthToken("secret-token");
    QVERIFY(server.start(0, dbPath_));

    const QByteArray resp = sendRaw(
        server.serverPort(),
        rawRequest("POST", "/heartbeat", R"({"agent_id":"x"})",
                   {{"X-Monitor-Token", "secret-tokeX"}}));
    QVERIFY2(resp.startsWith("HTTP/1.1 401 Unauthorized\r\n"), resp.constData());
}

void TestEventServer::heartbeatWithValidTokenEmitsSignal() {
    EventServer server;
    server.setAuthToken("secret-token");
    QVERIFY(server.start(0, dbPath_));
    QSignalSpy spy(&server, &EventServer::heartbeatReceived);

    const QByteArray body = R"({
        "agent_id": "colab-1",
        "platform": "Colab",
        "host": "worker-01",
        "cpu_percent": 42.5,
        "ram_mb": 2048.0,
        "gpu_vram_mb": 8192.0,
        "status": "running",
        "task": "training"
    })";
    const QByteArray resp = sendRaw(server.serverPort(),
                                    rawRequest("POST", "/heartbeat", body,
                                               {{"X-Monitor-Token", "secret-token"}}));
    QVERIFY2(resp.startsWith("HTTP/1.1 200 OK\r\n"), resp.constData());
    QCOMPARE(spy.count(), 1);

    const auto info = spy.at(0).at(0).value<RemoteAgentInfo>();
    QCOMPARE(info.agentId, QStringLiteral("colab-1"));
    QCOMPARE(info.platform, QStringLiteral("Colab"));
    QCOMPARE(info.host, QStringLiteral("worker-01"));
    QCOMPARE(info.cpuPercent, 42.5);
    QCOMPARE(info.ramMb, 2048.0);
    QCOMPARE(info.gpuVramMb, 8192.0);
    QCOMPARE(info.task, QStringLiteral("training"));
    QVERIFY(info.lastSeenEpoch > 0);
}

void TestEventServer::bearerTokenIsAccepted() {
    EventServer server;
    server.setAuthToken("secret-token");
    QVERIFY(server.start(0, dbPath_));

    const QByteArray resp = sendRaw(
        server.serverPort(),
        rawRequest("POST", "/heartbeat", R"({"agent_id":"bearer-agent"})",
                   {{"Authorization", "Bearer secret-token"}}));
    QVERIFY2(resp.startsWith("HTTP/1.1 200 OK\r\n"), resp.constData());
}

void TestEventServer::eventIsStoredAndEmitted() {
    EventServer server;
    server.setAuthToken("secret-token");
    QVERIFY(server.start(0, dbPath_));
    QSignalSpy spy(&server, &EventServer::eventReceived);

    const QByteArray payload = "event-payload-1";
    const QByteArray body = R"({"agent_id":"evt-agent","type":"tool_call","content":"event-payload-1"})";
    const QByteArray resp = sendRaw(server.serverPort(),
                                    rawRequest("POST", "/event", body, {{"X-Monitor-Token", "secret-token"}}));
    QVERIFY2(resp.startsWith("HTTP/1.1 200 OK\r\n"), resp.constData());
    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.at(0).at(1).toString(), QStringLiteral("evt-agent"));
    QCOMPARE(spy.at(0).at(2).toString(), QStringLiteral("tool_call"));
    QCOMPARE(spy.at(0).at(3).toString(), QStringLiteral("event-payload-1"));

    const QString connName = "tst_eventserver_check";
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
        db.setDatabaseName(dbPath_);
        QVERIFY(db.open());
        QSqlQuery q(db);
        q.prepare("SELECT COUNT(*) FROM events WHERE agent_id = ? AND payload = ?");
        q.addBindValue("evt-agent");
        q.addBindValue("event-payload-1");
        QVERIFY(q.exec());
        QVERIFY(q.next());
        QCOMPARE(q.value(0).toInt(), 1);
        db.close();
    }
    QSqlDatabase::removeDatabase(connName);
}

void TestEventServer::invalidJsonIsRejected() {
    EventServer server;
    server.setAuthToken("secret-token");
    QVERIFY(server.start(0, dbPath_));

    const QByteArray resp = sendRaw(server.serverPort(),
                                    rawRequest("POST", "/event", "not-json",
                                               {{"X-Monitor-Token", "secret-token"}}));
    QVERIFY2(resp.startsWith("HTTP/1.1 400 Bad Request\r\n"), resp.constData());
}

void TestEventServer::unknownPathReturns404() {
    EventServer server;
    server.setAuthToken("secret-token");
    QVERIFY(server.start(0, dbPath_));

    const QByteArray resp = sendRaw(server.serverPort(),
                                    rawRequest("GET", "/nope"));
    QVERIFY2(resp.startsWith("HTTP/1.1 401 Unauthorized\r\n"), resp.constData());

    const QByteArray authed = sendRaw(server.serverPort(),
                                      rawRequest("GET", "/nope", {},
                                                 {{"X-Monitor-Token", "secret-token"}}));
    QVERIFY2(authed.startsWith("HTTP/1.1 404 Not Found\r\n"), authed.constData());
}

void TestEventServer::oversizedBodyIsRejected() {
    EventServer server;
    server.setAuthToken("secret-token");
    server.setMaxRequestBodyBytes(1024);
    QVERIFY(server.start(0, dbPath_));

    const QByteArray bigBody = "{\"content\":\"" + QByteArray(2048, 'a') + "\"}";
    const QByteArray resp = sendRaw(server.serverPort(),
                                    rawRequest("POST", "/event", bigBody,
                                               {{"X-Monitor-Token", "secret-token"}}));
    QVERIFY2(resp.startsWith("HTTP/1.1 413 Payload Too Large\r\n"), resp.constData());

    const QByteArray health = sendRaw(server.serverPort(), rawRequest("GET", "/health"));
    QVERIFY(health.startsWith("HTTP/1.1 200 OK\r\n"));
}

void TestEventServer::invalidContentLengthIsRejected() {
    EventServer server;
    server.setAuthToken("secret-token");
    QVERIFY(server.start(0, dbPath_));

    const QByteArray resp = sendRaw(
        server.serverPort(),
        "POST /event HTTP/1.1\r\nHost: 127.0.0.1\r\nX-Monitor-Token: secret-token\r\n"
        "Content-Length: abc\r\n\r\n");
    QVERIFY2(resp.startsWith("HTTP/1.1 400 Bad Request\r\n"), resp.constData());
}

void TestEventServer::emptyTokenAllowsHeartbeat() {
    EventServer server;
    QVERIFY(server.start(0, dbPath_));

    const QByteArray resp = sendRaw(server.serverPort(),
                                    rawRequest("POST", "/heartbeat", R"({"agent_id":"open"})"));
    QVERIFY2(resp.startsWith("HTTP/1.1 200 OK\r\n"), resp.constData());
}

QTEST_GUILESS_MAIN(TestEventServer)
#include "tst_eventserver.moc"
