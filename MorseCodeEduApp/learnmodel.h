/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Jacob Wixom
*/
#ifndef LEARNMODEL_H
#define LEARNMODEL_H

#include <QSet>
#include <QStackedWidget>
#include "morsecodemodel.h"

///
/// \brief The LearnModel class A model class designed to hold the learn UI logic. Inherits from MorseCodeModel
///        so that it can translate Morse to English and vice versa
///
class LearnModel : public MorseCodeModel
{
    Q_OBJECT

public:
    ///
    /// \brief LearnModel Constructs a learn model for the learn UI
    /// \param source The parent MorseCodeModel
    /// \param parent The parent QObject
    ///
    explicit LearnModel(const MorseCodeModel& source, QObject* parent = nullptr);

    ///
    /// \brief getInCharacterPracticeMode Getter to see if in character practice mode
    /// \return Whether in character practice mode or not
    ///
    bool getInCharacterPracticeMode();

    ///
    /// \brief getInWordPracticeMode Getter to see if in word practice mode
    /// \return Whether in word practice mode or not
    ///
    bool getInWordPracticeMode();

    ///
    /// \brief getInSentencePracticeMode Getter to see if in sentence practice mode
    /// \return Whether in sentence practice mode or not
    ///
    bool getInSentencePracticeMode();


private:

    QVector<QChar> charactersToLearn;
    int charactersToLearnIndex;
    QVector<QString> wordsToLearn;
    int wordsToLearnIndex;
    QVector<QString> sentencesToLearn;
    int sentencesToLearnIndex;

    bool characterPracticeMode;

    bool wordPracticeMode;
    bool easyWordMode;
    bool mediumWordMode;
    bool hardWordMode;

    bool sentencePracticeMode;

    ///
    /// \brief setAllModesFalse Sets all of the different modes to false
    ///
    void setAllModesFalse();

    ///
    /// \brief fillVectorFromTextFile Fills the input vector with the strings from a given file.
    ///        Each new line is a different QString
    /// \param filePath Relative path to the file
    /// \param vector Vector to be filled
    ///
    void fillVectorFromTextFile(const QString& filePath, QVector<QString>& vector);


signals:
    void nextCharacters(const QString& morse, const QString& english);
    void nextWord(const QString& morse, const QString& english);
    void nextSentence(const QString& morse, const QString& english);


public slots:
    ///
    /// \brief resetLearnModel Resets this learn model to take in the instance varaibles from the source
    ///        MorseCodeModel
    /// \param source MorseCodeModel from which to pull the instance varaibles
    ///
    void resetLearnModel(const MorseCodeModel& source);


    // ---------- Main Learn Page ----------
    ///
    /// \brief characterPracticeButtonPressed Disables all modes, then sets characterMode to true
    ///
    void characterPracticeButtonPressed();

    ///
    /// \brief wordPracticeButtonPressed Disables all modes, then sets wordMode to true
    ///
    void wordPracticeButtonPressed();

    ///
    /// \brief sentencePracticeButtonPressed Disables all modes, then sets sentenceMode to true
    ///
    void sentencePracticeButtonPressed();


    // ---------- Character Selection Page ----------
    ///
    /// \brief charactersSelected Takes in the set of characters to be practiced and puts them sorted into an array.
    ///        Numbers come after letters
    /// \param characters Characters to be practiced
    ///
    void charactersSelected(const QSet<QChar>& characters);


    // ---------- Words Difficulty Selection Page ----------
    ///
    /// \brief easyWordButtonPressedSlot Sets the easyWord mode and fills the backing vector with words from the easy
    ///        word file in a random order
    ///
    void easyWordButtonPressedSlot();

    ///
    /// \brief mediumWordButtonPressedSlot Sets the mediumWord mode and fills the backing vector with words from the
    ///        medium word file in a random order
    ///
    void mediumWordButtonPressedSlot();

    ///
    /// \brief hardWordButtonPressedSlot Sets the hardWord mode and fills the backing vector with words from the hard
    ///        word file in a random order.
    ///
    void hardWordButtonPressedSlot();


    // ---------- Character Practice Page ----------
    ///
    /// \brief onCharacterCorrectInput Moves the character index. If at the back of the vector, shuffles the vector.
    ///        Emits nextCharacters
    ///
    void onCharacterCorrectInput();


    // ---------- Word Practice Page ----------
    ///
    /// \brief onWordCorrectInput Moves the word index. If at the back of the vector, shuffles the vector.
    ///        Emits nextWord
    ///
    void onWordCorrectInput();


    // ---------- Sentence Practice Page ----------
    ///
    /// \brief onSentenceCorrectInput Moves the sentence index. If at the back of the vector, shuffles the vector.
    ///        Emits nextSentence
    ///
    void onSentenceCorrectInput();

};

#endif // LEARNMODEL_H
