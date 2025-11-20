#ifndef GAMESELECTOR_H
#define GAMESELECTOR_H

#include <QWidget>

namespace Ui {
class GameSelector;
}

class GameSelector : public QWidget
{
    Q_OBJECT

public:
    explicit GameSelector(QWidget *parent = nullptr);
    ~GameSelector();

private:
    Ui::GameSelector *ui;

signals:
    void homeButtonPressed();
};

#endif // GAMESELECTOR_H
