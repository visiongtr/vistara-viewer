#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QApplication::setApplicationName(QStringLiteral("Vistara"));
    QApplication::setOrganizationName(QStringLiteral("VistaraOSS"));

    app.setWindowIcon(QIcon(QStringLiteral("vistara_icon.ico")));
    // or QIcon("C:/Program Files/VistaraViewer/vistara_icon.ico") if needed

    MainWindow w;

    const QStringList args = app.arguments();
    if (args.size() >= 2) {
        w.openFile(args[1]);
    }

    w.show();
    return app.exec();
}
