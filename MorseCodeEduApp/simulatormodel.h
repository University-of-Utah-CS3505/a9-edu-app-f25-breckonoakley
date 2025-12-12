/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Michael Pierce
*/

#ifndef SIMULATORMODEL_H
#define SIMULATORMODEL_H

#include <QObject>
#include "morsecodemodel.h"

class SimulatorModel : public MorseCodeModel {
    Q_OBJECT

    ///
    /// \brief currentCharMorse The current dots and dashes that are being written.
    ///
    QString currentCharMorse;

    ///
    /// \brief message The text that has been translated and is uneditable by user.
    ///
    QString message;

    ///
    /// \brief messageMorse The Morse version of the text that has been translated.
    ///
    QString messageMorse;

public:
    explicit SimulatorModel(QObject *parent = nullptr);

signals:
    void setCurrentCharText(QString text);
    void setCurrentCharMorseText(QString text);
    void setCurrentMessageText(QString text);
    void setCurrentMessageMorseText(QString text);
    void playMorseText(const QString& morseText);

public slots:
    ///
    /// \brief addDotToCurrentChar Adds a dot to the current character being created.
    ///
    void addDotToCurrentChar();

    ///
    /// \brief addDashToCurrentChar Adds a dash to the current character being created.
    ///
    void addDashToCurrentChar();

    ///
    /// \brief addCurrentCharToMessage Adds the current character to the message.
    ///
    void addCurrentCharToMessage();

    ///
    /// \brief clearMessage Clears the message and morse message.
    ///
    void clearMessage();

    ///
    /// \brief addSpace Adds a space to the message.
    ///
    void addSpace();

    ///
    /// \brief soundButtonPressed Plays the Morse message as dots and dashes.
    ///
    void soundButtonPressed();
};

#endif // SIMULATORMODEL_H
