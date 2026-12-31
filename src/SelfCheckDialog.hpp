#pragma once

#include "AppSettings.hpp"

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>

class SelfCheckDialog : public QDialog {
    Q_OBJECT
public:
    explicit SelfCheckDialog(const AppConfig& cfg, quint16 proxyPort, quint16 eventPort,
                             QWidget* parent = nullptr);

private slots:
    void runChecks();

private:
    AppConfig cfg_;
    quint16 proxyPort_ = 8888;
    quint16 eventPort_ = 9099;
    QString langCode_ = "en";

    QLabel* summaryLbl_ = nullptr;
    QTableWidget* table_ = nullptr;
    QPushButton* btnRun_ = nullptr;
    QPushButton* btnClose_ = nullptr;
};
