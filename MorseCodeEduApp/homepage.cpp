#include "homepage.h"
#include "ui_homepage.h"

Homepage::Homepage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Homepage)
{
    ui->setupUi(this);

    ui->settingsButton->setIcon(QIcon(":/imageFiles/settingsIcon.png"));
    ui->settingsButton->setIconSize(QSize(35,35));

    connect(ui->learnButton
            , &QPushButton::clicked
            , this
            , &Homepage::learnButtonClicked);

    connect(ui->translatorButton
            , &QPushButton::clicked
            , this
            , &Homepage::translatorButtonClicked);

    connect(ui->gamesButton
            , &QPushButton::clicked
            , this
            , &Homepage::gamesButtonClicked);
}

Homepage::~Homepage()
{
    delete ui;
}
