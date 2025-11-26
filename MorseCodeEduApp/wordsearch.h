#ifndef WORDSEARCH_H
#define WORDSEARCH_H

#include <QWidget>
#include <qtablewidget.h>
#include <morsecodemodel.h>
#include <wordsearchmodel.h>

namespace Ui {
class WordSearch;
}

namespace DIRECTIONENUM2 {
    enum Direction{horizontal, vertical, diagonal, none};
}

class WordSearch : public QWidget
{
    Q_OBJECT

public:
    explicit WordSearch(MorseCodeModel& model, QWidget *parent = nullptr);
    ~WordSearch();

private:
    Ui::WordSearch *ui;
    WordSearchModel *wordModel;

protected:
    bool eventFilter(QObject *object, QEvent *event) override;

signals:
    void homeButtonPressed();
    void mouseRelease();

public slots:
    void unhighlightCells(QVector<QPoint> cells);
    void highlightSingleCell(int row, int col);
    void displayWordSearch(QStringList letterGrid);
    void highlightCorrectWord(QVector<QPoint> cells);
};

#endif // WORDSEARCH_H
