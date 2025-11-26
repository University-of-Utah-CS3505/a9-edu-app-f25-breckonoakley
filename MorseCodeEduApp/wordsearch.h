#ifndef WORDSEARCH_H
#define WORDSEARCH_H

#include <QWidget>
#include <qtablewidget.h>
#include <morsecodemodel.h>
#include <wordsearchmodel.h>

namespace Ui {
class WordSearch;
}

namespace DIRECTIONENUM {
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

    bool mouseClicked;
    QVector<QString> letters;

    void resetColors(QColor);
    void highlightCell(int, int, QColor);

protected:
    bool eventFilter(QObject *object, QEvent *event) override;

signals:
    void homeButtonPressed();
    void cellPressed(int row, int col);
    void cellEntered(int row, int col);

public slots:
    void displayCellPressed(int row, int col);
    void displayCellEntered(int row, int col);
};

#endif // WORDSEARCH_H
