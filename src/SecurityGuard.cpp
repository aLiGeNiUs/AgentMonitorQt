#include "SecurityGuard.hpp"

#include <QCryptographicHash>
#include <QDateTime>
#include <algorithm>

namespace {

struct RuleDef {
    const char* id;
    const char* description;
    const char* pattern;
    const char* replacement;
};

const RuleDef kRuleDefs[] = {
    {"secrets.bearer-token", "Generic Bearer authorization token",
     R"rx(Bearer\s+[A-Za-z0-9\-._~+/]+=*)rx", "Bearer [REDACTED_TOKEN]"},
    {"secrets.jwt", "JSON Web Token",
     R"rx(\beyJ[A-Za-z0-9_-]{8,}\.eyJ[A-Za-z0-9_-]{8,}\.[A-Za-z0-9_-]{8,}\b)rx", "[REDACTED_JWT]"},
    {"secrets.openai-api-key", "OpenAI / Anthropic style API key",
     R"rx(\bsk-(?:proj-|ant-)?[A-Za-z0-9_-]{20,}\b)rx", "[REDACTED_API_KEY]"},
    {"secrets.xai-api-key", "xAI API key",
     R"rx(\bxai-[A-Za-z0-9_-]{20,}\b)rx", "[REDACTED_XAI_KEY]"},
    {"secrets.groq-api-key", "Groq API key",
     R"rx(\bgsk_[A-Za-z0-9_-]{20,}\b)rx", "[REDACTED_GROQ_KEY]"},
    {"secrets.huggingface-token", "Hugging Face access token",
     R"rx(\bhf_[A-Za-z0-9]{20,}\b)rx", "[REDACTED_HF_TOKEN]"},
    {"secrets.github-token", "GitHub personal access token",
     R"rx(\b(?:ghp|gho|ghu|ghs)_[A-Za-z0-9]{20,}\b)rx", "[REDACTED_GH_TOKEN]"},
    {"secrets.github-pat", "GitHub fine-grained personal access token",
     R"rx(\bgithub_pat_[A-Za-z0-9_]{20,}\b)rx", "[REDACTED_GH_PAT]"},
    {"secrets.aws-access-key", "AWS access key ID",
     R"rx(\bAKIA[0-9A-Z]{16}\b)rx", "[REDACTED_AWS_KEY]"},
    {"secrets.google-api-key", "Google API key",
     R"rx(\bAIza[0-9A-Za-z\-_]{35}\b)rx", "[REDACTED_GOOGLE_KEY]"},
    {"secrets.json-credential", "Credential value in JSON field",
     R"rx(("(?:api_key|apikey|secret|password|access_token|private_key)"\s*:\s*")([^"]{6,})("))rx",
     R"rx(\1[REDACTED_SECRET]\3)rx"}
};

} // namespace

SecurityGuard::SecurityGuard() {
    for (const RuleDef& def : kRuleDefs) {
        rules_.push_back(RedactRule{
            QString::fromLatin1(def.id),
            QString::fromLatin1(def.description),
            QRegularExpression(QString::fromLatin1(def.pattern)),
            QString::fromLatin1(def.replacement)
        });
    }
}

void SecurityGuard::configure(bool redactSecrets, int loopThreshold, int loopWindowSec, bool blockLoops) {
    redactSecrets_ = redactSecrets;
    loopThreshold_ = loopThreshold;
    loopWindowSec_ = (loopWindowSec > 5) ? loopWindowSec : 60;
    blockLoops_ = blockLoops;
}

QString SecurityGuard::redactText(const QString& input) const {
    if (!redactSecrets_ || input.isEmpty()) return input;
    QString out = input;
    for (const auto& r : rules_) {
        out.replace(r.regex, r.replacement);
    }
    return out;
}

QByteArray SecurityGuard::redactBytes(const QByteArray& input) const {
    if (!redactSecrets_ || input.isEmpty()) return input;
    return redactText(QString::fromUtf8(input)).toUtf8();
}

QVector<SecretMatch> SecurityGuard::findSecrets(const QString& input) const {
    QVector<SecretMatch> matches;
    if (input.isEmpty()) return matches;

    for (const auto& rule : rules_) {
        QRegularExpressionMatchIterator it = rule.regex.globalMatch(input);
        while (it.hasNext()) {
            const QRegularExpressionMatch m = it.next();
            if (!m.hasMatch() || m.capturedLength() <= 0) continue;
            SecretMatch sm;
            sm.ruleId = rule.ruleId;
            sm.description = rule.description;
            sm.start = static_cast<int>(m.capturedStart());
            sm.length = static_cast<int>(m.capturedLength());
            matches.push_back(std::move(sm));
        }
    }

    std::sort(matches.begin(), matches.end(),
              [](const SecretMatch& a, const SecretMatch& b) { return a.start < b.start; });
    return matches;
}

QVector<SecretRuleInfo> SecurityGuard::ruleCatalog() {
    QVector<SecretRuleInfo> out;
    for (const RuleDef& def : kRuleDefs) {
        out.push_back(SecretRuleInfo{QString::fromLatin1(def.id), QString::fromLatin1(def.description)});
    }
    return out;
}

LoopCheckResult SecurityGuard::recordAndCheckLoop(const QString& agentId, const QString& model,
                                                  const QByteArray& reqBody) {
    LoopCheckResult res;
    if (loopThreshold_ <= 1 || reqBody.isEmpty()) return res;

    const qint64 nowSec = QDateTime::currentSecsSinceEpoch();
    const qint64 cutoff = nowSec - loopWindowSec_;

    QCryptographicHash hasher(QCryptographicHash::Sha256);
    hasher.addData(model.toUtf8());
    hasher.addData("|");
    hasher.addData(reqBody);
    const QByteArray digest = hasher.result();

    auto& dq = history_[agentId];
    while (!dq.empty() && dq.front().epochSec < cutoff) {
        dq.pop_front();
    }

    dq.push_back(RequestFingerprint{nowSec, digest});
    if (dq.size() > 64) dq.pop_front();

    int matches = 0;
    for (const auto& fp : dq) {
        if (fp.hash == digest) ++matches;
    }

    res.repeatCount = matches;
    res.loopDetected = (matches >= loopThreshold_);
    return res;
}
