#include "BudgetGuard.hpp"

#include <QDateTime>

void BudgetGuard::configure(bool enabled, int maxRequestsPerWindow, qint64 maxTokensPerWindow, int windowSec) {
    enabled_ = enabled;
    maxRequests_ = maxRequestsPerWindow > 0 ? maxRequestsPerWindow : 0;
    maxTokens_ = maxTokensPerWindow > 0 ? maxTokensPerWindow : 0;
    windowSec_ = windowSec > 5 ? windowSec : 3600;
    history_.clear();
}

std::deque<BudgetGuard::Entry>& BudgetGuard::pruned(const QString& agentId) {
    const qint64 cutoff = QDateTime::currentSecsSinceEpoch() - windowSec_;
    auto& dq = history_[agentId];
    while (!dq.empty() && dq.front().epochSec < cutoff) {
        dq.pop_front();
    }
    return dq;
}

bool BudgetGuard::exceeded(const BudgetUsage& used) const {
    if (maxRequests_ > 0 && used.requests >= maxRequests_) return true;
    if (maxTokens_ > 0 && used.tokens >= maxTokens_) return true;
    return false;
}

BudgetUsage BudgetGuard::usage(const QString& agentId) {
    BudgetUsage u;
    if (!enabled_) return u;
    const auto& dq = pruned(agentId);
    for (const auto& e : dq) {
        u.requests += e.requests;
        u.tokens += e.tokens;
    }
    return u;
}

bool BudgetGuard::isOverBudget(const QString& agentId) {
    if (!enabled_) return false;
    return exceeded(usage(agentId));
}

bool BudgetGuard::checkAndRecordRequest(const QString& agentId) {
    if (!enabled_) return true;

    auto& dq = pruned(agentId);
    BudgetUsage u;
    for (const auto& e : dq) {
        u.requests += e.requests;
        u.tokens += e.tokens;
    }
    if (exceeded(u)) return false;

    dq.push_back(Entry{QDateTime::currentSecsSinceEpoch(), 1, 0});
    if (dq.size() > 1024) dq.pop_front();
    return true;
}

void BudgetGuard::recordTokens(const QString& agentId, qint64 tokens) {
    if (!enabled_ || tokens <= 0) return;
    auto& dq = pruned(agentId);
    if (dq.empty()) {
        dq.push_back(Entry{QDateTime::currentSecsSinceEpoch(), 0, tokens});
    } else {
        dq.back().tokens += tokens;
    }
}

void BudgetGuard::reset() {
    history_.clear();
}
