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
}

GameSelector::~GameSelector()
{
    delete ui;
}
