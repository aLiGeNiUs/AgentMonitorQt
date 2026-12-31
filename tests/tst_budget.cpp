#include "BudgetGuard.hpp"

#include <QtTest>

class TestBudget : public QObject {
    Q_OBJECT

private slots:
    void disabledByDefault();
    void requestLimitBlocks();
    void tokenLimitBlocks();
    void zeroMeansUnlimited();
    void agentsTrackedIndependently();
    void resetClearsUsage();
};

void TestBudget::disabledByDefault() {
    BudgetGuard guard;
    QVERIFY(!guard.isEnabled());
    for (int i = 0; i < 10; ++i) QVERIFY(guard.checkAndRecordRequest("a"));
    QVERIFY(!guard.isOverBudget("a"));
}

void TestBudget::requestLimitBlocks() {
    BudgetGuard guard;
    guard.configure(true, 2, 0, 60);

    QVERIFY(guard.checkAndRecordRequest("agent"));
    QVERIFY(guard.checkAndRecordRequest("agent"));
    QVERIFY(!guard.checkAndRecordRequest("agent"));
    QVERIFY(guard.isOverBudget("agent"));
    QCOMPARE(guard.usage("agent").requests, 2);
}

void TestBudget::tokenLimitBlocks() {
    BudgetGuard guard;
    guard.configure(true, 100, 50, 60);

    QVERIFY(guard.checkAndRecordRequest("agent"));
    guard.recordTokens("agent", 20);
    QVERIFY(!guard.isOverBudget("agent"));
    QVERIFY(guard.checkAndRecordRequest("agent"));
    guard.recordTokens("agent", 30);
    QVERIFY(guard.isOverBudget("agent"));
    QVERIFY(!guard.checkAndRecordRequest("agent"));

    const BudgetUsage used = guard.usage("agent");
    QCOMPARE(used.requests, 2);
    QCOMPARE(used.tokens, 50);
}

void TestBudget::zeroMeansUnlimited() {
    BudgetGuard guard;
    guard.configure(true, 0, 0, 60);
    for (int i = 0; i < 50; ++i) QVERIFY(guard.checkAndRecordRequest("agent"));
    guard.recordTokens("agent", 1'000'000);
    QVERIFY(!guard.isOverBudget("agent"));
}

void TestBudget::agentsTrackedIndependently() {
    BudgetGuard guard;
    guard.configure(true, 1, 0, 60);

    QVERIFY(guard.checkAndRecordRequest("alpha"));
    QVERIFY(!guard.checkAndRecordRequest("alpha"));
    QVERIFY(guard.checkAndRecordRequest("beta"));
    QCOMPARE(guard.usage("alpha").requests, 1);
    QCOMPARE(guard.usage("beta").requests, 1);
}

void TestBudget::resetClearsUsage() {
    BudgetGuard guard;
    guard.configure(true, 1, 0, 60);
    QVERIFY(guard.checkAndRecordRequest("agent"));
    QVERIFY(!guard.checkAndRecordRequest("agent"));
    guard.reset();
    QVERIFY(guard.checkAndRecordRequest("agent"));
}

QTEST_GUILESS_MAIN(TestBudget)
#include "tst_budget.moc"
