#include "simulatormodel.h"
#include <iostream>

SimulatorModel::SimulatorModel(MorseCodeModel& model, QObject *parent)
    : MorseCodeModel{parent}
    , model(model)
{}

void SimulatorModel::addDotToCurrentChar() {
    std::cout << "Adding dot" << std::endl;
    currentCharMorse += ".";

    QString translatedMorse = translateMorseCharToEnglishChar(currentCharMorse);
    if (translatedMorse == "")
        emit setCurrentCharText("Invalid character!");
    else
        emit setCurrentCharText(translatedMorse);

    emit setCurrentCharMorseText(currentCharMorse);
}

void SimulatorModel::addDashToCurrentChar() {
    std::cout << "Adding dash" << std::endl;
    currentCharMorse += "-";

    QString translatedMorse = translateMorseCharToEnglishChar(currentCharMorse);
    if (translatedMorse == "")
        emit setCurrentCharText("Invalid character!");
    else
        emit setCurrentCharText(translatedMorse);

    emit setCurrentCharMorseText(currentCharMorse);
}

void SimulatorModel::addCurrentCharToMessage() {
    std::cout << "Adding currentChar to message." << std::endl;

    QString translatedMorse = translateMorseCharToEnglishChar(currentCharMorse);
    if (!(translatedMorse == "")) {
    message += translateMorseCharToEnglishChar(currentCharMorse);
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
    emit setCurrentMessageText(message);
    emit setCurrentMessageMorseText(messageMorse);
    emit setCurrentCharMorseText(currentCharMorse);
    emit setCurrentCharText(currentCharMorse);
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
    playSoundFromMorseText(messageMorse, 100);
    std::cout << "Simulator trying to play sound" << std::endl;
}
