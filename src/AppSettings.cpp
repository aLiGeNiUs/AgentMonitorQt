#include "AppSettings.hpp"

#include <QSettings>

AppConfig AppSettings::load() {
    QSettings s;
    AppConfig cfg;

    cfg.darkMode = s.value("ui/darkMode", cfg.darkMode).toBool();
    cfg.language = s.value("ui/language", cfg.language).toString().trimmed().toLower();

    if (s.contains("monitor/agentKeywords")) {
        cfg.agentKeywords = s.value("monitor/agentKeywords").toStringList();
    }
    if (s.contains("monitor/ignoreKeywords")) {
        cfg.ignoreKeywords = s.value("monitor/ignoreKeywords").toStringList();
    }

    cfg.ollamaUrl = s.value("proxy/ollamaUrl", cfg.ollamaUrl).toString().trimmed();
    cfg.llamaUrl = s.value("proxy/llamaUrl", cfg.llamaUrl).toString().trimmed();
    cfg.openaiUrl = s.value("proxy/openaiUrl", cfg.openaiUrl).toString().trimmed();
    cfg.openaiApiKey = s.value("proxy/openaiApiKey", qEnvironmentVariable("OPENAI_API_KEY")).toString().trimmed();
    cfg.defaultBackend = s.value("proxy/defaultBackend", cfg.defaultBackend).toString().trimmed().toLower();

    const QStringList customLines = s.value("proxy/customBackends").toStringList();
    for (const QString& line : customLines) {
        const int eq = line.indexOf('=');
        if (eq > 0) {
            const QString name = line.left(eq).trimmed().toLower();
            const QString url = line.mid(eq + 1).trimmed();
            if (!name.isEmpty() && !url.isEmpty()) {
                cfg.customBackends.insert(name, url);
            }
        }
    }

    cfg.ramLimitMb = s.value("alerts/ramLimitMb", cfg.ramLimitMb).toDouble();
    cfg.pruneRawAfterDays = s.value("retention/pruneRawAfterDays", cfg.pruneRawAfterDays).toInt();
    cfg.deleteRowsAfterDays = s.value("retention/deleteRowsAfterDays", cfg.deleteRowsAfterDays).toInt();

    cfg.redactSecrets = s.value("security/redactSecrets", cfg.redactSecrets).toBool();
    cfg.loopThreshold = s.value("security/loopThreshold", cfg.loopThreshold).toInt();
    cfg.loopWindowSec = s.value("security/loopWindowSec", cfg.loopWindowSec).toInt();
    cfg.blockLoops = s.value("security/blockLoops", cfg.blockLoops).toBool();
    cfg.budgetEnabled = s.value("budget/enabled", cfg.budgetEnabled).toBool();
    cfg.budgetMaxRequests = s.value("budget/maxRequests", cfg.budgetMaxRequests).toInt();
    cfg.budgetMaxTokens = s.value("budget/maxTokens", cfg.budgetMaxTokens).toLongLong();
    cfg.budgetWindowSec = s.value("budget/windowSec", cfg.budgetWindowSec).toInt();
    cfg.cloudAuthToken = s.value("cloud/authToken", cfg.cloudAuthToken).toString().trimmed();
    cfg.cloudTimeoutSec = s.value("cloud/timeoutSec", cfg.cloudTimeoutSec).toInt();

    return cfg;
}

void AppSettings::save(const AppConfig& cfg) {
    QSettings s;
    s.setValue("ui/darkMode", cfg.darkMode);
    s.setValue("ui/language", cfg.language);
    s.setValue("monitor/agentKeywords", cfg.agentKeywords);
    s.setValue("monitor/ignoreKeywords", cfg.ignoreKeywords);

    s.setValue("proxy/ollamaUrl", cfg.ollamaUrl);
    s.setValue("proxy/llamaUrl", cfg.llamaUrl);
    s.setValue("proxy/openaiUrl", cfg.openaiUrl);
    s.setValue("proxy/openaiApiKey", cfg.openaiApiKey);
    s.setValue("proxy/defaultBackend", cfg.defaultBackend);

    QStringList customLines;
    for (auto it = cfg.customBackends.cbegin(); it != cfg.customBackends.cend(); ++it) {
        customLines << (it.key() + "=" + it.value());
    }
    s.setValue("proxy/customBackends", customLines);

    s.setValue("alerts/ramLimitMb", cfg.ramLimitMb);
    s.setValue("retention/pruneRawAfterDays", cfg.pruneRawAfterDays);
    s.setValue("retention/deleteRowsAfterDays", cfg.deleteRowsAfterDays);

    s.setValue("security/redactSecrets", cfg.redactSecrets);
    s.setValue("security/loopThreshold", cfg.loopThreshold);
    s.setValue("security/loopWindowSec", cfg.loopWindowSec);
    s.setValue("security/blockLoops", cfg.blockLoops);
    s.setValue("budget/enabled", cfg.budgetEnabled);
    s.setValue("budget/maxRequests", cfg.budgetMaxRequests);
    s.setValue("budget/maxTokens", cfg.budgetMaxTokens);
    s.setValue("budget/windowSec", cfg.budgetWindowSec);
    s.setValue("cloud/authToken", cfg.cloudAuthToken);
    s.setValue("cloud/timeoutSec", cfg.cloudTimeoutSec);
    s.sync();
}
