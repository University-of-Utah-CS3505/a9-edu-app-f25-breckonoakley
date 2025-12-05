#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <QWidget>
#include "morsecodemodel.h"
#include "morseplaintextedit.h"
#include <vector>

using MORSEENUM::Morse;
using std::vector;

namespace Ui {
class Translator;
}

class Translator : public QWidget
{
    Q_OBJECT
    MorseCodeModel& model;

public:
    explicit Translator(MorseCodeModel& model, QWidget *parent = nullptr);
    ~Translator();
    bool inEnglishTypingMode;

private:
    Ui::Translator *ui;


signals:
    void homeButtonPressed();
    void textEditorLabelChanged(bool inEnglishMode);
    // void translateEnglishChar(QChar englishChar);
    // void translateMorseChar(QString morse);


    void translateEnglishText(const QString& english);
    void tryToTranslateMorseCharacter(const QString& morseCharacter);
    void translateMorseCharacter(const QString& morseCharacter);

public slots:
    void switchTextEditorLabel();

    // void translateText();
    // void getTranslationCharSize();
    // void appendTranslation(const QString& translatedText);
    // void deleteInvalidMorseCharacter();
    // void deletePressedEnglish(const QString& text);

    // // Appending Morse Endings slors
    // // void endSentence();
    // // void endWord();
    // void endLetterMorse();


    void onDeletePressedEnglish(const QString& text);
    void onDeletePressedMorse(const QString& text);

    void onThreeSpacesPressed();
    void onTwoSpacesPressed();
    void onSpacePressed();

    void onLetterKeyPressedEnglish(const QString& text);

    void displayTranslation(const QString& translatedText);
    void onValidMorseCharacter(bool valid);
};

#endif // TRANSLATOR_H
