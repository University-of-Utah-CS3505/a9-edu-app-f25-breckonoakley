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
    map<QChar, vector<MORSEENUM::Morse>> englishToMorseMap;
    map<vector<MORSEENUM::Morse>, QChar> morseToEnglishMap;

    void buildMaps();

    bool checkEnglishToMorseInput(QChar englishChar, vector<MORSEENUM::Morse> morse);
    bool checkMorseToEnglishInput(vector<MORSEENUM::Morse> morse, QChar englishChar);

    bool validMorseChar(vector<MORSEENUM::Morse> morse);

    QChar translateMorse(vector<MORSEENUM::Morse> morse);
    vector<MORSEENUM::Morse> translateEnglish(QChar englishChar);

signals:


};

#endif // MORSECODEMODEL_H
