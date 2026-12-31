#pragma once

#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>
#include <chrono>
#include <unordered_map>

struct AgentProcess {
    int pid = 0;
    QString name;
    QString cmdline;
    double cpuPercent = 0.0;
    double ramMb = 0.0;
    int parentPid = 0;
};

class ProcMonitor {
public:
    explicit ProcMonitor(QStringList keywords, QStringList ignoreKeywords = {});
    void setFilters(QStringList keywords, QStringList ignoreKeywords);

    QVector<AgentProcess> scan();
    static bool terminateProcess(int pid);

private:
    QStringList keywords_;
    QStringList ignoreKeywords_;
    std::unordered_map<int, unsigned long long> prevCpuTicks_;
    QHash<int, QString> cmdlineCache_;
    std::chrono::steady_clock::time_point lastScanTime_;
    long clkTck_ = 100;

    static QString readCmdline(int pid);
    static double readRamMb(int pid);
    static bool readCpuTicks(int pid, QString& outComm, unsigned long long& outTicks, int* outParentPid = nullptr);
};
