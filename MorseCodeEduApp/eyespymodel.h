/*
    Team Name: SwoleMates
    Date: 12/6/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Kennis Borrowman
*/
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

///
/// \brief The EyeSpyModel class handles all the logic for the eyespy game and communicates with the
/// eyespy class. It inherits from MorseCodeModel.
///
class EyeSpyModel : public MorseCodeModel
{
    Q_OBJECT
public:
    ///
    /// \brief EyeSpyModel Constructs the eyespy logic
    /// \param parent Parent widget
    ///
    explicit EyeSpyModel(QObject *parent = nullptr);

    ///
    /// \brief images is a map of image names to the image in the resource folder.
    ///
    QMap<QString, QPixmap> images;

    ///
    /// \brief getImages is a getter method for the map of images
    /// \return the images map.
    ///
    QMap<QString, QPixmap> getImages();

    ///
    /// \brief addImageItemToMap creates a QGraphicsPixmapItem based on the QPixmap and adds it
    /// to the english to image map.
    ///
    void addImageItemToMap(QString&, QGraphicsPixmapItem*);

    ///
    /// \brief handlePeriodEntered handles when either a morse or an english word is finished being entered
    /// by the user.
    ///
    void handlePeriodEntered(QString);

    ///
    /// \brief setIsRunning is a setter
    ///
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
