#ifndef LEARNMODEL_H
#define LEARNMODEL_H

#include <QSet>
#include <QStackedWidget>
#include "morsecodemodel.h"

class LearnModel : public MorseCodeModel
{
    Q_OBJECT

public:
    explicit LearnModel(const MorseCodeModel& source, QObject* parent = nullptr);

    bool getInCharacterPracticeMode();
    bool getInWordPracticeMode();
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

    void setAllModesFalse();
    // ---------- Characters Practice ----------

    // ---------- Words Practice ----------
    void fillVectorFromTextFile(const QString& filePath, QVector<QString>& vector);

    // ---------- Sentences Practice ----------
    void fillSentencesToLearnVector();

signals:
    void nextCharacters(const QString& morse, const QString& english);
    void nextWord(const QString& morse, const QString& english);

public slots:
    void resetLearnModel(const MorseCodeModel& source);

    // ---------- Main Learn Page ----------
    void characterPracticeButtonPressed();
    void wordPracticeButtonPressed();
    void sentencePracticeButtonPressed();

    // ---------- Character Selection Page ----------
    void charactersSelected(const QSet<QChar>& characters);

    // ---------- Words Difficulty Selection Page ----------
    void easyWordButtonPressedSlot();
    void mediumWordButtonPressedSlot();
    void hardWordButtonPressedSlot();

    // ---------- Character Practice Page ----------
    void onCharacterCorrectInput();

    // ---------- Word Practice Page ----------
    void onWordCorrectInput();

};

#endif // LEARNMODEL_H
