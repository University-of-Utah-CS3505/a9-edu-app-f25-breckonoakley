#ifndef EYESPYMODEL_H
#define EYESPYMODEL_H

#include <QObject>
#include <morsecodemodel.h>
#include <QMap>
#include <Qstring>
#include <QPixmap>
#include <QDebug>
#include <QRandomGenerator>
#include <QTimer>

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
    QTimer* timer = nullptr;

signals:
    void addImage(const QPixmap& image);
    void toggleGameStartButton(bool isRunning);
    void spawnImage(const QString& imageName);
    void clearScene();

public slots:
    void startGame();
    void addImagesContinuously();

};

#endif // EYESPYMODEL_H
