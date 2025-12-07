#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <QDialog>
#include "morsecodemodel.h"
#include "simulatormodel.h"
#include <QElapsedTimer>
#include <QTimer>

namespace Ui {
class Simulator;
}

class Simulator : public QDialog
{
    Q_OBJECT
    // MorseCodeModel& model;
    SimulatorModel simulatorModel;

public:
    explicit Simulator(MorseCodeModel& model, QWidget *parent = nullptr);
    ~Simulator();

private:
    Ui::Simulator *ui;
    QElapsedTimer spacePressDuration;
    QTimer pauseTimer;
    QTimer doublePauseTimer;

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

signals:
    void homeButtonPressed();
    void shortSpacePress();
    void longSpacePress();
    void longPause();
    void doubleLongPause();
};

#endif // SIMULATOR_H
