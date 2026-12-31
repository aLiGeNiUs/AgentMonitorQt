#pragma once

#include "StatsExporter.hpp"

#include <QString>
#include <QVector>

struct AuditEvent {
    QString ts;
    QString category;
    QString agentId;
    QString action;
    QString detail;
};

class AuditLog {
public:
    enum class Format { Json, Csv };

    explicit AuditLog(QString dbPath);

    bool append(const QString& category, const QString& agentId,
                const QString& action, const QString& detail = {});

    static QVector<AuditEvent> fetch(const QString& dbPath, int daysBack, QString& outError);
    static ExportResult exportToFile(const QString& dbPath, const QString& outputPath,
                                     Format format, int daysBack = 0);

private:
    QString dbPath_;
    static QString escapeCsv(const QString& field);
};
