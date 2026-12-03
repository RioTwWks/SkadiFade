#include <QApplication>

#include "core/appinfo.h"
#include "ui/mainwindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName(QString::fromLatin1(core::kAppName));
    QApplication::setOrganizationName(QString::fromLatin1(core::kOrgName));
    QApplication::setApplicationVersion(QString::fromLatin1(core::kAppVersion));

    MainWindow window;
    window.show();

    return app.exec();
}
