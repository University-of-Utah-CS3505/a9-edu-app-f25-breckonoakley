/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Jacob Wixom
*/
#ifndef LEARN_H
#define LEARN_H

#include "morsecodemodel.h"
#include "learnmodel.h"
#include <QWidget>
#include <QSet>
#include <QMap>
#include <QPushButton>
#include <QLabel>

namespace Ui {
class Learn;
}

///
/// \brief The Learn class This class runs all of the UI and with the LearnModel the logic to run the
///        learn gamemode for the MorseCode learning application.
///
class Learn : public QWidget
{
    Q_OBJECT

public:
    ///
    /// \brief Learn Constructs the learn UI and a LearnModel to support it
    /// \param model Reference to MorseCodeModel
    /// \param parent Parent widget
    ///
    explicit Learn(MorseCodeModel& model, QWidget *parent = nullptr);
    ~Learn();

    ///
    /// \brief reset Resets both the UI and the learn model
    ///
    void reset();

private:
    Ui::Learn *ui;
    MorseCodeModel& model;
    LearnModel learnModel;

    bool showTranslation;
    bool inMorseMode;

    // ---------- Instructions UI Elements ----------
    QWidget *instructionsOverlay = nullptr;
    QLabel *instructionsLabel = nullptr;
    bool instructionsVisible;

    // ---------- Characters Instance Variables ----------
    QSet<QChar> charactersSelectedSet;
    QMap<QChar, QPushButton*> characterButtons;
    QString currentCharacterEnglish;
    QString currentCharacterMorse;

    // ---------- Word Instance Variables ----------
    QString currentWordEnglish;
    QString currentWordMorse;

    // ---------- Sentence Instance Variables ----------
    QString currentSentenceEnglish;
    QString currentSentenceMorse;



    // ---------- METHODS ----------
    ///
    /// \brief setupInstructionsOverlay Sets up the instruction UI which must be set up in the code and
    ///        not in a .ui file
    ///
    void setupInstructionsOverlay();

    ///
    /// \brief getInstructionsString Creates a single string with all of the instructions. Edit instructions here
    /// \return The string of instructions
    ///
    QString getInstructionsString();

    ///
    /// \brief resetUI Resets the UI elements to their original state
    ///
    void resetUI();


    // ---------- Characters Private Helpers ----------
    ///
    /// \brief setupCharacterButtons Creates the grid of character buttons and defines their connect calls
    ///
    void setupCharacterButtons();

    ///
    /// \brief characterDisplayCurrentCharacter Displays the current character in English or Morse depending
    ///        on the current mode
    ///
    void characterDisplayCurrentCharacter();

    ///
    /// \brief handleCharacterCorrectInput If the input was correct, shows next character, otherwise resets the
    ///        input text box and displays a message prompting the user to try again
    ///        Emits characterCorrectInput
    /// \param correct Determines whether the input was correct or not
    ///
    void handleCharacterCorrectInput(bool correct);


    // ---------- Word Private Helpers ----------
    ///
    /// \brief wordDisplayCurrentWord Displays the current word in English or Morse depending
    ///        on the current mode
    ///
    void wordDisplayCurrentWord();

    ///
    /// \brief handleWordCorrectInput If the input was correct and the end of the word being translated,
    ///        shows the next word. If the inputw as correct, but it is not the end of a word, does nothing.
    ///        Otherwise resets the input text box and displays a message prompting the user to try again
    ///        Emits wordCorrectInput
    /// \param correct Determines whether the input was correct or not
    ///
    void handleWordCorrectInput(bool correct);

    ///
    /// \brief setupWordPractice Sets up the word practice mode in both the model and the ui
    ///
    void setupWordPractice();


    // ---------- Sentence Private Helpers ----------
    ///
    /// \brief sentenceDisplayCurrentSentence Displays the current sentence in English or Morse depending
    ///        on the current mode
    ///
    void sentenceDisplayCurrentSentence();

    ///
    /// \brief handleSentenceCorrectInput If the input was correct and the end of the sentence being translated,
    ///        shows the next sentence. If the input was correct, but it is not the end of a sentence, does nothing.
    ///        Otherwise resets the input text box and displays a message prompting the user to try again
    ///        Emits sentenceCorrectInput
    /// \param correct Determines whether the input was correct or not
    ///
    void handleSentenceCorrectInput(bool correct);


protected:
    ///
    /// \brief resizeEvent Only affects the instructions to make sure that they resize correctly, otherwise
    ///        works like normal
    /// \param event resize event
    ///
    void resizeEvent(QResizeEvent *event);


signals:
    void homeButtonPressed();
    void resetLearnModel(MorseCodeModel& model);

    // ---------- Main Learn Page ---------
    void characterPracticeButtonPressed();
    void wordPracticeButtonPressed();
    void sentencePracticeButtonPressed();

    // ---------- Character Selection Page ----------
    void charactersSelected(QSet<QChar> characters);
    void noCharactersSelected();

    // ---------- Words Difficulty Selection Page ----------
    void easyWordButtonPressed();
    void mediumWordButtonPressed();
    void hardWordButtonPressed();

    // ---------- Character Practice Page ----------
    void characterCorrectInput();
    void characterShowTranslationButtonPressed();
    void characterSwitchModePressed();
    void characterCheckForCorrectMorseInput(QString morseInput, QString englishTranslation);
    void characterCheckForCorrectEnglishInput(QString englishInput, QString morse);

    // ---------- Word Practice Page ----------
    void wordCorrectInput();
    void wordShowTranslationButtonPressed();
    void wordSwitchModePressed();
    void wordCheckForCorrectMorseInput(QString morseInput, QString englishTranslation);
    void wordCheckForCorrectEnglishInput(QString englishInput, QString morse);

    // ---------- Sentence Practice Page ----------
    void sentenceCorrectInput();
    void sentenceShowTranslationButtonPressed();
    void sentenceSwitchModePressed();
    void sentenceCheckForCorrectMorseInput(QString morseInput, QString englishTranslation);
    void sentenceCheckForCorrectEnglishInput(QString englishInput, QString morse);


public slots:
    ///
    /// \brief onHomeButtonPressed Will send the user back to the homepage by showing the homepage widget
    ///        in the main stacked widget
    ///        Emits homeButtonPressed
    ///
    void onHomeButtonPressed();

    ///
    /// \brief toggleInstructions Will toggle the instructions overlay. If it is currently hidden, will show it,
    ///        otherwise will hide the instructions
    ///
    void toggleInstructions();

    ///
    /// \brief onInputsMatchCorrectTranslation Handles correct/incorrect inputs for characters, words and sentences.
    ///        Decides which to handle by looking at the current learn mode
    /// \param correctTranslation Determines whether the translation was correct.
    ///
    void onInputsMatchCorrectTranslation(bool correctTranslation);


    // ---------- Main Learn Page ---------
    ///
    /// \brief onCharacterPracticeButtonPressed When character practice button pressed, will show the character selection
    ///        page and set the learn mode to character mode
    ///        Emits wordPracticeButtonPressed for model
    ///
    void onCharacterPracticeButtonPressed();

    ///
    /// \brief onWordPracticeButtonPressed When word practice button pressed, will show the word difficulty selection page
    ///        and set the learn mode to word mode
    ///        Emits wordPracticeButtonPressed for model
    ///
    void onWordPracticeButtonPressed();

    ///
    /// \brief onSentencePracticeButtonPressed When sentence practice button pressed, will show the sentence practice page and
    ///        start the sentence practice mode
    ///        Emits sentencePracticeButtonPressed for model
    ///
    void onSentencePracticeButtonPressed();


    // ---------- Character Selection Page ----------
    ///
    /// \brief onCharacterSelectionStartButtonPressed Will take the selected characters and send them to the learn model as well as
    ///        start the learn character mode
    ///        Emits noCharactersSelected if no characters were selected
    ///        Emits charactersSelected if characters were selected
    ///
    void onCharacterSelectionStartButtonPressed();

    ///
    /// \brief onNoCharactersSelected If start button is pressed, but no characters have been chosen, will not start the game and will
    ///        prompt user to select at least one character in order to start
    ///
    void onNoCharactersSelected();


    // ---------- Words Difficulty Selection Page ----------
    ///
    /// \brief onEasyWordButtonPressed Emits easyWordButtonPressed for the model and sets the ui to the word practice page and starts
    ///        the word practice mode
    ///
    void onEasyWordButtonPressed();

    ///
    /// \brief onMediumWordButtonPressed Emits mediumWordButtonPressed for the model and sets the ui to the word practice page and starts
    ///        the word practice mode
    ///
    void onMediumWordButtonPressed();

    ///
    /// \brief onHardWordButtonPressed Emits hardWordButtonPressed for the model and sets the ui to the word practice page and starts
    ///        the word practice mode
    ///
    void onHardWordButtonPressed();


    // ---------- Character Practice Page ----------
    ///
    /// \brief characterOnSpaceBarPressed Handles when a space bar is pressed in character practice mode. If in English mode, does nothing.
    ///        If in morse mode, decides whether the character entered was valid or invalid.
    ///        Emits characterCheckForCorrectMorseInput
    ///
    void characterOnSpaceBarPressed();

    ///
    /// \brief characterOnLetterKeyPressedEnglish Handles when a character is entered in English mode. If in morse mode, does nothing.
    ///        Translates the character entered into morse.
    ///        Emits characterCheckForCorrectEnglishInput
    ///
    void characterOnLetterKeyPressedEnglish();

    ///
    /// \brief characterOnShowTranslationButtonPressed Handles when showTranslationButton is pressed while in character mode.
    ///        Will show the translation in English or Morse depending on which mode is currently set
    ///
    void characterOnShowTranslationButtonPressed();

    ///
    /// \brief characterOnSwitchModePressed Handles when switch Morse/English mode is pressed while in character mode. Will
    ///        swap the mode and show the character in the new mode.
    ///
    void characterOnSwitchModePressed();

    ///
    /// \brief charactersUpdateCharacters Will update the current character to be displayed as well as store the translation in both
    ///        English and Morse
    /// \param morse Character transation in Morse
    /// \param english Character translation in English
    ///
    void charactersUpdateCharacters(const QString& morse, const QString& english);


    // ---------- Word Practice Page ----------
    ///
    /// \brief wordOnSpaceBarPressed Handles when a space bar is pressed in word practice mode. If in English mode, does nothing.
    ///        If in morse mode, decides whether the word entered was valid or invalid.
    ///        Emits wordCheckForCorrectMorseInput
    ///
    void wordOnSpaceBarPressed();

    ///
    /// \brief wordOnLetterKeyPressedEnglish Handles when a word is entered in English mode. If in morse mode, does nothing.
    ///        Translates the word entered into morse.
    ///        Emits wordCheckForCorrectEnglishInput
    ///
    void wordOnLetterKeyPressedEnglish();

    ///
    /// \brief wordOnShowTranslationButtonPressed Handles when showTranslationButton is pressed while in word mode.
    ///        Will show the translation in English or Morse depending on which mode is currently set
    ///
    void wordOnShowTranslationButtonPressed();

    ///
    /// \brief wordOnSwitchModePressed Handles when switch Morse/English mode is pressed while in word mode. Will
    ///        swap the mode and show the word in the new mode.
    ///
    void wordOnSwitchModePressed();

    ///
    /// \brief wordUpdateWord Will update the current word to be displayed as well as store the translation in both
    ///        English and Morse
    /// \param morse Word translation in Morse
    /// \param english Word translation in English
    ///
    void wordUpdateWord(const QString& morse, const QString& english);


    // ---------- Sentence Practice Page ----------
    ///
    /// \brief sentenceOnSpaceBarPressed Handles when a space bar is pressed in sentence practice mode. If in English mode, does nothing.
    ///        If in morse mode, decides whether the sentence entered was valid or invalid.
    ///        Emits sentenceCheckForCorrectMorseInput
    ///
    void sentenceOnSpaceBarPressed();

    ///
    /// \brief sentenceOnLetterKeyPressedEnglish Handles when a sentence is entered in English mode. If in morse mode, does nothing.
    ///        Translates the sentence entered into morse.
    ///        Emits sentenceCheckForCorrectEnglishInput
    ///
    void sentenceOnLetterKeyPressedEnglish();

    ///
    /// \brief sentenceOnShowTranslationButtonPressed Handles when showTranslationButton is pressed while in sentence mode.
    ///        Will show the translation in English or Morse depending on which mode is currently set
    ///
    void sentenceOnShowTranslationButtonPressed();

    ///
    /// \brief sentenceOnSwitchModePressed Handles when switch Morse/English mode is pressed while in sentence mode. Will
    ///        swap the mode and show the sentence in the new mode.
    ///
    void sentenceOnSwitchModePressed();

    ///
    /// \brief sentenceUpdateSentence Will update the current sentence to be displayed as well as store the translation in both
    ///        English and Morse
    /// \param morse Sentence translation in Morse
    /// \param english Sentence translation in English
    ///
    void sentenceUpdateSentence(const QString& morse, const QString& english);

};

#endif // LEARN_H
