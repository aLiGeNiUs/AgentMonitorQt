#include "SelfCheck.hpp"

#include <QtTest>

class TestSelfCheck : public QObject {
    Q_OBJECT

private slots:
    void coreChecksPass();
};

void TestSelfCheck::coreChecksPass() {
    AppConfig cfg;
    cfg.agentKeywords = {"tst_selfcheck"};
    cfg.ignoreKeywords = {};

    const QVector<SelfCheckResult> results = SelfCheck::run(cfg, 1, 2);
    QVERIFY(results.size() >= 8);

    auto findResult = [&](const QString& name) {
        for (const auto& r : results) {
            if (r.name == name) return r;
        }
        return SelfCheckResult{};
    };

    const auto sqlite = findResult("SQLite (WAL)");
    QVERIFY2(sqlite.status == SelfCheckResult::Passed, qPrintable(sqlite.detail));

    const auto proxy = findResult("LLM Proxy loopback");
    QVERIFY2(proxy.status == SelfCheckResult::Passed, qPrintable(proxy.detail));

    const auto events = findResult("Event Server loopback");
    QVERIFY2(events.status == SelfCheckResult::Passed, qPrintable(events.detail));

    const auto telemetry = findResult("Process telemetry");
    QVERIFY2(telemetry.status == SelfCheckResult::Passed, qPrintable(telemetry.detail));
}

QTEST_GUILESS_MAIN(TestSelfCheck)
#include "tst_selfcheck.moc"
