/*
    Team Name: SwoleMates
    Date: 12/6/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Kennis Borrowman
*/
#include "eyespy.h"
#include "ui_eyespy.h"

EyeSpy::EyeSpy(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EyeSpy)
{
    inEnglishTypingMode = false;
    ui->setupUi(this);
    eyeSpyModel = new EyeSpyModel(this);
    scene = new QGraphicsScene(this);
    ui->imageViewer->setScene(scene);
    scene->setSceneRect(0, 0, ui->imageViewer->viewport()->width(), ui->imageViewer->viewport()->height());

    countdownTimer = new QTimer(this);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    ui->translationTextEditor->setMode(inEnglishTypingMode);

    // style for a label
    QString baseLabelStyle =
        "QLabel {"
        "   padding:6px 14px;"
        "   border-radius:8px;"
        "   color:#333;"
        "   font-size:18px;"
        "   font-weight:bold;"
        "}";

    // style for a button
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

    // builds off of baseGameButtonStyle for a green button
    QString pastelGreen =
        "QPushButton { background: #c8f7c5; }"
        "QPushButton:hover { background: #d8f9d6; }"
        "QPushButton:pressed { background: #b3e2b0; }";

    // builds off of baseGameButtonStyle for a blue button
    QString pastelBlue =
        "QPushButton { background: #b3d1ff; }"
        "QPushButton:hover { background: #c6ddff; }"
        "QPushButton:pressed { background: #9bbbea; }";

    // style for the comboBox
    QString comboStyle = R"(
    QComboBox {
        border: 2px solid #5a4a3a;
        border-radius: 12px;
        padding: 8px 12px;
        font-size: 18px;
        font-weight: 600;
        color: #2b241c;
        background: #b3d1ff;
    }

    QComboBox:hover {
        background: #c6ddff;
    }

    QComboBox:pressed,
    QComboBox:drop-down:pressed {
        background: #9bbbea;
    }
    QComboBox::drop-down {
        border: 0px;
        width: 30px;
    }

    QComboBox::down-arrow {
        image: url(":/imageFiles/swap.png");
        width: 20px;
        height: 20px;
    }

)";
    // sets the style for the text box.
    ui->translationTextEditor->setStyleSheet(
        "QPlainTextEdit {"
        "    background: rgba(255, 255, 255, 0.55);"
        "    border: 2px solid #6c5b47;"
        "    border-radius: 10px;"
        "    font-size: 18px;"
        "    padding: 10px;"
        "    color: #2b241c;"
        "}"
        "QPlainTextEdit:focus {"
        "    border: 2px solid #8b7256;"
        "    background: rgba(255, 255, 255, 0.75);"
        "}"
        );
    ui->translationTextEditor->setPlaceholderText("Type here...");

    // setting the style for the timer, mistakes counter, and score counter.
    ui->timer->setStyleSheet(baseLabelStyle + "QLabel { background: #b3d1ff; }");
    ui->scoreCounter->setStyleSheet(baseLabelStyle + "QLabel { background: #c8f7c5; }");
    ui->mistakesCounter->setStyleSheet(baseLabelStyle + "QLabel { background: #ffb3b3; }");

    //setting the style for the start button and comboBox
    ui->startButton->setStyleSheet(baseGameButtonStyle + pastelGreen);
    ui->modeSelectionBox->setStyleSheet(comboStyle);

    // to make the textEditor a MorsePlainTextEdit
    auto connectMorse = [&](MorsePlainTextEdit* editor)
    {
        connect(&model, &MorseCodeModel::morseDotChanged,
                editor, &MorsePlainTextEdit::updateDot);

        connect(&model, &MorseCodeModel::morseDashChanged,
                editor, &MorsePlainTextEdit::updateDash);
    };

    connectMorse(ui->translationTextEditor);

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

    connect(countdownTimer, &QTimer::timeout, this, [=]() {
        remainingSeconds--;

        QTime t(0, 0);
        ui->timer->setText("Time Left: " + t.addSecs(remainingSeconds).toString("mm:ss"));

        // when timer reaches zero
        if (remainingSeconds <= 0) {
            countdownTimer->stop();
            ui->timer->setText("Time Left: 00:00");
            gameOver();
        }
    });

    connect(eyeSpyModel
            , &EyeSpyModel::mistakesUpdated
            , this
            ,[this](int mistakes)
            {
                ui->mistakesCounter->setText("Mistakes: " + QString::number(mistakes));
            });

    connect(eyeSpyModel
            , &EyeSpyModel::scoreUpdated
            , this
            ,[this](int score)
            {
                ui->scoreCounter->setText("Score: " + QString::number(score));
            });

    connect(eyeSpyModel
            , &EyeSpyModel::fail
            , this
            , [this]()
            {
                gameOver();
            });
}

EyeSpy::~EyeSpy()
{
    delete ui;
}

void EyeSpy::toggleStartStop(bool isRunning){
    if(isRunning){
        ui->startButton->setText("Stop");
        ui->scoreCounter->setText("Score: 0");
        ui->translationTextEditor->setReadOnly(false);
        countdownTimer->start(1000);
    }
    else{
        ui->startButton->setText("Start");
        ui->translationTextEditor->setReadOnly(true);
        countdownTimer->stop();
        remainingSeconds = 60;
        ui->timer->setText("Time Left: 01:00");
        ui->mistakesCounter->setText("Mistakes: 0");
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
    eyeSpyModel->handlePeriodEntered(ui->translationTextEditor->toPlainText());
    ui->translationTextEditor->setPlainText("");
}

void EyeSpy::removeItemFromScene(QGraphicsPixmapItem* item){
    scene->removeItem(item);
}

void EyeSpy::gameOver(){
    eyeSpyModel->setIsRunning(false);
    toggleStartStop(false);
    countdownTimer->stop();
    remainingSeconds = 60;
    ui->timer->setText("Time Left: 01:00");
    ui->mistakesCounter->setText("Mistakes: 0");
    clearSceneContents();
}

