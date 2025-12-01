#include "listenmodel.h"

ListenModel::ListenModel(MorseCodeModel& model, QObject *parent)
    : QObject{parent}
    ,morseModel(model)
{
}
