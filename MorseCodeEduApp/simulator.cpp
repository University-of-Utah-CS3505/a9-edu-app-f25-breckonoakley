#include "simulator.h"
#include "ui_simulator.h"
#include "styleloader.h"
#include <iostream> //TODO: DELETE

Simulator::Simulator(MorseCodeModel& model, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Simulator)
    // , model(model)
    , simulatorModel(model)
{
    // Set up the UI
    ui->setupUi(this);

    // Loaded css for .qss in resource files
    QString sharedCss = loadStyle(":/styleFiles/styles.qss");

    // Home Button
    ui->homeButton_2->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton_2->setIconSize(QSize(35,35));

    // Sound Button
    ui->soundButton->setIcon(QIcon(":/imageFiles/SoundIcon.png"));
    ui->soundButton->setIconSize(QSize(45,45));
    ui->soundButton->setProperty("class", "IconButton");
    ui->soundButton->setStyleSheet(sharedCss);

    // Connect calls
    connect(ui->homeButton_2
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(this
            , &Simulator::shortSpacePress
            , &simulatorModel
            , &SimulatorModel::addDotToCurrentChar);

    connect(this
            , &Simulator::longSpacePress
            , &simulatorModel
            , &SimulatorModel::addDashToCurrentChar);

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

    connect(ui->clearButton
            ,&QPushButton::clicked
            , &simulatorModel
            , &SimulatorModel::clearMessage);

    connect(&pauseTimer
            , &QTimer::timeout
            , &simulatorModel
            , &SimulatorModel::addCurrentCharToMessage);

    connect(&doublePauseTimer
            , &QTimer::timeout
            , &simulatorModel
            , &SimulatorModel::addSpace);

    connect(ui->soundButton
            , &QPushButton::clicked
            , &simulatorModel
            , &SimulatorModel::soundButtonPressed);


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
        std::cout << "Space pressed" << std::endl; // TODO: DELETE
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
        if (elapsedMs < 250) {
            emit shortSpacePress();
        }
        else {
            emit longSpacePress();
        }
        pauseTimer.start();
        doublePauseTimer.start();

        simulatorModel.stopSound();
    }
    QWidget::keyReleaseEvent(event);
}
