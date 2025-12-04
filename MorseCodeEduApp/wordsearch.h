#ifndef WORDSEARCH_H
#define WORDSEARCH_H

#include <QWidget>
#include <qtablewidget.h>
#include <morsecodemodel.h>
#include <wordsearchmodel.h>

namespace Ui {
class WordSearch;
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
    void soundButtonClicked(QString word);

public slots:
    void closeGame();
    void displayWinScreen();
    void unhighlightCells(QVector<QPoint> cells);
    void highlightSingleCell(int row, int col);
    void displayWordSearch(QVector<QVector<QString>> letterGrid, bool isRunning);
    void displayWordList(QSet<QString> wordList, bool isMorseMode, bool isRunning);
    void highlightCorrectWord(QVector<QPoint> cells, QString word);
    void crossOutWordList(QString word, bool isMorseMode);
    void shakeCells(QVector<QPoint> cells);
};

#endif // WORDSEARCH_H
