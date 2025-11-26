#ifndef LEARN_H
#define LEARN_H

#include "morsecodemodel.h"
#include "learnmodel.h"
#include <QWidget>

namespace Ui {
class Learn;
}

class Learn : public QWidget
{
    Q_OBJECT

public:
    explicit Learn(MorseCodeModel& model, QWidget *parent = nullptr);
    ~Learn();

private:
    Ui::Learn *ui;
    MorseCodeModel& model;
    LearnModel learnModel;

signals:
    void homeButtonPressed();
};

#endif // LEARN_H
