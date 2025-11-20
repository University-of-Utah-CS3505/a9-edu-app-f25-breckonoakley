#include "learn.h"
#include "ui_learn.h"

Learn::Learn(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Learn)
{
    ui->setupUi(this);

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});
}

Learn::~Learn()
{
    delete ui;
}
