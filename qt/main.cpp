#include <QApplication>
#include <QFont>

#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("BMCC Advisor Studio");
    app.setOrganizationName("BMCC");
    app.setFont(QFont("Avenir Next", 11));

    MainWindow window;
    window.show();

    return app.exec();
}
