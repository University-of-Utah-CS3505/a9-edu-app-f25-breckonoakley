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

class EyeSpyModel : public MorseCodeModel
{
    Q_OBJECT
public:
    explicit EyeSpyModel(QObject *parent = nullptr);
    QMap<QString, QPixmap> images;
    QMap<QString, QPixmap> getImages();
    void addImageItemToMap(QString&, QGraphicsPixmapItem*);
    void handlePeriodEntered(QString);
    void setIsRunning(bool);
private:
    bool isRunning;
    bool isMorseMode;
    int mistakes;
    int score;
    QVector<QString> imageNames;
    QMap<QString, QQueue<QGraphicsPixmapItem*>> englishToImage;
    QTimer* timer = nullptr;
    void stopGame();

signals:
    void addImage(const QPixmap& image);
    void toggleGameStartButton(bool isRunning);
    void spawnImage(QString& imageName);
    void clearScene();
    void removeItem(QGraphicsPixmapItem*);
    void mistakesUpdated(int);
    void fail();
    void scoreUpdated(int);

public slots:
    void startGame();
    void addImagesContinuously();
    void setMorseMode(bool);

};

#endif // EYESPYMODEL_H
