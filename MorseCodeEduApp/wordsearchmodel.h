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

class WordSearchModel : public QObject
{
    Q_OBJECT
public:
    explicit WordSearchModel(MorseCodeModel &model, QObject *parent = nullptr);

private:
    MorseCodeModel& morseModel;
    bool isRunning;
    bool isLookingForMorse;
    bool mouseClicked = false;
    int startRow;
    int startCol;
    int foundWords;
    QVector<QVector<QString>> letterGrid;
    QVector<QVector<QString>> morseGrid;
    QSet<QString> wordList;
    QVector<QPoint> currentSelectedCells;

    void fillEmptyCells();
    void placeWord(QString word, int size);
    bool canPlaceWord(QString word, int size, int randRow, int randCol, DIRECTIONENUM::Direction randDir);
    QPoint findGridCoordinate(int startRow, int startCol, int offset, DIRECTIONENUM::Direction dir);

    DIRECTIONENUM::Direction determineUserDirection(int dx, int dy);

signals:
    void userHasWon();
    void highlightCell(int row, int col);
    void unhighlightCells(QVector<QPoint> cells);
    void selectedCells(QVector<QPoint> cells);
    void highlightCorrectWord(QVector<QPoint> cells, QString word);
    void currentLetterGrid(QVector<QVector<QString>> letterGrid, bool isRunning);
    void currentWordList(QSet<QString> wordList);

public slots:
    void cellPressedLogic(int row, int col);
    void cellEnteredLogic(int row, int col);
    void mouseReleaseLogic();
    void createWordSearch();
    void createMorseGrid(QString morseStringRow);
};

#endif // WORDSEARCHMODEL_H
