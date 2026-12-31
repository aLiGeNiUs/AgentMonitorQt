#include "SelfCheckDialog.hpp"
#include "I18nManager.hpp"
#include "SelfCheck.hpp"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QVBoxLayout>

SelfCheckDialog::SelfCheckDialog(const AppConfig& cfg, quint16 proxyPort, quint16 eventPort, QWidget* parent)
    : QDialog(parent), cfg_(cfg), proxyPort_(proxyPort), eventPort_(eventPort) {
    langCode_ = I18nManager::resolveLanguage(cfg.language);
    auto T = [&](const char* key) { return I18nManager::tr(langCode_, key); };

    setWindowTitle(T("selfcheck_title"));
    resize(720, 480);

    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(10);

    summaryLbl_ = new QLabel(this);
    summaryLbl_->setObjectName("mutedLabel");
    layout->addWidget(summaryLbl_);

    table_ = new QTableWidget(0, 3, this);
    table_->verticalHeader()->setVisible(false);
    table_->verticalHeader()->setDefaultSectionSize(34);
    table_->setAlternatingRowColors(true);
    table_->setShowGrid(false);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    table_->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    table_->setHorizontalHeaderLabels({
        T("selfcheck_col_check"), T("selfcheck_col_status"), T("selfcheck_col_detail")
    });
    layout->addWidget(table_, 1);

    auto* btnRow = new QHBoxLayout();
    btnRow->addStretch();
    btnRun_ = new QPushButton(T("selfcheck_run_btn"), this);
    btnClose_ = new QPushButton(T("conn_btn_close"), this);
    btnRow->addWidget(btnRun_);
    btnRow->addWidget(btnClose_);
    layout->addLayout(btnRow);

    connect(btnRun_, &QPushButton::clicked, this, &SelfCheckDialog::runChecks);
    connect(btnClose_, &QPushButton::clicked, this, &QDialog::accept);

    runChecks();
}

void SelfCheckDialog::runChecks() {
    auto T = [&](const char* key) { return I18nManager::tr(langCode_, key); };

    const QVector<SelfCheckResult> results = SelfCheck::run(cfg_, proxyPort_, eventPort_);
    table_->setRowCount(0);

    int passed = 0, warnings = 0, failed = 0;
    for (const SelfCheckResult& r : results) {
        const int row = table_->rowCount();
        table_->insertRow(row);

        QString statusText;
        QColor color;
        if (r.status == SelfCheckResult::Passed) {
            statusText = T("selfcheck_status_passed");
            color = QColor("#10b981");
            ++passed;
        } else if (r.status == SelfCheckResult::Warning) {
            statusText = T("selfcheck_status_warn");
            color = QColor("#f59e0b");
            ++warnings;
        } else {
            statusText = T("selfcheck_status_failed");
            color = QColor("#ef4444");
            ++failed;
        }

        auto* nameItem = new QTableWidgetItem(r.name);
        auto* statusItem = new QTableWidgetItem(statusText);
        statusItem->setForeground(color);
        statusItem->setTextAlignment(Qt::AlignCenter);
        auto* detailItem = new QTableWidgetItem(r.detail);
        detailItem->setToolTip(r.detail);

        table_->setItem(row, 0, nameItem);
        table_->setItem(row, 1, statusItem);
        table_->setItem(row, 2, detailItem);
    }

    summaryLbl_->setText(T("selfcheck_summary").arg(passed).arg(warnings).arg(failed));
}
