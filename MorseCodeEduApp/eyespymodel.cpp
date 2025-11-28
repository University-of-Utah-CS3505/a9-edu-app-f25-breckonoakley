#include "eyespymodel.h"

EyeSpyModel::EyeSpyModel(MorseCodeModel& model, QObject *parent)
    : QObject{parent}
    , morseModel(model)
{
    isRunning = false;
    isMorseMode = true;
    mistakes = 0;
    imageNames = {"apple"};

    for (const QString& name : imageNames) {
        QPixmap image = QPixmap(":/imageFiles/" + name + ".png");
        englishToImage[name] = image;
    }
}

const QMap<QString, QPixmap>& EyeSpyModel::images(){
    return englishToImage;
}
