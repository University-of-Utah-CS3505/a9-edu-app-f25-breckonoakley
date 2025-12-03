#include "playsound.h"

PlaySound::PlaySound(QObject *parent)
    : QObject{parent}
{
    mediaPlayer = new QMediaPlayer;
    audioOutput = new QAudioOutput;
}

void PlaySound::playSound(int duration) {
    mediaPlayer->setAudioOutput(audioOutput);
    mediaPlayer->setSource(QUrl("qrc:/soundFiles/longBeef.mp3"));
    mediaPlayer->play();
}
