#include "settingswindow.h"
#include "ui_settingswindow.h"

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
}

settingsWindow::~settingsWindow(){
    delete ui;
}

void settingsWindow::onConfigureButtonClicked(){


}


void settingsWindow::onCancelButtonClicked(){
    close();
}

