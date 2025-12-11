#ifndef SIMULATORMODEL_H
#define SIMULATORMODEL_H

#include <QObject>
#include "morsecodemodel.h"

class SimulatorModel : public MorseCodeModel
{
    Q_OBJECT

    QString currentCharMorse;
    QString message;
    QString messageMorse;
    MorseCodeModel& model;

public:
    explicit SimulatorModel(MorseCodeModel& model, QObject *parent = nullptr);

signals:
    void setCurrentCharText(QString text);
    void setCurrentCharMorseText(QString text);
    void setCurrentMessageText(QString text);
    void setCurrentMessageMorseText(QString text);
    void playMorseText(const QString& morseText);

public slots:
    void addDotToCurrentChar();
    void addDashToCurrentChar();
    void addCurrentCharToMessage();
    void clearMessage();
    void addSpace();
    void soundButtonPressed();
};

#endif // SIMULATORMODEL_H
