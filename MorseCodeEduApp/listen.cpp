#include "listen.h"
#include "ui_listen.h"

Listen::Listen(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Listen)
{
    ui->setupUi(this);

    listenModel = new ListenModel(model);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    ui->playAudioButton->setIcon(QIcon(":imageFiles/SoundIcon.png"));
    ui->playAudioButton->setIconSize(QSize(35, 35));

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});
}

Listen::~Listen()
{
    delete ui;
}
