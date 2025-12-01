#ifndef LISTENMODEL_H
#define LISTENMODEL_H

#include <QObject>
#include <morsecodemodel.h>

class ListenModel : public QObject
{
    Q_OBJECT
public:
    explicit ListenModel(MorseCodeModel& model, QObject *parent = nullptr);

private:
    MorseCodeModel& morseModel;

signals:
};

#endif // LISTENMODEL_H
