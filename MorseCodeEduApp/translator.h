/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Breckon Oakley
*/

#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <QWidget>
#include <vector>
#include "morsecodemodel.h"


using MORSEENUM::Morse;
using std::vector;

namespace Ui {
class Translator;
}

///
/// \brief The Translator class this class handles communcation between the
///        MPTE and the morseCodeModel. It displays live translation as the
///        user types.
///
class Translator : public QWidget
{
    Q_OBJECT
    MorseCodeModel& model;

public:
    ///
    /// \brief Translator the constructor of the Translator object
    /// \param model Reference to MorseCodeModel
    /// \param parent Parent widget
    ///
    explicit Translator(MorseCodeModel& model, QWidget *parent = nullptr);

    ///
    /// \brief Deconstructor of the Translator object
    ///
    ~Translator();

    ///
    /// \brief inEnglishTypingMode Tells whether the user is typing in English or Morse
    ///
    bool inEnglishTypingMode;

private:
    Ui::Translator *ui;


signals:
    // Button Signlas
    void homeButtonPressed();
    void textEditorLabelChanged(bool inEnglishMode);

    // Translation Signals
    void translateEnglishText(const QString& english);
    void tryToTranslateMorseCharacter(const QString& morseCharacter);
    void translateMorseCharacter(const QString& morseCharacter);

public slots:
    ///
    /// \brief switchTextEditorLabel handles all the switching from
    ///        morse to english and english to morse in the UI
    ///
    void switchTextEditorLabel();

    ///
    /// \brief onDeletePressedEnglish handles deletion of english char
    /// \param text the new text to be translated after removal of deleted char
    ///
    void onDeletePressedEnglish(const QString& text);

    ///
    /// \brief onDeletePressedMorse handles deletion of morse char
    /// \param text the text to be translated after removal of deleted char
    ///
    void onDeletePressedMorse(const QString& text);

    ///
    /// \brief onThreeSpacesPressed this adds a period when in morse mode
    ///
    void onThreeSpacesPressed();

    ///
    /// \brief onTwoSpacesPressed this adds a space when in morse mode
    ///
    void onTwoSpacesPressed();

    ///
    /// \brief onSpacePressed this initiates translation of morse sequence,
    ///        if valid sequence translate and show, if not valid morse
    ///        sequence delete text to be translated
    ///
    void onSpacePressed();

    ///
    /// \brief onLetterKeyPressedEnglish initiates translation of english char
    ///        all english letters have valid translation
    /// \param text text to be translated
    ///
    void onLetterKeyPressedEnglish(const QString& text);


    ///
    /// \brief onLetterKeyPressedMorse Handles the sound to be played
    /// \param text Dot or Dash to be played.
    ///
    void onLetterKeyPressedMorse(const QString& text);

    ///
    /// \brief displayTranslation show the translation in the output area
    /// \param translatedText text to display
    ///
    void displayTranslation(const QString& translatedText);

    ///
    /// \brief onValidMorseCharacter checks if morse sequence is valid morse input
    ///        (maps to english char)
    /// \param valid valid status of char
    ///
    void onValidMorseCharacter(bool valid);

    ///
    /// \brief onMorseDotChanged if morse dot key is changed it is updated
    ///        on the Translator's MPTE
    /// \param dot new dot configuration key
    ///
    void onMorseDotChanged(QChar dot);

    ///
    /// \brief onMorseDashChanged if morse dash key is changed it is updated
    ///        on the Translator's MPTE
    /// \param dash new dash configuration key
    ///
    void onMorseDashChanged(QChar dash);
};

#endif // TRANSLATOR_H
