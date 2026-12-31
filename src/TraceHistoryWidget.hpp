#pragma once

#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QNetworkAccessManager>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QWidget>

class TraceHistoryWidget : public QWidget {
    Q_OBJECT
public:
    explicit TraceHistoryWidget(QString dbPath, QWidget* parent = nullptr);

    void setBackends(const QStringList& backends);
    void applyLanguage(const QString& langCode);

public slots:
    void reload();

private slots:
    void onRowSelected(int row, int col);
    void replaySelected();

private:
    QString dbPath_;
    QString langCode_ = "en";
    QStringList cachedBackends_;
    QNetworkAccessManager* nam_ = nullptr;

    qint64 selectedTraceId_ = 0;
    QString selectedAgent_;
    QString selectedPath_;
    QByteArray selectedRequest_;

    QLabel* searchLbl_ = nullptr;
    QLineEdit* searchEdit_ = nullptr;
    QLabel* backendLbl_ = nullptr;
    QComboBox* backendCombo_ = nullptr;
    QPushButton* btnRefresh_ = nullptr;
    QPushButton* btnReplay_ = nullptr;
    QTableWidget* table_ = nullptr;
    QLabel* reqLbl_ = nullptr;
    QPlainTextEdit* requestView_ = nullptr;
    QLabel* resLbl_ = nullptr;
    QPlainTextEdit* responseView_ = nullptr;

    void loadTraceDetails(qint64 traceId);
    static QString formatJsonIfValid(const QString& raw);
};
