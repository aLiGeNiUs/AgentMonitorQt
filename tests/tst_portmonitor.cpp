#include "PortMonitor.hpp"

#include <QCoreApplication>
#include <QFileInfo>
#include <QTcpServer>
#include <QtTest>

class TestPortMonitor : public QObject {
    Q_OBJECT

private slots:
    void reportsSupportedPlatform();
    void listenerIsMappedToOwnProcess();
};

void TestPortMonitor::reportsSupportedPlatform() {
#ifdef Q_OS_WIN
    QVERIFY(PortMonitor::isSupported());
#else
    QVERIFY(!PortMonitor::isSupported());
#endif
}

void TestPortMonitor::listenerIsMappedToOwnProcess() {
    if (!PortMonitor::isSupported()) QSKIP("Port-to-PID mapping is Windows-only");

    QTcpServer server;
    QVERIFY(server.listen(QHostAddress::LocalHost, 0));
    const quint16 port = server.serverPort();
    const int selfPid = static_cast<int>(QCoreApplication::applicationPid());
    const QString exeName = QFileInfo(QCoreApplication::applicationFilePath()).fileName();

    const QVector<PortBinding> binds = PortMonitor::listActiveBindings(0, 0, {exeName}, {});
    bool found = false;
    for (const auto& b : binds) {
        if (b.localPort == port && b.pid == selfPid) {
            found = true;
            QCOMPARE(b.state, QStringLiteral("LISTEN"));
            QVERIFY(b.isAgent);
            QCOMPARE(b.protocol, QStringLiteral("TCP"));
            break;
        }
    }
    QVERIFY2(found, "Expected the test's ephemeral TCP listener to appear in port bindings");

    const QVector<PortBinding> ignored = PortMonitor::listActiveBindings(0, 0, {exeName}, {exeName});
    bool foundIgnored = false;
    for (const auto& b : ignored) {
        if (b.localPort == port && b.pid == selfPid) {
            foundIgnored = true;
            QVERIFY(!b.isAgent);
            break;
        }
    }
    QVERIFY(foundIgnored);
}

QTEST_GUILESS_MAIN(TestPortMonitor)
#include "tst_portmonitor.moc"
