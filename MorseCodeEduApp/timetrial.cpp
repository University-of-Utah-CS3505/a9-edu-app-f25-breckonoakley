#include "timetrial.h"
#include "ui_timetrial.h"

TimeTrial::TimeTrial(MorseCodeModel& model, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TimeTrial)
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

TimeTrial::~TimeTrial()
{
    delete ui;
}
