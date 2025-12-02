#include "gameselector.h"
#include "ui_gameselector.h"

GameSelector::GameSelector(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::GameSelector)
{
    ui->setupUi(this);

    this->setStyleSheet(
        "QWidget#GameSelector {"
        "    background: #f5f2eb;"       // same clean beige as Homepage
        "}"
        "QWidget#GameSelector QWidget {"
        "    background: transparent;"
        "}"
        );

    // Main layout spacing
    ui->verticalLayout->setContentsMargins(20, 20, 20, 20);
    ui->verticalLayout->setSpacing(20);


    ui->homeButton->setFlat(true);
    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35, 35));

    ui->homeButton->setStyleSheet(
        "QPushButton {"
        "    background: transparent;"
        "    border: none;"
        "}"
        "QPushButton:hover {"
        "    background: rgba(0,0,0,0.12);"
        "    border-radius: 8px;"
        "}"
        );


    // ---- Base button style (same for all) ----
    QString baseGameButtonStyle = R"(
    QPushButton {
        border: 2px solid #5a4a3a;
        border-radius: 12px;
        padding: 12px;
        font-size: 18px;
        font-weight: 600;
        color: #2b241c;
    }
)";

    // ---- Pastel variations (Qt-safe) ----
    QString pastelRed =
        "QPushButton { background: #ffb3b3; }"
        "QPushButton:hover { background: #ffc6c6; }"
        "QPushButton:pressed { background: #e69d9d; }";

    QString pastelBlue =
        "QPushButton { background: #b3d1ff; }"
        "QPushButton:hover { background: #c6ddff; }"
        "QPushButton:pressed { background: #9bbbea; }";

    QString pastelGreen =
        "QPushButton { background: #c8f7c5; }"
        "QPushButton:hover { background: #d8f9d6; }"
        "QPushButton:pressed { background: #b3e2b0; }";

    QString pastelPurple =
        "QPushButton { background: #e2c8ff; }"
        "QPushButton:hover { background: #ecd8ff; }"
        "QPushButton:pressed { background: #cdb0e6; }";


    // Apply individual colors
    ui->wordSearchButton->setStyleSheet(baseGameButtonStyle + pastelRed);
    ui->listenButton->setStyleSheet(baseGameButtonStyle + pastelBlue);
    ui->timeTrialButton->setStyleSheet(baseGameButtonStyle + pastelGreen);
    ui->eyeSpyButton->setStyleSheet(baseGameButtonStyle + pastelPurple);

    // Apply text and icons
    ui->eyeSpyButton->setText("Eye Spy");
    ui->eyeSpyButton->setIcon(QIcon(":/imageFiles/eye.png"));
    ui->eyeSpyButton->setIconSize(QSize(30,30));

    ui->listenButton->setText("Listening");
    ui->listenButton->setIcon(QIcon(":/imageFiles/ear.png"));
    ui->listenButton->setIconSize(QSize(30,30));

    ui->timeTrialButton->setText("Time Trial");
    ui->timeTrialButton->setIcon(QIcon(":/imageFiles/timer.png"));
    ui->timeTrialButton->setIconSize(QSize(30,30));

    ui->wordSearchButton->setText("Word Search");
    ui->wordSearchButton->setIcon(QIcon(":/imageFiles/search.png"));
    ui->wordSearchButton->setIconSize(QSize(30,30));





    ui->gridLayout_2->setVerticalSpacing(20);
    ui->gridLayout_2->setHorizontalSpacing(20);
    ui->gridLayout_2->setContentsMargins(10, 10, 10, 10);

    ui->horizontalLayout->setContentsMargins(0, 0, 0, 0);
    ui->horizontalLayout->setSpacing(0);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(ui->eyeSpyButton
            , &QPushButton::clicked
            , this
            , &GameSelector::eyeSpyClicked);

    connect(ui->listenButton
            , &QPushButton::clicked
            , this
            , &GameSelector::listenClicked);

    connect(ui->wordSearchButton
            , &QPushButton::clicked
            , this
            , &GameSelector::wordSearchClicked);

    connect(ui->timeTrialButton
            , &QPushButton::clicked
            , this
            , &GameSelector::timeTrialClicked);
}

GameSelector::~GameSelector()
{
    delete ui;
}
