#include "morsecodemodel.h"
#include <vector>
#include <iostream>

using std::vector;
using std::make_pair;
using MORSEENUM::Morse;
using MORSEENUM::dot;
using MORSEENUM::dash;

MorseCodeModel::MorseCodeModel(QObject *parent)
    : QObject{parent}
{
    this->buildMaps();

    this->morseDot = '.';
    this->morseDash = '-';
}

// TODO
// Do we need this?
bool MorseCodeModel::validMorseChar(const vector<Morse>& morse){
    auto it = morseToEnglishMap.find(morse);
    \
    if (it != morseToEnglishMap.end()){
        return true;
    }
    return false;
}

bool MorseCodeModel::checkEnglishToMorseInput(QChar englishChar, const vector<Morse>& morse){
    return englishToMorseMap.at(englishChar) == morse;
}

bool MorseCodeModel::checkMorseToEnglishInput(const vector<Morse>& morse, QChar englishChar){
    if (!validMorseChar(morse)){
        return false;
    }
    return morseToEnglishMap.at(morse) == englishChar;
}

QChar MorseCodeModel::translateMorse(const vector<Morse>& morse){
    return morseToEnglishMap.at(morse);
}

vector<Morse> MorseCodeModel::translateEnglish(QChar englishChar){
    return englishToMorseMap.at(englishChar);
}

void MorseCodeModel::buildMaps(){
    // ---------- Letters ----------
    // A
    this->englishToMorseMap.insert(make_pair('A', vector<Morse> {dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash}, 'A'));

    // B
    this->englishToMorseMap.insert(make_pair('B', vector<Morse> {dash, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dot, dot}, 'B'));

    // C
    this->englishToMorseMap.insert(make_pair('C', vector<Morse> {dash, dot, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dash, dot}, 'C'));

    // D
    this->englishToMorseMap.insert(make_pair('D', vector<Morse> {dash, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dot}, 'D'));

    // E
    this->englishToMorseMap.insert(make_pair('E', vector<Morse> {dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot}, 'E'));

    // F
    this->englishToMorseMap.insert(make_pair('F', vector<Morse> {dot, dot, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dash, dot}, 'F'));

    // G
    this->englishToMorseMap.insert(make_pair('G', vector<Morse> {dash, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dot}, 'G'));

    // H
    this->englishToMorseMap.insert(make_pair('H', vector<Morse> {dot, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dot}, 'H'));

    // I
    this->englishToMorseMap.insert(make_pair('I', vector<Morse> {dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot}, 'I'));

    // J
    this->englishToMorseMap.insert(make_pair('J', vector<Morse> {dot, dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dash, dash}, 'J'));

    // K
    this->englishToMorseMap.insert(make_pair('K', vector<Morse> {dash, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dash}, 'K'));

    // L
    this->englishToMorseMap.insert(make_pair('L', vector<Morse> {dot, dash, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dot, dot}, 'L'));

    // M
    this->englishToMorseMap.insert(make_pair('M', vector<Morse> {dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash}, 'M'));

    // N
    this->englishToMorseMap.insert(make_pair('N', vector<Morse> {dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot}, 'N'));

    // O
    this->englishToMorseMap.insert(make_pair('O', vector<Morse> {dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dash}, 'O'));

    // P
    this->englishToMorseMap.insert(make_pair('P', vector<Morse> {dot, dash, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dash, dot}, 'P'));

    // Q
    this->englishToMorseMap.insert(make_pair('Q', vector<Morse> {dash, dash, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dot, dash}, 'Q'));

    // R
    this->englishToMorseMap.insert(make_pair('R', vector<Morse> {dot, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dot}, 'R'));

    // S
    this->englishToMorseMap.insert(make_pair('S', vector<Morse> {dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot}, 'S'));

    // T
    this->englishToMorseMap.insert(make_pair('T', vector<Morse> {dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash}, 'T'));

    // U
    this->englishToMorseMap.insert(make_pair('U', vector<Morse> {dot, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dash}, 'U'));

    // V
    this->englishToMorseMap.insert(make_pair('V', vector<Morse> {dot, dot, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dash}, 'V'));

    // W
    this->englishToMorseMap.insert(make_pair('W', vector<Morse> {dot, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dash}, 'W'));

    // X
    this->englishToMorseMap.insert(make_pair('X', vector<Morse> {dash, dot, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dot, dash}, 'X'));

    // Y
    this->englishToMorseMap.insert(make_pair('Y', vector<Morse> {dash, dot, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dash, dash}, 'Y'));

    // Z
    this->englishToMorseMap.insert(make_pair('Z', vector<Morse> {dash, dash, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dot, dot}, 'Z'));


    // ---------- Numbers ----------
    // 0
    this->englishToMorseMap.insert(make_pair('0', vector<Morse> {dash, dash, dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dash, dash, dash}, '0'));

    // 1
    this->englishToMorseMap.insert(make_pair('1', vector<Morse> {dot, dash, dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dash, dash, dash}, '1'));

    // 2
    this->englishToMorseMap.insert(make_pair('2', vector<Morse> {dot, dot, dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dash, dash, dash}, '2'));

    // 3
    this->englishToMorseMap.insert(make_pair('3', vector<Morse> {dot, dot, dot, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dash, dash}, '3'));

    // 4
    this->englishToMorseMap.insert(make_pair('4', vector<Morse> {dot, dot, dot, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dot, dash}, '4'));

    // 5
    this->englishToMorseMap.insert(make_pair('5', vector<Morse> {dot, dot, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dot, dot}, '5'));

    // 6
    this->englishToMorseMap.insert(make_pair('6', vector<Morse> {dash, dot, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dot, dot, dot}, '6'));

    // 7
    this->englishToMorseMap.insert(make_pair('7', vector<Morse> {dash, dash, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dot, dot, dot}, '7'));

    // 8
    this->englishToMorseMap.insert(make_pair('8', vector<Morse> {dash, dash, dash, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dash, dot, dot}, '8'));

    // 9
    this->englishToMorseMap.insert(make_pair('9', vector<Morse> {dash, dash, dash, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dash, dash, dot}, '9'));
}


// ---------- Translator Slots ----------

void MorseCodeModel::translatorTranslateMorse(QString morse){
    bool invalidCharacter = false;
    vector<Morse> morseVector;

    for(int i = 0; i < morse.size(); i++){
        if(morse[i] == morseDot){
            morseVector.push_back(dot);
        }
        else if(morse[i] == morseDash){
            morseVector.push_back(dash);
        }
        else{
            invalidCharacter = true;
            break;
        }
    }

    if(invalidCharacter || !validMorseChar(morseVector)){
        emit invalidMorseInput();
        return;
    }

    emit displayTranslation(QString(translateMorse(morseVector)));
}

void MorseCodeModel::translatorTranslateEnglish(QChar english){
    std::cout << "start of translatorTrnslateEnglish" << std::endl;
    vector<Morse> morseVector = translateEnglish(english);
    QString translatedText;

    for(Morse morse : morseVector){
        if(morse == dot){
            translatedText = translatedText.append('.');
        }
        else{
            translatedText = translatedText.append('-');
        }
    }

    emit displayTranslation(translatedText);
}




