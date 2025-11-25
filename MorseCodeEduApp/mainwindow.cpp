#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(MorseCodeModel& model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model(model)
    , translatorWindow(model)
{
    ui->setupUi(this);
    ui->stackedWidget->addWidget(&gameSelectorWindow);
    ui->stackedWidget->addWidget(&homepageWindow);
    ui->stackedWidget->addWidget(&translatorWindow);
    ui->stackedWidget->addWidget(&learnWindow);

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
                ui->stackedWidget->setCurrentWidget(&learnWindow);
            });

    connect(&gameSelectorWindow
            , &GameSelector::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);});

    connect(&learnWindow
            , &Learn::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);});

    connect(&translatorWindow
            , &Translator::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);});

    connect(&translatorWindow
            , &Translator::homeButtonPressed
            , this
            , [this](){ui->stackedWidget->setCurrentWidget(&homepageWindow);});
}

MainWindow::~MainWindow()
{
    delete ui;
}
