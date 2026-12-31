#include "SettingsDialog.hpp"
#include "I18nManager.hpp"

#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>

SettingsDialog::SettingsDialog(const AppConfig& current, QWidget* parent)
    : QDialog(parent) {
    const QString lang = I18nManager::resolveLanguage(current.language);
    const bool isRtl = I18nManager::isRightToLeft(lang);
    const Qt::Alignment labelAlign = isRtl ? (Qt::AlignRight | Qt::AlignVCenter)
                                           : (Qt::AlignLeft | Qt::AlignVCenter);

    auto T = [&](const char* key) { return I18nManager::tr(lang, key); };
    auto setupForm = [&](QFormLayout* form) {
        form->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
        form->setLabelAlignment(labelAlign);
        form->setSpacing(10);
    };

    setWindowTitle(T("set_title"));
    resize(620, 560);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setSpacing(12);

    auto* tabs = new QTabWidget(this);

    // --- Tab 1: Language, Theme & /proc ---
    auto* tabMonitor = new QWidget(tabs);
    auto* monLayout = new QVBoxLayout(tabMonitor);
    monLayout->setSpacing(12);

    auto* uiGroup = new QGroupBox(T("set_grp_ui"), tabMonitor);
    auto* uiForm = new QFormLayout(uiGroup);
    setupForm(uiForm);

    langCombo_ = new QComboBox(uiGroup);
    langCombo_->addItem(T("lang_auto"), QStringLiteral("auto"));
    for (const auto& entry : I18nManager::supportedLanguages()) {
        langCombo_->addItem(I18nManager::displayLabel(entry.code), entry.code);
    }
    const int langIdx = langCombo_->findData(current.language.isEmpty() ? QStringLiteral("auto") : current.language);
    if (langIdx >= 0) langCombo_->setCurrentIndex(langIdx);

    themeCombo_ = new QComboBox(uiGroup);
    themeCombo_->addItems({T("set_theme_dark"), T("set_theme_light")});
    themeCombo_->setCurrentIndex(current.darkMode ? 0 : 1);

    ramLimitSpin_ = new QDoubleSpinBox(uiGroup);
    ramLimitSpin_->setLocale(QLocale::c());
    ramLimitSpin_->setLayoutDirection(Qt::LeftToRight);
    ramLimitSpin_->setRange(128.0, 65536.0);
    ramLimitSpin_->setSingleStep(128.0);
    ramLimitSpin_->setDecimals(0);
    ramLimitSpin_->setSuffix(" MB");
    ramLimitSpin_->setValue(current.ramLimitMb);

    uiForm->addRow(T("set_lbl_lang"), langCombo_);
    uiForm->addRow(T("set_lbl_theme"), themeCombo_);
    uiForm->addRow(T("set_lbl_ram"), ramLimitSpin_);
    monLayout->addWidget(uiGroup);

    auto* procGroup = new QGroupBox(T("set_grp_proc"), tabMonitor);
    auto* procForm = new QFormLayout(procGroup);
    setupForm(procForm);

    agentKeywordsEdit_ = new QLineEdit(current.agentKeywords.join(", "), procGroup);
    agentKeywordsEdit_->setLayoutDirection(Qt::LeftToRight);
    agentKeywordsEdit_->setCursorPosition(0);

    ignoreKeywordsEdit_ = new QLineEdit(current.ignoreKeywords.join(", "), procGroup);
    ignoreKeywordsEdit_->setLayoutDirection(Qt::LeftToRight);
    ignoreKeywordsEdit_->setCursorPosition(0);

    procForm->addRow(T("set_lbl_keywords"), agentKeywordsEdit_);
    procForm->addRow(T("set_lbl_ignore"), ignoreKeywordsEdit_);
    monLayout->addWidget(procGroup);
    monLayout->addStretch();

    // --- Tab 2: Proxy Backends ---
    auto* tabProxy = new QWidget(tabs);
    auto* proxyLayout = new QVBoxLayout(tabProxy);
    proxyLayout->setSpacing(12);

    auto* bkGroup = new QGroupBox(T("set_grp_backends"), tabProxy);
    auto* bkForm = new QFormLayout(bkGroup);
    setupForm(bkForm);

    ollamaUrlEdit_ = new QLineEdit(current.ollamaUrl, bkGroup);
    ollamaUrlEdit_->setLayoutDirection(Qt::LeftToRight);
    ollamaUrlEdit_->setCursorPosition(0);

    llamaUrlEdit_ = new QLineEdit(current.llamaUrl, bkGroup);
    llamaUrlEdit_->setLayoutDirection(Qt::LeftToRight);
    llamaUrlEdit_->setCursorPosition(0);

    openaiUrlEdit_ = new QLineEdit(current.openaiUrl, bkGroup);
    openaiUrlEdit_->setLayoutDirection(Qt::LeftToRight);
    openaiUrlEdit_->setCursorPosition(0);

    openaiKeyEdit_ = new QLineEdit(current.openaiApiKey, bkGroup);
    openaiKeyEdit_->setLayoutDirection(Qt::LeftToRight);
    openaiKeyEdit_->setEchoMode(QLineEdit::Password);
    openaiKeyEdit_->setPlaceholderText("sk-...");

    defaultBackendCombo_ = new QComboBox(bkGroup);
    defaultBackendCombo_->setLayoutDirection(Qt::LeftToRight);
    defaultBackendCombo_->addItems({"ollama", "llama", "openai"});
    for (auto it = current.customBackends.cbegin(); it != current.customBackends.cend(); ++it) {
        if (defaultBackendCombo_->findText(it.key()) == -1) defaultBackendCombo_->addItem(it.key());
    }
    const int defIdx = defaultBackendCombo_->findText(current.defaultBackend);
    if (defIdx >= 0) defaultBackendCombo_->setCurrentIndex(defIdx);

    bkForm->addRow("Ollama URL:", ollamaUrlEdit_);
    bkForm->addRow("llama.cpp URL:", llamaUrlEdit_);
    bkForm->addRow("OpenAI URL:", openaiUrlEdit_);
    bkForm->addRow("OpenAI API Key:", openaiKeyEdit_);
    bkForm->addRow(T("set_lbl_default_bk"), defaultBackendCombo_);
    proxyLayout->addWidget(bkGroup);

    auto* customGroup = new QGroupBox(T("set_grp_custom_bk"), tabProxy);
    auto* customLayout = new QVBoxLayout(customGroup);
    customBackendsEdit_ = new QPlainTextEdit(customGroup);
    customBackendsEdit_->setLayoutDirection(Qt::LeftToRight);
    customBackendsEdit_->setPlaceholderText("vllm=http://127.0.0.1:8000\nxai=https://api.x.ai");
    QStringList customLines;
    for (auto it = current.customBackends.cbegin(); it != current.customBackends.cend(); ++it) {
        customLines << (it.key() + "=" + it.value());
    }
    customBackendsEdit_->setPlainText(customLines.join('\n'));
    customLayout->addWidget(customBackendsEdit_);
    proxyLayout->addWidget(customGroup);

    // --- Tab 3: Security & Cloud ---
    auto* tabSec = new QWidget(tabs);
    auto* secLayout = new QVBoxLayout(tabSec);
    secLayout->setSpacing(12);

    auto* guardGroup = new QGroupBox(T("set_grp_guard"), tabSec);
    auto* guardForm = new QFormLayout(guardGroup);
    setupForm(guardForm);

    redactSecretsChk_ = new QCheckBox(T("set_chk_redact"), guardGroup);
    redactSecretsChk_->setChecked(current.redactSecrets);

    loopThresholdSpin_ = new QSpinBox(guardGroup);
    loopThresholdSpin_->setLocale(QLocale::c());
    loopThresholdSpin_->setLayoutDirection(Qt::LeftToRight);
    loopThresholdSpin_->setRange(0, 50);
    loopThresholdSpin_->setValue(current.loopThreshold);

    loopWindowSpin_ = new QSpinBox(guardGroup);
    loopWindowSpin_->setLocale(QLocale::c());
    loopWindowSpin_->setLayoutDirection(Qt::LeftToRight);
    loopWindowSpin_->setRange(10, 600);
    loopWindowSpin_->setSuffix(" s");
    loopWindowSpin_->setValue(current.loopWindowSec);

    blockLoopsChk_ = new QCheckBox(T("set_chk_block_loop"), guardGroup);
    blockLoopsChk_->setChecked(current.blockLoops);

    guardForm->addRow(redactSecretsChk_);
    guardForm->addRow(T("set_lbl_loop_thr"), loopThresholdSpin_);
    guardForm->addRow(T("set_lbl_loop_win"), loopWindowSpin_);
    guardForm->addRow(blockLoopsChk_);
    secLayout->addWidget(guardGroup);

    auto* budgetGroup = new QGroupBox(T("set_grp_budget"), tabSec);
    auto* budgetForm = new QFormLayout(budgetGroup);
    setupForm(budgetForm);

    budgetChk_ = new QCheckBox(T("set_chk_budget"), budgetGroup);
    budgetChk_->setChecked(current.budgetEnabled);

    budgetReqSpin_ = new QSpinBox(budgetGroup);
    budgetReqSpin_->setLocale(QLocale::c());
    budgetReqSpin_->setLayoutDirection(Qt::LeftToRight);
    budgetReqSpin_->setRange(0, 100000);
    budgetReqSpin_->setSpecialValueText(QStringLiteral("∞"));
    budgetReqSpin_->setValue(current.budgetMaxRequests);

    budgetTokSpin_ = new QSpinBox(budgetGroup);
    budgetTokSpin_->setLocale(QLocale::c());
    budgetTokSpin_->setLayoutDirection(Qt::LeftToRight);
    budgetTokSpin_->setRange(0, 1000000000);
    budgetTokSpin_->setSingleStep(1000);
    budgetTokSpin_->setSpecialValueText(QStringLiteral("∞"));
    budgetTokSpin_->setValue(static_cast<int>(qMin<qint64>(current.budgetMaxTokens, 1000000000)));

    budgetWinSpin_ = new QSpinBox(budgetGroup);
    budgetWinSpin_->setLocale(QLocale::c());
    budgetWinSpin_->setLayoutDirection(Qt::LeftToRight);
    budgetWinSpin_->setRange(10, 86400);
    budgetWinSpin_->setSuffix(" s");
    budgetWinSpin_->setValue(current.budgetWindowSec);

    budgetForm->addRow(budgetChk_);
    budgetForm->addRow(T("set_lbl_budget_req"), budgetReqSpin_);
    budgetForm->addRow(T("set_lbl_budget_tok"), budgetTokSpin_);
    budgetForm->addRow(T("set_lbl_budget_win"), budgetWinSpin_);
    secLayout->addWidget(budgetGroup);

    auto* cloudGroup = new QGroupBox(T("set_grp_cloud"), tabSec);
    auto* cloudForm = new QFormLayout(cloudGroup);
    setupForm(cloudForm);

    cloudTokenEdit_ = new QLineEdit(current.cloudAuthToken, cloudGroup);
    cloudTokenEdit_->setLayoutDirection(Qt::LeftToRight);
    cloudTokenEdit_->setEchoMode(QLineEdit::Password);

    cloudTimeoutSpin_ = new QSpinBox(cloudGroup);
    cloudTimeoutSpin_->setLocale(QLocale::c());
    cloudTimeoutSpin_->setLayoutDirection(Qt::LeftToRight);
    cloudTimeoutSpin_->setRange(10, 300);
    cloudTimeoutSpin_->setSuffix(" s");
    cloudTimeoutSpin_->setValue(current.cloudTimeoutSec);

    cloudForm->addRow(T("set_lbl_cloud_tok"), cloudTokenEdit_);
    cloudForm->addRow(T("set_lbl_cloud_to"), cloudTimeoutSpin_);
    secLayout->addWidget(cloudGroup);
    secLayout->addStretch();

    // --- Tab 4: Database ---
    auto* tabDb = new QWidget(tabs);
    auto* dbLayout = new QVBoxLayout(tabDb);
    dbLayout->setSpacing(12);

    auto* retGroup = new QGroupBox(T("set_grp_retention"), tabDb);
    auto* retForm = new QFormLayout(retGroup);
    setupForm(retForm);

    pruneDaysSpin_ = new QSpinBox(retGroup);
    pruneDaysSpin_->setLocale(QLocale::c());
    pruneDaysSpin_->setLayoutDirection(Qt::LeftToRight);
    pruneDaysSpin_->setRange(0, 365);
    pruneDaysSpin_->setSuffix(" d");
    pruneDaysSpin_->setValue(current.pruneRawAfterDays);

    deleteDaysSpin_ = new QSpinBox(retGroup);
    deleteDaysSpin_->setLocale(QLocale::c());
    deleteDaysSpin_->setLayoutDirection(Qt::LeftToRight);
    deleteDaysSpin_->setRange(0, 3650);
    deleteDaysSpin_->setSuffix(" d");
    deleteDaysSpin_->setValue(current.deleteRowsAfterDays);

    retForm->addRow(T("set_lbl_prune"), pruneDaysSpin_);
    retForm->addRow(T("set_lbl_delete"), deleteDaysSpin_);
    dbLayout->addWidget(retGroup);

    auto* hint = new QLabel(T("set_db_hint"), tabDb);
    hint->setObjectName("mutedLabel");
    hint->setWordWrap(true);
    dbLayout->addWidget(hint);
    dbLayout->addStretch();

    tabs->addTab(tabMonitor, T("set_tab_ui"));
    tabs->addTab(tabProxy, T("set_tab_proxy"));
    tabs->addTab(tabSec, T("set_tab_sec"));
    tabs->addTab(tabDb, T("set_tab_db"));
    rootLayout->addWidget(tabs);

    auto* btnRow = new QHBoxLayout();
    btnRow->addStretch();
    auto* btnCancel = new QPushButton(T("btn_cancel"), this);
    auto* btnSave = new QPushButton(T("btn_save"), this);
    btnSave->setObjectName("primaryBtn");
    connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(btnSave, &QPushButton::clicked, this, &QDialog::accept);
    btnRow->addWidget(btnCancel);
    btnRow->addWidget(btnSave);
    rootLayout->addLayout(btnRow);
}

QStringList SettingsDialog::splitCommaList(const QString& text) {
    QStringList out;
    for (const QString& part : text.split(',', Qt::SkipEmptyParts)) {
        const QString cleaned = part.trimmed();
        if (!cleaned.isEmpty()) out << cleaned;
    }
    return out;
}

AppConfig SettingsDialog::resultConfig() const {
    AppConfig cfg;
    cfg.language = langCombo_->currentData().toString();
    cfg.darkMode = (themeCombo_->currentIndex() == 0);
    cfg.agentKeywords = splitCommaList(agentKeywordsEdit_->text());
    cfg.ignoreKeywords = splitCommaList(ignoreKeywordsEdit_->text());

    cfg.ollamaUrl = ollamaUrlEdit_->text().trimmed();
    cfg.llamaUrl = llamaUrlEdit_->text().trimmed();
    cfg.openaiUrl = openaiUrlEdit_->text().trimmed();
    cfg.openaiApiKey = openaiKeyEdit_->text().trimmed();
    cfg.defaultBackend = defaultBackendCombo_->currentText().trimmed().toLower();

    for (const QString& line : customBackendsEdit_->toPlainText().split('\n', Qt::SkipEmptyParts)) {
        const int eq = line.indexOf('=');
        if (eq > 0) {
            const QString name = line.left(eq).trimmed().toLower();
            const QString url = line.mid(eq + 1).trimmed();
            if (!name.isEmpty() && !url.isEmpty()) cfg.customBackends.insert(name, url);
        }
    }

    cfg.ramLimitMb = ramLimitSpin_->value();
    cfg.pruneRawAfterDays = pruneDaysSpin_->value();
    cfg.deleteRowsAfterDays = deleteDaysSpin_->value();

    cfg.redactSecrets = redactSecretsChk_->isChecked();
    cfg.loopThreshold = loopThresholdSpin_->value();
    cfg.loopWindowSec = loopWindowSpin_->value();
    cfg.blockLoops = blockLoopsChk_->isChecked();
    cfg.budgetEnabled = budgetChk_->isChecked();
    cfg.budgetMaxRequests = budgetReqSpin_->value();
    cfg.budgetMaxTokens = budgetTokSpin_->value();
    cfg.budgetWindowSec = budgetWinSpin_->value();
    cfg.cloudAuthToken = cloudTokenEdit_->text().trimmed();
    cfg.cloudTimeoutSec = cloudTimeoutSpin_->value();
    return cfg;
}
