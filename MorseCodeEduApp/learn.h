#ifndef LEARN_H
#define LEARN_H

#include <QWidget>

namespace Ui {
class Learn;
}

class Learn : public QWidget
{
    Q_OBJECT

public:
    explicit Learn(QWidget *parent = nullptr);
    ~Learn();

private:
    Ui::Learn *ui;

signals:
    void homeButtonPressed();
};

#endif // LEARN_H
