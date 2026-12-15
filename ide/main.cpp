#include "splash.h"
#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //Mostrar Splash
    splash s;
    s.show();
    s.exec();


    //Ventana Principal
    MainWindow w;
    w.show();

    return a.exec();
}
