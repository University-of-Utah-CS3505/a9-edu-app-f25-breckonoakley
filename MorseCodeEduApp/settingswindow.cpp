#include "settingswindow.h"
#include "ui_settingswindow.h"

#include <QInputDialog>
#include <QLineEdit>
#include <QDebug>


settingsWindow::settingsWindow(MorseCodeModel& model,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::settingsWindow)
    , model(model)
{
    ui->setupUi(this);

    qDebug() << "SettingsWindow model address:" << &model;



    this->setModal(true);

    this->setWindowTitle("Settings");

    // Default values
    ui->dotKeyEdit->setText(".");
    ui->dashKeyEdit->setText("-");

    // Limit input to 1 character
    ui->dotKeyEdit->setMaxLength(1);
    ui->dashKeyEdit->setMaxLength(1);

    // this->setStyleSheet(
    //     "QDialog {"
    //     "    background: #f5f2eb;"
    //     "}"
    // );

    connect(ui->cancelButton
            , &QPushButton::clicked
            , this
            , &settingsWindow::onCancelButtonClicked);

    connect(ui->configureButton
            , &QPushButton::clicked
            , this
            , &settingsWindow::onConfigureButtonClicked);
}

settingsWindow::~settingsWindow(){
    delete ui;
}

void settingsWindow::onConfigureButtonClicked(){
    QString dotText = ui->dotKeyEdit->text();
    QString dashText = ui->dashKeyEdit->text();

    if (!dotText.isEmpty())
        model.setMorseDot(dotText[0]);

    if (!dashText.isEmpty())
        model.setMorseDash(dashText[0]);

    close();
}


void settingsWindow::onCancelButtonClicked(){
    close();
}

