#pragma once

#include <QByteArray>
#include <QHash>
#include <QRegularExpression>
#include <QString>
#include <QVector>
#include <deque>

struct LoopCheckResult {
    bool loopDetected = false;
    int repeatCount = 0;
};

struct SecretMatch {
    QString ruleId;
    QString description;
    int start = 0;
    int length = 0;
};

struct SecretRuleInfo {
    QString ruleId;
    QString description;
};

class SecurityGuard {
public:
    SecurityGuard();

    void configure(bool redactSecrets, int loopThreshold, int loopWindowSec, bool blockLoops);

    bool isRedactionEnabled() const { return redactSecrets_; }
    bool shouldBlockLoops() const { return blockLoops_; }

    QString redactText(const QString& input) const;
    QByteArray redactBytes(const QByteArray& input) const;

    QVector<SecretMatch> findSecrets(const QString& input) const;
    static QVector<SecretRuleInfo> ruleCatalog();

    LoopCheckResult recordAndCheckLoop(const QString& agentId, const QString& model, const QByteArray& reqBody);

private:
    struct RedactRule {
        QString ruleId;
        QString description;
        QRegularExpression regex;
        QString replacement;
    };

    struct RequestFingerprint {
        qint64 epochSec = 0;
        QByteArray hash;
    };

    bool redactSecrets_ = true;
    int loopThreshold_ = 4;
    int loopWindowSec_ = 60;
    bool blockLoops_ = false;

    QVector<RedactRule> rules_;
    QHash<QString, std::deque<RequestFingerprint>> history_;
};
