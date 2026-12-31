#pragma once

#include "AppSettings.hpp"

#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDoubleSpinBox>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QSpinBox>

class SettingsDialog : public QDialog {
    Q_OBJECT
public:
    explicit SettingsDialog(const AppConfig& current, QWidget* parent = nullptr);
    AppConfig resultConfig() const;

private:
    QComboBox* langCombo_ = nullptr;
    QComboBox* themeCombo_ = nullptr;
    QLineEdit* agentKeywordsEdit_ = nullptr;
    QLineEdit* ignoreKeywordsEdit_ = nullptr;

    QLineEdit* ollamaUrlEdit_ = nullptr;
    QLineEdit* llamaUrlEdit_ = nullptr;
    QLineEdit* openaiUrlEdit_ = nullptr;
    QLineEdit* openaiKeyEdit_ = nullptr;
    QComboBox* defaultBackendCombo_ = nullptr;
    QPlainTextEdit* customBackendsEdit_ = nullptr;

    QDoubleSpinBox* ramLimitSpin_ = nullptr;
    QSpinBox* pruneDaysSpin_ = nullptr;
    QSpinBox* deleteDaysSpin_ = nullptr;

    QCheckBox* redactSecretsChk_ = nullptr;
    QSpinBox* loopThresholdSpin_ = nullptr;
    QSpinBox* loopWindowSpin_ = nullptr;
    QCheckBox* blockLoopsChk_ = nullptr;
    QCheckBox* budgetChk_ = nullptr;
    QSpinBox* budgetReqSpin_ = nullptr;
    QSpinBox* budgetTokSpin_ = nullptr;
    QSpinBox* budgetWinSpin_ = nullptr;
    QLineEdit* cloudTokenEdit_ = nullptr;
    QSpinBox* cloudTimeoutSpin_ = nullptr;

    static QStringList splitCommaList(const QString& text);
};
