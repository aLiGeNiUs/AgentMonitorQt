#include "AuditLog.hpp"
#include "SarifExporter.hpp"
#include "SecurityGuard.hpp"

#include <QDateTime>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QTemporaryDir>
#include <QUuid>
#include <QtTest>

namespace {

QString uniqueConn() {
    return "tst_sarif_" + QUuid::createUuid().toString(QUuid::WithoutBraces);
}

void createFindingsTable(const QString& dbPath) {
    const QString conn = uniqueConn();
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", conn);
        db.setDatabaseName(dbPath);
        QVERIFY(db.open());
        QSqlQuery q(db);
        QVERIFY(q.exec(R"sql(
            CREATE TABLE IF NOT EXISTS secret_findings (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                trace_id INTEGER,
                ts TEXT,
                agent_id TEXT,
                backend TEXT,
                rule_id TEXT,
                line INTEGER,
                snippet TEXT
            )
        )sql"));
        db.close();
    }
    QSqlDatabase::removeDatabase(conn);
}

} // namespace

class TestSarif : public QObject {
    Q_OBJECT

private slots:
    void findSecretsDetectsMultipleRules();
    void ruleCatalogExposesRules();
    void auditLogAppendFetchAndExport();
    void sarifExportProducesValidDocument();
    void sarifExportOnEmptyDatabaseHasNoResults();
};

void TestSarif::findSecretsDetectsMultipleRules() {
    SecurityGuard guard;
    guard.configure(false, 4, 60, false);

    const QString text = QStringLiteral(
        "tokenA sk-proj-abcdefghijklmnopqrstuvwx1234 and tokenB gsk_abcdefghijklmnopqrstuvwx1234");
    const QVector<SecretMatch> matches = guard.findSecrets(text);
    QCOMPARE(matches.size(), 2);
    QStringList ids;
    for (const auto& m : matches) {
        ids << m.ruleId;
        QVERIFY(m.length > 0);
        QVERIFY(m.start >= 0);
    }
    QVERIFY(ids.contains(QStringLiteral("secrets.openai-api-key")));
    QVERIFY(ids.contains(QStringLiteral("secrets.groq-api-key")));
}

void TestSarif::ruleCatalogExposesRules() {
    const auto catalog = SecurityGuard::ruleCatalog();
    QVERIFY(!catalog.isEmpty());
    bool hasOpenAi = false;
    for (const auto& rule : catalog) {
        QVERIFY(!rule.ruleId.isEmpty());
        QVERIFY(!rule.description.isEmpty());
        if (rule.ruleId == QStringLiteral("secrets.openai-api-key")) hasOpenAi = true;
    }
    QVERIFY(hasOpenAi);
}

void TestSarif::auditLogAppendFetchAndExport() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString dbPath = dir.filePath("audit.db");

    AuditLog log(dbPath);
    QVERIFY(log.append("guard", "agent-1", "loop_blocked", "repeat_count=4"));
    QVERIFY(log.append("alert", "agent-2", "crash_detected", "pid=1234"));

    QString error;
    const auto events = AuditLog::fetch(dbPath, 0, error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QCOMPARE(events.size(), 2);
    QCOMPARE(events.at(0).category, QStringLiteral("guard"));
    QCOMPARE(events.at(0).agentId, QStringLiteral("agent-1"));
    QCOMPARE(events.at(0).action, QStringLiteral("loop_blocked"));
    QCOMPARE(events.at(1).detail, QStringLiteral("pid=1234"));

    const QString jsonPath = dir.filePath("audit.json");
    const ExportResult jsonRes = AuditLog::exportToFile(dbPath, jsonPath, AuditLog::Format::Json);
    QVERIFY2(jsonRes.ok, qPrintable(jsonRes.errorMessage));
    QCOMPARE(jsonRes.rowCount, 2);

    QFile jsonFile(jsonPath);
    QVERIFY(jsonFile.open(QIODevice::ReadOnly));
    const QJsonObject root = QJsonDocument::fromJson(jsonFile.readAll()).object();
    QCOMPARE(root.value("count").toInt(), 2);
    const QJsonArray arr = root.value("events").toArray();
    QCOMPARE(arr.size(), 2);
    QCOMPARE(arr.at(0).toObject().value("action").toString(), QStringLiteral("loop_blocked"));

    const QString csvPath = dir.filePath("audit.csv");
    const ExportResult csvRes = AuditLog::exportToFile(dbPath, csvPath, AuditLog::Format::Csv);
    QVERIFY2(csvRes.ok, qPrintable(csvRes.errorMessage));
    QFile csvFile(csvPath);
    QVERIFY(csvFile.open(QIODevice::ReadOnly));
    const QByteArray csv = csvFile.readAll();
    QVERIFY(csv.contains("ts,category,agent_id,action,detail"));
    QVERIFY(csv.contains("guard,agent-1,loop_blocked"));
}

void TestSarif::sarifExportProducesValidDocument() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString dbPath = dir.filePath("sast.db");
    createFindingsTable(dbPath);

    const QString conn = uniqueConn();
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", conn);
        db.setDatabaseName(dbPath);
        QVERIFY(db.open());
        QSqlQuery q(db);
        q.prepare("INSERT INTO secret_findings (trace_id, ts, agent_id, backend, rule_id, line, snippet) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");
        q.addBindValue(7);
        q.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
        q.addBindValue("coder");
        q.addBindValue("openai");
        q.addBindValue("secrets.openai-api-key");
        q.addBindValue(3);
        q.addBindValue("content: [REDACTED_API_KEY]");
        QVERIFY(q.exec());
        db.close();
    }
    QSqlDatabase::removeDatabase(conn);

    const QString sarifPath = dir.filePath("findings.sarif");
    const ExportResult res = SarifExporter::exportSarif(dbPath, sarifPath);
    QVERIFY2(res.ok, qPrintable(res.errorMessage));
    QCOMPARE(res.rowCount, 1);

    QFile file(sarifPath);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QByteArray raw = file.readAll();
    const QJsonObject root = QJsonDocument::fromJson(raw).object();
    QCOMPARE(root.value("version").toString(), QStringLiteral("2.1.0"));
    QVERIFY(root.value("$schema").toString().contains("sarif-2.1.0"));

    const QJsonArray runs = root.value("runs").toArray();
    QCOMPARE(runs.size(), 1);
    const QJsonObject run = runs.at(0).toObject();
    const QJsonObject driver = run.value("tool").toObject().value("driver").toObject();
    QCOMPARE(driver.value("name").toString(), QStringLiteral("AgentMonitorQt"));
    QVERIFY(!driver.value("rules").toArray().isEmpty());

    const QJsonArray results = run.value("results").toArray();
    QCOMPARE(results.size(), 1);
    const QJsonObject r = results.at(0).toObject();
    QCOMPARE(r.value("ruleId").toString(), QStringLiteral("secrets.openai-api-key"));
    QCOMPARE(r.value("level").toString(), QStringLiteral("error"));

    const QJsonObject phys = r.value("locations").toArray().at(0).toObject()
                                 .value("physicalLocation").toObject();
    QVERIFY(phys.value("artifactLocation").toObject().value("uri").toString().endsWith("#llm_traces/7"));
    QCOMPARE(phys.value("region").toObject().value("startLine").toInt(), 3);
    QVERIFY(phys.value("region").toObject().value("snippet").toObject().value("text")
                .toString().contains("[REDACTED_API_KEY]"));
}

void TestSarif::sarifExportOnEmptyDatabaseHasNoResults() {
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString dbPath = dir.filePath("empty.db");

    {
        const QString conn = uniqueConn();
        {
            QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", conn);
            db.setDatabaseName(dbPath);
            QVERIFY(db.open());
            db.close();
        }
        QSqlDatabase::removeDatabase(conn);
    }

    const QString sarifPath = dir.filePath("empty.sarif");
    const ExportResult res = SarifExporter::exportSarif(dbPath, sarifPath);
    QVERIFY2(res.ok, qPrintable(res.errorMessage));
    QCOMPARE(res.rowCount, 0);

    QFile file(sarifPath);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonObject root = QJsonDocument::fromJson(file.readAll()).object();
    const QJsonObject run = root.value("runs").toArray().at(0).toObject();
    QVERIFY(run.value("results").toArray().isEmpty());
}

QTEST_GUILESS_MAIN(TestSarif)
#include "tst_sarif.moc"
