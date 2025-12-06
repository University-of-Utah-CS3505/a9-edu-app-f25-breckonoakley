#include "eyespy.h"
#include "ui_eyespy.h"

EyeSpy::EyeSpy(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EyeSpy)
{
    inEnglishTypingMode = false;
    ui->setupUi(this);
    eyeSpyModel = new EyeSpyModel();
    scene = new QGraphicsScene(this);
    ui->imageViewer->setScene(scene);
    scene->setSceneRect(0, 0, ui->imageViewer->viewport()->width(), ui->imageViewer->viewport()->height());

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    ui->translationTextEditor->setMode(inEnglishTypingMode);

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

    QString pastelGreen =
        "QPushButton { background: #c8f7c5; }"
        "QPushButton:hover { background: #d8f9d6; }"
        "QPushButton:pressed { background: #b3e2b0; }";

    ui->startButton->setStyleSheet(baseGameButtonStyle + pastelGreen);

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

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::twoSpacesPressed
            , this
            , &EyeSpy::handleThreeSpacesPressed);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::englishSpacePressed
            , this
            , &EyeSpy::handleThreeSpacesPressed);

    connect(eyeSpyModel
            ,&EyeSpyModel::removeItem
            , this
            , &EyeSpy::removeItemFromScene);

    connect(ui->modeSelectionBox,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            [this](int index)
            {
                bool english = (index == 1);

                ui->translationTextEditor->setMode(english);
                eyeSpyModel->setMorseMode(!english);
            });

}

EyeSpy::~EyeSpy()
{
    delete ui;
}

void EyeSpy::toggleStartStop(bool isRunning){
    if(isRunning){
        ui->startButton->setText("Stop");
        ui->translationTextEditor->setReadOnly(false);
    }
    else{
        ui->startButton->setText("Start");
        ui->translationTextEditor->setReadOnly(false);
    }
}

void EyeSpy::spawnImageInScene(QString& name)
{
    const QPixmap& image = eyeSpyModel->getImages().value(name);
    QGraphicsPixmapItem* item = new QGraphicsPixmapItem(image);

    QRectF rect = scene->sceneRect();

    const qreal scale = 0.3;
    qreal imgW = image.width() * scale;
    qreal imgH = image.height() * scale;

    qreal x = QRandomGenerator::global()->bounded(rect.width()  - imgW);
    qreal y = QRandomGenerator::global()->bounded(rect.height() - imgH);

    item->setScale(scale);
    item->setPos(x, y);

    scene->addItem(item);
    eyeSpyModel->addImageItemToMap(name, item);
}

void EyeSpy::clearSceneContents(){
    scene->clear();
}

void EyeSpy::handleThreeSpacesPressed(){
    qDebug() << "three spaces pressed";
    eyeSpyModel->handlePeriodEntered(ui->translationTextEditor->toPlainText());
    ui->translationTextEditor->setPlainText("");
}

void EyeSpy::removeItemFromScene(QGraphicsPixmapItem* item){
    scene->removeItem(item);
}

