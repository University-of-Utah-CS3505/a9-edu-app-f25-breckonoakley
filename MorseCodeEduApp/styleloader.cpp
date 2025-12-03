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
