#include "TraceHistoryWidget.hpp"
#include "I18nManager.hpp"

#include <QFontDatabase>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonDocument>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSignalBlocker>
#include <QSplitter>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QUrl>
#include <QVBoxLayout>

TraceHistoryWidget::TraceHistoryWidget(QString dbPath, QWidget* parent)
    : QWidget(parent), dbPath_(std::move(dbPath)) {
    nam_ = new QNetworkAccessManager(this);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(12, 12, 12, 12);
    mainLayout->setSpacing(10);

    auto* filterBar = new QHBoxLayout();
    filterBar->setSpacing(8);

    searchLbl_ = new QLabel(this);
    searchEdit_ = new QLineEdit(this);
    searchEdit_->setClearButtonEnabled(true);

    backendLbl_ = new QLabel(this);
    backendCombo_ = new QComboBox(this);

    btnRefresh_ = new QPushButton(this);
    btnReplay_ = new QPushButton(this);

    filterBar->addWidget(searchLbl_);
    filterBar->addWidget(searchEdit_, 1);
    filterBar->addWidget(backendLbl_);
    filterBar->addWidget(backendCombo_);
    filterBar->addWidget(btnReplay_);
    filterBar->addWidget(btnRefresh_);
    mainLayout->addLayout(filterBar);

    auto* vSplitter = new QSplitter(Qt::Vertical, this);

    table_ = new QTableWidget(0, 9, vSplitter);
    table_->verticalHeader()->setVisible(false);
    table_->verticalHeader()->setDefaultSectionSize(34);
    table_->setAlternatingRowColors(true);
    table_->setShowGrid(false);
    table_->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto* hdr = table_->horizontalHeader();
    hdr->setSectionResizeMode(QHeaderView::Interactive);
    hdr->setSectionResizeMode(4, QHeaderView::Stretch);
    hdr->setSectionResizeMode(8, QHeaderView::Stretch);
    table_->setColumnWidth(0, 48);
    table_->setColumnWidth(1, 130);
    table_->setColumnWidth(2, 110);
    table_->setColumnWidth(3, 78);
    table_->setColumnWidth(5, 86);
    table_->setColumnWidth(6, 86);
    table_->setColumnWidth(7, 68);

    auto* detailSplitter = new QSplitter(Qt::Horizontal, vSplitter);
    const QFont monoFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);

    auto* reqBox = new QWidget(detailSplitter);
    auto* reqLayout = new QVBoxLayout(reqBox);
    reqLayout->setContentsMargins(0, 6, 0, 0);
    reqLbl_ = new QLabel(reqBox);
    reqLbl_->setObjectName("mutedLabel");
    reqLayout->addWidget(reqLbl_);
    requestView_ = new QPlainTextEdit(reqBox);
    requestView_->setReadOnly(true);
    requestView_->setLayoutDirection(Qt::LeftToRight);
    requestView_->setFont(monoFont);
    reqLayout->addWidget(requestView_);

    auto* resBox = new QWidget(detailSplitter);
    auto* resLayout = new QVBoxLayout(resBox);
    resLayout->setContentsMargins(0, 6, 0, 0);
    resLbl_ = new QLabel(resBox);
    resLbl_->setObjectName("mutedLabel");
    resLayout->addWidget(resLbl_);
    responseView_ = new QPlainTextEdit(resBox);
    responseView_->setReadOnly(true);
    responseView_->setLayoutDirection(Qt::LeftToRight);
    responseView_->setFont(monoFont);
    resLayout->addWidget(responseView_);

    detailSplitter->setSizes({400, 400});
    vSplitter->addWidget(table_);
    vSplitter->addWidget(detailSplitter);
    vSplitter->setSizes({260, 300});
    mainLayout->addWidget(vSplitter);

    setBackends({"ollama", "llama", "openai"});
    applyLanguage("en");

    connect(btnRefresh_, &QPushButton::clicked, this, &TraceHistoryWidget::reload);
    connect(btnReplay_, &QPushButton::clicked, this, &TraceHistoryWidget::replaySelected);
    connect(searchEdit_, &QLineEdit::returnPressed, this, &TraceHistoryWidget::reload);
    connect(backendCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TraceHistoryWidget::reload);
    connect(table_, &QTableWidget::cellClicked, this, &TraceHistoryWidget::onRowSelected);
}

void TraceHistoryWidget::setBackends(const QStringList& backends) {
    cachedBackends_ = backends;
    QSignalBlocker blocker(backendCombo_);
    const QString currentData = backendCombo_->currentData().toString();
    backendCombo_->clear();
    backendCombo_->addItem(I18nManager::tr(langCode_, "hist_all"), QString());
    for (const QString& b : cachedBackends_) {
        backendCombo_->addItem(b, b);
    }
    const int idx = backendCombo_->findData(currentData);
    backendCombo_->setCurrentIndex(idx >= 0 ? idx : 0);
}

void TraceHistoryWidget::applyLanguage(const QString& langCode) {
    langCode_ = I18nManager::resolveLanguage(langCode);

    searchLbl_->setText(I18nManager::tr(langCode_, "hist_search_lbl"));
    searchEdit_->setPlaceholderText(I18nManager::tr(langCode_, "hist_search_ph"));
    backendLbl_->setText(I18nManager::tr(langCode_, "hist_backend_lbl"));
    btnRefresh_->setText(I18nManager::tr(langCode_, "hist_refresh_btn"));
    btnReplay_->setText(I18nManager::tr(langCode_, "hist_replay_btn"));
    btnReplay_->setToolTip(I18nManager::tr(langCode_, "hist_replay_tip"));
    reqLbl_->setText(I18nManager::tr(langCode_, "hist_req_lbl"));
    resLbl_->setText(I18nManager::tr(langCode_, "hist_res_lbl"));

    setBackends(cachedBackends_);

    table_->setHorizontalHeaderLabels({
        I18nManager::tr(langCode_, "hist_col_id"),
        I18nManager::tr(langCode_, "hist_col_time"),
        I18nManager::tr(langCode_, "hist_col_agent"),
        I18nManager::tr(langCode_, "hist_col_backend"),
        I18nManager::tr(langCode_, "hist_col_model"),
        I18nManager::tr(langCode_, "hist_col_ms"),
        I18nManager::tr(langCode_, "hist_col_tokens"),
        I18nManager::tr(langCode_, "hist_col_tps"),
        I18nManager::tr(langCode_, "hist_col_tools")
    });
}

void TraceHistoryWidget::reload() {
    const QString connName = "history_viewer_ro_db";
    const QString search = searchEdit_->text().trimmed();
    const QString backend = backendCombo_->currentData().toString();

    table_->setRowCount(0);

    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
        db.setDatabaseName(dbPath_);
        db.setConnectOptions("QSQLITE_OPEN_READONLY");

        if (db.open()) {
            QSqlQuery q(db);
            q.exec("PRAGMA busy_timeout = 3000;");

            QString sql = R"sql(
                SELECT id, ts, agent_id, backend, COALESCE(model, ''),
                       elapsed_ms, prompt_tokens, completion_tokens, COALESCE(tool_calls, '')
                FROM llm_traces
                WHERE 1=1
            )sql";

            if (!backend.isEmpty()) sql += " AND backend = ? ";
            if (!search.isEmpty()) sql += " AND (agent_id LIKE ? OR model LIKE ? OR response_text LIKE ?) ";
            sql += " ORDER BY id DESC LIMIT 200;";

            q.prepare(sql);
            if (!backend.isEmpty()) q.addBindValue(backend);
            if (!search.isEmpty()) {
                const QString pattern = "%" + search + "%";
                q.addBindValue(pattern);
                q.addBindValue(pattern);
                q.addBindValue(pattern);
            }

            if (q.exec()) {
                int row = 0;
                while (q.next()) {
                    table_->insertRow(row);
                    const QString shortTs = q.value(1).toString().replace('T', ' ');
                    const qint64 elapsed = q.value(5).toLongLong();
                    const int inTok = q.value(6).toInt();
                    const int outTok = q.value(7).toInt();
                    const QString tokens = QString("%1 / %2").arg(inTok).arg(outTok);
                    const QString tps = (outTok > 0 && elapsed > 0)
                                            ? QString::number(static_cast<double>(outTok) * 1000.0 / static_cast<double>(elapsed), 'f', 1)
                                            : "-";

                    auto makeItem = [](const QString& txt, bool center = false) {
                        auto* item = new QTableWidgetItem(txt);
                        if (center) item->setTextAlignment(Qt::AlignCenter);
                        return item;
                    };

                    table_->setItem(row, 0, makeItem(q.value(0).toString(), true));
                    table_->setItem(row, 1, makeItem(shortTs, true));
                    table_->setItem(row, 2, makeItem(q.value(2).toString(), false));
                    table_->setItem(row, 3, makeItem(q.value(3).toString(), true));
                    table_->setItem(row, 4, makeItem(q.value(4).toString(), false));
                    table_->setItem(row, 5, makeItem(QString::number(elapsed), true));
                    table_->setItem(row, 6, makeItem(tokens, true));
                    table_->setItem(row, 7, makeItem(tps, true));
                    table_->setItem(row, 8, makeItem(q.value(8).toString(), false));
                    ++row;
                }
            }
            db.close();
        }
    }

    QSqlDatabase::removeDatabase(connName);
}

void TraceHistoryWidget::onRowSelected(int row, int) {
    if (row < 0 || !table_->item(row, 0)) return;
    loadTraceDetails(table_->item(row, 0)->text().toLongLong());
}

void TraceHistoryWidget::loadTraceDetails(qint64 traceId) {
    const QString connName = "history_detail_ro_db";
    QString reqOut, resOut;
    selectedTraceId_ = traceId;
    selectedAgent_.clear();
    selectedPath_.clear();
    selectedRequest_.clear();

    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
        db.setDatabaseName(dbPath_);
        db.setConnectOptions("QSQLITE_OPEN_READONLY");

        if (db.open()) {
            QSqlQuery q(db);
            q.exec("PRAGMA busy_timeout = 3000;");
            q.prepare("SELECT agent_id, path, request_json, response_text, raw_response FROM llm_traces WHERE id = ?;");
            q.addBindValue(traceId);

            if (q.exec() && q.next()) {
                selectedAgent_ = q.value(0).toString();
                selectedPath_ = q.value(1).toString();
                if (!q.value(2).isNull()) selectedRequest_ = q.value(2).toString().toUtf8();

                if (q.value(2).isNull() || q.value(2).toString().isEmpty()) {
                    reqOut = I18nManager::tr(langCode_, "hist_pruned_msg");
                } else {
                    reqOut = formatJsonIfValid(q.value(2).toString());
                }

                const QString parsedText = q.value(3).toString();
                if (!parsedText.isEmpty()) {
                    resOut = parsedText;
                } else if (!q.value(4).isNull() && !q.value(4).toString().isEmpty()) {
                    resOut = formatJsonIfValid(q.value(4).toString());
                } else {
                    resOut = I18nManager::tr(langCode_, "hist_no_res_msg");
                }
            }
            db.close();
        }
    }

    QSqlDatabase::removeDatabase(connName);

    requestView_->setPlainText(reqOut);
    responseView_->setPlainText(resOut);
}

void TraceHistoryWidget::replaySelected() {
    if (selectedAgent_.isEmpty() || selectedPath_.isEmpty() || selectedRequest_.isEmpty()) {
        responseView_->setPlainText(I18nManager::tr(langCode_, "hist_replay_none"));
        return;
    }

    QString path = selectedPath_;
    if (!path.startsWith('/')) path.prepend('/');

    const QUrl url(QString("http://127.0.0.1:8888/agent/%1/replay%2").arg(selectedAgent_, path));
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("X-Agent-Id", selectedAgent_.toUtf8());

    btnReplay_->setEnabled(false);
    responseView_->setPlainText(I18nManager::tr(langCode_, "hist_replay_running"));

    QNetworkReply* reply = nam_->post(req, selectedRequest_);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        const QByteArray body = reply->readAll();
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (status == 0) {
            responseView_->setPlainText(
                I18nManager::tr(langCode_, "hist_replay_failed").arg(reply->errorString()));
        } else {
            const QString text = formatJsonIfValid(QString::fromUtf8(body));
            responseView_->setPlainText(
                I18nManager::tr(langCode_, "hist_replay_header").arg(status) + "\n" + text);
        }
        reply->deleteLater();
        btnReplay_->setEnabled(true);
    });
}

QString TraceHistoryWidget::formatJsonIfValid(const QString& raw) {
    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(raw.toUtf8(), &err);
    if (err.error == QJsonParseError::NoError) {
        return QString::fromUtf8(doc.toJson(QJsonDocument::Indented));
    }
    return raw;
}
