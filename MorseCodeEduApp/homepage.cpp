#include "homepage.h"
#include "ui_homepage.h"

Homepage::Homepage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Homepage)
{
    ui->setupUi(this);

    //-------------------------------------------------------------
    // A. Clean Soft Background + Transparency
    //-------------------------------------------------------------
    this->setStyleSheet(
        // Main page background
        "QWidget#Homepage {"
        "    background: #f5f2eb;"        // soft modern beige
        "}"
        // All child widgets transparent unless styled
        "QWidget#Homepage QWidget {"
        "    background: transparent;"
        "}"
        );

    // Soft spacing for main vertical layout
    ui->verticalLayout->setContentsMargins(20, 20, 20, 20);
    ui->verticalLayout->setSpacing(20);


    //-------------------------------------------------------------
    // B. Title Label (name: label)
    //-------------------------------------------------------------
    ui->label->setStyleSheet(
        "QLabel {"
        "    font-family: 'Georgia';"
        "    font-size: 36px;"
        "    font-weight: bold;"
        "    letter-spacing: 1px;"
        "    color: #3a2816;"
        "    background: rgba(255, 255, 255, 0.35);"
        "    border: 3px solid #6d543a;"
        "    border-radius: 12px;"
        "    padding: 12px 24px;"
        "    qproperty-alignment: AlignCenter;"
        "}"
        );


    //-------------------------------------------------------------
    // C. Main Buttons (learnButton, translatorButton, gamesButton)
    //-------------------------------------------------------------
    QString mainButtonStyle = R"(
    QPushButton {
        background: rgba(255, 255, 255, 0.55);
        border: 2px solid #5a4a3a;
        border-radius: 12px;
        padding: 12px 18px;
        font-size: 20px;
        font-weight: 600;
        color: #2b241c;
    }
    QPushButton:hover {
        background: rgba(255, 255, 255, 0.75);
    }
    QPushButton:pressed {
        background: rgba(255, 255, 255, 0.90);
    }
)";

    ui->learnButton->setStyleSheet(mainButtonStyle);
    ui->translatorButton->setStyleSheet(mainButtonStyle);
    ui->gamesButton->setStyleSheet(mainButtonStyle);


    //-------------------------------------------------------------
    // D. Settings Button (icon-only top-left)
    //-------------------------------------------------------------
    ui->settingsButton->setFlat(true);
    ui->settingsButton->setStyleSheet(
        "QPushButton {"
        "    background: transparent;"
        "    border: none;"
        "}"
        "QPushButton:hover {"
        "    background: rgba(0,0,0,0.12);"
        "    border-radius: 8px;"
        "}"
        );
    ui->settingsButton->setIcon(QIcon(":/imageFiles/settingsIcon.png"));
    ui->settingsButton->setIconSize(QSize(35,35));


    //-------------------------------------------------------------
    // E. Layout Polish
    //-------------------------------------------------------------
    ui->horizontalLayout->setContentsMargins(0, 0, 0, 0);
    ui->horizontalLayout_2->setSpacing(15);
    ui->horizontalLayout_2->setContentsMargins(0, 0, 0, 0);

    ui->verticalLayout_2->setSpacing(10);
    ui->verticalLayout_2->setContentsMargins(0, 0, 0, 0);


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
