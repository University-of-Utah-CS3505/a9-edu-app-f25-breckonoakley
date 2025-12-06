#include "eyespymodel.h"

EyeSpyModel::EyeSpyModel(MorseCodeModel& model, QObject *parent)
    : QObject{parent}
    , morseModel(model)
{
    isRunning = false;
    isMorseMode = true;
    mistakes = 0;
    imageNames = {"apple", "bear", "dog", "cat", "egg", "frog", "grape", "hat", "igloo",
                    "jam", "koala", "lion", "mouse", "nail", "orca", "pie", "quill", "ring"
                    "shoe", "top", "ufo", "van", "watchs", "xray", "yarn", "zebra"};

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
    emit toggleGameStartButton(isRunning);


    if (isRunning)
    {
        addImagesContinuously();
        timer = new QTimer(this);
        connect(timer, &QTimer::timeout,
                this, &EyeSpyModel::addImagesContinuously);
        timer->start(3000);
    }
    else
    {
        if (timer)
        {
            timer->stop();
            timer->deleteLater();
            timer = nullptr;
        }
        emit clearScene();
    }
}

void EyeSpyModel::addImagesContinuously(){
    QStringList keys = images.keys();
    int index = QRandomGenerator::global()->bounded(keys.size());
    QString randomName = keys.at(index);
    emit spawnImage(randomName);
}


void EyeSpyModel::addImageItemToMap(QString& name, QGraphicsPixmapItem* item){
    name = name.toUpper();
    englishToImage[name].enqueue(item);
}


void EyeSpyModel::handlePeriodEntered(QString word){
    qDebug()<< word;
    word = word.trimmed();
    if (englishToImage.contains(word)){
        emit removeItem(englishToImage[word].dequeue());
    }
    else{
        mistakes++;
    }


}
