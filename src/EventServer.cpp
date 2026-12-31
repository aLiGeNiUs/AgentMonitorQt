#include "EventServer.hpp"
#include "HttpUtil.hpp"

#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSqlQuery>
#include <QTcpSocket>
#include <algorithm>
#include <memory>

EventServer::EventServer(QObject* parent) : QObject(parent) {
    connName_ = QStringLiteral("event_server_db_%1").arg(reinterpret_cast<quintptr>(this), 0, 16);
    connect(&server_, &QTcpServer::newConnection, this, &EventServer::onNewConnection);
}

EventServer::~EventServer() {
    stop();
}

void EventServer::stop() {
    if (server_.isListening()) server_.close();
    if (db_.isOpen()) db_.close();
    if (!connName_.isEmpty() && QSqlDatabase::contains(connName_)) {
        db_ = QSqlDatabase();
        QSqlDatabase::removeDatabase(connName_);
    }
}

void EventServer::setAuthToken(const QString& token) {
    authToken_ = token.trimmed();
}

void EventServer::setMaxRequestBodyBytes(qint64 bytes) {
    maxRequestBodyBytes_ = std::clamp<qint64>(bytes, 1024, 64LL * 1024 * 1024);
}

bool EventServer::initDatabase(const QString& dbPath) {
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

    return q.exec(R"sql(
        CREATE TABLE IF NOT EXISTS events (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            ts TEXT,
            agent_id TEXT,
            event_type TEXT,
            payload TEXT
        )
    )sql");
}

bool EventServer::start(quint16 port, const QString& dbPath) {
    if (authToken_.isEmpty()) {
        qWarning("EventServer: no auth token configured; /heartbeat and /event accept unauthenticated requests");
    }
    if (!initDatabase(dbPath)) return false;
    return server_.listen(QHostAddress::LocalHost, port);
}

bool EventServer::isAuthorized(const QByteArray& rawHeaders) const {
    if (authToken_.isEmpty()) return true;

    const QByteArray expected = authToken_.toUtf8();
    const QList<QByteArray> lines = rawHeaders.split('\n');
    for (int i = 1; i < lines.size(); ++i) {
        const QByteArray line = lines[i].trimmed();
        const int colon = line.indexOf(':');
        if (colon == -1) continue;
        const QByteArray key = line.left(colon).trimmed().toLower();
        const QByteArray val = line.mid(colon + 1).trimmed();

        if (key == "x-monitor-token" && HttpUtil::constantTimeEquals(val, expected)) return true;
        if (key == "authorization" && val.startsWith("Bearer ") &&
            HttpUtil::constantTimeEquals(val.mid(7).trimmed(), expected)) {
            return true;
        }
    }
    return false;
}

void EventServer::sendResponse(QTcpSocket* socket, int statusCode, const QByteArray& contentType,
                               const QByteArray& body) {
    socket->write(HttpUtil::statusLine(statusCode) +
                  "Content-Type: " + contentType + "\r\n"
                  "Content-Length: " + QByteArray::number(body.size()) + "\r\n"
                  "Connection: close\r\n\r\n" + body);
    socket->flush();
}

void EventServer::onNewConnection() {
    while (auto* socket = server_.nextPendingConnection()) {
        struct ConnectionState {
            QByteArray buffer;
            bool handled = false;
        };
        auto state = std::make_shared<ConnectionState>();

        connect(socket, &QTcpSocket::readyRead, this, [this, socket, state]() {
            if (state->handled) return;
            state->buffer.append(socket->readAll());

            const qsizetype headerEnd = state->buffer.indexOf("\r\n\r\n");
            if (headerEnd == -1) {
                if (state->buffer.size() > HttpUtil::kMaxHeaderBytes) {
                    state->handled = true;
                    sendResponse(socket, 431, "text/plain", "Request headers too large");
                    socket->disconnectFromHost();
                }
                return;
            }
            if (headerEnd > HttpUtil::kMaxHeaderBytes) {
                state->handled = true;
                sendResponse(socket, 431, "text/plain", "Request headers too large");
                socket->disconnectFromHost();
                return;
            }

            const QByteArray rawHeaders = state->buffer.left(headerEnd);
            qint64 bodyLen = 0;
            const QByteArray cl = HttpUtil::findHeader(rawHeaders, "content-length");
            if (!cl.isEmpty()) {
                bool ok = false;
                bodyLen = cl.toLongLong(&ok);
                if (!ok || bodyLen < 0) {
                    state->handled = true;
                    sendResponse(socket, 400, "text/plain", "Invalid Content-Length");
                    socket->disconnectFromHost();
                    return;
                }
                if (bodyLen > maxRequestBodyBytes_) {
                    state->handled = true;
                    sendResponse(socket, 413, "text/plain", "Request body too large");
                    socket->disconnectFromHost();
                    return;
                }
            }

            const qsizetype bodyStart = headerEnd + 4;
            if (state->buffer.size() < bodyStart + bodyLen) return;

            state->handled = true;
            handleHttpRequest(socket, rawHeaders, state->buffer.mid(bodyStart, bodyLen));
            socket->disconnectFromHost();
        });
        connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);
    }
}

void EventServer::handleHttpRequest(QTcpSocket* socket, const QByteArray& rawHeaders,
                                    const QByteArray& body) {
    const QList<QByteArray> headerLines = rawHeaders.split('\n');
    if (headerLines.isEmpty()) return;

    const QList<QByteArray> reqLine = headerLines[0].trimmed().split(' ');
    if (reqLine.size() < 2) return;

    const QByteArray method = reqLine[0].toUpper();
    const QString path = QString::fromUtf8(reqLine[1]);

    if (method == "GET" && path == "/health") {
        sendResponse(socket, 200, "application/json", R"json({"status":"ok","version":"1.0.0"})json");
        return;
    }

    if (!isAuthorized(rawHeaders)) {
        sendResponse(socket, 401, "text/plain", "Unauthorized");
        return;
    }

    if (path != "/heartbeat" && path != "/event") {
        sendResponse(socket, 404, "text/plain", "Not Found");
        return;
    }

    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(body, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        sendResponse(socket, 400, "text/plain", "Invalid JSON");
        return;
    }

    const QJsonObject obj = doc.object();

    if (path == "/heartbeat") {
        RemoteAgentInfo info;
        info.agentId = obj.value("agent_id").toString("cloud-agent");
        info.platform = obj.value("platform").toString("Cloud");
        info.host = obj.value("host").toString("");
        info.cpuPercent = obj.value("cpu_percent").toDouble(0.0);
        info.ramMb = obj.value("ram_mb").toDouble(0.0);
        info.gpuVramMb = obj.value("gpu_vram_mb").toDouble(0.0);
        info.status = obj.value("status").toString("running");
        info.task = obj.value("task").toString("");
        info.lastSeenEpoch = QDateTime::currentSecsSinceEpoch();

        emit heartbeatReceived(info);
        sendResponse(socket, 200, "application/json", R"json({"status":"ok"})json");
        return;
    }

    if (path == "/event") {
        const QString ts = QDateTime::currentDateTime().toString("HH:mm:ss");
        const QString agentId = obj.value("agent_id").toString("unknown");
        const QString type = obj.value("type").toString("info");
        const QString content = obj.value("content").toString("");

        QSqlQuery q(db_);
        q.prepare("INSERT INTO events (ts, agent_id, event_type, payload) VALUES (?, ?, ?, ?)");
        q.addBindValue(ts);
        q.addBindValue(agentId);
        q.addBindValue(type);
        q.addBindValue(content);
        q.exec();

        emit eventReceived(ts, agentId, type, content);
        sendResponse(socket, 200, "application/json", R"json({"status":"ok"})json");
        return;
    }
}
