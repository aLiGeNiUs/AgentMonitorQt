#include "ProcMonitor.hpp"

#include <algorithm>
#include <cctype>
#include <chrono>

#ifdef Q_OS_WIN
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <winternl.h>

namespace {
using NtQueryInformationProcessFn = LONG(NTAPI*)(HANDLE, ULONG, PVOID, ULONG, PULONG);
constexpr ULONG kProcessCommandLineInformation = 60;
}
#else
#include <csignal>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <unistd.h>

namespace fs = std::filesystem;
#endif

ProcMonitor::ProcMonitor(QStringList keywords, QStringList ignoreKeywords)
    : keywords_(std::move(keywords)),
      ignoreKeywords_(std::move(ignoreKeywords)),
      lastScanTime_(std::chrono::steady_clock::now()) {
#ifdef Q_OS_WIN
    clkTck_ = 10000000; // GetProcessTimes reports 100-ns ticks
#else
    clkTck_ = sysconf(_SC_CLK_TCK);
    if (clkTck_ <= 0) clkTck_ = 100;
#endif
}

void ProcMonitor::setFilters(QStringList keywords, QStringList ignoreKeywords) {
    keywords_ = std::move(keywords);
    ignoreKeywords_ = std::move(ignoreKeywords);
}

QString ProcMonitor::readCmdline(int pid) {
#ifdef Q_OS_WIN
    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, static_cast<DWORD>(pid));
    if (!proc) return {};

    static const auto ntQuery = reinterpret_cast<NtQueryInformationProcessFn>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationProcess"));

    QString cmdline;
    if (ntQuery) {
        ULONG needed = 0;
        LONG status = ntQuery(proc, kProcessCommandLineInformation, nullptr, 0, &needed);
        if (status < 0 && needed > 0) {
            QByteArray buffer(static_cast<qsizetype>(needed), '\0');
            status = ntQuery(proc, kProcessCommandLineInformation, buffer.data(), needed, &needed);
            if (status >= 0) {
                const auto* us = reinterpret_cast<const UNICODE_STRING*>(buffer.constData());
                if (us->Buffer && us->Length > 0) {
                    cmdline = QString::fromWCharArray(us->Buffer, us->Length / static_cast<int>(sizeof(wchar_t)));
                }
            }
        }
    }

    CloseHandle(proc);
    return cmdline.trimmed();
#else
    std::ifstream file("/proc/" + std::to_string(pid) + "/cmdline", std::ios::binary);
    if (!file.is_open()) return {};

    std::string raw((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    for (char& c : raw) {
        if (c == '\0') c = ' ';
    }
    return QString::fromStdString(raw).trimmed();
#endif
}

double ProcMonitor::readRamMb(int pid) {
#ifdef Q_OS_WIN
    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, static_cast<DWORD>(pid));
    if (!proc) return 0.0;

    PROCESS_MEMORY_COUNTERS pmc{};
    double mb = 0.0;
    if (GetProcessMemoryInfo(proc, &pmc, sizeof(pmc))) {
        mb = static_cast<double>(pmc.WorkingSetSize) / (1024.0 * 1024.0);
    }
    CloseHandle(proc);
    return mb;
#else
    std::ifstream file("/proc/" + std::to_string(pid) + "/status");
    if (!file.is_open()) return 0.0;

    std::string line;
    while (std::getline(file, line)) {
        if (line.rfind("VmRSS:", 0) == 0) {
            std::istringstream iss(line.substr(6));
            unsigned long long kb = 0;
            iss >> kb;
            return static_cast<double>(kb) / 1024.0;
        }
    }
    return 0.0;
#endif
}

bool ProcMonitor::readCpuTicks(int pid, QString& outComm, unsigned long long& outTicks, int* outParentPid) {
#ifdef Q_OS_WIN
    Q_UNUSED(outComm);
    Q_UNUSED(outParentPid);
    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, static_cast<DWORD>(pid));
    if (!proc) return false;

    FILETIME creation{}, exitTime{}, kernel{}, user{};
    const BOOL ok = GetProcessTimes(proc, &creation, &exitTime, &kernel, &user);
    CloseHandle(proc);
    if (!ok) return false;

    ULARGE_INTEGER kernelTicks{}, userTicks{};
    kernelTicks.LowPart = kernel.dwLowDateTime;
    kernelTicks.HighPart = kernel.dwHighDateTime;
    userTicks.LowPart = user.dwLowDateTime;
    userTicks.HighPart = user.dwHighDateTime;

    outTicks = kernelTicks.QuadPart + userTicks.QuadPart;
    return true;
#else
    std::ifstream file("/proc/" + std::to_string(pid) + "/stat");
    if (!file.is_open()) return false;

    std::string line;
    if (!std::getline(file, line)) return false;

    const auto openParen = line.find('(');
    const auto closeParen = line.rfind(')');
    if (openParen == std::string::npos || closeParen == std::string::npos || closeParen <= openParen) {
        return false;
    }

    outComm = QString::fromStdString(line.substr(openParen + 1, closeParen - openParen - 1));
    if (closeParen + 2 >= line.size()) return false;

    std::istringstream iss(line.substr(closeParen + 2));
    std::string token;
    unsigned long long utime = 0, stime = 0;
    int ppid = 0;

    for (int i = 0; i <= 12 && (iss >> token); ++i) {
        try {
            if (i == 1) ppid = std::stoi(token);
            if (i == 11) utime = std::stoull(token);
            if (i == 12) stime = std::stoull(token);
        } catch (...) {
            return false;
        }
    }
    outTicks = utime + stime;
    if (outParentPid) *outParentPid = ppid;
    return true;
#endif
}

QVector<AgentProcess> ProcMonitor::scan() {
    QVector<AgentProcess> results;
    const auto now = std::chrono::steady_clock::now();
    double elapsedSec = std::chrono::duration<double>(now - lastScanTime_).count();
    if (elapsedSec <= 0.0) elapsedSec = 1.0;

    std::unordered_map<int, unsigned long long> currentTicks;

#ifdef Q_OS_WIN
    const int selfPid = static_cast<int>(GetCurrentProcessId());
    QHash<int, QString> newCmdCache;

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W entry{};
        entry.dwSize = sizeof(entry);
        if (Process32FirstW(snapshot, &entry)) {
            do {
                const int pid = static_cast<int>(entry.th32ProcessID);
                if (pid == 0 || pid == 4 || pid == selfPid) continue;

                const QString comm = QString::fromWCharArray(entry.szExeFile);
                QString cmdline;
                if (cmdlineCache_.contains(pid)) {
                    cmdline = cmdlineCache_.value(pid);
                } else {
                    cmdline = readCmdline(pid);
                }
                newCmdCache.insert(pid, cmdline);

                const QString searchable = (cmdline.isEmpty() ? comm : (comm + " " + cmdline)).toLower();

                const bool ignored = std::any_of(ignoreKeywords_.begin(), ignoreKeywords_.end(), [&](const QString& ig) {
                    return !ig.isEmpty() && searchable.contains(ig, Qt::CaseInsensitive);
                });
                if (ignored) continue;

                const bool matched = std::any_of(keywords_.begin(), keywords_.end(), [&](const QString& k) {
                    return !k.isEmpty() && searchable.contains(k, Qt::CaseInsensitive);
                });
                if (!matched) continue;

                QString commFromStat;
                unsigned long long ticks = 0;
                if (!readCpuTicks(pid, commFromStat, ticks)) continue;

                double cpuPct = 0.0;
                if (auto it = prevCpuTicks_.find(pid); it != prevCpuTicks_.end() && ticks >= it->second) {
                    const double deltaSec = static_cast<double>(ticks - it->second) / static_cast<double>(clkTck_);
                    cpuPct = (deltaSec / elapsedSec) * 100.0;
                }
                currentTicks[pid] = ticks;

                results.push_back(AgentProcess{
                    pid,
                    comm,
                    cmdline.isEmpty() ? comm : cmdline,
                    cpuPct,
                    readRamMb(pid),
                    static_cast<int>(entry.th32ParentProcessID)
                });
            } while (Process32NextW(snapshot, &entry));
        }
        CloseHandle(snapshot);
    }
    cmdlineCache_ = std::move(newCmdCache);
#else
    const int selfPid = getpid();

    std::error_code ec;
    for (const auto& entry : fs::directory_iterator("/proc", ec)) {
        if (ec) break;
        if (!entry.is_directory(ec)) continue;

        const std::string dirName = entry.path().filename().string();
        if (dirName.empty() || !std::all_of(dirName.begin(), dirName.end(),
                                            [](unsigned char ch) { return std::isdigit(ch) != 0; })) {
            continue;
        }

        int pid = 0;
        try {
            pid = std::stoi(dirName);
        } catch (...) {
            continue;
        }
        if (pid == selfPid) continue;

        const QString cmdline = readCmdline(pid);
        QString comm;
        unsigned long long ticks = 0;
        int ppid = 0;
        if (!readCpuTicks(pid, comm, ticks, &ppid)) continue;

        const QString searchable = (cmdline.isEmpty() ? comm : (comm + " " + cmdline)).toLower();

        const bool ignored = std::any_of(ignoreKeywords_.begin(), ignoreKeywords_.end(), [&](const QString& ig) {
            return !ig.isEmpty() && searchable.contains(ig, Qt::CaseInsensitive);
        });
        if (ignored) continue;

        const bool matched = std::any_of(keywords_.begin(), keywords_.end(), [&](const QString& k) {
            return !k.isEmpty() && searchable.contains(k, Qt::CaseInsensitive);
        });
        if (!matched) continue;

        double cpuPct = 0.0;
        if (auto it = prevCpuTicks_.find(pid); it != prevCpuTicks_.end() && ticks >= it->second) {
            const double deltaSec = static_cast<double>(ticks - it->second) / static_cast<double>(clkTck_);
            cpuPct = (deltaSec / elapsedSec) * 100.0;
        }
        currentTicks[pid] = ticks;

        results.push_back(AgentProcess{
            pid,
            comm,
            cmdline.isEmpty() ? comm : cmdline,
            cpuPct,
            readRamMb(pid),
            ppid
        });
    }
#endif

    prevCpuTicks_ = std::move(currentTicks);
    lastScanTime_ = now;
    return results;
}

bool ProcMonitor::terminateProcess(int pid) {
#ifdef Q_OS_WIN
    HANDLE proc = OpenProcess(PROCESS_TERMINATE, FALSE, static_cast<DWORD>(pid));
    if (!proc) return false;
    const BOOL ok = TerminateProcess(proc, 1);
    CloseHandle(proc);
    return ok != FALSE;
#else
    return ::kill(pid, SIGTERM) == 0;
#endif
}
