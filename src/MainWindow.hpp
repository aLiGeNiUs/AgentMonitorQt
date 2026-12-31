#pragma once

#include "AppSettings.hpp"
#include "AuditLog.hpp"
#include "DbRetentionManager.hpp"
#include "EventServer.hpp"
#include "GpuMonitor.hpp"
#include "LlmProxyServer.hpp"
#include "LogHighlighter.hpp"
#include "ProcMonitor.hpp"
#include "SparklineWidget.hpp"
#include "TraceHistoryWidget.hpp"

#include <QAction>
#include <QCloseEvent>
#include <QComboBox>
#include <QFrame>
#include <QHash>
#include <QLabel>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSet>
#include <QStringList>
#include <QSystemTrayIcon>
#include <QTabWidget>
#include <QTableWidget>
#include <QTimer>

class PortsWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void refreshProcesses();
    void onAgentSelected(int row, int col);
    void onShowAllLogs();
    void onClearLiveLogs();
    void onEventReceived(const QString& ts, const QString& agentId,
                         const QString& eventType, const QString& payload);
    void onRemoteHeartbeat(const RemoteAgentInfo& info);
    void onLoopDetected(const QString& agentId, int repeatCount, bool blocked);
    void onBudgetExceeded(const QString& agentId, int usedRequests, qint64 usedTokens);
    void onGpuUpdated(const GpuTelemetry& info);
    void killSelectedAgent();
    void exportStatistics();
    void toggleTheme();
    void openSettings();
    void openConnectDialog();
    void openSelfCheck();
    void onTrayActivated(QSystemTrayIcon::ActivationReason reason);

private:
    void buildUi();
    QFrame* createKpiCard(const QString& valueObjectName,
                          QLabel*& outTitleLabel, QLabel*& outValueLabel,
                          QWidget* extraWidget = nullptr);
    void applyConfig(bool initialLoad);
    void applyAppearanceAndLanguage();
    void updateSignatureLabel();
    void setupSystemTray();
    void checkAlerts(const QVector<AgentProcess>& currentProcs);
    void pruneOfflineCloudAgents();
    void refreshDbKpis();
    void notifyUser(const QString& title, const QString& message,
                    QSystemTrayIcon::MessageIcon icon = QSystemTrayIcon::Warning);

    QString dbPath_ = "agents_monitor.db";
    AppConfig config_;
    AuditLog auditLog_;

    ProcMonitor procMonitor_;
    GpuMonitor gpuMonitor_;
    EventServer eventServer_;
    LlmProxyServer llmProxy_;
    DbRetentionManager* retentionMgr_ = nullptr;
    QTimer refreshTimer_;
    int tickCounter_ = 0;

    // Header bar widgets
    QLabel* titleLbl_ = nullptr;
    QLabel* verBadge_ = nullptr;
    QLabel* proxyPill_ = nullptr;
    QLabel* eventsPill_ = nullptr;
    QPushButton* connectBtn_ = nullptr;
    QComboBox* langCombo_ = nullptr;
    QPushButton* themeBtn_ = nullptr;
    QPushButton* selfCheckBtn_ = nullptr;
    QPushButton* settingsBtn_ = nullptr;
    QPushButton* exportBtn_ = nullptr;

    // KPI widgets
    QLabel* kpiAgentsTitle_ = nullptr;
    QLabel* kpiAgentsVal_ = nullptr;
    QLabel* kpiRamTitle_ = nullptr;
    QLabel* kpiRamVal_ = nullptr;
    SparklineWidget* ramSparkline_ = nullptr;
    QLabel* kpiGpuTitle_ = nullptr;
    QLabel* kpiGpuVal_ = nullptr;
    QLabel* kpiRequestsTitle_ = nullptr;
    QLabel* kpiRequestsVal_ = nullptr;
    QLabel* kpiTokensTitle_ = nullptr;
    QLabel* kpiTokensVal_ = nullptr;

    // Left panel widgets
    QLabel* agentsTitle_ = nullptr;
    QLabel* agentsSub_ = nullptr;
    QTableWidget* table_ = nullptr;
    QPushButton* btnKill_ = nullptr;

    // Right panel widgets
    QTabWidget* rightTabs_ = nullptr;
    QLabel* detailHeader_ = nullptr;
    QPushButton* btnShowAll_ = nullptr;
    QPushButton* btnClear_ = nullptr;
    QPlainTextEdit* traceView_ = nullptr;
    LogHighlighter* logHighlighter_ = nullptr;
    TraceHistoryWidget* historyWidget_ = nullptr;
    PortsWidget* portsWidget_ = nullptr;
    QLabel* signatureLabel_ = nullptr;

    // Runtime state
    QString selectedAgent_;
    QHash<QString, QStringList> agentLogs_;
    QStringList allLogs_;
    QHash<QString, RemoteAgentInfo> remoteAgents_;
    GpuTelemetry lastGpu_;
    bool gpuPolledOnce_ = false;

    // System tray
    QSystemTrayIcon* trayIcon_ = nullptr;
    QAction* actToggle_ = nullptr;
    QAction* actConnect_ = nullptr;
    QAction* actTheme_ = nullptr;
    QAction* actSettings_ = nullptr;
    QAction* actExport_ = nullptr;
    QAction* actQuit_ = nullptr;

    bool forceQuit_ = false;
    QHash<int, QString> activePids_;
    QSet<int> intentionallyKilledPids_;
    QSet<int> ramAlertedPids_;
};
