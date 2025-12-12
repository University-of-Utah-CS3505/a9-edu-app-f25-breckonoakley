/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Kennis Borrowman and Breckon Oakley
*/
#include "eyespymodel.h"

EyeSpyModel::EyeSpyModel(QObject *parent)
    : MorseCodeModel{parent}
{
    isRunning = false;
    isMorseMode = true;
    mistakes = 0;
    imageNames = {"apple", "bear", "dog", "cat", "egg", "frog", "grape", "hat", "igloo",
                    "jam", "koala", "lion", "mouse", "nail", "orca", "pie", "quill", "ring"
                    "shoe", "top", "ufo", "van", "watch", "xray", "yarn", "zebra"};

    for (QString& name : imageNames) {
        QPixmap image = QPixmap(":/imageFiles/" + name + ".png");
        images[name] = image;
    }
}

QMap<QString, QPixmap> EyeSpyModel::getImages(){
    return images;
}

void EyeSpyModel::startGame(){
    isRunning = !isRunning;
    score = 0;
    emit toggleGameStartButton(isRunning);

    if (isRunning)
    {
        addImagesContinuously();
        timer = new QTimer(this);
        connect(timer, &QTimer::timeout,
                this, &EyeSpyModel::addImagesContinuously);
        timer->start(5000);
    }
    else
    {
        stopGame();
    }
}

void EyeSpyModel::addImagesContinuously(){
    if(isRunning){
        QStringList keys = images.keys();
        int index = QRandomGenerator::global()->bounded(keys.size());
        QString randomName = keys.at(index);
        emit spawnImage(randomName);
    }
}


void EyeSpyModel::addImageItemToMap(QString& name, QGraphicsPixmapItem* item){
    name = name.toUpper();
    englishToImage[name].enqueue(item);
}


void EyeSpyModel::handlePeriodEntered(QString word)
{
    word = word.trimmed();

    QString translatedWord = word;

    // if in morse mode, translate morse to english
    if (isMorseMode)
    {
        translatedWord = translateMorseCharToEnglishChar(word);
        if (translatedWord.isEmpty())
        {
            QStringList morseLetters = word.split(' ', Qt::SkipEmptyParts);
            translatedWord.clear();

            for (QString& morseLetter : morseLetters)
                translatedWord += translateMorseCharToEnglishChar(morseLetter);
        }
        if(translatedWord.isEmpty()){
            return;
        }
    }

    translatedWord = translatedWord.toUpper();

    if (englishToImage.contains(translatedWord) && !englishToImage[translatedWord].isEmpty())
    {
        auto item = englishToImage[translatedWord].dequeue();
        if (item)
            emit removeItem(item);
        score++;
        emit scoreUpdated(score);
    }
    else
    {
        mistakes++;
        emit mistakesUpdated(mistakes);
        if(mistakes > 10){
            emit fail();
            stopGame();
        }
    }
}

void EyeSpyModel::setMorseMode(bool morse)
{
    isMorseMode = morse;
}

void EyeSpyModel::setIsRunning(bool running){
    isRunning = running;
}

void EyeSpyModel::stopGame(){
    if (timer) {
        timer->stop();
        timer->deleteLater();
        timer = nullptr;
    }
    englishToImage.clear();
    mistakes = 0;
    isRunning = false;
    emit toggleGameStartButton(false);
    emit clearScene();
}
