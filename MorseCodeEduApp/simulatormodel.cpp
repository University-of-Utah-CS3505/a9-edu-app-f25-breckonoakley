/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Michael Pierce
*/

#include "simulatormodel.h"

SimulatorModel::SimulatorModel(QObject *parent)
    : MorseCodeModel{parent}
{}

void SimulatorModel::addDotToCurrentChar() {
    currentCharMorse += ".";

    QString translatedMorse = translateMorseCharToEnglishChar(currentCharMorse);
    if (translatedMorse == "")
        emit setCurrentCharText("Invalid character!");
    else
        emit setCurrentCharText(translatedMorse);

    emit setCurrentCharMorseText(currentCharMorse);
}

void SimulatorModel::addDashToCurrentChar() {
    currentCharMorse += "-";

    QString translatedMorse = translateMorseCharToEnglishChar(currentCharMorse);
    if (translatedMorse == "")
        emit setCurrentCharText("Invalid character!");
    else
        emit setCurrentCharText(translatedMorse);

    emit setCurrentCharMorseText(currentCharMorse);
}

void SimulatorModel::addCurrentCharToMessage() {
    QString translatedMorse = translateMorseCharToEnglishChar(currentCharMorse);
    if (!(translatedMorse == "")) {
    message += translatedMorse;
    messageMorse += currentCharMorse + " ";
    }

    emit setCurrentMessageText(message);
    emit setCurrentMessageMorseText(messageMorse);

    currentCharMorse = "";
    emit setCurrentCharText("");
    emit setCurrentCharMorseText("");
}

void SimulatorModel::clearMessage() {
    message = "";
    messageMorse = "";
    currentCharMorse = "";
    emit setCurrentMessageText("");
    emit setCurrentMessageMorseText("");
    emit setCurrentCharMorseText("");
    emit setCurrentCharText("");
}

void SimulatorModel::addSpace() {
    message += " ";
    messageMorse += "   ";
    emit setCurrentMessageText(message);
    emit setCurrentMessageMorseText(messageMorse);
    emit setCurrentCharMorseText("");
    emit setCurrentCharText("SPACE");
}

void SimulatorModel::soundButtonPressed() {
    playSoundFromMorseText(messageMorse);
}
