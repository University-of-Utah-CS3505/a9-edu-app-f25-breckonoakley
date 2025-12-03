#ifndef SETTINGSWINDOW_H
#define SETTINGSWINDOW_H

#include <QDialog>
#include "morsecodemodel.h"

namespace Ui {
class settingsWindow;
}

class settingsWindow : public QDialog
{
    Q_OBJECT

public:
    explicit settingsWindow(MorseCodeModel& model, QWidget *parent = nullptr);
    ~settingsWindow();

private:
    MorseCodeModel& model;
    Ui::settingsWindow *ui;

private slots:
    void onConfigureButtonClicked();
    void onCancelButtonClicked();
};

#endif // SETTINGSWINDOW_H
