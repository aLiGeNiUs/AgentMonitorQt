#include "MainWindow.hpp"
#include "AgentConnectDialog.hpp"
#include "I18nManager.hpp"
#include "PortsWidget.hpp"
#include "SarifExporter.hpp"
#include "SelfCheckDialog.hpp"
#include "SettingsDialog.hpp"
#include "StatsExporter.hpp"
#include "ThemeManager.hpp"

#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QIcon>
#include <QMenu>
#include <QMessageBox>
#include <QSignalBlocker>
#include <QSplitter>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QStatusBar>
#include <QStyle>
#include <QVBoxLayout>

namespace {

QVector<QPair<AgentProcess, int>> orderByProcessTree(const QVector<AgentProcess>& procs) {
    const int n = procs.size();
    QHash<int, int> indexByPid;
    for (int i = 0; i < n; ++i) indexByPid.insert(procs[i].pid, i);

    QVector<int> parentIdx(n, -1);
    for (int i = 0; i < n; ++i) {
        const auto it = indexByPid.constFind(procs[i].parentPid);
        if (it != indexByPid.constEnd() && it.value() != i) parentIdx[i] = it.value();
    }

    // Break any parent cycles left by PID reuse so the graph stays a forest.
    for (int i = 0; i < n; ++i) {
        int cur = i;
        QSet<int> seen;
        while (cur != -1) {
            if (seen.contains(cur)) {
                parentIdx[cur] = -1;
                break;
            }
            seen.insert(cur);
            cur = parentIdx[cur];
        }
    }

    QHash<int, QVector<int>> children;
    QVector<int> roots;
    for (int i = 0; i < n; ++i) {
        if (parentIdx[i] == -1) roots.push_back(i);
        else children[parentIdx[i]].push_back(i);
    }

    QVector<QPair<AgentProcess, int>> out;
    out.reserve(n);
    struct Frame { int idx; int depth; };
    QVector<Frame> stack;
    for (int r = roots.size() - 1; r >= 0; --r) stack.push_back({roots[r], 0});
    while (!stack.isEmpty()) {
        const Frame f = stack.takeLast();
        out.push_back({procs[f.idx], f.depth});
        const auto chIt = children.constFind(f.idx);
        if (chIt != children.constEnd()) {
            const QVector<int>& ch = chIt.value();
            for (int c = ch.size() - 1; c >= 0; --c) stack.push_back({ch[c], f.depth + 1});
        }
    }
    return out;
}

} // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      config_(AppSettings::load()),
      auditLog_(dbPath_),
      procMonitor_(config_.agentKeywords, config_.ignoreKeywords),
      gpuMonitor_(this),
      eventServer_(this),
      llmProxy_(this) {

    resize(1360, 800);
    setMinimumSize(1120, 680);
    buildUi();
    setupSystemTray();
    applyConfig(true);
    applyAppearanceAndLanguage();

    // 1. Events & Cloud Heartbeats Server (Port 9099)
    connect(&eventServer_, &EventServer::eventReceived, this, &MainWindow::onEventReceived);
    connect(&eventServer_, &EventServer::heartbeatReceived, this, &MainWindow::onRemoteHeartbeat);
    if (!eventServer_.start(9099, dbPath_)) {
        QMessageBox::warning(this,
                             I18nManager::tr(config_.language, "warn_title"),
                             I18nManager::tr(config_.language, "warn_port_9099"));
    }

    // 2. Multi-Backend LLM Reverse Proxy (Port 8888)
    connect(&llmProxy_, &LlmProxyServer::traceCaptured, this, &MainWindow::onEventReceived);
    connect(&llmProxy_, &LlmProxyServer::loopDetected, this, &MainWindow::onLoopDetected);
    connect(&llmProxy_, &LlmProxyServer::budgetExceeded, this, &MainWindow::onBudgetExceeded);
    connect(&llmProxy_, &LlmProxyServer::traceSaved, this, [this]() {
        refreshDbKpis();
        if (rightTabs_->currentWidget() == historyWidget_) {
            historyWidget_->reload();
        }
    });
    if (!llmProxy_.start(8888, dbPath_)) {
        QMessageBox::warning(this,
                             I18nManager::tr(config_.language, "warn_title"),
                             I18nManager::tr(config_.language, "warn_port_8888"));
    }

    // 3. Background SQLite Retention Manager
    RetentionPolicy policy;
    policy.pruneRawAfterDays = config_.pruneRawAfterDays;
    policy.deleteRowsAfterDays = config_.deleteRowsAfterDays;
    policy.intervalHours = 6;

    retentionMgr_ = new DbRetentionManager(dbPath_, policy, this);
    connect(retentionMgr_, &DbRetentionManager::cleanupFinished, this,
            [this](int pruned, int deleted, qint64 sizeKb) {
        statusBar()->showMessage(
            I18nManager::tr(config_.language, "status_ready").arg(sizeKb)
        );
        if (pruned > 0 || deleted > 0) {
            traceView_->appendPlainText(
                QString("[DB] retention pruned=%1 deleted=%2 size=%3 KB")
                    .arg(pruned).arg(deleted).arg(sizeKb));
        }
    });
    retentionMgr_->start();

    // 4. GPU Monitor & /proc Refresh Timer
    connect(&gpuMonitor_, &GpuMonitor::telemetryUpdated, this, &MainWindow::onGpuUpdated);
    refreshDbKpis();
    gpuMonitor_.poll();

    connect(&refreshTimer_, &QTimer::timeout, this, &MainWindow::refreshProcesses);
    refreshTimer_.start(2000);
    refreshProcesses();
}

QFrame* MainWindow::createKpiCard(const QString& valueObjectName,
                                  QLabel*& outTitleLabel, QLabel*& outValueLabel,
                                  QWidget* extraWidget) {
    auto* card = new QFrame(this);
    card->setObjectName("kpiCard");
    auto* lay = new QVBoxLayout(card);
    lay->setContentsMargins(14, 10, 14, 10);
    lay->setSpacing(3);

    outTitleLabel = new QLabel(card);
    outTitleLabel->setObjectName("kpiTitle");

    outValueLabel = new QLabel("0", card);
    outValueLabel->setObjectName(valueObjectName);
    outValueLabel->setLayoutDirection(Qt::LeftToRight);

    lay->addWidget(outTitleLabel);
    lay->addWidget(outValueLabel);
    if (extraWidget) lay->addWidget(extraWidget);
    return card;
}

void MainWindow::buildUi() {
    auto* central = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(16, 14, 16, 10);
    rootLayout->setSpacing(12);

    // =========================================================
    // 1. Header Bar
    // =========================================================
    auto* headerBar = new QFrame(central);
    headerBar->setObjectName("headerBar");
    auto* headerLayout = new QHBoxLayout(headerBar);
    headerLayout->setContentsMargins(16, 10, 16, 10);
    headerLayout->setSpacing(8);

    titleLbl_ = new QLabel(headerBar);
    titleLbl_->setObjectName("appTitle");

    verBadge_ = new QLabel("v1.0", headerBar);
    verBadge_->setObjectName("versionBadge");
    verBadge_->setLayoutDirection(Qt::LeftToRight);

    proxyPill_ = new QLabel("● Proxy :8888", headerBar);
    proxyPill_->setObjectName("pillOnline");
    proxyPill_->setLayoutDirection(Qt::LeftToRight);

    eventsPill_ = new QLabel("● Cloud/Events :9099", headerBar);
    eventsPill_->setObjectName("pillCyan");
    eventsPill_->setLayoutDirection(Qt::LeftToRight);

    connectBtn_ = new QPushButton(headerBar);
    connectBtn_->setObjectName("accentBtn");
    connect(connectBtn_, &QPushButton::clicked, this, &MainWindow::openConnectDialog);

    langCombo_ = new QComboBox(headerBar);
    langCombo_->setMinimumWidth(160);
    langCombo_->addItem("", QStringLiteral("auto"));
    for (const auto& entry : I18nManager::supportedLanguages()) {
        langCombo_->addItem(entry.nativeName + " (" + entry.code.toUpper() + ")", entry.code);
    }
    connect(langCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
        const QString code = langCombo_->itemData(idx).toString();
        if (config_.language == code) return;
        config_.language = code;
        AppSettings::save(config_);
        applyAppearanceAndLanguage();
        refreshProcesses();
    });

    themeBtn_ = new QPushButton(headerBar);
    themeBtn_->setObjectName("themeBtn");
    connect(themeBtn_, &QPushButton::clicked, this, &MainWindow::toggleTheme);

    selfCheckBtn_ = new QPushButton(headerBar);
    connect(selfCheckBtn_, &QPushButton::clicked, this, &MainWindow::openSelfCheck);

    settingsBtn_ = new QPushButton(headerBar);
    connect(settingsBtn_, &QPushButton::clicked, this, &MainWindow::openSettings);

    exportBtn_ = new QPushButton(headerBar);
    exportBtn_->setObjectName("primaryBtn");
    connect(exportBtn_, &QPushButton::clicked, this, &MainWindow::exportStatistics);

    headerLayout->addWidget(titleLbl_);
    headerLayout->addWidget(verBadge_);
    headerLayout->addSpacing(4);
    headerLayout->addWidget(proxyPill_);
    headerLayout->addWidget(eventsPill_);
    headerLayout->addStretch();
    headerLayout->addWidget(connectBtn_);
    headerLayout->addWidget(langCombo_);
    headerLayout->addWidget(themeBtn_);
    headerLayout->addWidget(selfCheckBtn_);
    headerLayout->addWidget(settingsBtn_);
    headerLayout->addWidget(exportBtn_);

    rootLayout->addWidget(headerBar);

    // =========================================================
    // 2. KPI Cards Row
    // =========================================================
    auto* kpiRow = new QHBoxLayout();
    kpiRow->setSpacing(10);

    ramSparkline_ = new SparklineWidget(central);

    kpiRow->addWidget(createKpiCard("kpiValueEmerald", kpiAgentsTitle_, kpiAgentsVal_), 1);
    kpiRow->addWidget(createKpiCard("kpiValueCyan", kpiRamTitle_, kpiRamVal_, ramSparkline_), 2);
    kpiRow->addWidget(createKpiCard("kpiValueViolet", kpiGpuTitle_, kpiGpuVal_), 2);
    kpiRow->addWidget(createKpiCard("kpiValueIndigo", kpiRequestsTitle_, kpiRequestsVal_), 1);
    kpiRow->addWidget(createKpiCard("kpiValueAmber", kpiTokensTitle_, kpiTokensVal_), 1);
    rootLayout->addLayout(kpiRow);

    // =========================================================
    // 3. Main Split Dashboard
    // =========================================================
    auto* splitter = new QSplitter(Qt::Horizontal, central);

    // --- Agents Card (/proc + Cloud) ---
    auto* leftCard = new QFrame(splitter);
    leftCard->setObjectName("card");
    auto* leftLayout = new QVBoxLayout(leftCard);
    leftLayout->setContentsMargins(14, 14, 14, 14);
    leftLayout->setSpacing(10);

    auto* leftTitleRow = new QHBoxLayout();
    agentsTitle_ = new QLabel(leftCard);
    agentsTitle_->setObjectName("sectionTitle");
    agentsSub_ = new QLabel("/proc + Cloud", leftCard);
    agentsSub_->setObjectName("mutedLabel");
    agentsSub_->setLayoutDirection(Qt::LeftToRight);
    leftTitleRow->addWidget(agentsTitle_);
    leftTitleRow->addStretch();
    leftTitleRow->addWidget(agentsSub_);
    leftLayout->addLayout(leftTitleRow);

    table_ = new QTableWidget(0, 4, leftCard);
    table_->verticalHeader()->setVisible(false);
    table_->verticalHeader()->setDefaultSectionSize(36);
    table_->setAlternatingRowColors(true);
    table_->setShowGrid(false);
    table_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    connect(table_, &QTableWidget::cellClicked, this, &MainWindow::onAgentSelected);
    leftLayout->addWidget(table_);

    btnKill_ = new QPushButton(leftCard);
    btnKill_->setObjectName("dangerBtn");
    connect(btnKill_, &QPushButton::clicked, this, &MainWindow::killSelectedAgent);
    leftLayout->addWidget(btnKill_);

    // --- Live Stream + SQLite History Tabs ---
    rightTabs_ = new QTabWidget(splitter);

    auto* liveTab = new QWidget(rightTabs_);
    auto* liveLayout = new QVBoxLayout(liveTab);
    liveLayout->setContentsMargins(12, 12, 12, 12);
    liveLayout->setSpacing(10);

    auto* liveHeaderRow = new QHBoxLayout();
    detailHeader_ = new QLabel(liveTab);
    detailHeader_->setObjectName("sectionTitle");

    btnShowAll_ = new QPushButton(liveTab);
    btnClear_ = new QPushButton(liveTab);
    connect(btnShowAll_, &QPushButton::clicked, this, &MainWindow::onShowAllLogs);
    connect(btnClear_, &QPushButton::clicked, this, &MainWindow::onClearLiveLogs);

    liveHeaderRow->addWidget(detailHeader_);
    liveHeaderRow->addStretch();
    liveHeaderRow->addWidget(btnShowAll_);
    liveHeaderRow->addWidget(btnClear_);
    liveLayout->addLayout(liveHeaderRow);

    traceView_ = new QPlainTextEdit(liveTab);
    traceView_->setReadOnly(true);
    traceView_->setLayoutDirection(Qt::LeftToRight);
    traceView_->setMaximumBlockCount(1500);
    logHighlighter_ = new LogHighlighter(traceView_->document(), config_.darkMode);
    liveLayout->addWidget(traceView_);

    historyWidget_ = new TraceHistoryWidget(dbPath_, rightTabs_);
    portsWidget_ = new PortsWidget(rightTabs_);

    rightTabs_->addTab(liveTab, "");
    rightTabs_->addTab(historyWidget_, "");
    rightTabs_->addTab(portsWidget_, "");

    connect(rightTabs_, &QTabWidget::currentChanged, this, [this](int index) {
        if (rightTabs_->widget(index) == historyWidget_) {
            historyWidget_->reload();
        } else if (rightTabs_->widget(index) == portsWidget_) {
            portsWidget_->refresh();
        }
    });

    splitter->addWidget(leftCard);
    splitter->addWidget(rightTabs_);
    splitter->setSizes({460, 900});
    rootLayout->addWidget(splitter, 1);

    setCentralWidget(central);

    // =========================================================
    // 4. Permanent Single-Line Developer Signature
    // =========================================================
    signatureLabel_ = new QLabel(this);
    signatureLabel_->setObjectName("signatureLabel");
    signatureLabel_->setLayoutDirection(Qt::LeftToRight);
    signatureLabel_->setTextFormat(Qt::RichText);
    signatureLabel_->setOpenExternalLinks(true);
    statusBar()->addPermanentWidget(signatureLabel_);
}

void MainWindow::updateSignatureLabel() {
    if (!signatureLabel_) return;
    const QString linkHex = ThemeManager::colors(config_.darkMode).linkColor.name();
    signatureLabel_->setText(
        QString("© 2027 The Hackers | Ali Al-Kazaly (علي عاصف) – aLi GeNiUs  •  "
                "🔗 <a href='https://www.youtube.com/@aLiGeNiUs.TheHackers' "
                "style='color:%1; text-decoration:none; font-weight:600;'>"
                "https://www.youtube.com/@aLiGeNiUs.TheHackers</a>").arg(linkHex)
    );
}

void MainWindow::applyAppearanceAndLanguage() {
    const QString lang = I18nManager::resolveLanguage(config_.language);
    const bool isRtl = I18nManager::isRightToLeft(lang);
    const Qt::LayoutDirection dir = isRtl ? Qt::RightToLeft : Qt::LeftToRight;
    auto T = [&](const char* key) { return I18nManager::tr(lang, key); };

    // 1. Apply global Qt direction FIRST, then reapply theme QSS (re-polishes every widget cleanly)
    qApp->setLayoutDirection(dir);
    ThemeManager::applyTheme(qApp, config_.darkMode, isRtl);

    if (logHighlighter_) logHighlighter_->setDarkMode(config_.darkMode);
    if (ramSparkline_) ramSparkline_->setStrokeColor(ThemeManager::colors(config_.darkMode).sparklineStroke);
    updateSignatureLabel();

    // 2. Sync KPI value alignments with active direction
    const Qt::Alignment valAlign = isRtl ? (Qt::AlignRight | Qt::AlignVCenter)
                                         : (Qt::AlignLeft | Qt::AlignVCenter);
    kpiAgentsVal_->setAlignment(valAlign);
    kpiRamVal_->setAlignment(valAlign);
    kpiGpuVal_->setAlignment(valAlign);
    kpiRequestsVal_->setAlignment(valAlign);
    kpiTokensVal_->setAlignment(valAlign);

    // 3. Retranslate Header Bar
    setWindowTitle(T("window_title"));
    titleLbl_->setText(T("app_title"));
    connectBtn_->setText("🔗 " + T("connect_btn"));
    themeBtn_->setText(config_.darkMode ? ("☀ " + T("theme_light_btn")) : ("☾ " + T("theme_dark_btn")));
    selfCheckBtn_->setText("🩺 " + T("selfcheck_btn"));
    selfCheckBtn_->setToolTip(T("selfcheck_title"));
    settingsBtn_->setText("⚙ " + T("settings_btn"));
    exportBtn_->setText("⬇ " + T("export_btn"));

    if (langCombo_) {
        QSignalBlocker blocker(langCombo_);
        langCombo_->setItemText(0, "🌐 " + T("lang_auto"));
        const int idx = langCombo_->findData(config_.language.isEmpty() ? QStringLiteral("auto") : config_.language);
        if (idx >= 0) langCombo_->setCurrentIndex(idx);
    }

    // 4. Retranslate KPI Titles
    kpiAgentsTitle_->setText(T("kpi_agents"));
    kpiRamTitle_->setText(T("kpi_ram"));
    kpiGpuTitle_->setText(T("kpi_gpu"));
    kpiRequestsTitle_->setText(T("kpi_requests"));
    kpiTokensTitle_->setText(T("kpi_tokens"));

    // 5. Retranslate Left Panel & Table
    agentsTitle_->setText(T("agents_title"));
    btnKill_->setText(T("kill_btn"));
    table_->setHorizontalHeaderLabels({
        T("col_pid_src"), T("col_agent"), T("col_cpu"), T("col_ram")
    });

    // 6. Retranslate Tabs & Live Stream
    rightTabs_->setTabText(0, T("tab_live"));
    rightTabs_->setTabText(1, T("tab_history"));
    rightTabs_->setTabText(2, T("tab_ports"));
    btnShowAll_->setText(T("show_all_btn"));
    btnClear_->setText(T("clear_btn"));
    detailHeader_->setText(selectedAgent_.isEmpty()
                               ? T("live_header_all")
                               : T("live_header_agent").arg(selectedAgent_));

    const QString ph = T("live_placeholder");
    traceView_->setPlaceholderText(isRtl ? (QChar(0x200F) + ph) : ph);

    // 7. Retranslate History Widget
    if (historyWidget_) {
        historyWidget_->applyLanguage(lang);
    }
    if (portsWidget_) {
        portsWidget_->applyLanguage(lang);
    }

    // 8. Retranslate System Tray & StatusBar
    if (trayIcon_) trayIcon_->setToolTip(T("window_title") + " (Proxy :8888 | Cloud :9099)");
    if (actToggle_) actToggle_->setText(T("tray_toggle"));
    if (actConnect_) actConnect_->setText(T("tray_connect"));
    if (actTheme_) actTheme_->setText(T("tray_theme"));
    if (actSettings_) actSettings_->setText(T("tray_settings"));
    if (actExport_) actExport_->setText(T("tray_export"));
    if (actQuit_) actQuit_->setText(T("tray_quit"));

    if (gpuPolledOnce_) {
        onGpuUpdated(lastGpu_);
    } else {
        kpiGpuVal_->setText(T("gpu_checking"));
    }

    statusBar()->showMessage(
        T("status_ready").arg(QFileInfo(dbPath_).size() / 1024)
    );

    if (centralWidget() && centralWidget()->layout()) {
        centralWidget()->layout()->activate();
    }
    update();
}

void MainWindow::toggleTheme() {
    config_.darkMode = !config_.darkMode;
    AppSettings::save(config_);
    applyAppearanceAndLanguage();
    refreshProcesses();
}

void MainWindow::applyConfig(bool initialLoad) {
    procMonitor_.setFilters(config_.agentKeywords, config_.ignoreKeywords);
    eventServer_.setAuthToken(config_.cloudAuthToken);

    llmProxy_.clearBackends();
    llmProxy_.addBackend("ollama", config_.ollamaUrl);
    llmProxy_.addBackend("llama", config_.llamaUrl);
    llmProxy_.addBackend("openai", config_.openaiUrl, config_.openaiApiKey);
    for (auto it = config_.customBackends.cbegin(); it != config_.customBackends.cend(); ++it) {
        llmProxy_.addBackend(it.key(), it.value());
    }
    llmProxy_.setDefaultBackend(config_.defaultBackend);
    llmProxy_.configureSecurity(config_.redactSecrets, config_.loopThreshold,
                                config_.loopWindowSec, config_.blockLoops);
    llmProxy_.configureBudget(config_.budgetEnabled, config_.budgetMaxRequests,
                              config_.budgetMaxTokens, config_.budgetWindowSec);

    if (portsWidget_) {
        portsWidget_->setConfig(config_.agentKeywords, config_.ignoreKeywords, 8888, 9099);
    }

    if (historyWidget_) {
        historyWidget_->setBackends(llmProxy_.backendNames());
    }

    if (retentionMgr_) {
        RetentionPolicy policy;
        policy.pruneRawAfterDays = config_.pruneRawAfterDays;
        policy.deleteRowsAfterDays = config_.deleteRowsAfterDays;
        policy.intervalHours = 6;
        retentionMgr_->updatePolicy(policy);
    }

    if (!initialLoad) {
        applyAppearanceAndLanguage();
        refreshProcesses();
    }
}

void MainWindow::openSettings() {
    SettingsDialog dlg(config_, this);
    if (dlg.exec() == QDialog::Accepted) {
        config_ = dlg.resultConfig();
        AppSettings::save(config_);
        applyConfig(false);
        traceView_->appendPlainText("[DB] " + I18nManager::tr(config_.language, "db_saved_msg"));
    }
}

void MainWindow::openConnectDialog() {
    AgentConnectDialog dlg(llmProxy_.backendNames(), config_.cloudAuthToken, config_.language, this);
    dlg.exec();
}

void MainWindow::setupSystemTray() {
    if (!QSystemTrayIcon::isSystemTrayAvailable()) return;

    trayIcon_ = new QSystemTrayIcon(this);
    const QIcon appIcon = windowIcon();
    const QIcon icon = !appIcon.isNull()
                           ? appIcon
                           : QIcon::fromTheme("agent_monitor",
                                              QIcon::fromTheme("utilities-system-monitor",
                                                               style()->standardIcon(QStyle::SP_ComputerIcon)));
    trayIcon_->setIcon(icon);

    auto* trayMenu = new QMenu(this);
    actToggle_ = trayMenu->addAction("");
    actConnect_ = trayMenu->addAction("");
    actTheme_ = trayMenu->addAction("");
    actSettings_ = trayMenu->addAction("");
    actExport_ = trayMenu->addAction("");
    trayMenu->addSeparator();
    actQuit_ = trayMenu->addAction("");

    connect(actToggle_, &QAction::triggered, this, [this]() {
        if (isVisible()) hide();
        else { showNormal(); raise(); activateWindow(); }
    });
    connect(actConnect_, &QAction::triggered, this, &MainWindow::openConnectDialog);
    connect(actTheme_, &QAction::triggered, this, &MainWindow::toggleTheme);
    connect(actSettings_, &QAction::triggered, this, &MainWindow::openSettings);
    connect(actExport_, &QAction::triggered, this, &MainWindow::exportStatistics);
    connect(actQuit_, &QAction::triggered, this, [this]() {
        forceQuit_ = true;
        qApp->quit();
    });

    trayIcon_->setContextMenu(trayMenu);
    connect(trayIcon_, &QSystemTrayIcon::activated, this, &MainWindow::onTrayActivated);
    trayIcon_->show();
}

void MainWindow::onTrayActivated(QSystemTrayIcon::ActivationReason reason) {
    if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick) {
        if (isVisible()) hide();
        else { showNormal(); raise(); activateWindow(); }
    }
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (!forceQuit_ && trayIcon_ && trayIcon_->isVisible()) {
        hide();
        notifyUser(I18nManager::tr(config_.language, "tray_bg_title"),
                   I18nManager::tr(config_.language, "tray_bg_msg"),
                   QSystemTrayIcon::Information);
        event->ignore();
        return;
    }
    event->accept();
}

void MainWindow::notifyUser(const QString& title, const QString& message,
                            QSystemTrayIcon::MessageIcon icon) {
    if (trayIcon_ && trayIcon_->supportsMessages()) {
        trayIcon_->showMessage(title, message, icon, 6000);
    }
}

void MainWindow::onGpuUpdated(const GpuTelemetry& info) {
    gpuPolledOnce_ = true;
    lastGpu_ = info;
    if (!info.available) {
        kpiGpuVal_->setText(I18nManager::tr(config_.language, "gpu_cpu_only"));
        kpiGpuVal_->setToolTip("nvidia-smi unavailable");
        return;
    }
    kpiGpuVal_->setText(QString("%1 / %2 MB • %3°C")
                            .arg(info.vramUsedMb)
                            .arg(info.vramTotalMb)
                            .arg(info.tempC));
    kpiGpuVal_->setToolTip(QString("%1 | GPU Util: %2%").arg(info.name).arg(info.utilizationPct));
}

void MainWindow::onRemoteHeartbeat(const RemoteAgentInfo& info) {
    const bool isNew = !remoteAgents_.contains(info.agentId);
    remoteAgents_.insert(info.agentId, info);
    if (isNew) {
        const QString msg = QString("[CLOUD] %1 (%2 | VRAM: %3 MB)")
                                .arg(info.agentId, info.platform)
                                .arg(info.gpuVramMb, 0, 'f', 0);
        traceView_->appendPlainText(msg);
        auditLog_.append("cloud", info.agentId, "heartbeat_new",
                         QString("platform=%1 host=%2").arg(info.platform, info.host));
        notifyUser(I18nManager::tr(config_.language, "alert_cloud_conn_title"),
                   msg, QSystemTrayIcon::Information);
        refreshProcesses();
    }
}

void MainWindow::pruneOfflineCloudAgents() {
    const qint64 nowSec = QDateTime::currentSecsSinceEpoch();
    QStringList expired;
    for (auto it = remoteAgents_.cbegin(); it != remoteAgents_.cend(); ++it) {
        if (nowSec - it.value().lastSeenEpoch > config_.cloudTimeoutSec) {
            expired << it.key();
        }
    }
    for (const QString& id : expired) {
        const RemoteAgentInfo old = remoteAgents_.take(id);
        const QString msg = I18nManager::tr(config_.language, "alert_cloud_disc_msg")
                                .arg(old.agentId, old.platform).arg(config_.cloudTimeoutSec);
        traceView_->appendPlainText("[ALERT] " + msg);
        auditLog_.append("cloud", old.agentId, "offline",
                         QString("platform=%1 timeout=%2s").arg(old.platform).arg(config_.cloudTimeoutSec));
        notifyUser(I18nManager::tr(config_.language, "alert_cloud_disc_title"),
                   msg, QSystemTrayIcon::Warning);
    }
}

void MainWindow::onLoopDetected(const QString& agentId, int repeatCount, bool blocked) {
    const QString action = I18nManager::tr(config_.language, blocked ? "loop_blocked" : "loop_alert_only");
    const QString msg = I18nManager::tr(config_.language, "alert_loop_msg")
                            .arg(agentId).arg(repeatCount).arg(action);
    traceView_->appendPlainText("[GUARD] " + msg);
    auditLog_.append("guard", agentId, blocked ? "loop_blocked" : "loop_alert",
                     QString("repeat_count=%1 threshold=%2 window=%3s")
                         .arg(repeatCount).arg(config_.loopThreshold).arg(config_.loopWindowSec));
    notifyUser(I18nManager::tr(config_.language, "alert_loop_title"), msg,
               blocked ? QSystemTrayIcon::Critical : QSystemTrayIcon::Warning);
}

void MainWindow::onBudgetExceeded(const QString& agentId, int usedRequests, qint64 usedTokens) {
    const QString msg = I18nManager::tr(config_.language, "alert_budget_msg")
                            .arg(agentId).arg(usedRequests).arg(usedTokens);
    traceView_->appendPlainText("[BUDGET] " + msg);
    auditLog_.append("guard", agentId, "budget_blocked",
                     QString("requests=%1 tokens=%2 max_requests=%3 max_tokens=%4 window=%5s")
                         .arg(usedRequests).arg(usedTokens)
                         .arg(config_.budgetMaxRequests).arg(config_.budgetMaxTokens)
                         .arg(config_.budgetWindowSec));
    notifyUser(I18nManager::tr(config_.language, "alert_budget_title"), msg, QSystemTrayIcon::Critical);
}

void MainWindow::openSelfCheck() {
    SelfCheckDialog dlg(config_, 8888, 9099, this);
    dlg.exec();
}

void MainWindow::refreshProcesses() {
    ++tickCounter_;
    if (tickCounter_ % 2 == 0) gpuMonitor_.poll();
    pruneOfflineCloudAgents();

    QString selectedKey;
    const int curRow = table_->currentRow();
    if (curRow >= 0 && table_->item(curRow, 0)) {
        selectedKey = table_->item(curRow, 0)->data(Qt::UserRole + 1).toString();
    }

    const auto procs = procMonitor_.scan();
    const auto treeRows = orderByProcessTree(procs);
    const ThemeColors tc = ThemeManager::colors(config_.darkMode);

    QSignalBlocker blocker(table_);
    table_->setRowCount(treeRows.size() + remoteAgents_.size());

    double localRamMb = 0.0;
    int restoreRow = -1;
    int row = 0;

    for (const auto& entry : treeRows) {
        const AgentProcess& p = entry.first;
        const int depth = entry.second;
        localRamMb += p.ramMb;
        const QString key = QString::number(p.pid) + "|" + p.name;
        if (key == selectedKey) restoreRow = row;

        auto* pidItem = new QTableWidgetItem(QString::number(p.pid));
        pidItem->setTextAlignment(Qt::AlignCenter);
        pidItem->setData(Qt::UserRole, p.pid);
        pidItem->setData(Qt::UserRole + 1, key);

        const QString displayName =
            (depth > 0) ? (QString(depth * 3, ' ') + QStringLiteral("↳ ") + p.name) : p.name;
        auto* nameItem = new QTableWidgetItem(displayName);
        nameItem->setToolTip(QString("Parent PID: %1\n%2").arg(p.parentPid).arg(p.cmdline));

        auto* cpuItem = new QTableWidgetItem(QString::number(p.cpuPercent, 'f', 1) + "%");
        cpuItem->setTextAlignment(Qt::AlignCenter);

        auto* ramItem = new QTableWidgetItem(QString::number(p.ramMb, 'f', 1));
        ramItem->setTextAlignment(Qt::AlignCenter);
        if (p.ramMb >= config_.ramLimitMb) ramItem->setForeground(tc.ramCrit);
        else if (p.ramMb >= config_.ramLimitMb * 0.75) ramItem->setForeground(tc.ramWarn);

        table_->setItem(row, 0, pidItem);
        table_->setItem(row, 1, nameItem);
        table_->setItem(row, 2, cpuItem);
        table_->setItem(row, 3, ramItem);
        ++row;
    }

    for (auto it = remoteAgents_.cbegin(); it != remoteAgents_.cend(); ++it) {
        const RemoteAgentInfo& r = it.value();
        const QString srcTag = "☁ " + r.platform;
        const QString key = srcTag + "|" + r.agentId;
        if (key == selectedKey) restoreRow = row;

        auto* srcItem = new QTableWidgetItem(srcTag);
        srcItem->setTextAlignment(Qt::AlignCenter);
        srcItem->setForeground(tc.cloudBadge);
        srcItem->setData(Qt::UserRole, -1);
        srcItem->setData(Qt::UserRole + 1, key);

        auto* nameItem = new QTableWidgetItem(r.agentId);
        nameItem->setToolTip(QString("Platform: %1 | Host: %2 | Task: %3 | VRAM: %4 MB")
                                 .arg(r.platform, r.host, r.task)
                                 .arg(r.gpuVramMb, 0, 'f', 0));

        auto* cpuItem = new QTableWidgetItem(QString::number(r.cpuPercent, 'f', 1) + "%");
        cpuItem->setTextAlignment(Qt::AlignCenter);

        const QString memStr = (r.gpuVramMb > 0.0)
                                   ? QString("%1 / G:%2").arg(r.ramMb, 0, 'f', 0).arg(r.gpuVramMb, 0, 'f', 0)
                                   : QString::number(r.ramMb, 'f', 1);
        auto* ramItem = new QTableWidgetItem(memStr);
        ramItem->setTextAlignment(Qt::AlignCenter);
        ramItem->setForeground(tc.cloudBadge);

        table_->setItem(row, 0, srcItem);
        table_->setItem(row, 1, nameItem);
        table_->setItem(row, 2, cpuItem);
        table_->setItem(row, 3, ramItem);
        ++row;
    }

    if (restoreRow >= 0) table_->selectRow(restoreRow);

    kpiAgentsVal_->setText(QString("%1 (%2 ☁)").arg(procs.size() + remoteAgents_.size()).arg(remoteAgents_.size()));
    kpiRamVal_->setText(QString::number(localRamMb, 'f', 1) + " MB");
    if (ramSparkline_) ramSparkline_->addSample(localRamMb);

    checkAlerts(procs);

    if (portsWidget_ && rightTabs_ && rightTabs_->currentWidget() == portsWidget_) {
        portsWidget_->refresh();
    }
}

void MainWindow::refreshDbKpis() {
    const QString connName = "kpi_ro_db";
    qint64 totalReqs = 0, totalTokens = 0;

    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
        db.setDatabaseName(dbPath_);
        db.setConnectOptions("QSQLITE_OPEN_READONLY");
        if (db.open()) {
            QSqlQuery q(db);
            q.exec("PRAGMA busy_timeout = 2000;");
            if (q.exec("SELECT COUNT(*), COALESCE(SUM(prompt_tokens + completion_tokens), 0) FROM llm_traces;")
                && q.next()) {
                totalReqs = q.value(0).toLongLong();
                totalTokens = q.value(1).toLongLong();
            }
            db.close();
        }
    }
    QSqlDatabase::removeDatabase(connName);

    kpiRequestsVal_->setText(QString::number(totalReqs));
    if (totalTokens >= 1000000) kpiTokensVal_->setText(QString::number(totalTokens / 1000000.0, 'f', 2) + "M");
    else if (totalTokens >= 1000) kpiTokensVal_->setText(QString::number(totalTokens / 1000.0, 'f', 1) + "K");
    else kpiTokensVal_->setText(QString::number(totalTokens));
}

void MainWindow::checkAlerts(const QVector<AgentProcess>& currentProcs) {
    QHash<int, QString> currentPids;

    for (const auto& p : currentProcs) {
        currentPids.insert(p.pid, p.name);
        if (p.ramMb >= config_.ramLimitMb) {
            if (!ramAlertedPids_.contains(p.pid)) {
                ramAlertedPids_.insert(p.pid);
                const QString msg = I18nManager::tr(config_.language, "alert_ram_msg")
                                        .arg(p.name).arg(p.pid)
                                        .arg(p.ramMb, 0, 'f', 1)
                                        .arg(config_.ramLimitMb, 0, 'f', 0);
                notifyUser(I18nManager::tr(config_.language, "alert_ram_title"), msg, QSystemTrayIcon::Warning);
                traceView_->appendPlainText("[ALERT] " + msg);
                auditLog_.append("alert", p.name, "ram_exceeded",
                                 QString("pid=%1 ram_mb=%2 limit_mb=%3")
                                     .arg(p.pid).arg(p.ramMb, 0, 'f', 1).arg(config_.ramLimitMb, 0, 'f', 0));
            }
        } else if (p.ramMb < config_.ramLimitMb * 0.90) {
            ramAlertedPids_.remove(p.pid);
        }
    }

    for (auto it = activePids_.cbegin(); it != activePids_.cend(); ++it) {
        const int oldPid = it.key();
        if (!currentPids.contains(oldPid)) {
            ramAlertedPids_.remove(oldPid);
            if (intentionallyKilledPids_.remove(oldPid)) continue;

            const QString msg = I18nManager::tr(config_.language, "alert_crash_msg")
                                    .arg(it.value()).arg(oldPid);
            notifyUser(I18nManager::tr(config_.language, "alert_crash_title"), msg, QSystemTrayIcon::Critical);
            traceView_->appendPlainText("[ALERT] " + msg);
            auditLog_.append("alert", it.value(), "crash_detected", QString("pid=%1").arg(oldPid));
        }
    }

    activePids_ = std::move(currentPids);
}

void MainWindow::onAgentSelected(int row, int) {
    if (row < 0 || !table_->item(row, 1)) return;
    selectedAgent_ = table_->item(row, 1)->text();
    detailHeader_->setText(I18nManager::tr(config_.language, "live_header_agent").arg(selectedAgent_));
    traceView_->clear();

    for (auto it = agentLogs_.cbegin(); it != agentLogs_.cend(); ++it) {
        if (it.key().contains(selectedAgent_, Qt::CaseInsensitive)) {
            for (const QString& line : it.value()) {
                traceView_->appendPlainText(line);
            }
        }
    }
}

void MainWindow::onShowAllLogs() {
    selectedAgent_.clear();
    table_->clearSelection();
    detailHeader_->setText(I18nManager::tr(config_.language, "live_header_all"));
    traceView_->clear();
    for (const QString& line : allLogs_) {
        traceView_->appendPlainText(line);
    }
}

void MainWindow::onClearLiveLogs() {
    traceView_->clear();
}

void MainWindow::onEventReceived(const QString& ts, const QString& agentId,
                                 const QString& eventType, const QString& payload) {
    const QString line = QString("[%1] [%2] (%3): %4").arg(ts, agentId, eventType.toUpper(), payload);
    agentLogs_[agentId].append(line);
    allLogs_.append(line);
    if (allLogs_.size() > 1500) allLogs_.removeFirst();

    if (selectedAgent_.isEmpty() || agentId.contains(selectedAgent_, Qt::CaseInsensitive)) {
        traceView_->appendPlainText(line);
    }
}

void MainWindow::killSelectedAgent() {
    const int row = table_->currentRow();
    if (row < 0 || !table_->item(row, 0)) return;

    const int pid = table_->item(row, 0)->data(Qt::UserRole).toInt();
    if (pid <= 0) {
        QMessageBox::information(this,
                                 I18nManager::tr(config_.language, "cloud_kill_title"),
                                 I18nManager::tr(config_.language, "cloud_kill_msg"));
        return;
    }

    intentionallyKilledPids_.insert(pid);
    if (!ProcMonitor::terminateProcess(pid)) {
        intentionallyKilledPids_.remove(pid);
        QMessageBox::warning(this,
                             I18nManager::tr(config_.language, "kill_err_title"),
                             I18nManager::tr(config_.language, "kill_err_msg").arg(pid));
    } else {
        refreshProcesses();
    }
}

void MainWindow::exportStatistics() {
    const QString stamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmm");
    const QString defaultName = QDir::homePath() + "/agents_report_" + stamp + ".md";

    QString selectedFilter;
    QString filePath = QFileDialog::getSaveFileName(
        this,
        I18nManager::tr(config_.language, "export_dialog_title"),
        defaultName,
        "Markdown Report (*.md);;CSV Files (*.csv);;JSON Files (*.json);;"
        "SARIF 2.1.0 (*.sarif);;Audit Log JSON (*.audit.json);;Audit Log CSV (*.audit.csv)",
        &selectedFilter
    );

    if (filePath.isEmpty()) return;

    ExportResult res;
    if (selectedFilter.contains("SARIF", Qt::CaseInsensitive) || filePath.endsWith(".sarif", Qt::CaseInsensitive)) {
        if (!filePath.endsWith(".sarif", Qt::CaseInsensitive)) filePath += ".sarif";
        res = SarifExporter::exportSarif(dbPath_, filePath);
    } else if (selectedFilter.contains("Audit", Qt::CaseInsensitive) ||
               filePath.endsWith(".audit.json", Qt::CaseInsensitive) ||
               filePath.endsWith(".audit.csv", Qt::CaseInsensitive)) {
        const bool csv = selectedFilter.contains("CSV", Qt::CaseInsensitive) ||
                         filePath.endsWith(".csv", Qt::CaseInsensitive);
        if (csv) {
            if (!filePath.endsWith(".csv", Qt::CaseInsensitive)) filePath += ".csv";
        } else {
            if (!filePath.endsWith(".json", Qt::CaseInsensitive)) filePath += ".json";
        }
        res = AuditLog::exportToFile(dbPath_, filePath,
                                     csv ? AuditLog::Format::Csv : AuditLog::Format::Json);
    } else {
        StatsExporter::Format format = StatsExporter::Format::Markdown;
        if (selectedFilter.contains("JSON", Qt::CaseInsensitive) || filePath.endsWith(".json", Qt::CaseInsensitive)) {
            format = StatsExporter::Format::Json;
            if (!filePath.endsWith(".json", Qt::CaseInsensitive)) filePath += ".json";
        } else if (selectedFilter.contains("CSV", Qt::CaseInsensitive) || filePath.endsWith(".csv", Qt::CaseInsensitive)) {
            format = StatsExporter::Format::Csv;
            if (!filePath.endsWith(".csv", Qt::CaseInsensitive)) filePath += ".csv";
        } else {
            format = StatsExporter::Format::Markdown;
            if (!filePath.endsWith(".md", Qt::CaseInsensitive)) filePath += ".md";
        }
        res = StatsExporter::exportToFile(dbPath_, filePath, format);
    }

    if (res.ok) {
        QMessageBox::information(
            this,
            I18nManager::tr(config_.language, "export_done_title"),
            I18nManager::tr(config_.language, "export_done_msg").arg(res.rowCount).arg(filePath)
        );
    } else {
        QMessageBox::warning(this, I18nManager::tr(config_.language, "export_fail_title"), res.errorMessage);
    }
}
