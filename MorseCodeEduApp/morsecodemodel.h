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
    char morseDot;
    char morseDash;

    void buildMaps();

    bool checkEnglishToMorseInput(QChar englishChar, const vector<MORSEENUM::Morse>& morse);
    bool checkMorseToEnglishInput(const vector<MORSEENUM::Morse>& morse, QChar englishChar);

    bool validMorseChar(const vector<MORSEENUM::Morse>& morse);

    QChar translateMorse(const vector<MORSEENUM::Morse>& morse);
    vector<MORSEENUM::Morse> translateEnglish(QChar englishChar);

signals:
    void invalidMorseInput();
    void displayTranslation(QString translatedText);

public slots:
    void translatorTranslateMorse(QString morse);
    void translatorTranslateEnglish(QChar english);


};

#endif // MORSECODEMODEL_H
