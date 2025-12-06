#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(MorseCodeModel& model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model(model)
    , translatorWindow(model, this)
    , wordSearchWindow(model)
    , learnWindow(model)
    , eyeSpyWindow(model)
    , listenWindow(model)
    , simulatorWindow(model)
    , homepageWindow(model)
    , settingsWindow(model)
{
    ui->setupUi(this);

    qDebug() << "MainWindow model address:" << &model;


    ui->stackedWidget->addWidget(&gameSelectorWindow);
    ui->stackedWidget->addWidget(&homepageWindow);
    ui->stackedWidget->addWidget(&translatorWindow);
    ui->stackedWidget->addWidget(&learnWindow);
    ui->stackedWidget->addWidget(&wordSearchWindow);
    ui->stackedWidget->addWidget(&eyeSpyWindow);
    ui->stackedWidget->addWidget(&listenWindow);
    ui->stackedWidget->addWidget(&simulatorWindow);

    ui->stackedWidget->setCurrentWidget(&homepageWindow);

    connect(&homepageWindow
            , &Homepage::gamesButtonClicked
            , this
            , [this](){
                 ui->stackedWidget->setCurrentWidget(&gameSelectorWindow);
    });

    connect(&homepageWindow
            , &Homepage::translatorButtonClicked
            , this
            , [this](){
                ui->stackedWidget->setCurrentWidget(&translatorWindow);
    });

    connect(&homepageWindow
            , &Homepage::learnButtonClicked
            , this
            , [this](){
                this->learnWindow.reset();
                ui->stackedWidget->setCurrentWidget(&learnWindow);
    });

    connect(&gameSelectorWindow
            , &GameSelector::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);
    });

    connect(&gameSelectorWindow
            , &GameSelector::wordSearchClicked
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&wordSearchWindow);
    });

    connect(&gameSelectorWindow
            , &GameSelector::eyeSpyClicked
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&eyeSpyWindow);
    });

    connect(&gameSelectorWindow
            , &GameSelector::listenClicked
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&listenWindow);
    });

    connect(&gameSelectorWindow
            , &GameSelector::simulatorClicked
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&simulatorWindow);});

    connect(&learnWindow
            , &Learn::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);
    });

    connect(&translatorWindow
            , &Translator::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);
    });

    connect(&translatorWindow
            , &Translator::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);
    });

    connect(&wordSearchWindow
            , &WordSearch::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);
    });

    connect(&eyeSpyWindow
            , &EyeSpy::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);
    });

    connect(&listenWindow
            , &Listen::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);
    });

    connect(&simulatorWindow
            , &Simulator::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);});

    connect(&homepageWindow, &Homepage::openSettingsRequested,
            this, [this]() {
                settingsWindow.exec();
            });


}

MainWindow::~MainWindow()
{
    delete ui;
}
