#ifndef EYESPYMODEL_H
#define EYESPYMODEL_H

#include <QObject>
#include <morsecodemodel.h>
#include <QMap>
#include <Qstring>
#include <QPixmap>
#include <QDebug>

class EyeSpyModel : public QObject
{
    Q_OBJECT
public:
    explicit EyeSpyModel(MorseCodeModel& model, QObject *parent = nullptr);
    const QMap<QString, QPixmap>& images();

private:
    MorseCodeModel& morseModel;
    bool isRunning;
    bool isMorseMode;
    int mistakes;
    QVector<QString> imageNames;
    QMap<QString, QPixmap> englishToImage;
    QMap<QString, QPixmap> morseToImage;

signals:
    void addImage(const QPixmap& image);

};

#endif // EYESPYMODEL_H
