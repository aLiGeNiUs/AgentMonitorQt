#include <QtTest>

#include "SecurityGuard.hpp"

class TestSecurityGuard : public QObject {
    Q_OBJECT

private slots:
    void redactsKnownSecretPatterns_data();
    void redactsKnownSecretPatterns();
    void keepsPlainTextUnchanged();
    void redactionCanBeDisabled();
    void detectsRepeatedRequests();
    void separatesAgentsAndModels();
    void ignoresEmptyBodies();
};

void TestSecurityGuard::redactsKnownSecretPatterns_data() {
    QTest::addColumn<QString>("input");
    QTest::addColumn<QString>("secret");
    QTest::addColumn<QString>("marker");

    QTest::newRow("openai") << QStringLiteral("key=sk-proj-abcdefghijklmnopqrstuvwx1234")
                            << QStringLiteral("sk-proj-abcdefghijklmnopqrstuvwx1234")
                            << QStringLiteral("[REDACTED_API_KEY]");
    QTest::newRow("xai") << QStringLiteral("key=xai-abcdefghijklmnopqrstuvwx1234")
                         << QStringLiteral("xai-abcdefghijklmnopqrstuvwx1234")
                         << QStringLiteral("[REDACTED_XAI_KEY]");
    QTest::newRow("groq") << QStringLiteral("key=gsk_abcdefghijklmnopqrstuvwx1234")
                          << QStringLiteral("gsk_abcdefghijklmnopqrstuvwx1234")
                          << QStringLiteral("[REDACTED_GROQ_KEY]");
    QTest::newRow("huggingface") << QStringLiteral("key=hf_abcdefghijklmnopqrstuvwx")
                                 << QStringLiteral("hf_abcdefghijklmnopqrstuvwx")
                                 << QStringLiteral("[REDACTED_HF_TOKEN]");
    QTest::newRow("github") << QStringLiteral("key=ghp_abcdefghijklmnopqrstuvwx1234")
                            << QStringLiteral("ghp_abcdefghijklmnopqrstuvwx1234")
                            << QStringLiteral("[REDACTED_GH_TOKEN]");
    QTest::newRow("github_pat") << QStringLiteral("key=github_pat_abcdefghijklmnopqrstuvwx1234")
                                << QStringLiteral("github_pat_abcdefghijklmnopqrstuvwx1234")
                                << QStringLiteral("[REDACTED_GH_PAT]");
    QTest::newRow("aws") << QStringLiteral("key=AKIAABCDEFGHIJKLMNOP")
                         << QStringLiteral("AKIAABCDEFGHIJKLMNOP")
                         << QStringLiteral("[REDACTED_AWS_KEY]");
    QTest::newRow("google") << QStringLiteral("key=AIzaSyA1234567890abcdefghijklmnopqrstuv")
                            << QStringLiteral("AIzaSyA1234567890abcdefghijklmnopqrstuv")
                            << QStringLiteral("[REDACTED_GOOGLE_KEY]");
    const QString jwtToken = QStringLiteral("eyJhbGciOiJIUzI1NiJ9") + QLatin1Char('.')
                           + QStringLiteral("eyJzdWIiOiIxMjM0NTY3ODkwIn0") + QLatin1Char('.')
                           + QStringLiteral("abcdefghijklmnopqrstuvwxyz");
    QTest::newRow("jwt") << QStringLiteral("token=") + jwtToken << jwtToken
                         << QStringLiteral("[REDACTED_JWT]");
    const QString bearerToken = QStringLiteral("abcdefghijklmnop") + QLatin1Char('.')
                              + QStringLiteral("qrstuv");
    QTest::newRow("bearer") << QStringLiteral("Authorization: Bearer ") + bearerToken << bearerToken
                            << QStringLiteral("[REDACTED_TOKEN]");
    QTest::newRow("json_secret") << QStringLiteral(R"({"api_key": "supersecretvalue"})")
                                 << QStringLiteral("supersecretvalue")
                                 << QStringLiteral("[REDACTED_SECRET]");
}

void TestSecurityGuard::redactsKnownSecretPatterns() {
    QFETCH(QString, input);
    QFETCH(QString, secret);
    QFETCH(QString, marker);

    SecurityGuard guard;
    const QString out = guard.redactText(input);
    QVERIFY2(out.contains(marker), qPrintable(out));
    QVERIFY2(!out.contains(secret), qPrintable(out));
    QCOMPARE(guard.redactBytes(input.toUtf8()), out.toUtf8());
}

void TestSecurityGuard::keepsPlainTextUnchanged() {
    SecurityGuard guard;
    const QString plain = QStringLiteral("hello world, nothing secret here");
    QCOMPARE(guard.redactText(plain), plain);
}

void TestSecurityGuard::redactionCanBeDisabled() {
    SecurityGuard guard;
    guard.configure(false, 4, 60, false);
    const QString input = QStringLiteral("key=sk-proj-abcdefghijklmnopqrstuvwx1234");
    QCOMPARE(guard.redactText(input), input);
}

void TestSecurityGuard::detectsRepeatedRequests() {
    SecurityGuard guard;
    guard.configure(true, 3, 60, false);

    const QByteArray body = R"({"model":"m","messages":[{"role":"user","content":"again"}]})";

    const LoopCheckResult first = guard.recordAndCheckLoop("agent-a", "m", body);
    QCOMPARE(first.repeatCount, 1);
    QVERIFY(!first.loopDetected);

    const LoopCheckResult second = guard.recordAndCheckLoop("agent-a", "m", body);
    QCOMPARE(second.repeatCount, 2);
    QVERIFY(!second.loopDetected);

    const LoopCheckResult third = guard.recordAndCheckLoop("agent-a", "m", body);
    QCOMPARE(third.repeatCount, 3);
    QVERIFY(third.loopDetected);
}

void TestSecurityGuard::separatesAgentsAndModels() {
    SecurityGuard guard;
    guard.configure(true, 2, 60, false);

    const QByteArray body = R"({"model":"m","messages":[]})";

    QCOMPARE(guard.recordAndCheckLoop("agent-a", "m", body).repeatCount, 1);
    QCOMPARE(guard.recordAndCheckLoop("agent-b", "m", body).repeatCount, 1);
    QCOMPARE(guard.recordAndCheckLoop("agent-a", "other-model", body).repeatCount, 1);

    const LoopCheckResult repeat = guard.recordAndCheckLoop("agent-a", "m", body);
    QCOMPARE(repeat.repeatCount, 2);
    QVERIFY(repeat.loopDetected);
}

void TestSecurityGuard::ignoresEmptyBodies() {
    SecurityGuard guard;
    guard.configure(true, 2, 60, false);
    const LoopCheckResult res = guard.recordAndCheckLoop("agent-a", "m", QByteArray());
    QCOMPARE(res.repeatCount, 0);
    QVERIFY(!res.loopDetected);
}

QTEST_GUILESS_MAIN(TestSecurityGuard)
#include "tst_securityguard.moc"
