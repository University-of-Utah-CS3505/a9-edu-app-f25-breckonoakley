#ifndef WORDSEARCHMODEL_H
#define WORDSEARCHMODEL_H

#include <QObject>
#include <morsecodemodel.h>
#include <qcolor.h>
#include <qtablewidget.h>

namespace DIRECTIONENUM {
    enum Direction{none, horizontalRight, horizontalLeft, verticalUp, verticalDown
                , diagonalUpRight, diagonalUpLeft, diagonalDownRight, diagonalDownLeft};
}
namespace DIFFICULTYENUM {
    enum Difficulty{normal, hard};
}

class WordSearchModel : public MorseCodeModel
{
    Q_OBJECT

public:
    explicit WordSearchModel(QObject *parent = nullptr);

private:
    bool isRunning;
    bool isMorseMode;
    bool mouseClicked = false;
    int startRow;
    int startCol;
    int gridSize;
    DIFFICULTYENUM::Difficulty difficulty;
    QSet<QString> foundWords;
    QVector<QVector<QString>> letterGrid;
    QVector<QVector<QString>> morseGrid;
    QSet<QString> wordList;
    QList<QString> fileWordList;
    QVector<QPoint> currentSelectedCells;

    void fillEmptyCells();
    void createFileWordList();
    void randomizeWordList();
    bool placeWord(QString word);
    bool canPlaceWord(QString word, int randRow, int randCol, DIRECTIONENUM::Direction randDir);
    bool isWithinGrid(int row, int col);
    QPoint findGridCoordinate(int startRow, int startCol, int offset, DIRECTIONENUM::Direction dir);

    DIRECTIONENUM::Direction determineUserDirection(int dx, int dy);

signals:
    void userHasWon();
    void closeGame();
    void highlightCell(int row, int col);
    void unhighlightCells(QVector<QPoint> cells);
    void selectedCells(QVector<QPoint> cells);
    void incorrectWord(QVector<QPoint> cells);
    void highlightCorrectWord(QVector<QPoint> cells, QString word);
    void crossOutWordList(QString word, bool isMorseMode);
    void currentLetterGrid(QVector<QVector<QString>> letterGrid, bool isRunning);
    void currentWordList(QSet<QString> wordList, bool isMorseMode, bool isRunning);
    void playDotSound();
    void playDashSound();

public slots:
    void cellPressedLogic(int row, int col);
    void cellEnteredLogic(int row, int col);
    void mouseReleaseLogic();
    void createWordSearch();
    void createMorseGrid(QString morseStringRow);
    void changeSearchType(QString option);
    void homeButtonLogic();
    void setNormalMode();
    void setHardMode();
    void readSoundButton(QString word);
};

#endif // WORDSEARCHMODEL_H
