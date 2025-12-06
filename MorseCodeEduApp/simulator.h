#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <QDialog>
#include "morsecodemodel.h"

namespace Ui {
class Simulator;
}

class Simulator : public QDialog
{
    Q_OBJECT
    MorseCodeModel& model;

public:
    explicit Simulator(MorseCodeModel& model, QWidget *parent = nullptr);
    ~Simulator();

private:
    Ui::Simulator *ui;

signals:
    void homeButtonPressed();
};

#endif // SIMULATOR_H
