/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Michael Pierce
*/

#include "simulator.h"
#include "ui_simulator.h"
#include "styleloader.h"

Simulator::Simulator(MorseCodeModel& model, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Simulator)
    , simulatorModel() {

    // Set up the UI
    ui->setupUi(this);

    // Loaded css for .qss in resource files
    QString sharedCss = loadStyle(":/styleFiles/styles.qss");

    QString pastelRed =
        "QLabel { background: #ffb3b3; }";

    QString pastelBlue =
        "QLabel { background: #b3d1ff; }"
;

    QString pastelGreen =
        "QLabel { background: #c8f7c5; }";

    QString pastelPurple =
        "QLabel { background: #e2c8ff; }";

    QString baseLabelStyle =
        "QLabel {"
        "   padding:6px 14px;"
        "   border-radius:8px;"
        "   color:#333;"
        "   font-size:18px;"
        "   font-weight:bold;"
        "}";

    QString baseGameButtonStyle = R"(
    QPushButton {
        border: 2px solid #5a4a3a;
        border-radius: 12px;
        padding: 12px;
        font-size: 18px;
        font-weight: 600;
        color: #2b241c;
    }
    )";

    // Home Button
    ui->homeButton_2->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton_2->setIconSize(QSize(35,35));

    // Sound Button
    ui->soundButton->setIcon(QIcon(":/imageFiles/SoundIcon.png"));
    ui->soundButton->setIconSize(QSize(45,45));
    ui->soundButton->setProperty("class", "IconButton");
    ui->soundButton->setStyleSheet(sharedCss);

    // Clear Button
    ui->clearButton->setProperty("class", "SwitchButton");
    ui->clearButton->setStyleSheet(pastelRed);

    // Labels
    ui->title->setProperty("class", "LabelInstruction");
    ui->title->setStyleSheet(pastelGreen);
    ui->messageLabel->setProperty("class", "LabelInstruction");
    ui->messageLabel->setStyleSheet(pastelRed);
    ui->morseMessageLabel->setProperty("class", "LabelInstruction");
    ui->morseMessageLabel->setStyleSheet(pastelRed);
    ui->morseEntryLabel->setProperty("class", "LabelInstruction");
    ui->morseEntryLabel->setStyleSheet(pastelPurple);
    ui->entryLabel->setProperty("class", "LabelInstruction");
    ui->entryLabel->setStyleSheet(pastelPurple);

    // Connect calls

    // Buttons
    connect(ui->homeButton_2
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(ui->clearButton
            ,&QPushButton::clicked
            , &simulatorModel
            , &SimulatorModel::clearMessage);

    connect(ui->soundButton
            , &QPushButton::clicked
            , &simulatorModel
            , &SimulatorModel::soundButtonPressed);

    // Spacebar Press
    connect(this
            , &Simulator::shortSpacePress
            , &simulatorModel
            , &SimulatorModel::addDotToCurrentChar);

    connect(this
            , &Simulator::longSpacePress
            , &simulatorModel
            , &SimulatorModel::addDashToCurrentChar);

    // Message sending between boxes
    connect(&simulatorModel,
            &SimulatorModel::setCurrentCharText
            , this
            , [this](QString textToSet) {ui->entry->setPlainText(textToSet);});

    connect(&simulatorModel,
            &SimulatorModel::setCurrentCharMorseText
            , this
            , [this](QString textToSet) {ui->morseEntry->setPlainText(textToSet);});

    connect(&simulatorModel,
            &SimulatorModel::setCurrentMessageText
            , this
            , [this](QString textToSet) {ui->message->setPlainText(textToSet);});

    connect(&simulatorModel,
            &SimulatorModel::setCurrentMessageMorseText
            , this
            , [this](QString textToSet) {ui->morseMessage->setPlainText(textToSet);});

    // Timers
    connect(&pauseTimer
            , &QTimer::timeout
            , &simulatorModel
            , &SimulatorModel::addCurrentCharToMessage);

    connect(&doublePauseTimer
            , &QTimer::timeout
            , &simulatorModel
            , &SimulatorModel::addSpace);


    // Set up the state of the window and variables
    pauseTimer.setTimerType(Qt::PreciseTimer);
    pauseTimer.setInterval(400);
    pauseTimer.setSingleShot(true);
    doublePauseTimer.setTimerType(Qt::PreciseTimer);
    doublePauseTimer.setInterval(900);
    doublePauseTimer.setSingleShot(true);
}

Simulator::~Simulator()
{
    delete ui;
}

void Simulator::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Space && !event->isAutoRepeat()) {
        spacePressDuration.start();
        pauseTimer.stop();
        doublePauseTimer.stop();

        simulatorModel.playSound();
    }
    QWidget::keyPressEvent(event);
}

void Simulator::keyReleaseEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Space && !event->isAutoRepeat()) {
        int elapsedMs = spacePressDuration.elapsed();

        if (elapsedMs < 250)
            emit shortSpacePress();
        else
            emit longSpacePress();

        pauseTimer.start();
        doublePauseTimer.start();

        simulatorModel.stopSound();
    }
    QWidget::keyReleaseEvent(event);
}
