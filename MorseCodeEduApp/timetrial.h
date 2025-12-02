#ifndef TIMETRIAL_H
#define TIMETRIAL_H

#include <QDialog>
#include "morsecodemodel.h"

namespace Ui {
class TimeTrial;
}

class TimeTrial : public QDialog
{
    Q_OBJECT
    MorseCodeModel& model;

public:
    explicit TimeTrial(MorseCodeModel& model, QWidget *parent = nullptr);
    ~TimeTrial();

private:
    Ui::TimeTrial *ui;

signals:
    void homeButtonPressed();
};

#endif // TIMETRIAL_H
