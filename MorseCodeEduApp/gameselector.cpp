#include "gameselector.h"
#include "ui_gameselector.h"

GameSelector::GameSelector(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::GameSelector)
{
    ui->setupUi(this);

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});
}

GameSelector::~GameSelector()
{
    delete ui;
}
