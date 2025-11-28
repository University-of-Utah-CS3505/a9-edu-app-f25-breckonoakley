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

class Learn : public QWidget
{
    Q_OBJECT

public:
    explicit Learn(MorseCodeModel& model, QWidget *parent = nullptr);
    ~Learn();

    void reset();

private:
    Ui::Learn *ui;
    MorseCodeModel& model;
    LearnModel learnModel;

    QWidget *instructionsOverlay = nullptr;
    QLabel *instructionsLabel = nullptr;
    bool instructionsVisible;

    QSet<QChar> charactersSelectedSet;
    QMap<QChar, QPushButton*> characterButtons;

    QString currentCharacterEnglish;
    QString currentCharacterMorse;

    QString currentWordEnglish;
    QString currentWordMorse;

    QString currentSentenceEnglish;
    QString currentSentenceMorse;

    bool showTranslation;
    bool inMorseMode;



    void setupInstructionsOverlay();
    QString getInstructionsString();

    void setupCharacterButtons();
    void resetUI();

    void characterDisplayCurrentCharacter();
    void wordDisplayCurrentWord();
    void sentenceDisplayCurrentSentence();

    void handleCharacterCorrectInput(bool correct);
    void handleWordCorrectInput(bool correct);
    void handleSentenceCorrectInput(bool correct);

    void setupWordPractice();

protected:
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
    void onHomeButtonPressed();
    void toggleInstructions();
    void onInputsMatchCorrectTranslation(bool correctTranslation);

    // ---------- Main Learn Page ---------
    void onCharacterPracticeButtonPressed();
    void onWordPracticeButtonPressed();
    void onSentencePracticeButtonPressed();

    // ---------- Character Selection Page ----------
    void onCharacterSelectionStartButtonPressed();
    void onNoCharactersSelected();

    // ---------- Words Difficulty Selection Page ----------
    void onEasyWordButtonPressed();
    void onMediumWordButtonPressed();
    void onHardWordButtonPressed();

    // ---------- Character Practice Page ----------
    void characterOnSpaceBarPressed();
    void characterOnLetterKeyPressedEnglish();
    void characterOnShowTranslationButtonPressed();
    void characterOnSwitchModePressed();
    void charactersUpdateCharacters(const QString& morse, const QString& english);

    // ---------- Word Practice Page ----------
    void wordOnSpaceBarPressed();
    void wordOnLetterKeyPressedEnglish();
    void wordOnShowTranslationButtonPressed();
    void wordOnSwitchModePressed();
    void wordUpdateWord(const QString& morse, const QString& english);

    // ---------- Sentence Practice Page ----------
    void sentenceOnSpaceBarPressed();
    void sentenceOnLetterKeyPressedEnglish();
    void sentenceOnShowTranslationButtonPressed();
    void sentenceOnSwitchModePressed();
    void sentenceUpdateSentence(const QString& morse, const QString& english);

};

#endif // LEARN_H
