#ifndef LISTENMODEL_H
#define LISTENMODEL_H

#include <QObject>
#include <morsecodemodel.h>

class ListenModel :  public MorseCodeModel
{
    Q_OBJECT
public:
    explicit ListenModel(QObject* parent = nullptr);
    void createWordList();
    void generateQuestion();
    QList<QString> getOptions();
    QString getAnswer();

private:
    int wordListSize;
    int timeUnit;
    int answerIndex;
    int answerChoiceOneIndex;
    int answerChoiceTwoIndex;
    int answerChoiceThreeIndex;
    bool isSoundPlaying;

    QString answer;

    QList<QString> wordList;
    QList<QString> answerList;
signals:

public slots:
    void soundButtonPressed();
};

#endif // LISTENMODEL_H
