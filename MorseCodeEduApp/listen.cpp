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

    buttonGroup.addButton(ui->answer1, 0);
    buttonGroup.addButton(ui->answer2, 1);
    buttonGroup.addButton(ui->answer3, 2);
    buttonGroup.addButton(ui->answer4, 3);

    buttonGroup.setExclusive(false);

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
            , &Listen::nextQuestion);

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
    if (options[int(buttonGroup.checkedId())] == listenModel->getAnswer()){
        ui->CheckAnswerLabel->setText(QString("Correct"));
    }
    else{
        ui->CheckAnswerLabel->setText(QString("Incorrect"));
    }
    ui->answer1->setEnabled(false);
    ui->answer2->setEnabled(false);
    ui->answer3->setEnabled(false);
    ui->answer4->setEnabled(false);
}

void Listen::nextQuestion(){
    ui->answer1->setEnabled(true);
    ui->answer2->setEnabled(true);
    ui->answer3->setEnabled(true);
    ui->answer4->setEnabled(true);
    displayQuestion();
}

Listen::~Listen()
{
    delete ui;
}
