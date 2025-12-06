#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "translator.h"
#include "gameselector.h"
#include "learn.h"
#include "morsecodemodel.h"
#include "homepage.h"
#include "wordsearch.h"
#include "eyespy.h"
#include "listen.h"
#include "simulator.h"
#include "settingswindow.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(MorseCodeModel& model, QWidget *parent = nullptr);
    ~MainWindow();
    Translator translatorWindow;
    GameSelector gameSelectorWindow;
    Learn learnWindow;
    Homepage homepageWindow;
    WordSearch wordSearchWindow;
    EyeSpy eyeSpyWindow;
    Listen listenWindow;
    Simulator simulatorWindow;
    settingsWindow settingsWindow;

private:
    Ui::MainWindow *ui;
    MorseCodeModel& model;
};
#endif // MAINWINDOW_H
