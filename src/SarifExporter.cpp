#include "SarifExporter.hpp"
#include "SecurityGuard.hpp"

#include <QDateTime>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QUuid>

namespace {

const char* kSarifSchema = "https://json.schemastore.org/sarif-2.1.0.json";
const char* kToolVersion = "1.0.0";
const char* kInfoUri = "https://github.com/aLiGeNiUs/AgentMonitorQt";

} // namespace

QVector<SarifFinding> SarifExporter::fetchFindings(const QString& dbPath, int daysBack, QString& outError) {
    QVector<SarifFinding> findings;
    const QString connName = "sarif_read_db_" + QUuid::createUuid().toString(QUuid::WithoutBraces);
    bool success = false;

    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
        db.setDatabaseName(dbPath);
        db.setConnectOptions("QSQLITE_OPEN_READONLY");
        if (!db.open()) {
            outError = "Failed to open SQLite database: " + db.lastError().text();
        } else {
            QSqlQuery q(db);
            q.exec("PRAGMA busy_timeout = 3000;");
            QString sql = R"sql(
                SELECT COALESCE(trace_id, 0), COALESCE(ts, ''), COALESCE(agent_id, ''),
                       COALESCE(backend, ''), COALESCE(rule_id, ''), COALESCE(line, 1),
                       COALESCE(snippet, '')
                FROM secret_findings
            )sql";
            if (daysBack > 0) sql += " WHERE ts >= ?";
            sql += " ORDER BY id ASC;";
            const bool prepared = q.prepare(sql);
            if (prepared && daysBack > 0) {
                q.addBindValue(QDateTime::currentDateTime().addDays(-daysBack).toString(Qt::ISODate));
            }
            if (!prepared) {
                const QString err = q.lastError().text();
                if (err.contains("no such table", Qt::CaseInsensitive)) {
                    success = true;
                } else {
                    outError = "Query failed: " + err;
                }
            } else if (!q.exec()) {
                const QString err = q.lastError().text();
                if (err.contains("no such table", Qt::CaseInsensitive)) {
                    success = true;
                } else {
                    outError = "Query failed: " + err;
                }
            } else {
                while (q.next()) {
                    findings.push_back(SarifFinding{
                        q.value(0).toLongLong(),
                        q.value(1).toString(),
                        q.value(2).toString(),
                        q.value(3).toString(),
                        q.value(4).toString(),
                        q.value(5).toInt(),
                        q.value(6).toString()
                    });
                }
                success = true;
            }
            db.close();
        }
    }

    QSqlDatabase::removeDatabase(connName);
    if (!success) findings.clear();
    return findings;
}

ExportResult SarifExporter::exportSarif(const QString& dbPath, const QString& outputPath, int daysBack) {
    ExportResult res;
    const QVector<SarifFinding> findings = fetchFindings(dbPath, daysBack, res.errorMessage);
    if (!res.errorMessage.isEmpty()) return res;

    QJsonArray rulesArr;
    for (const auto& rule : SecurityGuard::ruleCatalog()) {
        QJsonObject r;
        r["id"] = rule.ruleId;
        r["name"] = rule.ruleId;
        QJsonObject shortDesc;
        shortDesc["text"] = rule.description;
        r["shortDescription"] = shortDesc;
        QJsonObject cfg;
        cfg["level"] = "error";
        r["defaultConfiguration"] = cfg;
        rulesArr.append(r);
    }

    QJsonArray resultsArr;
    for (const auto& f : findings) {
        QJsonObject result;
        result["ruleId"] = f.ruleId;
        result["level"] = "error";

        QJsonObject message;
        message["text"] = QString("Potential secret (%1) detected in response for agent '%2' (trace #%3)")
                              .arg(f.ruleId, f.agentId.isEmpty() ? QStringLiteral("unknown") : f.agentId)
                              .arg(f.traceId);
        result["message"] = message;

        QJsonObject artifactLocation;
        artifactLocation["uri"] = QString("agents_monitor.db#llm_traces/%1").arg(f.traceId);
        QJsonObject region;
        region["startLine"] = f.line > 0 ? f.line : 1;
        if (!f.snippet.isEmpty()) region["snippet"] = QJsonObject{{"text", f.snippet}};
        QJsonObject physicalLocation;
        physicalLocation["artifactLocation"] = artifactLocation;
        physicalLocation["region"] = region;
        QJsonObject location;
        location["physicalLocation"] = physicalLocation;
        result["locations"] = QJsonArray{location};

        QJsonObject props;
        props["trace_id"] = f.traceId;
        props["agent_id"] = f.agentId;
        props["backend"] = f.backend;
        props["detected_at"] = f.ts;
        result["properties"] = props;

        resultsArr.append(result);
    }

    QJsonObject driver;
    driver["name"] = "AgentMonitorQt";
    driver["version"] = kToolVersion;
    driver["informationUri"] = kInfoUri;
    driver["rules"] = rulesArr;

    QJsonObject tool;
    tool["driver"] = driver;

    QJsonObject run;
    run["tool"] = tool;
    run["results"] = resultsArr;

    QJsonObject root;
    root["$schema"] = kSarifSchema;
    root["version"] = "2.1.0";
    root["runs"] = QJsonArray{run};

    QFile file(outputPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        res.errorMessage = "Cannot create file: " + file.errorString();
        return res;
    }
    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));

    res.ok = true;
    res.rowCount = findings.size();
    return res;
}
