#pragma once

#include <QMap>
#include <QString>
#include <QStringList>

struct AppConfig {
    bool darkMode = true;
    QString language = "auto";

    QStringList agentKeywords = {
        "aider", "openhands", "swe-agent", "cline", "opencode",
        "ollama", "llama-server", "vllm", "grok", "claude", "codex", "cursor"
    };

    QStringList ignoreKeywords = {
        "gcr-ssh-agent", "ssh-agent", "gpg-agent", "polkit",
        "at-spi", "xdg-desktop", "gnome-keyring", "sd-pam", "curl"
    };

    QString ollamaUrl = "http://127.0.0.1:11434";
    QString llamaUrl = "http://127.0.0.1:8080";
    QString openaiUrl = "https://api.openai.com";
    QString openaiApiKey;
    QMap<QString, QString> customBackends;
    QString defaultBackend = "ollama";

    double ramLimitMb = 1500.0;
    int pruneRawAfterDays = 7;
    int deleteRowsAfterDays = 90;

    bool redactSecrets = true;
    int loopThreshold = 4;
    int loopWindowSec = 60;
    bool blockLoops = false;
    bool budgetEnabled = false;
    int budgetMaxRequests = 0;
    qint64 budgetMaxTokens = 0;
    int budgetWindowSec = 3600;
    QString cloudAuthToken;
    int cloudTimeoutSec = 30;
};

class AppSettings {
public:
    static AppConfig load();
    static void save(const AppConfig& cfg);
};
