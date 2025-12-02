#include "settingswindow.h"
#include "ui_settingswindow.h"

#include <QInputDialog>
#include <QLineEdit>
#include <QDebug>


settingsWindow::settingsWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::settingsWindow){
    ui->setupUi(this);

    this->setModal(true);

    this->setWindowTitle("Settings");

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

}


void settingsWindow::onCancelButtonClicked(){
    close();
}

