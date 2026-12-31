#pragma once

#include <QLabel>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QWidget>

class PortsWidget : public QWidget {
    Q_OBJECT
public:
    explicit PortsWidget(QWidget* parent = nullptr);

    void setConfig(const QStringList& agentKeywords, const QStringList& ignoreKeywords,
                   quint16 proxyPort, quint16 eventPort);
    void applyLanguage(const QString& langCode);

public slots:
    void refresh();

private:
    QString langCode_ = "en";
    QStringList agentKeywords_;
    QStringList ignoreKeywords_;
    quint16 proxyPort_ = 8888;
    quint16 eventPort_ = 9099;

    QLabel* hintLbl_ = nullptr;
    QPushButton* btnRefresh_ = nullptr;
    QTableWidget* table_ = nullptr;
};
