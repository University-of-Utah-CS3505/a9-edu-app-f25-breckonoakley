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
#include <QGraphicsPixmapItem>
#include <QQueue>

class EyeSpyModel : public QObject
{
    Q_OBJECT
public:
    explicit EyeSpyModel(MorseCodeModel& model, QObject *parent = nullptr);
    QMap<QString, QPixmap> images;
    QMap<QString, QPixmap> getImages();
    void addImageItemToMap(QString&, QGraphicsPixmapItem*);
    void handlePeriodEntered(QString);
private:
    MorseCodeModel& morseModel;
    bool isRunning;
    bool isMorseMode;
    int mistakes;
    QVector<QString> imageNames;
    QMap<QString, QQueue<QGraphicsPixmapItem*>> englishToImage;
    QTimer* timer = nullptr;

signals:
    void addImage(const QPixmap& image);
    void toggleGameStartButton(bool isRunning);
    void spawnImage(QString& imageName);
    void clearScene();
    void removeItem(QGraphicsPixmapItem*);

public slots:
    void startGame();
    void addImagesContinuously();

};

#endif // EYESPYMODEL_H
