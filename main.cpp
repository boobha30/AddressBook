#include <QApplication>
#include "mainwindow.h"

/**
 * @brief Application entry point.
 *
 * Creates the QApplication, shows the MainWindow, and enters the
 * Qt event loop.
 */
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Set application metadata (used by QStandardPaths for database location)
    app.setOrganizationName("HiProIT");
    app.setApplicationName("AddressBook");

    MainWindow window;
    window.show();

    return app.exec();
}
