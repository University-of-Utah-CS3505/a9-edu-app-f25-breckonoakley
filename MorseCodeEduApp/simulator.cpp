#include "simulator.h"
#include "ui_simulator.h"

Simulator::Simulator(MorseCodeModel& model, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Simulator)
    , model(model)
{
    ui->setupUi(this);

    ui->homeButton_2->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton_2->setIconSize(QSize(35,35));

    connect(ui->homeButton_2
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});
}

Simulator::~Simulator()
{
    delete ui;
}
