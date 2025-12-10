#include "homepage.h"
#include "ui_homepage.h"
#include <QFile>
#include "styleloader.h"

Homepage::Homepage(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent),
    ui(new Ui::Homepage)
{
    ui->setupUi(this);

    QString sharedCss = loadStyle(":/styleFiles/styles.qss");

    ui->centralHBox->setProperty("class", "TitleBox");
    ui->mainLabel->setProperty("class", "TitleMain");
    ui->centralHBox->setStyleSheet(sharedCss);

    // ---- Pastel color blocks with hover + pressed ----
    QString pastelRed =
        "QPushButton { background: #ffb3b3; }"
        "QPushButton:hover { background: #ffc6c6; }"
        "QPushButton:pressed { background: #e69d9d; }";

    QString pastelBlue =
        "QPushButton { background: #b3d1ff; }"
        "QPushButton:hover { background: #c6ddff; }"
        "QPushButton:pressed { background: #9bbbea; }";

    QString pastelYellow =
        "QPushButton { background: #fff2b3; }"
        "QPushButton:hover { background: #fff6c6; }"
        "QPushButton:pressed { background: #e6dba0; }";

    // --- Buttons ---
    ui->learnButton->setProperty("class", "generalButton");
    ui->translatorButton->setProperty("class", "generalButton");
    ui->gamesButton->setProperty("class", "generalButton");

    ui->learnButton->setStyleSheet(sharedCss + pastelRed);
    ui->translatorButton->setStyleSheet(sharedCss + pastelYellow);
    ui->gamesButton->setStyleSheet(sharedCss + pastelBlue);

    // --- Settings Button ---
    ui->settingsButton->setProperty("class", "IconButton");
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

    connect(ui->settingsButton
            , &QPushButton::clicked
            , this
            , &Homepage::settingsButtonClicked);
}

Homepage::~Homepage()
{
    delete ui;
}

void Homepage::settingsButtonClicked(){
    emit openSettingsRequested();
}
