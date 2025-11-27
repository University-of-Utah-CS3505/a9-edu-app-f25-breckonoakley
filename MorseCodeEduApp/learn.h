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


    void setupCharacterButtons();

signals:
    void homeButtonPressed();
    void resetLearnModel(MorseCodeModel& model);

    // ---------- Main Learn Page ---------
    void characterPracticeButtonPressed();
    void wordPracticeButtonPressed();
    void sentencePracticeButtonPressed();

    // ---------- Character Selection Page ----------
    void charactersSelected(QSet<QChar> characters);

    // ---------- Words Difficulty Selection Page ----------
    void easyWordButtonPressed();
    void mediumWordButtonPressed();
    void hardWordButtonPressed();




public slots:
    // ---------- Main Learn Page ---------
    void onCharacterPracticeButtonPressed();
    void onWordPracticeButtonPressed();
    void onSentencePracticeButtonPressed();

    // ---------- Character Selection Page ----------
    void onCharacterSelectionStartButtonPressed();

    // ---------- Words Difficulty Selection Page ----------
    void onEasyWordButtonPressed();
    void onMediumWordButtonPressed();
    void onHardWordButtonPressed();




};

#endif // LEARN_H
