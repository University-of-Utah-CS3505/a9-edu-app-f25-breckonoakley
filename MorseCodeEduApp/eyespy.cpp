#include "eyespy.h"
#include "ui_eyespy.h"

EyeSpy::EyeSpy(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EyeSpy)
{
    ui->setupUi(this);
    eyeSpyModel = new EyeSpyModel(model);
    scene = new QGraphicsScene(this);
    ui->imageViewer->setScene(scene);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , &EyeSpy::homeButtonPressed);

    connect(ui->startButton
            , &QPushButton::clicked
            , eyeSpyModel
            , &EyeSpyModel::startGame);

    connect(eyeSpyModel,
            &EyeSpyModel::toggleGameStartButton,
            this,
            &EyeSpy::toggleStartStop);

    connect(eyeSpyModel,
            &EyeSpyModel::spawnImage,
            this,
            &EyeSpy::spawnImageInScene);

    connect(eyeSpyModel,
            &EyeSpyModel::clearScene,
            this,
            &EyeSpy::clearSceneContents);

}

EyeSpy::~EyeSpy()
{
    delete ui;
}

void EyeSpy::toggleStartStop(bool isRunning){
    if(isRunning){
        ui->startButton->setText("Stop");
    }
    else{
        ui->startButton->setText("Start");
    }
}

void EyeSpy::spawnImageInScene(const QString& name)
{
    const QPixmap& image = eyeSpyModel->images().value(name);
    QGraphicsPixmapItem* item = new QGraphicsPixmapItem(image);

    int x = QRandomGenerator::global()->bounded(300);
    int y = QRandomGenerator::global()->bounded(300);

    item->setPos(x, y);

    scene->addItem(item);
}

void EyeSpy::clearSceneContents(){
    scene->clear();
}
