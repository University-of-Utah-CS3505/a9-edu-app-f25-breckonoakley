#include "gameselector.h"
#include "ui_gameselector.h"

GameSelector::GameSelector(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::GameSelector)
{
    ui->setupUi(this);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(ui->eyeSpyButton
            , &QPushButton::clicked
            , this
            , &GameSelector::eyeSpyClicked);

    connect(ui->listenButton
            , &QPushButton::clicked
            , this
            , &GameSelector::listenClicked);

    connect(ui->wordSearchButton
            , &QPushButton::clicked
            , this
            , &GameSelector::wordSearchClicked);

    connect(ui->timeTrialButton
            , &QPushButton::clicked
            , this
            , &GameSelector::timeTrialClicked);
}

GameSelector::~GameSelector()
{
    delete ui;
}
