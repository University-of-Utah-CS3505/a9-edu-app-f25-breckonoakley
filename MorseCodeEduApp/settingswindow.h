/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Breckon Oakley
*/
#ifndef SETTINGSWINDOW_H
#define SETTINGSWINDOW_H

#include <QDialog>
#include "morsecodemodel.h"

namespace Ui {
class settingsWindow;
}

///
/// \brief The settingsWindow class
/// Dialog for configuring the Morse dot and dash keys.
/// Updates the shared MorseCodeModel when the user saves changes.
///
class settingsWindow : public QDialog
{
    Q_OBJECT

public:
    ///
    /// \brief settingsWindow constructor
    /// \param model Reference to the shared MorseCodeModel.
    /// \param parent Parent QWidget.
    ///
    explicit settingsWindow(MorseCodeModel& model, QWidget *parent = nullptr);

    ///
    /// \brief Destructor for settingsWindow
    ///
    ~settingsWindow();

private:
    MorseCodeModel& model;
    Ui::settingsWindow *ui;

private slots:
    ///
    /// \brief Handles user confirmation and updates Morse keys.
    ///
    void onConfigureButtonClicked();

    ///
    /// \brief Closes the dialog without saving changes.
    ///
    void onCancelButtonClicked();
    void on_volumeSlider_valueChanged(int value);
};

#endif // SETTINGSWINDOW_H
