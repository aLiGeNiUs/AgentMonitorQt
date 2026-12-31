#pragma once

#include <QHash>
#include <QString>
#include <deque>

struct BudgetUsage {
    int requests = 0;
    qint64 tokens = 0;
};

class BudgetGuard {
public:
    void configure(bool enabled, int maxRequestsPerWindow, qint64 maxTokensPerWindow, int windowSec);

    bool isEnabled() const { return enabled_; }
    int maxRequests() const { return maxRequests_; }
    qint64 maxTokens() const { return maxTokens_; }
    int windowSec() const { return windowSec_; }

    bool isOverBudget(const QString& agentId);
    bool checkAndRecordRequest(const QString& agentId);
    void recordTokens(const QString& agentId, qint64 tokens);
    BudgetUsage usage(const QString& agentId);
    void reset();

private:
    struct Entry {
        qint64 epochSec = 0;
        int requests = 0;
        qint64 tokens = 0;
    };

    bool enabled_ = false;
    int maxRequests_ = 0;
    qint64 maxTokens_ = 0;
    int windowSec_ = 3600;
    QHash<QString, std::deque<Entry>> history_;

    std::deque<Entry>& pruned(const QString& agentId);
    bool exceeded(const BudgetUsage& used) const;
};
