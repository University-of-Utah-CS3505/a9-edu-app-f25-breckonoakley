#ifndef PLAYSOUND_H
#define PLAYSOUND_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>

class PlaySound : public QObject
{
    Q_OBJECT
public:
    explicit PlaySound(QObject *parent = nullptr);
    void playSound(int duration);

private:
    QMediaPlayer *mediaPlayer;
    QAudioOutput *audioOutput;

signals:
};

#endif // PLAYSOUND_H
