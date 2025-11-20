#include "translator.h"
#include "ui_translator.h"

Translator::Translator(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Translator)
{
    ui->setupUi(this);

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});
}

Translator::~Translator()
{
    delete ui;
}
