#include "morsecodemodel.h"

MorseCodeModel::MorseCodeModel(QObject *parent)
    : QObject{parent}
{

}

bool MorseCodeModel::validMorseChar(vector<MORSEENUM::Morse> morse){
    auto it = morseToEnglishMap.find(morse);
    \
    if (it != morseToEnglishMap.end()){
        return true;
    }
    return false;
}
