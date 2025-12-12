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
    /// \brief setIsRunning is a setter that updates the isRunning boolean to the value of the parameter.
    ///
    void setIsRunning(bool);
private:

    ///
    /// \brief isRunning keeps track of if the game is currently running or not.
    ///
    bool isRunning;

    ///
    /// \brief isMorseMode keeps track of if the game is in morse mode or not.
    ///
    bool isMorseMode;

    ///
    /// \brief mistakes keeps track of the number of mistakes made for the current game.
    ///
    int mistakes;

    ///
    /// \brief score keeps track of the number of successes in the current game.
    ///
    int score;

    ///
    /// \brief imageNames is a list of names of images in the resource file that we can add to the game.
    ///
    QVector<QString> imageNames;

    ///
    /// \brief englishToImage maps the name of the object in the image to the item in the scene that holds
    /// the image.
    ///
    QMap<QString, QQueue<QGraphicsPixmapItem*>> englishToImage;

    ///
    /// \brief timer controls the speed at which images are added to the scene.
    ///
    QTimer* timer = nullptr;

    ///
    /// \brief stopGame resets all the variables and cleans up the scene when the game ends.
    ///
    void stopGame();

signals:
    void addImage(const QPixmap&);
    void toggleGameStartButton(bool);
    void spawnImage(QString&);
    void clearScene();
    void removeItem(QGraphicsPixmapItem*);
    void mistakesUpdated(int);
    void fail();
    void scoreUpdated(int);

public slots:

    ///
    /// \brief startGame starts the countdown timer and starts adding images to the scene.
    ///
    void startGame();

    ///
    /// \brief addImagesContinuously will add an image based on the timer while the game is running.
    ///
    void addImagesContinuously();

    ///
    /// \brief setMorseMode sets the value of isMorseMode to the value of the parameter.
    ///
    void setMorseMode(bool);

};

#endif // EYESPYMODEL_H
