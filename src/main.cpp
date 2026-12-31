#include "AppSettings.hpp"
#include "I18nManager.hpp"
#include "MainWindow.hpp"

#include <QApplication>
#include <QDir>
#include <QFont>
#include <QIcon>
#include <QStandardPaths>
#include <QStyleFactory>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setOrganizationName("AgentMonitorQt");
    app.setApplicationName("agent_monitor");
    app.setApplicationVersion("1.0.0");
    app.setDesktopFileName("agent_monitor");
    app.setWindowIcon(QIcon(":/packaging/agent_monitor.ico"));

    app.setStyle(QStyleFactory::create("Fusion"));

    const AppConfig cfg = AppSettings::load();
    const bool isRtl = I18nManager::isRightToLeft(cfg.language);
    app.setLayoutDirection(isRtl ? Qt::RightToLeft : Qt::LeftToRight);

    QFont baseFont = app.font();
    baseFont.setPointSize(10);
    app.setFont(baseFont);

    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    QDir::setCurrent(dataDir);

    MainWindow win;
    win.show();
    return app.exec();
}
