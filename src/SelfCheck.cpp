#include "SelfCheck.hpp"
#include "EventServer.hpp"
#include "LlmProxyServer.hpp"
#include "PortMonitor.hpp"
#include "ProcMonitor.hpp"

#include <QEventLoop>
#include <QHostAddress>
#include <QProcess>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>
#include <QUuid>

namespace {

QString uniqueConn(const char* prefix) {
    return QString("%1_%2").arg(QString::fromLatin1(prefix),
                                QUuid::createUuid().toString(QUuid::WithoutBraces));
}

QByteArray loopbackHttp(quint16 port, const QByteArray& rawRequest, int timeoutMs) {
    QTcpSocket sock;
    QByteArray response;
    QEventLoop loop;

    QObject::connect(&sock, &QTcpSocket::connected, &sock, [&]() {
        sock.write(rawRequest);
        sock.flush();
    });
    QObject::connect(&sock, &QTcpSocket::readyRead, &sock, [&]() {
        response += sock.readAll();
    });
    QObject::connect(&sock, &QTcpSocket::disconnected, &loop, &QEventLoop::quit);
    QTimer::singleShot(timeoutMs, &loop, &QEventLoop::quit);

    sock.connectToHost(QHostAddress::LocalHost, port);
    loop.exec();
    response += sock.readAll();
    return response;
}

SelfCheckResult checkSqlite() {
    SelfCheckResult r;
    r.name = "SQLite (WAL)";
    QTemporaryDir tmp;
    if (!tmp.isValid()) {
        r.status = SelfCheckResult::Failed;
        r.detail = "Cannot create temporary directory";
        return r;
    }

    const QString conn = uniqueConn("selfcheck_sqlite");
    bool ok = false;
    QString err;
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", conn);
        db.setDatabaseName(tmp.filePath("selfcheck.db"));
        if (db.open()) {
            QSqlQuery q(db);
            ok = q.exec("PRAGMA journal_mode = WAL;") &&
                 q.exec("CREATE TABLE t (id INTEGER PRIMARY KEY, v TEXT);") &&
                 q.exec("INSERT INTO t (v) VALUES ('ok');");
            if (ok && q.exec("SELECT v FROM t;") && q.next()) {
                ok = (q.value(0).toString() == QLatin1String("ok"));
            } else {
                ok = false;
            }
            if (!ok) err = q.lastError().text();
            db.close();
        } else {
            err = db.lastError().text();
        }
    }
    QSqlDatabase::removeDatabase(conn);

    r.status = ok ? SelfCheckResult::Passed : SelfCheckResult::Failed;
    r.detail = ok ? QStringLiteral("WAL + write/read OK") : ("SQLite error: " + err);
    return r;
}

SelfCheckResult checkProxy() {
    SelfCheckResult r;
    r.name = "LLM Proxy loopback";
    QTemporaryDir tmp;
    if (!tmp.isValid()) {
        r.status = SelfCheckResult::Failed;
        r.detail = "Cannot create temporary directory";
        return r;
    }

    LlmProxyServer proxy;
    proxy.clearBackends();
    proxy.setDefaultBackend("missing");
    proxy.configureSecurity(true, 4, 60, false);
    proxy.configureBudget(false, 0, 0, 3600);
    if (!proxy.start(0, tmp.filePath("selfcheck_proxy.db"))) {
        r.status = SelfCheckResult::Failed;
        r.detail = "Failed to start proxy on an ephemeral port";
        return r;
    }

    const QByteArray resp = loopbackHttp(
        proxy.serverPort(),
        "GET /agent/selfcheck/missing/ HTTP/1.1\r\nHost: 127.0.0.1\r\nContent-Length: 0\r\n\r\n",
        3000);
    proxy.stop();

    const bool ok = resp.startsWith("HTTP/1.1 404") && resp.contains("Unknown backend");
    r.status = ok ? SelfCheckResult::Passed : SelfCheckResult::Failed;
    r.detail = ok ? QStringLiteral("Ephemeral port accepted, routed and answered 404")
                  : ("Unexpected response: " + QString::fromUtf8(resp.left(120)));
    return r;
}

SelfCheckResult checkEventServer() {
    SelfCheckResult r;
    r.name = "Event Server loopback";
    QTemporaryDir tmp;
    if (!tmp.isValid()) {
        r.status = SelfCheckResult::Failed;
        r.detail = "Cannot create temporary directory";
        return r;
    }

    EventServer server;
    server.setAuthToken("selfcheck-token");
    if (!server.start(0, tmp.filePath("selfcheck_events.db"))) {
        r.status = SelfCheckResult::Failed;
        r.detail = "Failed to start event server on an ephemeral port";
        return r;
    }

    const QByteArray health = loopbackHttp(
        server.serverPort(),
        "GET /health HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n", 3000);
    const QByteArray unauthorized = loopbackHttp(
        server.serverPort(),
        "POST /heartbeat HTTP/1.1\r\nHost: 127.0.0.1\r\nContent-Type: application/json\r\nContent-Length: 2\r\n\r\n{}",
        3000);
    server.stop();

    const bool healthOk = health.startsWith("HTTP/1.1 200") && health.contains("\"ok\"");
    const bool authOk = unauthorized.startsWith("HTTP/1.1 401");
    r.status = (healthOk && authOk) ? SelfCheckResult::Passed : SelfCheckResult::Failed;
    if (r.status == SelfCheckResult::Passed) {
        r.detail = "Health 200 OK, unauthenticated heartbeat rejected (401)";
    } else {
        r.detail = QString("health=%1 auth=%2")
                       .arg(QString::fromUtf8(health.left(24)))
                       .arg(QString::fromUtf8(unauthorized.left(24)));
    }
    return r;
}

SelfCheckResult checkProcessTelemetry(const AppConfig& cfg) {
    SelfCheckResult r;
    r.name = "Process telemetry";
    ProcMonitor monitor(cfg.agentKeywords, cfg.ignoreKeywords);
    const auto procs = monitor.scan();
    r.status = SelfCheckResult::Passed;
    r.detail = QString("%1 agent process(es) matched").arg(procs.size());
    return r;
}

SelfCheckResult checkPortBindings(const AppConfig& cfg) {
    SelfCheckResult r;
    r.name = "Port bindings";
    if (!PortMonitor::isSupported()) {
        r.status = SelfCheckResult::Warning;
        r.detail = "Port-to-PID mapping is only available on Windows";
        return r;
    }
    const auto binds = PortMonitor::listActiveBindings(8888, 9099, cfg.agentKeywords, cfg.ignoreKeywords);
    r.status = SelfCheckResult::Passed;
    r.detail = QString("%1 binding(s) visible").arg(binds.size());
    return r;
}

SelfCheckResult checkGpu() {
    SelfCheckResult r;
    r.name = "GPU (nvidia-smi)";
    const QString exe = QStandardPaths::findExecutable("nvidia-smi");
    if (exe.isEmpty()) {
        r.status = SelfCheckResult::Warning;
        r.detail = "nvidia-smi not found on PATH (optional)";
        return r;
    }
    QProcess proc;
    proc.start(exe, {"--query-gpu=name,memory.used,memory.total", "--format=csv,noheader,nounits"});
    if (!proc.waitForFinished(2500) || proc.exitCode() != 0) {
        if (proc.state() != QProcess::NotRunning) {
            proc.kill();
            proc.waitForFinished(500);
        }
        r.status = SelfCheckResult::Warning;
        r.detail = "nvidia-smi did not return telemetry (optional)";
        return r;
    }
    const QString out = QString::fromUtf8(proc.readAllStandardOutput()).trimmed();
    r.status = out.isEmpty() ? SelfCheckResult::Warning : SelfCheckResult::Passed;
    r.detail = out.isEmpty() ? QStringLiteral("No GPU rows returned (optional)") : out.section('\n', 0, 0);
    return r;
}

SelfCheckResult checkLivePort(const QString& name, quint16 port) {
    SelfCheckResult r;
    r.name = name;
    QTcpSocket sock;
    sock.connectToHost(QHostAddress::LocalHost, port);
    const bool ok = sock.waitForConnected(500);
    if (ok) sock.abort();
    r.status = ok ? SelfCheckResult::Passed : SelfCheckResult::Warning;
    r.detail = ok ? QString("Listening on 127.0.0.1:%1").arg(port)
                  : QString("Not listening on 127.0.0.1:%1").arg(port);
    return r;
}

} // namespace

QVector<SelfCheckResult> SelfCheck::run(const AppConfig& cfg, quint16 liveProxyPort, quint16 liveEventPort) {
    QVector<SelfCheckResult> results;
    results.push_back(checkSqlite());
    results.push_back(checkProxy());
    results.push_back(checkEventServer());
    results.push_back(checkProcessTelemetry(cfg));
    results.push_back(checkPortBindings(cfg));
    results.push_back(checkGpu());
    results.push_back(checkLivePort("Live proxy listener", liveProxyPort));
    results.push_back(checkLivePort("Live event listener", liveEventPort));
    return results;
}
