#ifndef WORDSEARCH_H
#define WORDSEARCH_H

#include <QWidget>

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
    explicit WordSearch(QWidget *parent = nullptr);
    ~WordSearch();

private:
    Ui::WordSearch *ui;
    bool mouseClicked;
    QVector<QString> letters;

protected:
    void mouseReleaseEvent(QMouseEvent *event) override;

signals:
    void homeButtonPressed();
    void cellPressed(int row, int col);
    void cellEntered(int row, int col);

public slots:
    void displayCellPressed(int row, int col);
    void displayCellEntered(int row, int col);
};

#endif // WORDSEARCH_H
