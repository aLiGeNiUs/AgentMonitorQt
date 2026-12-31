#include "LlmProxyServer.hpp"
#include "HttpUtil.hpp"

#include <QDateTime>
#include <QElapsedTimer>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPointer>
#include <QSqlQuery>
#include <QTcpSocket>
#include <QUrl>
#include <QVariant>
#include <algorithm>
#include <memory>

namespace {
constexpr qint64 kMaxCapturedResponseBytes = 4 * 1024 * 1024;
constexpr qsizetype kMaxStoredFieldBytes = 256 * 1024;

QString cappedForStorage(const QString& text) {
    const QByteArray utf8 = text.toUtf8();
    if (utf8.size() <= kMaxStoredFieldBytes) return text;
    return QString::fromUtf8(utf8.left(kMaxStoredFieldBytes)) + "\n[truncated]";
}
} // namespace

LlmProxyServer::LlmProxyServer(QObject* parent) : QObject(parent) {
    connName_ = QStringLiteral("llm_proxy_db_%1").arg(reinterpret_cast<quintptr>(this), 0, 16);
    connect(&server_, &QTcpServer::newConnection, this, &LlmProxyServer::onNewConnection);
}

LlmProxyServer::~LlmProxyServer() {
    stop();
}

void LlmProxyServer::stop() {
    if (server_.isListening()) server_.close();
    if (db_.isOpen()) db_.close();
    if (!connName_.isEmpty() && QSqlDatabase::contains(connName_)) {
        db_ = QSqlDatabase();
        QSqlDatabase::removeDatabase(connName_);
    }
}

void LlmProxyServer::clearBackends() {
    backends_.clear();
}

void LlmProxyServer::addBackend(const QString& name, const QString& baseUrl, const QString& apiKey) {
    QString cleanUrl = baseUrl.trimmed();
    while (cleanUrl.endsWith('/')) cleanUrl.chop(1);
    if (!name.trimmed().isEmpty() && !cleanUrl.isEmpty()) {
        backends_.insert(name.trimmed().toLower(), BackendConfig{cleanUrl, apiKey});
    }
}

void LlmProxyServer::setDefaultBackend(const QString& name) {
    defaultBackend_ = name.trimmed().toLower();
}

QStringList LlmProxyServer::backendNames() const {
    QStringList names = backends_.keys();
    names << QStringLiteral("replay");
    names.removeDuplicates();
    names.sort();
    return names;
}

void LlmProxyServer::configureSecurity(bool redactSecrets, int loopThreshold, int loopWindowSec, bool blockLoops) {
    guard_.configure(redactSecrets, loopThreshold, loopWindowSec, blockLoops);
}

void LlmProxyServer::configureBudget(bool enabled, int maxRequestsPerWindow, qint64 maxTokensPerWindow, int windowSec) {
    budget_.configure(enabled, maxRequestsPerWindow, maxTokensPerWindow, windowSec);
}

void LlmProxyServer::setMaxRequestBodyBytes(qint64 bytes) {
    maxRequestBodyBytes_ = std::clamp<qint64>(bytes, 1024, 1024LL * 1024 * 1024);
}

bool LlmProxyServer::initDatabase(const QString& dbPath) {
    if (QSqlDatabase::contains(connName_)) {
        db_ = QSqlDatabase::database(connName_);
    } else {
        db_ = QSqlDatabase::addDatabase("QSQLITE", connName_);
        db_.setDatabaseName(dbPath);
    }
    if (!db_.open()) return false;

    QSqlQuery q(db_);
    q.exec("PRAGMA auto_vacuum = INCREMENTAL;");
    q.exec("PRAGMA journal_mode = WAL;");
    q.exec("PRAGMA synchronous = NORMAL;");
    q.exec("PRAGMA wal_autocheckpoint = 100;");
    q.exec("PRAGMA busy_timeout = 5000;");

    const bool ok = q.exec(R"sql(
        CREATE TABLE IF NOT EXISTS llm_traces (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            ts TEXT NOT NULL,
            agent_id TEXT NOT NULL,
            backend TEXT NOT NULL,
            model TEXT,
            path TEXT,
            status_code INTEGER,
            elapsed_ms INTEGER,
            prompt_tokens INTEGER DEFAULT 0,
            completion_tokens INTEGER DEFAULT 0,
            tool_calls TEXT,
            request_json TEXT,
            response_text TEXT,
            raw_response TEXT
        )
    )sql");
    q.exec("CREATE INDEX IF NOT EXISTS idx_traces_agent_ts ON llm_traces(agent_id, ts DESC);");

    q.exec(R"sql(
        CREATE TABLE IF NOT EXISTS secret_findings (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            trace_id INTEGER,
            ts TEXT,
            agent_id TEXT,
            backend TEXT,
            rule_id TEXT,
            line INTEGER,
            snippet TEXT
        )
    )sql");
    q.exec("CREATE INDEX IF NOT EXISTS idx_findings_ts ON secret_findings(ts DESC);");
    return ok;
}

bool LlmProxyServer::start(quint16 listenPort, const QString& dbPath) {
    if (backends_.isEmpty()) {
        addBackend("ollama", "http://127.0.0.1:11434");
    }
    if (!initDatabase(dbPath)) return false;
    return server_.listen(QHostAddress::LocalHost, listenPort);
}

LlmProxyServer::RouteInfo LlmProxyServer::parseRoute(const QString& rawPath) const {
    RouteInfo info;
    QString p = rawPath;

    if (p.startsWith("/agent/")) {
        const int nextSlash = p.indexOf('/', 7);
        if (nextSlash != -1) {
            info.agentId = p.mid(7, nextSlash - 7);
            p = p.mid(nextSlash);
        } else {
            info.agentId = p.mid(7);
            p = "/";
        }
    }

    if (p.startsWith('/')) {
        const int nextSlash = p.indexOf('/', 1);
        const QString firstSeg = (nextSlash == -1) ? p.mid(1) : p.mid(1, nextSlash - 1);
        const QString lowerSeg = firstSeg.toLower();

        if (backends_.contains(lowerSeg)) {
            info.backendName = lowerSeg;
            info.upstreamPath = (nextSlash == -1) ? "/" : p.mid(nextSlash);
            return info;
        }
        if (lowerSeg == QLatin1String("replay")) {
            info.backendName = QStringLiteral("replay");
            info.upstreamPath = (nextSlash == -1) ? "/" : p.mid(nextSlash);
            return info;
        }
    }

    info.backendName = defaultBackend_;
    info.upstreamPath = p;
    return info;
}

void LlmProxyServer::sendErrorResponse(QTcpSocket* socket, int statusCode, const QByteArray& message) {
    const QByteArray body = "{\"error\":{\"message\":\"" + message + "\",\"type\":\"proxy_error\"}}";
    socket->write(HttpUtil::statusLine(statusCode) +
                  "Content-Type: application/json\r\n"
                  "Content-Length: " + QByteArray::number(body.size()) + "\r\n"
                  "Connection: close\r\n\r\n" + body);
    socket->flush();
    socket->disconnectFromHost();
}

void LlmProxyServer::onNewConnection() {
    while (auto* socket = server_.nextPendingConnection()) {
        struct ConnectionState {
            QByteArray buffer;
            bool forwarded = false;
            bool continueSent = false;
        };
        auto state = std::make_shared<ConnectionState>();

        connect(socket, &QTcpSocket::readyRead, this, [this, socket, state]() {
            if (state->forwarded) return;
            state->buffer.append(socket->readAll());

            const qsizetype headerEnd = state->buffer.indexOf("\r\n\r\n");
            if (headerEnd == -1) {
                if (state->buffer.size() > HttpUtil::kMaxHeaderBytes) {
                    state->forwarded = true;
                    sendErrorResponse(socket, 431, "Request headers too large");
                }
                return;
            }
            if (headerEnd > HttpUtil::kMaxHeaderBytes) {
                state->forwarded = true;
                sendErrorResponse(socket, 431, "Request headers too large");
                return;
            }

            const QByteArray rawHeaders = state->buffer.left(headerEnd);
            const bool isChunked =
                HttpUtil::findHeader(rawHeaders, "transfer-encoding").toLower().contains("chunked");

            qint64 bodyLen = 0;
            if (!isChunked) {
                const QByteArray cl = HttpUtil::findHeader(rawHeaders, "content-length");
                if (!cl.isEmpty()) {
                    bool ok = false;
                    bodyLen = cl.toLongLong(&ok);
                    if (!ok || bodyLen < 0) {
                        state->forwarded = true;
                        sendErrorResponse(socket, 400, "Invalid Content-Length");
                        return;
                    }
                    if (bodyLen > maxRequestBodyBytes_) {
                        state->forwarded = true;
                        sendErrorResponse(socket, 413, "Request body too large");
                        return;
                    }
                }
            }

            if (!state->continueSent &&
                HttpUtil::findHeader(rawHeaders, "expect").toLower().contains("100-continue")) {
                state->continueSent = true;
                socket->write("HTTP/1.1 100 Continue\r\n\r\n");
                socket->flush();
            }

            const qsizetype bodyStart = headerEnd + 4;

            if (isChunked) {
                const HttpUtil::ChunkedResult decoded =
                    HttpUtil::decodeChunkedBody(state->buffer, bodyStart, maxRequestBodyBytes_);
                if (decoded.status == HttpUtil::ChunkedResult::Malformed) {
                    state->forwarded = true;
                    sendErrorResponse(socket, 400, "Malformed chunked request body");
                    return;
                }
                if (decoded.status == HttpUtil::ChunkedResult::TooLarge) {
                    state->forwarded = true;
                    sendErrorResponse(socket, 413, "Request body too large");
                    return;
                }
                if (decoded.status == HttpUtil::ChunkedResult::Incomplete) return;

                state->forwarded = true;
                forwardRequest(socket, rawHeaders, decoded.body);
                return;
            }

            if (state->buffer.size() < bodyStart + bodyLen) return;
            state->forwarded = true;
            forwardRequest(socket, rawHeaders, state->buffer.mid(bodyStart, bodyLen));
        });

        connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);
    }
}

void LlmProxyServer::forwardRequest(QTcpSocket* clientSocket, const QByteArray& rawHeaders,
                                    const QByteArray& reqBody) {
    const QList<QByteArray> headerLines = rawHeaders.split('\n');
    if (headerLines.isEmpty()) {
        clientSocket->disconnectFromHost();
        return;
    }

    const QList<QByteArray> reqLine = headerLines[0].trimmed().split(' ');
    if (reqLine.size() < 2) {
        sendErrorResponse(clientSocket, 400, "Malformed request line");
        return;
    }

    const QByteArray method = reqLine[0].toUpper();
    const QByteArray rawTarget = reqLine[1];
    if (!HttpUtil::isSafeRequestTarget(rawTarget)) {
        sendErrorResponse(clientSocket, 400, "Invalid request target");
        return;
    }
    const QString rawPath = QString::fromUtf8(rawTarget);

    RouteInfo route = parseRoute(rawPath);
    if (route.backendName == QLatin1String("replay")) {
        handleReplay(clientSocket, route, reqBody);
        return;
    }
    if (!backends_.contains(route.backendName)) {
        const QByteArray body = "Unknown backend";
        clientSocket->write(HttpUtil::statusLine(404) +
                            "Content-Type: text/plain\r\n"
                            "Content-Length: " + QByteArray::number(body.size()) + "\r\n"
                            "Connection: close\r\n\r\n" + body);
        clientSocket->flush();
        clientSocket->disconnectFromHost();
        return;
    }

    const BackendConfig& cfg = backends_[route.backendName];
    QNetworkRequest upstreamReq(QUrl(cfg.baseUrl + route.upstreamPath));

    bool hasAuthHeader = false;
    for (int i = 1; i < headerLines.size(); ++i) {
        const QByteArray line = headerLines[i].trimmed();
        const int colon = line.indexOf(':');
        if (colon == -1) continue;

        const QByteArray key = line.left(colon).trimmed();
        const QByteArray val = line.mid(colon + 1).trimmed();
        const QByteArray keyLower = key.toLower();

        if (keyLower == "x-agent-id") {
            route.agentId = QString::fromUtf8(val);
            continue;
        }
        if (keyLower == "authorization") hasAuthHeader = true;
        if (keyLower == "host" || keyLower == "content-length" ||
            keyLower == "connection" || keyLower == "accept-encoding" ||
            keyLower == "transfer-encoding" || keyLower == "expect") {
            continue;
        }
        upstreamReq.setRawHeader(key, val);
    }

    if (!hasAuthHeader && !cfg.apiKey.isEmpty()) {
        upstreamReq.setRawHeader("Authorization", ("Bearer " + cfg.apiKey).toUtf8());
    }

    const QString model = extractModel(reqBody);

    if (!budget_.checkAndRecordRequest(route.agentId)) {
        const BudgetUsage used = budget_.usage(route.agentId);
        emit budgetExceeded(route.agentId, used.requests, used.tokens);
        const QByteArray errJson = R"json({"error":{"message":"AgentMonitor Budget Guard blocked request: agent exceeded its request/token budget","type":"budget_exceeded"}})json";
        clientSocket->write(HttpUtil::statusLine(429) +
                            "Content-Type: application/json\r\n"
                            "Content-Length: " + QByteArray::number(errJson.size()) + "\r\n"
                            "Connection: close\r\n\r\n" + errJson);
        clientSocket->flush();
        clientSocket->disconnectFromHost();
        return;
    }

    if (method == "POST" && !reqBody.isEmpty()) {
        const LoopCheckResult lc = guard_.recordAndCheckLoop(route.agentId, model, reqBody);
        if (lc.loopDetected) {
            const bool blocked = guard_.shouldBlockLoops();
            emit loopDetected(route.agentId, lc.repeatCount, blocked);
            if (blocked) {
                const QByteArray errJson = R"json({"error":{"message":"AgentMonitor Loop Guard blocked repeated request","type":"loop_detected"}})json";
                clientSocket->write(HttpUtil::statusLine(429) +
                                    "Content-Type: application/json\r\n"
                                    "Content-Length: " + QByteArray::number(errJson.size()) + "\r\n"
                                    "Connection: close\r\n\r\n" + errJson);
                clientSocket->flush();
                clientSocket->disconnectFromHost();
                return;
            }
        }
    }

    const QByteArray safeReqForLog = guard_.redactBytes(reqBody);
    if (!safeReqForLog.isEmpty()) {
        const QString uiTs = QDateTime::currentDateTime().toString("HH:mm:ss");
        emit traceCaptured(uiTs, route.agentId, "req:" + route.backendName,
                           summarizeRequest(route.backendName, route.upstreamPath, safeReqForLog));
    }

    auto timer = std::make_shared<QElapsedTimer>();
    timer->start();

    QNetworkReply* reply = nullptr;
    if (method == "POST") reply = nam_.post(upstreamReq, reqBody);
    else if (method == "GET") reply = nam_.get(upstreamReq);
    else reply = nam_.sendCustomRequest(upstreamReq, method, reqBody);

    QPointer<QTcpSocket> safeClient(clientSocket);
    auto headersSent = std::make_shared<bool>(false);
    auto capturedResp = std::make_shared<QByteArray>();

    connect(clientSocket, &QTcpSocket::disconnected, reply, [reply]() {
        if (reply->isRunning()) reply->abort();
    });

    auto sendHeadersIfNeeded = [reply, safeClient, headersSent]() {
        if (*headersSent || !safeClient) return;
        *headersSent = true;

        int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (statusCode == 0) statusCode = (reply->error() == QNetworkReply::NoError) ? 200 : 502;

        QByteArray contentType = reply->header(QNetworkRequest::ContentTypeHeader).toByteArray();
        if (contentType.isEmpty()) contentType = "application/json";

        const QByteArray respHead = HttpUtil::statusLine(statusCode) +
                                    "Content-Type: " + contentType + "\r\n"
                                    "Transfer-Encoding: chunked\r\n"
                                    "Connection: close\r\n\r\n";
        safeClient->write(respHead);
    };

    connect(reply, &QNetworkReply::readyRead, this,
            [reply, safeClient, sendHeadersIfNeeded, capturedResp]() {
        if (!safeClient) return;
        sendHeadersIfNeeded();

        const QByteArray chunk = reply->readAll();
        if (chunk.isEmpty()) return;

        if (capturedResp->size() < kMaxCapturedResponseBytes) {
            const qsizetype room = kMaxCapturedResponseBytes - capturedResp->size();
            capturedResp->append(chunk.left(room));
        }
        safeClient->write(QByteArray::number(chunk.size(), 16) + "\r\n" + chunk + "\r\n");
        safeClient->flush();
    });

    connect(reply, &QNetworkReply::finished, this,
            [this, reply, safeClient, sendHeadersIfNeeded, capturedResp, timer, route, model, safeReqForLog]() {
        if (safeClient) {
            sendHeadersIfNeeded();
            safeClient->write("0\r\n\r\n");
            safeClient->flush();
            safeClient->disconnectFromHost();
        }

        const int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const qint64 elapsedMs = timer->elapsed();
        const QDateTime now = QDateTime::currentDateTime();

        ParsedResponse parsed = parseResponseBody(*capturedResp);
        budget_.recordTokens(route.agentId, parsed.promptTokens + parsed.completionTokens);
        parsed.fullText = guard_.redactText(parsed.fullText);
        const QByteArray safeRawResp = guard_.redactBytes(*capturedResp);

        const qint64 savedId = saveTraceToDb(
            now.toString(Qt::ISODate), route.agentId, route.backendName, model,
            route.upstreamPath, statusCode, elapsedMs, parsed, safeReqForLog, safeRawResp,
            *capturedResp
        );

        if (savedId > 0) {
            emit traceSaved(savedId, route.agentId, route.backendName);
        }

        if (reply->error() == QNetworkReply::NoError || !capturedResp->isEmpty()) {
            const double tokPerSec = (parsed.completionTokens > 0 && elapsedMs > 0)
                                         ? (static_cast<double>(parsed.completionTokens) * 1000.0 / static_cast<double>(elapsedMs))
                                         : 0.0;

            QString summary = QString("#%1 | %2ms | in:%3 out:%4")
                                  .arg(savedId).arg(elapsedMs)
                                  .arg(parsed.promptTokens).arg(parsed.completionTokens);
            if (tokPerSec > 0.0) summary += QString(" | %1 tok/s").arg(tokPerSec, 0, 'f', 1);
            if (!parsed.toolCalls.isEmpty()) summary += " | tools=[" + parsed.toolCalls.join(", ") + "]";
            if (!parsed.fullText.isEmpty()) summary += " | \"" + parsed.fullText.left(150).replace('\n', ' ') + "\"";

            emit traceCaptured(now.toString("HH:mm:ss"), route.agentId, "res:" + route.backendName, summary);
        } else {
            emit traceCaptured(now.toString("HH:mm:ss"), route.agentId, "err:" + route.backendName, reply->errorString());
        }
        reply->deleteLater();
    });
}

void LlmProxyServer::handleReplay(QTcpSocket* clientSocket, const RouteInfo& route, const QByteArray& reqBody) {
    struct StoredTrace {
        qint64 id = 0;
        int status = 200;
        QByteArray raw;
    };

    StoredTrace stored;
    if (db_.isOpen()) {
        const QString model = extractModel(reqBody);
        const QString base =
            "SELECT id, COALESCE(status_code, 200), COALESCE(raw_response, '') FROM llm_traces "
            "WHERE backend != 'replay' AND raw_response IS NOT NULL AND raw_response != '' ";

        auto tryQuery = [&](const QString& sql, const QVariantList& binds) -> bool {
            QSqlQuery q(db_);
            q.prepare(sql);
            for (const auto& b : binds) q.addBindValue(b);
            if (q.exec() && q.next()) {
                stored.id = q.value(0).toLongLong();
                stored.status = q.value(1).toInt();
                stored.raw = q.value(2).toByteArray();
                return true;
            }
            return false;
        };

        bool found = false;
        if (model != QLatin1String("unknown")) {
            found = tryQuery(base + "AND agent_id = ? AND model = ? ORDER BY id DESC LIMIT 1;",
                             {route.agentId, model});
        }
        if (!found) {
            found = tryQuery(base + "AND agent_id = ? ORDER BY id DESC LIMIT 1;", {route.agentId});
        }
        if (!found) {
            tryQuery(base + "ORDER BY id DESC LIMIT 1;", {});
        }
    }

    const QString ts = QDateTime::currentDateTime().toString("HH:mm:ss");
    if (stored.id <= 0) {
        const QByteArray errJson =
            R"json({"error":{"message":"No stored trace available for replay","type":"replay_not_found"}})json";
        clientSocket->write(HttpUtil::statusLine(404) +
                            "Content-Type: application/json\r\n"
                            "Content-Length: " + QByteArray::number(errJson.size()) + "\r\n"
                            "Connection: close\r\n\r\n" + errJson);
        clientSocket->flush();
        clientSocket->disconnectFromHost();
        emit traceCaptured(ts, route.agentId, "replay", "No stored trace available for replay");
        return;
    }

    const int status = stored.status > 0 ? stored.status : 200;
    clientSocket->write(HttpUtil::statusLine(status) +
                        "Content-Type: application/json\r\n"
                        "Content-Length: " + QByteArray::number(stored.raw.size()) + "\r\n"
                        "Connection: close\r\n\r\n" + stored.raw);
    clientSocket->flush();
    clientSocket->disconnectFromHost();
    emit traceCaptured(ts, route.agentId, "replay",
                       QString("Replayed stored trace #%1 (%2 bytes)").arg(stored.id).arg(stored.raw.size()));
}

QString LlmProxyServer::extractModel(const QByteArray& reqBody) {
    const QJsonDocument doc = QJsonDocument::fromJson(reqBody);
    return doc.isObject() ? doc.object().value("model").toString("unknown") : "unknown";
}

QString LlmProxyServer::summarizeRequest(const QString& backend, const QString& path, const QByteArray& body) {
    const QJsonDocument doc = QJsonDocument::fromJson(body);
    if (!doc.isObject()) return QString("[%1] %2 (%3 bytes)").arg(backend, path).arg(body.size());

    const QJsonObject obj = doc.object();
    const QString model = obj.value("model").toString("unknown");
    QString preview;

    if (obj.contains("messages") && obj["messages"].isArray()) {
        const QJsonArray msgs = obj["messages"].toArray();
        if (!msgs.isEmpty()) {
            preview = msgs.last().toObject().value("content").toString().left(140).replace('\n', ' ');
        }
    } else if (obj.contains("prompt")) {
        preview = obj.value("prompt").toString().left(140).replace('\n', ' ');
    }

    return QString("[%1] model=%2 | prompt=\"%3\"").arg(backend, model, preview);
}

LlmProxyServer::ParsedResponse LlmProxyServer::parseResponseBody(const QByteArray& body) {
    ParsedResponse res;

    auto extractObj = [&](const QJsonObject& obj) {
        if (obj.contains("choices") && obj["choices"].isArray()) {
            for (const auto& cVal : obj["choices"].toArray()) {
                const QJsonObject c = cVal.toObject();
                const QJsonObject msg = c.contains("delta") ? c["delta"].toObject() : c["message"].toObject();
                res.fullText += msg.value("content").toString();

                for (const auto& tcVal : msg.value("tool_calls").toArray()) {
                    const QString fn = tcVal.toObject().value("function").toObject().value("name").toString();
                    if (!fn.isEmpty()) res.toolCalls << fn;
                }
            }
            if (obj.contains("usage") && obj["usage"].isObject()) {
                const QJsonObject u = obj["usage"].toObject();
                res.promptTokens = u.value("prompt_tokens").toInt(res.promptTokens);
                res.completionTokens = u.value("completion_tokens").toInt(res.completionTokens);
            }
        }
        if (obj.contains("message") && obj["message"].isObject()) {
            const QJsonObject msg = obj["message"].toObject();
            res.fullText += msg.value("content").toString();
            for (const auto& tcVal : msg.value("tool_calls").toArray()) {
                const QString fn = tcVal.toObject().value("function").toObject().value("name").toString();
                if (!fn.isEmpty()) res.toolCalls << fn;
            }
        } else if (obj.contains("response")) {
            res.fullText += obj.value("response").toString();
        }
        if (obj.contains("prompt_eval_count")) res.promptTokens = obj["prompt_eval_count"].toInt();
        if (obj.contains("eval_count")) res.completionTokens = obj["eval_count"].toInt();
    };

    for (QByteArray line : body.split('\n')) {
        line = line.trimmed();
        if (line.isEmpty() || line == "data: [DONE]") continue;
        if (line.startsWith("data: ")) line = line.mid(6);

        const QJsonDocument d = QJsonDocument::fromJson(line);
        if (d.isObject()) extractObj(d.object());
    }

    res.toolCalls.removeDuplicates();
    return res;
}

qint64 LlmProxyServer::saveTraceToDb(const QString& isoTs, const QString& agentId,
                                     const QString& backend, const QString& model,
                                     const QString& path, int statusCode, qint64 elapsedMs,
                                     const ParsedResponse& parsed, const QByteArray& reqBody,
                                     const QByteArray& rawResp,
                                     const QByteArray& rawUnredactedResp) {
    if (!db_.isOpen()) return -1;

    QSqlQuery q(db_);
    q.prepare(R"sql(
        INSERT INTO llm_traces (
            ts, agent_id, backend, model, path, status_code, elapsed_ms,
            prompt_tokens, completion_tokens, tool_calls,
            request_json, response_text, raw_response
        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    )sql");
    q.addBindValue(isoTs);
    q.addBindValue(agentId);
    q.addBindValue(backend);
    q.addBindValue(model);
    q.addBindValue(path);
    q.addBindValue(statusCode);
    q.addBindValue(elapsedMs);
    q.addBindValue(parsed.promptTokens);
    q.addBindValue(parsed.completionTokens);
    q.addBindValue(parsed.toolCalls.join(", "));
    q.addBindValue(cappedForStorage(QString::fromUtf8(reqBody)));
    q.addBindValue(cappedForStorage(parsed.fullText));
    q.addBindValue(cappedForStorage(QString::fromUtf8(rawResp)));

    if (!q.exec()) return -1;
    const qint64 traceId = q.lastInsertId().toLongLong();
    saveSecretFindings(traceId, isoTs, agentId, backend, rawUnredactedResp);
    return traceId;
}

void LlmProxyServer::saveSecretFindings(qint64 traceId, const QString& isoTs, const QString& agentId,
                                        const QString& backend, const QByteArray& rawUnredactedResp) {
    if (!db_.isOpen() || rawUnredactedResp.isEmpty()) return;

    const QString text = QString::fromUtf8(rawUnredactedResp);
    const QVector<SecretMatch> matches = guard_.findSecrets(text);
    if (matches.isEmpty()) return;

    QSqlQuery q(db_);
    q.prepare("INSERT INTO secret_findings (trace_id, ts, agent_id, backend, rule_id, line, snippet) "
              "VALUES (?, ?, ?, ?, ?, ?, ?)");

    QStringList ruleIds;
    for (const SecretMatch& m : matches) {
        const QString before = text.left(m.start);
        const int line = static_cast<int>(before.count('\n')) + 1;

        const int lineStart = before.lastIndexOf('\n') + 1;
        int lineEnd = text.indexOf('\n', m.start + m.length);
        if (lineEnd == -1) lineEnd = static_cast<int>(text.size());
        const QString snippetLine = text.mid(lineStart, lineEnd - lineStart);
        const QString safeSnippet = guard_.redactText(snippetLine).trimmed().left(240);

        q.addBindValue(traceId);
        q.addBindValue(isoTs);
        q.addBindValue(agentId);
        q.addBindValue(backend);
        q.addBindValue(m.ruleId);
        q.addBindValue(line);
        q.addBindValue(safeSnippet);
        q.exec();

        if (!ruleIds.contains(m.ruleId)) ruleIds << m.ruleId;
    }

    emit traceCaptured(QDateTime::currentDateTime().toString("HH:mm:ss"), agentId, "sast",
                       QString("%1 potential secret(s) in response [%2]")
                           .arg(matches.size()).arg(ruleIds.join(", ")));
}
