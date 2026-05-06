#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("TextEditor");
    app.setOrganizationName("YourName");

    MainWindow window;
    window.show();

    return app.exec();
}
