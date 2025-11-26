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


    QStackedWidget* stackedWidget;

    QWidget* mainMenuPage;
    QWidget* characterSelectPage;
    QWidget* difficultySelectPage;
    QWidget* practicePage;

    void setupMainMenu();
    void setupCharacterSelect();
    void setupDifficultySelect();
    void setupPracticePage();

signals:

public slots:

};

#endif // LEARNMODEL_H
