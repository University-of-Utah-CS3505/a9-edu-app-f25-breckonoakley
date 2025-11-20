#include "translator.h"
#include "ui_translator.h"

Translator::Translator(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Translator)
{
    ui->setupUi(this);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});
}

Translator::~Translator()
{
    delete ui;
}
