#include "PortMonitor.hpp"

#include <algorithm>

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
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>
#include <tlhelp32.h>

#include <QByteArray>
#include <QHash>
#include <QString>

namespace {

QString tcpStateName(DWORD state) {
    switch (state) {
        case MIB_TCP_STATE_CLOSED: return QStringLiteral("CLOSED");
        case MIB_TCP_STATE_LISTEN: return QStringLiteral("LISTEN");
        case MIB_TCP_STATE_SYN_SENT: return QStringLiteral("SYN_SENT");
        case MIB_TCP_STATE_SYN_RCVD: return QStringLiteral("SYN_RCVD");
        case MIB_TCP_STATE_ESTAB: return QStringLiteral("ESTABLISHED");
        case MIB_TCP_STATE_FIN_WAIT1: return QStringLiteral("FIN_WAIT1");
        case MIB_TCP_STATE_FIN_WAIT2: return QStringLiteral("FIN_WAIT2");
        case MIB_TCP_STATE_CLOSE_WAIT: return QStringLiteral("CLOSE_WAIT");
        case MIB_TCP_STATE_CLOSING: return QStringLiteral("CLOSING");
        case MIB_TCP_STATE_LAST_ACK: return QStringLiteral("LAST_ACK");
        case MIB_TCP_STATE_TIME_WAIT: return QStringLiteral("TIME_WAIT");
        case MIB_TCP_STATE_DELETE_TCB: return QStringLiteral("DELETE_TCB");
        default: return QStringLiteral("STATE_%1").arg(state);
    }
}

QHash<int, QString> snapshotProcessNames() {
    QHash<int, QString> names;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return names;

    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    if (Process32FirstW(snap, &entry)) {
        do {
            names.insert(static_cast<int>(entry.th32ProcessID), QString::fromWCharArray(entry.szExeFile));
        } while (Process32NextW(snap, &entry));
    }
    CloseHandle(snap);
    return names;
}

QByteArray fetchTcpTable(ULONG family) {
    DWORD size = 0;
    DWORD result = GetExtendedTcpTable(nullptr, &size, FALSE, family, TCP_TABLE_OWNER_PID_ALL, 0);
    if (result != ERROR_INSUFFICIENT_BUFFER || size == 0) return {};

    QByteArray buffer(static_cast<qsizetype>(size), '\0');
    result = GetExtendedTcpTable(buffer.data(), &size, FALSE, family, TCP_TABLE_OWNER_PID_ALL, 0);
    if (result != NO_ERROR) return {};
    return buffer;
}

} // namespace
#endif

bool PortMonitor::isSupported() {
#ifdef Q_OS_WIN
    return true;
#else
    return false;
#endif
}

QVector<PortBinding> PortMonitor::listActiveBindings(quint16 proxyPort, quint16 eventPort,
                                                     const QStringList& agentKeywords,
                                                     const QStringList& ignoreKeywords) {
    QVector<PortBinding> out;
#ifdef Q_OS_WIN
    const auto names = snapshotProcessNames();

    auto isAgentName = [&](const QString& name) {
        const QString lower = name.toLower();
        const bool ignored = std::any_of(ignoreKeywords.begin(), ignoreKeywords.end(), [&](const QString& ig) {
            return !ig.isEmpty() && lower.contains(ig, Qt::CaseInsensitive);
        });
        if (ignored) return false;
        return std::any_of(agentKeywords.begin(), agentKeywords.end(), [&](const QString& k) {
            return !k.isEmpty() && lower.contains(k, Qt::CaseInsensitive);
        });
    };

    auto consider = [&](int pid, const QString& protocol, const QString& localAddr, quint16 localPort,
                        const QString& remoteAddr, quint16 remotePort, const QString& state) {
        const bool agent = isAgentName(names.value(pid));
        const bool isListen = (state == QLatin1String("LISTEN"));

        const bool involvesMonitorPort =
            (proxyPort != 0 && (localPort == proxyPort || remotePort == proxyPort)) ||
            (eventPort != 0 && (localPort == eventPort || remotePort == eventPort));

        if (!isListen && !agent && !involvesMonitorPort) return;

        PortBinding b;
        b.pid = pid;
        b.processName = names.value(pid, QStringLiteral("?"));
        b.protocol = protocol;
        b.localAddress = localAddr;
        b.localPort = localPort;
        b.remoteAddress = remoteAddr;
        b.remotePort = remotePort;
        b.state = state;
        b.isAgent = agent;
        out.push_back(std::move(b));
    };

    const QByteArray v4 = fetchTcpTable(AF_INET);
    if (!v4.isEmpty()) {
        const auto* table = reinterpret_cast<const MIB_TCPTABLE_OWNER_PID*>(v4.constData());
        for (DWORD i = 0; i < table->dwNumEntries; ++i) {
            const MIB_TCPROW_OWNER_PID& row = table->table[i];
            in_addr localAddr{};
            localAddr.s_addr = row.dwLocalAddr;
            in_addr remoteAddr{};
            remoteAddr.s_addr = row.dwRemoteAddr;
            char localBuf[INET_ADDRSTRLEN] = {0};
            char remoteBuf[INET_ADDRSTRLEN] = {0};
            inet_ntop(AF_INET, &localAddr, localBuf, sizeof(localBuf));
            inet_ntop(AF_INET, &remoteAddr, remoteBuf, sizeof(remoteBuf));

            consider(static_cast<int>(row.dwOwningPid), QStringLiteral("TCP"),
                     QString::fromLatin1(localBuf), ntohs(static_cast<u_short>(row.dwLocalPort)),
                     QString::fromLatin1(remoteBuf), ntohs(static_cast<u_short>(row.dwRemotePort)),
                     tcpStateName(row.dwState));
        }
    }

    const QByteArray v6 = fetchTcpTable(AF_INET6);
    if (!v6.isEmpty()) {
        const auto* table = reinterpret_cast<const MIB_TCP6TABLE_OWNER_PID*>(v6.constData());
        for (DWORD i = 0; i < table->dwNumEntries; ++i) {
            const MIB_TCP6ROW_OWNER_PID& row = table->table[i];
            char localBuf[INET6_ADDRSTRLEN] = {0};
            char remoteBuf[INET6_ADDRSTRLEN] = {0};
            inet_ntop(AF_INET6, row.ucLocalAddr, localBuf, sizeof(localBuf));
            inet_ntop(AF_INET6, row.ucRemoteAddr, remoteBuf, sizeof(remoteBuf));

            consider(static_cast<int>(row.dwOwningPid), QStringLiteral("TCP6"),
                     QString::fromLatin1(localBuf), ntohs(static_cast<u_short>(row.dwLocalPort)),
                     QString::fromLatin1(remoteBuf), ntohs(static_cast<u_short>(row.dwRemotePort)),
                     tcpStateName(row.dwState));
        }
    }

    std::sort(out.begin(), out.end(), [](const PortBinding& a, const PortBinding& b) {
        const bool aListen = (a.state == QLatin1String("LISTEN"));
        const bool bListen = (b.state == QLatin1String("LISTEN"));
        if (aListen != bListen) return aListen;
        if (a.localPort != b.localPort) return a.localPort < b.localPort;
        return a.pid < b.pid;
    });
#else
    Q_UNUSED(proxyPort);
    Q_UNUSED(eventPort);
    Q_UNUSED(agentKeywords);
    Q_UNUSED(ignoreKeywords);
#endif
    return out;
}
