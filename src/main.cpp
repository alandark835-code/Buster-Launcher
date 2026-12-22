#include <QApplication>
#include <QStyleFactory>
#include <QDebug>

#include "ui/MainWindow.h"
#include "core/Version.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Application metadata
    app.setApplicationName("Buster Launcher");
    app.setApplicationVersion(Buster::Version::VERSION);
    app.setOrganizationName("BusterLauncher");
    app.setOrganizationDomain("busterlauncher.local");

    // Use Fusion style for consistent cross-platform look
    app.setStyle(QStyleFactory::create("Fusion"));

    qInfo() << "Starting Buster Launcher" << Buster::Version::VERSION;
    qInfo() << "Build timestamp:" << Buster::Version::BUILD_TIMESTAMP;

    // Create and initialize main window
    Buster::MainWindow window;
    if (!window.initialize()) {
        qCritical() << "Failed to initialize application";
        return 1;
    }

    window.show();

    int result = app.exec();

    qInfo() << "Application exiting with code" << result;
    return result;
}
