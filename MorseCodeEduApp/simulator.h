/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Michael Pierce
*/

#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <QDialog>
#include "morsecodemodel.h"
#include "simulatormodel.h"
#include <QElapsedTimer>
#include <QTimer>

namespace Ui {
class Simulator;
}

///
/// \brief The Simulator class holds the page for a Morse Code Simulator, where you can press space to
/// create dots and dashes.
///
class Simulator : public QDialog {
    Q_OBJECT
    ///
    /// \brief simulatorModel The model that holds the logic.
    ///
    SimulatorModel simulatorModel;

public:
    explicit Simulator(MorseCodeModel& model, QWidget *parent = nullptr);
    ~Simulator();

private:
    Ui::Simulator *ui;

    ///
    /// \brief spacePressDuration The duration that the space bar needs to be pressed to determine if it is a dot or a dash.
    ///
    QElapsedTimer spacePressDuration;

    ///
    /// \brief pauseTimer The length of pause that indicates to turn the current dots and dashes into a character.
    ///
    QTimer pauseTimer;

    ///
    /// \brief doublePauseTimer The length of pause that indicates a space between words.
    ///
    QTimer doublePauseTimer;

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

signals:
    void homeButtonPressed();
    void shortSpacePress();
    void longSpacePress();
    void longPause();
    void doubleLongPause();
};

#endif // SIMULATOR_H
