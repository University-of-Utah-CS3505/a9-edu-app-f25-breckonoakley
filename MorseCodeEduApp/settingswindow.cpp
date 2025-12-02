#include "settingswindow.h"
#include "ui_settingswindow.h"

settingsWindow::settingsWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::settingsWindow)
{
    ui->setupUi(this);

    this->setModal(true);

    this->setWindowTitle("Settings");

    this->setStyleSheet(
        "QDialog {"
        "    background: #f5f2eb;"
        "}"
    );
}

settingsWindow::~settingsWindow()
{
    delete ui;
}
