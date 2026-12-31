#include "AuditLog.hpp"

#include <QDateTime>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QStringConverter>
#include <QTextStream>
#include <QUuid>

namespace {

const char* kCreateTableSql = R"sql(
    CREATE TABLE IF NOT EXISTS audit_events (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        ts TEXT NOT NULL,
        category TEXT NOT NULL,
        agent_id TEXT,
        action TEXT NOT NULL,
        detail TEXT
    )
)sql";

QString uniqueConnName(const char* prefix) {
    return QString("%1_%2").arg(QString::fromLatin1(prefix),
                                QUuid::createUuid().toString(QUuid::WithoutBraces));
}

} // namespace

AuditLog::AuditLog(QString dbPath) : dbPath_(std::move(dbPath)) {}

bool AuditLog::append(const QString& category, const QString& agentId,
                      const QString& action, const QString& detail) {
    const QString connName = uniqueConnName("audit_append_db");
    bool ok = false;
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
        db.setDatabaseName(dbPath_);
        if (db.open()) {
            QSqlQuery q(db);
            q.exec("PRAGMA busy_timeout = 3000;");
            q.exec(kCreateTableSql);
            q.exec("CREATE INDEX IF NOT EXISTS idx_audit_ts ON audit_events(ts DESC);");

            q.prepare("INSERT INTO audit_events (ts, category, agent_id, action, detail) VALUES (?, ?, ?, ?, ?)");
            q.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
            q.addBindValue(category);
            q.addBindValue(agentId);
            q.addBindValue(action);
            q.addBindValue(detail);
            ok = q.exec();
            db.close();
        }
    }
    QSqlDatabase::removeDatabase(connName);
    return ok;
}

QVector<AuditEvent> AuditLog::fetch(const QString& dbPath, int daysBack, QString& outError) {
    QVector<AuditEvent> events;
    const QString connName = uniqueConnName("audit_read_db");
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
            QString sql = "SELECT ts, category, COALESCE(agent_id, ''), action, COALESCE(detail, '') FROM audit_events";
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
                    events.push_back(AuditEvent{
                        q.value(0).toString(),
                        q.value(1).toString(),
                        q.value(2).toString(),
                        q.value(3).toString(),
                        q.value(4).toString()
                    });
                }
                success = true;
            }
            db.close();
        }
    }
    QSqlDatabase::removeDatabase(connName);
    if (!success) events.clear();
    return events;
}

QString AuditLog::escapeCsv(const QString& field) {
    if (!field.contains(',') && !field.contains('"') && !field.contains('\n')) return field;
    QString escaped = field;
    escaped.replace('"', "\"\"");
    return '"' + escaped + '"';
}

ExportResult AuditLog::exportToFile(const QString& dbPath, const QString& outputPath,
                                    Format format, int daysBack) {
    ExportResult res;
    QString error;
    const QVector<AuditEvent> events = fetch(dbPath, daysBack, error);
    if (!error.isEmpty()) {
        res.errorMessage = error;
        return res;
    }

    QFile file(outputPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        res.errorMessage = "Cannot create file: " + file.errorString();
        return res;
    }

    if (format == Format::Json) {
        QJsonArray arr;
        for (const auto& e : events) {
            QJsonObject obj;
            obj["ts"] = e.ts;
            obj["category"] = e.category;
            obj["agent_id"] = e.agentId;
            obj["action"] = e.action;
            obj["detail"] = e.detail;
            arr.append(obj);
        }
        QJsonObject root;
        root["generated_at"] = QDateTime::currentDateTime().toString(Qt::ISODate);
        root["scope_days"] = (daysBack > 0) ? QJsonValue(daysBack) : QJsonValue("all_time");
        root["count"] = arr.size();
        root["events"] = arr;
        file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    } else {
        QTextStream out(&file);
        out.setEncoding(QStringConverter::Utf8);
        out.setGenerateByteOrderMark(true);
        out << "ts,category,agent_id,action,detail\n";
        for (const auto& e : events) {
            out << escapeCsv(e.ts) << ','
                << escapeCsv(e.category) << ','
                << escapeCsv(e.agentId) << ','
                << escapeCsv(e.action) << ','
                << escapeCsv(e.detail) << '\n';
        }
    }

    res.ok = true;
    res.rowCount = events.size();
    return res;
}
