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
    map<QString, vector<MORSEENUM::Morse>> englishToMorseMap;
    map<vector<MORSEENUM::Morse>, QString> morseToEnglishMap;

    QChar morseDot;
    QChar morseDash;
    QChar morseSpace;
    QString morsePeriod;

    void buildMaps();

    bool checkEnglishInputMatchesMorseChar(const QString& englishChar, const QString& morseChar);
    bool checkMorseInputMatchesEnglishChar(const QString& morseChar, const QString& englishChar);
    bool validMorseChar(const QString& morseChar);
    bool validMorseChar(const vector<MORSEENUM::Morse>& morseCharVector);

    // QString translateMorseToEnglish(const QString& morseText);
    QString translateEnglishToMorse(const QString& englishText);
    QString translateMorseCharToEnglishChar(const QString& morseText);
    QString convertMorseTextVectorToString(const vector<MORSEENUM::Morse>& morseText);
    void fillMorseTextVectorFromMorse(const QString& morseText, vector<MORSEENUM::Morse>& morseVector);
    void fillMorseTextVectorFromEnglish(const QString& englishText, vector<MORSEENUM::Morse>& morseVector);
    void fillMorseCharVector(const QString& morseChar, vector<MORSEENUM::Morse>& morseVector);

signals:
    void invalidMorseInput();
    void displayTranslation(QString translatedText);

public slots:
    void translatorTranslateMorseChar(const QString& morse);
    void translatorTranslateEnglish(const QString& english);


};

#endif // MORSECODEMODEL_H
