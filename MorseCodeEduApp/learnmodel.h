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

private:
    QSet<QChar> charactersToLearn;
    QSet<QString> wordsToLearn;
    QSet<QString> sentencesToLearn;

    bool characterPracticeMode;

    bool wordPracticeMode;
    bool easyWordMode;
    bool mediumWordMode;
    bool hardWordMode;

    bool sentencePracticeMode;


    // ---------- Characters Practice ----------

    // ---------- Words Practice ----------
    void fillWordsToLearnSet(const QString& filePath);

    // ---------- Sentences Practice ----------
    void fillSentencesToLearnSet();

signals:


public slots:
    void resetLearnModel(const MorseCodeModel& source);

    // ---------- Main Learn Page ----------
    void characterPracticeButtonPressed();
    void wordPracticeButtonPressed();
    void sentencePracticeButtonPressed();

    // ---------- Character Selection Page ----------
    void charactersSelected(const QSet<QChar>& characters);

    // ---------- Words Difficulty Selection Page ----------
    void easyWordButtonPressed();
    void mediumWordButtonPressed();
    void hardWordButtonPressed();


};

#endif // LEARNMODEL_H
