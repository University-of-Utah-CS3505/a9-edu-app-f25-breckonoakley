#ifndef MORSECODEMODEL_H
#define MORSECODEMODEL_H

#include "MORSEENUM.h"
#include <QObject>
#include <map>
#include <string>
#include <vector>

using std::map;
using std::string;
using std::vector;

class MorseCodeModel : public QObject
{
    Q_OBJECT
public:
    explicit MorseCodeModel(QObject *parent = nullptr);

private:
    map<char, vector<MORSEENUM::Morse>> englishToMorseMap;
    map<vector<MORSEENUM::Morse>, char> morseToEnglishMap;

    void buildMaps();

    bool checkEnglishToMorseInput(char englishChar, vector<MORSEENUM::Morse> morse);
    bool checkMorseToEnglishInput(vector<MORSEENUM::Morse> morse, char englishChar);

    bool validMorseChar(vector<MORSEENUM::Morse> morse);

    char translateMorse(vector<MORSEENUM::Morse> morse);
    vector<MORSEENUM::Morse> translateEnglish(char englishChar);

signals:


};

#endif // MORSECODEMODEL_H
