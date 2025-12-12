#include "listen.h"
#include "ui_listen.h"

Listen::Listen(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Listen)
{
    ui->setupUi(this);

    listenModel = new ListenModel(this);


    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    ui->soundButton->setIcon(QIcon(":imageFiles/SoundIcon.png"));
    ui->soundButton->setIconSize(QSize(64,64));

    displayQuestion();

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(ui->soundButton
            , &QPushButton::clicked
            , listenModel
            , &ListenModel::soundButtonPressed);

    connect(ui->checkButton
            , &QPushButton::clicked
            , this
            , &Listen::checkAnswer);

    connect(ui->nextButton
            , &QPushButton::clicked
            , this
            , &Listen::nextButtonPressed);

}

void Listen::displayQuestion(){
    listenModel->createWordList();
    listenModel->generateQuestion();
    options = listenModel->getOptions();
    ui->answer1->setText(QString(options[0]));
    ui->answer2->setText(QString(options[1]));
    ui->answer3->setText(QString(options[2]));
    ui->answer4->setText(QString(options[3]));
}

void Listen::checkAnswer(){
    buttonGroup.addButton(ui->answer1, 0);
    buttonGroup.addButton(ui->answer2, 1);
    buttonGroup.addButton(ui->answer3, 2);
    buttonGroup.addButton(ui->answer4, 3);

    if (options[int(buttonGroup.checkedId())] == listenModel->getAnswer()){
        ui->CheckAnswerLabel->setText(QString("Correct"));
    }
    else{
        ui->CheckAnswerLabel->setText(QString("Incorrect"));
    }
}

Listen::~Listen()
{
    delete ui;
}
