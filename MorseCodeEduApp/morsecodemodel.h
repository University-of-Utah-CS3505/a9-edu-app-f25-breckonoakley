/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Jacob Wixom and Breckon Oakley
*/
#ifndef MORSECODEMODEL_H
#define MORSECODEMODEL_H

#include "MORSEENUM.h"
#include <QObject>
#include <map>
#include <string>
#include <vector>
#include <QSoundEffect>

using std::map;
using std::string;
using std::vector;

///
/// \brief The MorseCodeModel class This class is designed to hold all of the logic required to translate
///        English to Morse and vice versa. It can be used by examining the slots and signals. Each slot will
///        emit one signal.
///
class MorseCodeModel : public QObject
{
    Q_OBJECT
    friend class LearnModel;

public:

    QChar morseDot;
    QChar morseDash;

    ///
    /// \brief MorseCodeModel Constructor for the MorseCodeModel
    /// \param parent Parent QObject
    ///
    explicit MorseCodeModel(QObject *parent = nullptr);

    ///
    /// \brief getMorseDot Getter for the character considered to be a morse dot
    /// \return character representing a morse dot
    ///
    QChar getMorseDot();

    ///
    /// \brief getMorseDash Getter for the character considered to be a morse dash
    /// \return character representing a morse dash
    ///
    QChar getMorseDash();

    ///
    /// \brief setMorseDot Setter for the character considered to be a morse dot
    /// \param dot Character to represent morse dots
    ///
    void setMorseDot(QChar dot);

    ///
    /// \brief setMorseDash character representing a morse dash
    /// \param dash Character to represent morse dashes
    ///
    void setMorseDash(QChar dash);

    ///
    /// \brief playSound plays a morse code beep for up to 10 seconds
    ///
    void playSound();

    ///
    /// \brief stopSound stops the morse code beep
    ///
    void stopSound();

    ///
    /// \brief playSoundFromMorseText plays the beeps for the given dots and dashes
    /// \param textToPlay Text to convert to a sound
    ///
    void playSoundFromMorseText(const QString& textToPlay);

    ///
    /// \brief playSoundFromMorseText plays the beeps for some given dots and dashes
    /// \param textToPlay The text to play
    /// \param timeUnit The speed at which it is played. 100 is a solid spot with a smaller number being faster.
    ///
    void playSoundFromMorseText(const QString& textToPlay, int timeUnit);

    ///
    /// \brief setVolume Sets the volume of the beeps.
    /// \param newVolume - New volume in the range of (0, 100).
    ///
    void setVolume(int newVolume);


private:
    ///
    /// \brief buildMaps Helper method designed to build the MorseToEnglish and EnglishToMorse translation maps
    ///
    void buildMaps();

    ///
    /// \brief convertMorseTextVectorToString Will convert a vector of morse enums into a string of morse defined by the
    ///        translation and the current morse dot/dash
    /// \param morseText Vector of morse enums
    /// \return String representing the input vector
    ///
    QString convertMorseTextVectorToString(const vector<MORSEENUM::Morse>& morseText);

    ///
    /// \brief fillMorseTextVectorFromMorse Will fill a vector with morse enums that are the equivalent of the input morse
    ///        text
    /// \param morseText The morse text in string form
    /// \param morseVector Vector to hold the morse enums
    ///
    void fillMorseTextVectorFromMorse(const QString& morseText, vector<MORSEENUM::Morse>& morseVector);

    ///
    /// \brief fillMorseTextVectorFromEnglish Will fill a vector with morse enums that are the translation of the input
    ///        English text
    /// \param englishText The English text to be translated to a morse enum vector
    /// \param morseVector Vector to hold the morse enums
    ///
    void fillMorseTextVectorFromEnglish(const QString& englishText, vector<MORSEENUM::Morse>& morseVector);

    ///
    /// \brief fillMorseCharVector Will fill a vector representing a single morse char from a given morse char input
    /// \param morseChar The morse char in string form
    /// \param morseVector The vector to be filled with the single morse char enum representation
    ///
    void fillMorseCharVector(const QString& morseChar, vector<MORSEENUM::Morse>& morseVector);

    ///
    /// \brief beepSound The sound effect that gets played.
    ///
    QSoundEffect* beepSound;


protected:
    map<QString, vector<MORSEENUM::Morse>> englishToMorseMap;
    map<vector<MORSEENUM::Morse>, QString> morseToEnglishMap;
    QChar morseSpace;
    QString morsePeriod;


    ///
    /// \brief checkEnglishInputMatchesMorseChar Will check to see if a single english char is the correct translation of the
    ///        given morse char
    /// \param englishChar English char entered
    /// \param morseChar Morse char to be compared with
    /// \return True if correct translation, false otherwise
    ///
    bool checkEnglishInputMatchesMorseChar(const QString& englishChar, const QString& morseChar);

    ///
    /// \brief checkMorseInputMatchesEnglishChar Will check to see if a single morse char is the correct translation of the
    ///        give english char
    /// \param morseChar Morse char entered
    /// \param englishChar English char to be compared with
    /// \return True if correct translation, false otherwise
    ///
    bool checkMorseInputMatchesEnglishChar(const QString& morseChar, const QString& englishChar);

    ///
    /// \brief validMorseChar Determines whether the morse char input is a valid morse character or not
    /// \param morseChar Morse char input
    /// \return True if valid morse character, false otherwise
    ///
    bool validMorseChar(const QString& morseChar);

    ///
    /// \brief validEnglishText Determines whether the english text consists of only valid characters
    /// \param englishText English input
    /// \return True if all characters are valid, false otherwise
    ///
    bool validEnglishText(const QString& englishText);

    ///
    /// \brief validMorseCharVector Determines whether the morse vector of enums representing a single morse character
    ///        represent a valid morse character or not
    /// \param morseCharVector Vector of mrose enums representing a morse character
    /// \return True if valid morse character, false otherwise
    ///
    bool validMorseCharVector(const vector<MORSEENUM::Morse>& morseCharVector);

    ///
    /// \brief translateEnglishTextToMorseText Returns a QString of morse with the translation to an entire string of English
    ///        text
    /// \param englishText English text to be translated
    /// \return Morse translation of English input in QString form
    ///
    QString translateEnglishTextToMorseText(const QString& englishText);

    ///
    /// \brief translateMorseCharToEnglishChar Returns a QString representing a single English character that is the translation
    ///        of the morse character that is input. Only a single morse character will be translated
    /// \param morseChar A single morse character to be translated to English
    /// \return English translation of single morse character input
    ///
    QString translateMorseCharToEnglishChar(const QString& morseChar);


signals:
    void isValidMorseInput(bool valid);
    void isValidEnglishInput(bool valid);
    void inputsMatchCorrectTranslation(bool translationsMatch);
    void displayTranslation(QString translatedText);
    void morseDotChanged(QChar newDot);
    void morseDashChanged(QChar newDash);



public slots:
    ///
    /// \brief translatorTranslateMorseChar Translates a single morse character to English.
    ///        Emits displayTranslation
    /// \param morse Morse character to be translated
    ///
    void translatorTranslateMorseChar(const QString& morse);

    ///
    /// \brief translatorTranslateEnglish Translates the English text into morse.
    ///        Emits displayTranslation
    /// \param english English text to be translated
    ///
    void translatorTranslateEnglish(const QString& english);

    ///
    /// \brief translatorIsValidMorseCharInput Determines whether a single morse character is a valid
    ///        morse character.
    ///        Emits isValidMorseInput
    /// \param morseChar Morse character to be validated
    ///
    void translatorIsValidMorseCharInput(const QString& morseChar);

    ///
    /// \brief translatorIsValidEnglishInput Determines whether the English text consists of only valid characters.
    ///        Emits isValidEnglishInput
    /// \param english English character to be validated
    ///
    void translatorIsValidEnglishInput(const QString& english);

    ///
    /// \brief translatorMorseCharInputMatchesEnglish Determines whether the input morse char matches English text.
    ///        Emits inputsMatchCorrectTranslation
    /// \param morseChar Single morse character input
    /// \param englishChar English character used to see if the input is correct
    ///
    void translatorMorseCharInputMatchesEnglish(const QString& morseChar, const QString& englishChar);

    ///
    /// \brief translatorEnglishInputMatchesMorse Determines whether the input Englisht ext matches the morse translation
    ///        provided.
    ///        Emits inputsMatchCorrectTranslation
    /// \param englishText English text input
    /// \param morseText Morse translation used to see if the input is correct
    ///
    void translatorEnglishInputMatchesMorse(const QString& englishText, const QString& morseText);

};

#endif // MORSECODEMODEL_H
