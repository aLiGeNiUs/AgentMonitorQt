#pragma once

#include <QObject>
#include <QSqlDatabase>
#include <QTcpServer>

class QTcpSocket;

struct RemoteAgentInfo {
    QString agentId;
    QString platform;
    QString host;
    double cpuPercent = 0.0;
    double ramMb = 0.0;
    double gpuVramMb = 0.0;
    QString status;
    QString task;
    qint64 lastSeenEpoch = 0;
};

class EventServer : public QObject {
    Q_OBJECT
public:
    explicit EventServer(QObject* parent = nullptr);
    ~EventServer() override;

    void setAuthToken(const QString& token);
    void setMaxRequestBodyBytes(qint64 bytes);
    bool start(quint16 port = 9099, const QString& dbPath = "agents_monitor.db");
    void stop();
    quint16 serverPort() const { return server_.serverPort(); }

signals:
    void eventReceived(const QString& ts, const QString& agentId,
                       const QString& eventType, const QString& payload);
    void heartbeatReceived(const RemoteAgentInfo& info);

private slots:
    void onNewConnection();

private:
    QTcpServer server_;
    QSqlDatabase db_;
    QString connName_;
    QString authToken_;
    qint64 maxRequestBodyBytes_ = 1024 * 1024;

    bool initDatabase(const QString& dbPath);
    bool isAuthorized(const QByteArray& rawHeaders) const;
    void handleHttpRequest(QTcpSocket* socket, const QByteArray& rawHeaders, const QByteArray& body);
    void sendResponse(QTcpSocket* socket, int statusCode, const QByteArray& contentType, const QByteArray& body);
};
