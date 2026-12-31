#pragma once

#include <QString>
#include <QStringList>
#include <QVector>

struct PortBinding {
    int pid = 0;
    QString processName;
    QString protocol;
    QString localAddress;
    quint16 localPort = 0;
    QString remoteAddress;
    quint16 remotePort = 0;
    QString state;
    bool isAgent = false;
};

class PortMonitor {
public:
    static bool isSupported();
    static QVector<PortBinding> listActiveBindings(quint16 proxyPort, quint16 eventPort,
                                                   const QStringList& agentKeywords,
                                                   const QStringList& ignoreKeywords);
};
