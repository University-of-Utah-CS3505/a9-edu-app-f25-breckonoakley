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
    friend class LearnModel;

public:
    explicit MorseCodeModel(QObject *parent = nullptr);

    QChar getMorseDot();
    QChar getMorseDash();

    void setMorseDot(QChar dot);
    void setMorseDash(QChar dash);

private:
    void buildMaps();

    QString convertMorseTextVectorToString(const vector<MORSEENUM::Morse>& morseText);
    void fillMorseTextVectorFromMorse(const QString& morseText, vector<MORSEENUM::Morse>& morseVector);
    void fillMorseTextVectorFromEnglish(const QString& englishText, vector<MORSEENUM::Morse>& morseVector);
    void fillMorseCharVector(const QString& morseChar, vector<MORSEENUM::Morse>& morseVector);

protected:
    map<QString, vector<MORSEENUM::Morse>> englishToMorseMap;
    map<vector<MORSEENUM::Morse>, QString> morseToEnglishMap;
    QChar morseDot;
    QChar morseDash;
    QChar morseSpace;
    QString morsePeriod;


    bool checkEnglishInputMatchesMorseChar(const QString& englishChar, const QString& morseChar);
    bool checkMorseInputMatchesEnglishChar(const QString& morseChar, const QString& englishChar);
    bool validMorseChar(const QString& morseChar);
    bool validEnglishText(const QString& englishText);
    bool validMorseCharVector(const vector<MORSEENUM::Morse>& morseCharVector);

    // QString translateMorseToEnglish(const QString& morseText);
    QString translateEnglishTextToMorseText(const QString& englishText);
    QString translateMorseCharToEnglishChar(const QString& morseChar);


signals:
    void isValidMorseInput(bool valid);
    void isValidEnglishInput(bool valid);
    void inputsMatchCorrectTranslation(bool translationsMatch);
    void displayTranslation(QString translatedText);

public slots:
    void translatorTranslateMorseChar(const QString& morse);
    void translatorTranslateEnglish(const QString& english);
    void translatorIsValidMorseCharInput(const QString& morseChar);
    void translatorIsValidEnglishInput(const QString& english);
    void translatorMorseCharInputMatchesEnglish(const QString& morseChar, const QString& englishChar);
    void translatorEnglishInputMatchesMorse(const QString& englishText, const QString& morseText);


};

#endif // MORSECODEMODEL_H
