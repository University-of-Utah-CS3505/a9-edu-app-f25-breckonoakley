#include "mainwindow.h"
#include "morsecodemodel.h"

#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QFile styleFile(":/styleFiles/styles.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString style = QLatin1String(styleFile.readAll());
        a.setStyleSheet(style);
    } else {
        qDebug() << "Failed to load QSS file!";
    }

    MorseCodeModel model;
    MainWindow w(model);
    w.show();
    return a.exec();
}
