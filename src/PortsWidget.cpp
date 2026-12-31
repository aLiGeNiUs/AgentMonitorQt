#include "PortsWidget.hpp"
#include "I18nManager.hpp"
#include "PortMonitor.hpp"

#include <QFont>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QVBoxLayout>

PortsWidget::PortsWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(10);

    auto* topRow = new QHBoxLayout();
    hintLbl_ = new QLabel(this);
    hintLbl_->setObjectName("mutedLabel");
    hintLbl_->setWordWrap(true);
    btnRefresh_ = new QPushButton(this);
    topRow->addWidget(hintLbl_, 1);
    topRow->addWidget(btnRefresh_);
    layout->addLayout(topRow);

    table_ = new QTableWidget(0, 6, this);
    table_->verticalHeader()->setVisible(false);
    table_->verticalHeader()->setDefaultSectionSize(32);
    table_->setAlternatingRowColors(true);
    table_->setShowGrid(false);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table_->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    table_->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    table_->setColumnWidth(0, 64);
    table_->setColumnWidth(2, 70);
    table_->setColumnWidth(5, 110);
    layout->addWidget(table_);

    connect(btnRefresh_, &QPushButton::clicked, this, &PortsWidget::refresh);
    applyLanguage("en");
}

void PortsWidget::setConfig(const QStringList& agentKeywords, const QStringList& ignoreKeywords,
                            quint16 proxyPort, quint16 eventPort) {
    agentKeywords_ = agentKeywords;
    ignoreKeywords_ = ignoreKeywords;
    proxyPort_ = proxyPort;
    eventPort_ = eventPort;
}

void PortsWidget::applyLanguage(const QString& langCode) {
    langCode_ = I18nManager::resolveLanguage(langCode);
    btnRefresh_->setText(I18nManager::tr(langCode_, "ports_refresh_btn"));
    hintLbl_->setText(I18nManager::tr(langCode_, PortMonitor::isSupported()
                                               ? "ports_hint"
                                               : "ports_unsupported"));
    table_->setHorizontalHeaderLabels({
        I18nManager::tr(langCode_, "ports_col_proto"),
        I18nManager::tr(langCode_, "ports_col_local"),
        I18nManager::tr(langCode_, "ports_col_pid"),
        I18nManager::tr(langCode_, "ports_col_process"),
        I18nManager::tr(langCode_, "ports_col_remote"),
        I18nManager::tr(langCode_, "ports_col_state")
    });
}

void PortsWidget::refresh() {
    const QVector<PortBinding> binds = PortMonitor::listActiveBindings(
        proxyPort_, eventPort_, agentKeywords_, ignoreKeywords_);
    table_->setRowCount(0);

    auto makeItem = [](const QString& text, bool center = false) {
        auto* item = new QTableWidgetItem(text);
        if (center) item->setTextAlignment(Qt::AlignCenter);
        return item;
    };

    for (const PortBinding& b : binds) {
        const int row = table_->rowCount();
        table_->insertRow(row);

        const QString localStr = QString("%1:%2").arg(b.localAddress).arg(b.localPort);
        const bool hasRemote = b.remotePort != 0 || (b.remoteAddress != QLatin1String("0.0.0.0") &&
                                                      b.remoteAddress != QLatin1String("::"));
        const QString remoteStr = hasRemote
                                      ? QString("%1:%2").arg(b.remoteAddress).arg(b.remotePort)
                                      : QStringLiteral("-");
        const QString procStr = b.isAgent ? ("● " + b.processName) : b.processName;

        table_->setItem(row, 0, makeItem(b.protocol, true));
        table_->setItem(row, 1, makeItem(localStr, false));
        table_->setItem(row, 2, makeItem(QString::number(b.pid), true));
        table_->setItem(row, 3, makeItem(procStr, false));
        table_->setItem(row, 4, makeItem(remoteStr, false));
        table_->setItem(row, 5, makeItem(b.state, true));

        if (b.isAgent) {
            QFont f = table_->font();
            f.setBold(true);
            for (int col = 0; col < table_->columnCount(); ++col) {
                if (auto* item = table_->item(row, col)) item->setFont(f);
            }
        }
    }
}
