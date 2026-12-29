#pragma once

#include "SecurityGuard.hpp"

#include <QHash>
#include <QNetworkAccessManager>
#include <QObject>
#include <QSqlDatabase>
#include <QStringList>
#include <QTcpServer>

struct BackendConfig {
    QString baseUrl;
    QString apiKey;
};

class LlmProxyServer : public QObject {
    Q_OBJECT
public:
    explicit LlmProxyServer(QObject* parent = nullptr);
    ~LlmProxyServer() override;

    void clearBackends();
    void addBackend(const QString& name, const QString& baseUrl, const QString& apiKey = {});
    void setDefaultBackend(const QString& name);
    QStringList backendNames() const;

    void configureSecurity(bool redactSecrets, int loopThreshold, int loopWindowSec, bool blockLoops);
    void setMaxRequestBodyBytes(qint64 bytes);

    bool start(quint16 listenPort = 8888, const QString& dbPath = "agents_monitor.db");
    quint16 serverPort() const { return server_.serverPort(); }

signals:
    void traceCaptured(const QString& ts, const QString& agentId,
                       const QString& eventType, const QString& payload);
    void traceSaved(qint64 traceId, const QString& agentId, const QString& backend);
    void loopDetected(const QString& agentId, int repeatCount, bool blocked);

private slots:
    void onNewConnection();

private:
    struct RouteInfo {
        QString agentId = "default-agent";
        QString backendName;
        QString upstreamPath;
    };

    struct ParsedResponse {
        QString fullText;
        QStringList toolCalls;
        int promptTokens = 0;
        int completionTokens = 0;
    };

    QTcpServer server_;
    QNetworkAccessManager nam_;
    QSqlDatabase db_;
    SecurityGuard guard_;

    QHash<QString, BackendConfig> backends_;
    QString defaultBackend_ = "ollama";
    qint64 maxRequestBodyBytes_ = 16 * 1024 * 1024;

    bool initDatabase(const QString& dbPath);
    RouteInfo parseRoute(const QString& rawPath) const;
    void forwardRequest(QTcpSocket* clientSocket, const QByteArray& rawHeaders, const QByteArray& reqBody);
    void sendErrorResponse(QTcpSocket* socket, int statusCode, const QByteArray& message);

    static QString extractModel(const QByteArray& reqBody);
    static QString summarizeRequest(const QString& backend, const QString& path, const QByteArray& body);
    static ParsedResponse parseResponseBody(const QByteArray& body);

    qint64 saveTraceToDb(const QString& isoTs, const QString& agentId, const QString& backend,
                         const QString& model, const QString& path, int statusCode,
                         qint64 elapsedMs, const ParsedResponse& parsed,
                         const QByteArray& reqBody, const QByteArray& rawResp);
};
