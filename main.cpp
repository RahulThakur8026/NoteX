#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QApplication::setApplicationName("NoteX");
    QApplication::setOrganizationName("NoteX");

    MainWindow window;
    window.show();

    return app.exec();
}
