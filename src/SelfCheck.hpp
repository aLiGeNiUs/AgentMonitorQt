#pragma once

#include "AppSettings.hpp"

#include <QString>
#include <QVector>

struct SelfCheckResult {
    enum Status { Failed = 0, Warning = 1, Passed = 2 };

    QString name;
    Status status = Failed;
    QString detail;
};

class SelfCheck {
public:
    static QVector<SelfCheckResult> run(const AppConfig& cfg,
                                        quint16 liveProxyPort = 8888,
                                        quint16 liveEventPort = 9099);
};
