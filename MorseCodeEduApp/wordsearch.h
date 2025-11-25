#ifndef WORDSEARCH_H
#define WORDSEARCH_H

#include <QWidget>

namespace Ui {
class WordSearch;
}

class WordSearch : public QWidget
{
    Q_OBJECT

public:
    explicit WordSearch(QWidget *parent = nullptr);
    ~WordSearch();

private:
    Ui::WordSearch *ui;

signals:
    void homeButtonPressed();
};

#endif // WORDSEARCH_H
