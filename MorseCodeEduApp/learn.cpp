#include "learn.h"
#include "ui_learn.h"

Learn::Learn(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Learn)
{
    ui->setupUi(this);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});
}

Learn::~Learn()
{
    delete ui;
}
