#include "listenmodel.h"
#include <QFile>
#include <QTextStream>
#include <QRandomGenerator>
#include <algorithm>
#include <random>
#include <QDebug>
#include <QTimer>

ListenModel::ListenModel(QObject *parent)
    : MorseCodeModel(parent)
{
    isSoundPlaying = false;
    timeUnit = 87;
}

void ListenModel::createWordList(){
    QStringList filePaths = {
        ":/textFiles/EasyWords.txt",
        ":/textFiles/MediumWords.txt",
        ":/textFiles/HardWords.txt"
    };

    for(const QString &filePath : filePaths){
        QFile file(filePath);
        QTextStream in(&file);

        if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
            wordList = {"HAPPY", "YOUNG", "PULL", "HELLO"};
            return;
        }

        while(!in.atEnd()){
            QString line = in.readLine();
            wordList.append(line);
        }
    }
}

void ListenModel::generateQuestion(){
    wordListSize = wordList.size();
    answerIndex = QRandomGenerator::global()->bounded(wordListSize);
    answerChoiceOneIndex = answerIndex;
    answerChoiceTwoIndex = answerIndex;
    answerChoiceThreeIndex = answerIndex;
    while(answerChoiceOneIndex == answerIndex){
        answerChoiceOneIndex = QRandomGenerator::global()->bounded(wordListSize);
    }
    while(answerChoiceTwoIndex == answerIndex){
        answerChoiceTwoIndex = QRandomGenerator::global()->bounded(wordListSize);
    }
    while(answerChoiceThreeIndex == answerIndex){
        answerChoiceThreeIndex = QRandomGenerator::global()->bounded(wordListSize);
    }
    answer = wordList[answerIndex];
    answerList = {answer, wordList[answerChoiceOneIndex], wordList[answerChoiceTwoIndex], wordList[answerChoiceThreeIndex]};
}

QList<QString> ListenModel::getOptions(){
    std::random_device randomDevice;
    std::mt19937 g(randomDevice());

    // shuffle
    std::shuffle(answerList.begin(), answerList.end(), g);
    return answerList;
}

QString ListenModel::getAnswer() {
    return answer;
}

void ListenModel::soundButtonPressed(){
    qDebug() << "Button Pressed: " << answer;
    QString morseVersion = this->translateEnglishTextToMorseText(answer);
    qDebug() << "Morse Variant: " << morseVersion;

    if(isSoundPlaying){
        return;
    }

    isSoundPlaying = true;
    int time = 0;

    this->playSoundFromMorseText(morseVersion, timeUnit);
    for (QChar c : morseVersion) {
        if (c == this->morseDot) {
            time += timeUnit;
        }
        else if (c == this->morseDash) {
            time += timeUnit * 3;
        }
        else if (c == this->morseSpace) {
            time += timeUnit * 2;
        }
        time += timeUnit;
    }

    QTimer::singleShot(time, this, [this, time] {
        isSoundPlaying = false;
    });
}
