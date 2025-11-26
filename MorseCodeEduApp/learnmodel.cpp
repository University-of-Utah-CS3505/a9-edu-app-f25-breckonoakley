#include "learnmodel.h"

LearnModel::LearnModel(const MorseCodeModel& source, QObject* parent)
    : MorseCodeModel(parent)
{
    this->morseDash = source.morseDash;
    this->morseDot = source.morseDot;
    this->morsePeriod = source.morsePeriod;
    this->morseSpace = source.morseSpace;
}
