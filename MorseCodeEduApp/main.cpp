#include "mainwindow.h"
#include "morsecodemodel.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MorseCodeModel model;
    MainWindow w(model);
    w.show();
    return a.exec();
}
