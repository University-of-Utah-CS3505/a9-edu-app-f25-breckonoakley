#include "eyespymodel.h"

EyeSpyModel::EyeSpyModel(MorseCodeModel& model, QObject *parent)
    : QObject{parent}
    , morseModel(model)
{
    isRunning = false;
    isMorseMode = true;
    mistakes = 0;
    imageNames = {"apple"};

    for (QString& name : imageNames) {
        QPixmap image = QPixmap(":/imageFiles/" + name + ".png");
        englishToImage[name] = image;
    }
}

const QMap<QString, QPixmap>& EyeSpyModel::images(){
    return englishToImage;
}

void EyeSpyModel::startGame(){
    isRunning = !isRunning;
    emit toggleGameStartButton(isRunning);

    if (isRunning)
    {
        QStringList keys = englishToImage.keys();
        int index = QRandomGenerator::global()->bounded(keys.size());
        QString randomName = keys.at(index);
        emit spawnImage(randomName);
    }
    else
    {
        emit clearScene();
    }
}




