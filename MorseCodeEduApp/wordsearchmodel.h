#ifndef WORDSEARCHMODEL_H
#define WORDSEARCHMODEL_H

#include <QObject>
#include <morsecodemodel.h>
#include <qcolor.h>
#include <qtablewidget.h>

namespace DIRECTIONENUM {
    enum Direction{horizontal, vertical, diagonal, none};
}

class WordSearchModel : public QObject
{
    Q_OBJECT
public:
    explicit WordSearchModel(MorseCodeModel &model, QObject *parent = nullptr);

private:
    bool mouseClicked = false;
    int startRow;
    int startCol;
    QStringList letterGrid;
    QSet<QString> wordList;
    QVector<QPoint> currentSelectedCells;

signals:
    void highlightCell(int row, int col);
    void unhighlightCells(QVector<QPoint> cells);
    void selectedCells(QVector<QPoint> cells);
    void highlightCorrectWord(QVector<QPoint> cells, QString word);
    void currentLetterGrid(QStringList letterGrid);
    void currentWordList(QSet<QString> wordList);

public slots:
    void cellPressedLogic(int row, int col);
    void cellEnteredLogic(int row, int col);
    void mouseReleaseLogic();
    void createWordSearch();
};

#endif // WORDSEARCHMODEL_H
