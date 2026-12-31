#pragma once

#include "StatsExporter.hpp"

#include <QString>
#include <QVector>

struct SarifFinding {
    qint64 traceId = 0;
    QString ts;
    QString agentId;
    QString backend;
    QString ruleId;
    int line = 1;
    QString snippet;
};

class SarifExporter {
public:
    static QVector<SarifFinding> fetchFindings(const QString& dbPath, int daysBack, QString& outError);
    static ExportResult exportSarif(const QString& dbPath, const QString& outputPath, int daysBack = 0);
};
