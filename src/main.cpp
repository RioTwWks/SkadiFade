#include <QApplication>
#include <QStandardPaths>
#include <QStyleFactory>

#include <QCefContext.h>

#include "core/appinfo.h"
#include "ui/mainwindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName(QString::fromLatin1(core::kAppName));
    QApplication::setOrganizationName(QString::fromLatin1(core::kOrgName));
    QApplication::setApplicationVersion(QString::fromLatin1(core::kAppVersion));
    // Fusion style gives a consistent cross-platform base and proper dark-mode support.
    QApplication::setStyle(QStyleFactory::create(QStringLiteral("Fusion")));

    QCefConfig config;
    config.setLogLevel(QCefConfig::LOGSEVERITY_DEFAULT);
    // OSR (offscreen) rendering: required to embed CEF inside a QStackedWidget tabbed UI.
    config.setWindowlessRenderingEnabled(true);
    config.setSandboxDisabled(true);
    // Privacy: no background network chatter (GCM registration, component updates, sync, pings).
    config.addCommandLineSwitch("disable-background-networking");
    config.addCommandLineSwitch("disable-component-update");
    config.addCommandLineSwitch("disable-sync");
    config.addCommandLineSwitch("no-pings");
    config.setCachePath(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation));

    // QCefContext must live as long as QApplication and outlive every QCefView.
    QCefContext cefContext(&app, argc, argv, &config);

    MainWindow window;
    window.show();

    return app.exec();
}
