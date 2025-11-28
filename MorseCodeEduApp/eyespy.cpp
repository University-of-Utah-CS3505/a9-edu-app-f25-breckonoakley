#include "eyespy.h"
#include "ui_eyespy.h"

EyeSpy::EyeSpy(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EyeSpy)
{
    ui->setupUi(this);
    eyeSpyModel = new EyeSpyModel(model);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    ui->eyeSpyTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->eyeSpyTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->eyeSpyTable->setSelectionMode(QAbstractItemView::NoSelection);

    for (const QPixmap& image : eyeSpyModel->images()) {
        QTableWidgetItem* item = new QTableWidgetItem();
        item->setIcon(QIcon(image));
        item->setText("");
        ui->eyeSpyTable->setItem(1,1, item);
    }

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , &EyeSpy::homeButtonPressed);

}

EyeSpy::~EyeSpy()
{
    delete ui;
}
