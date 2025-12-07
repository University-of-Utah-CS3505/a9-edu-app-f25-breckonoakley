/*
    Team Name: SwoleMates
    Date: 12/6/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Kennis Borrowman
*/
#ifndef EYESPY_H
#define EYESPY_H

#include <QWidget>
#include <morsecodemodel.h>
#include <eyespymodel.h>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QTime>

namespace Ui {
class EyeSpy;
}

///
/// \brief The EyeSpy class handles all of the visual elements of the eyespy game. It interacts with EyeSpyModel which
/// contains the logic for the game.
///
class EyeSpy : public QWidget
{
    Q_OBJECT

public:
    ///
    /// \brief EyeSpy Constructs the eyespy UI and a EyeSpyModel to support it
    /// \param model Reference to MorseCodeModel
    /// \param parent Parent widget
    ///
    explicit EyeSpy(MorseCodeModel& model, QWidget *parent = nullptr);
    ~EyeSpy();

private:
    ///
    /// \brief ui is a pointer to the EyeSpy ui
    ///
    Ui::EyeSpy *ui;

    ///
    /// \brief eyeSpyModel is a pointer to the EyeSpyModel that contains logic for the game.
    ///
    EyeSpyModel *eyeSpyModel;

    ///
    /// \brief scene is the scene where all of the images will appear/disappear
    ///
    QGraphicsScene *scene;

    ///
    /// \brief inEnglishTypingMode is whether or not the MorseCodePlainTextEdit is in englishTypingMode
    ///
    bool inEnglishTypingMode;

    ///
    /// \brief countdownTimer is a timer that shows the player how much time they have left in their game.
    ///
    QTimer* countdownTimer;

    ///
    /// \brief remainingSeconds is the number of seconds left in the game
    ///
    int remainingSeconds = 60;

    ///
    /// \brief gameOver is a method to be called when the game ends to reset the ui.
    ///
    void gameOver();

signals:
    void homeButtonPressed();
    void startButtonPressed();

public slots:
    ///
    /// \brief toggleStartStop changes the text in the start/stop button, sets the textbox to be editable or not,
    /// and resets parts of the ui according to the game state.
    /// \param isRunning is the state the game is in, running or stopped.
    ///
    void toggleStartStop(bool isRunning);

    ///
    /// \brief spawnImageInScene adds an image to the scene.
    /// \param imageName is the name of the image to be added.
    ///
    void spawnImageInScene(QString& imageName);

    ///
    /// \brief clearSceneContents resets the scene to be blank.
    ///
    void clearSceneContents();

    ///
    /// \brief handleThreeSpacesPressed handles the ui side of when a user has completed a word.
    ///
    void handleThreeSpacesPressed();

    ///
    /// \brief removeItemFromScene removes a specific image from the scene.
    ///
    void removeItemFromScene(QGraphicsPixmapItem*);
};

#endif // EYESPY_H

