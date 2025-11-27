#ifndef LEARN_H
#define LEARN_H

#include "morsecodemodel.h"
#include "learnmodel.h"
#include <QWidget>
#include <QSet>
#include <QMap>
#include <QPushButton>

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

    QSet<QChar> charactersSelectedSet;
    QMap<QChar, QPushButton*> characterButtons;

    QString currentCharacterEnglish;
    QString currentCharacterMorse;

    bool characterShowTranslation;
    bool characterMorseMode;


    void setupCharacterButtons();
    void resetUI();

    void characterDisplayCurrentCharacter();

    void handleCharacterCorrectInput(bool correct);
    void handleWordCorrectInput(bool correct);
    void handleSentenceCorrectInput(bool correct);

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
    // void characterIncorrectInput();
    void characterCorrectInput();
    void characterShowTranslationButtonPressed();
    void characterSwitchModePressed();
    void characterCheckForCorrectMorseInput(QString morseInput, QString englishTranslation);



public slots:
    void onHomeButtonPressed();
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
    // void characterOnIncorrectInput();
    // void characterOnCorrectInput();
    void characterOnShowTranslationButtonPressed();
    void characterOnSwitchModePressed();
    void charactersUpdateCharacters(const QString& morse, const QString& english);


};

#endif // LEARN_H
