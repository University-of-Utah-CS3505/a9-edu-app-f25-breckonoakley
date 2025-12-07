/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Breckon Oakley
*/

#include "styleloader.h"
#include <QFile>
#include <QDebug>

QString loadStyle(const QString &path) {
    QFile file(path);

    if (!file.open(QFile::ReadOnly)) {
        qWarning() << "Failed to load stylesheet:" << path;
        return "";
    }

    return QString::fromUtf8(file.readAll());
}
