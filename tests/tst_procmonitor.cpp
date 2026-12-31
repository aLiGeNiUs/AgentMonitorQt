#include "ProcMonitor.hpp"

#include <QProcess>
#include <QStandardPaths>
#include <QtTest>

class TestProcMonitor : public QObject {
    Q_OBJECT

private slots:
    void findsChildProcessByCommandLine();
    void terminateProcessStopsChild();
};

void TestProcMonitor::findsChildProcessByCommandLine() {
    const QString python = QStandardPaths::findExecutable("python3");
    const QString interpreter = python.isEmpty() ? QStandardPaths::findExecutable("python") : python;
    if (interpreter.isEmpty()) {
        QSKIP("No python interpreter available to spawn a test child");
    }

    QProcess child;
    child.start(interpreter, {"-c", "import time; time.sleep(60) # agentmonitor_procmon_test_marker"});
    QVERIFY2(child.waitForStarted(5000), qPrintable(child.errorString()));
    const int childPid = static_cast<int>(child.processId());

    ProcMonitor monitor({"agentmonitor_procmon_test_marker"}, {});

    bool found = false;
    for (int attempt = 0; attempt < 40 && !found; ++attempt) {
        const auto procs = monitor.scan();
        for (const auto& proc : procs) {
            if (proc.pid == childPid) {
                found = true;
                QVERIFY(proc.ramMb > 0.0);
                QVERIFY(proc.cmdline.contains("agentmonitor_procmon_test_marker"));
                QCOMPARE(proc.parentPid, static_cast<int>(QCoreApplication::applicationPid()));
                break;
            }
        }
        if (!found) QTest::qWait(100);
    }

    if (!found) child.kill();
    QVERIFY(found);
    child.kill();
    child.waitForFinished(2000);
}

void TestProcMonitor::terminateProcessStopsChild() {
    const QString python = QStandardPaths::findExecutable("python3");
    const QString interpreter = python.isEmpty() ? QStandardPaths::findExecutable("python") : python;
    if (interpreter.isEmpty()) {
        QSKIP("No python interpreter available to spawn a test child");
    }

    QProcess child;
    child.start(interpreter, {"-c", "import time; time.sleep(60)"});
    QVERIFY2(child.waitForStarted(5000), qPrintable(child.errorString()));
    const int childPid = static_cast<int>(child.processId());

    QVERIFY(ProcMonitor::terminateProcess(childPid));
    QVERIFY(child.waitForFinished(5000));
}

QTEST_GUILESS_MAIN(TestProcMonitor)
#include "tst_procmonitor.moc"
