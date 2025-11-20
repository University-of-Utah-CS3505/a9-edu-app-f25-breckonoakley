#include "gameselector.h"
#include "ui_gameselector.h"

GameSelector::GameSelector(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::GameSelector)
{
    ui->setupUi(this);
}

GameSelector::~GameSelector()
{
    delete ui;
}
