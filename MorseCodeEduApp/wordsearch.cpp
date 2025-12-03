#include "wordsearch.h"
#include "ui_wordsearch.h"
#include <QDebug>
#include <qlabel.h>

WordSearch::WordSearch(MorseCodeModel &model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WordSearch)
{
    ui->setupUi(this);
    wordModel = new WordSearchModel(this);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    ui->tableWidget->hide();

    ui->normalMode->click();

    connect(ui->homeButton
            , &QPushButton::clicked
            , wordModel
            , &WordSearchModel::homeButtonLogic);

    connect(ui->startButton
            , &QPushButton::clicked
            , wordModel
            , &WordSearchModel::createWordSearch);

    connect(ui->comboBox
            , &QComboBox::currentTextChanged
            , wordModel
            , &WordSearchModel::changeSearchType);

    connect(ui->normalMode
            , &QRadioButton::clicked
            , wordModel
            , &WordSearchModel::setNormalMode);

    connect(ui->hardMode
            , &QRadioButton::clicked
            , wordModel
            , &WordSearchModel::setHardMode);

    connect(ui->tableWidget
            , &QTableWidget::cellPressed
            , wordModel
            , &WordSearchModel::cellPressedLogic);

    connect(ui->tableWidget
            , &QTableWidget::cellEntered
            , wordModel
            , &WordSearchModel::cellEnteredLogic);

    connect(this
            , &WordSearch::soundButtonClicked
            , wordModel
            , &WordSearchModel::readSoundButton);

    connect(wordModel
            , &WordSearchModel::closeGame
            , this
            , &WordSearch::closeGame);

    connect(wordModel
            , &WordSearchModel::unhighlightCells
            , this
            , &WordSearch::unhighlightCells);

    connect(wordModel
            , &WordSearchModel::highlightCell
            , this
            , &WordSearch::highlightSingleCell);

    connect(wordModel
            , &WordSearchModel::crossOutWordList
            , this
            , &WordSearch::crossOutWordList);

    connect(wordModel
            , &WordSearchModel::currentLetterGrid
            , this
            , &WordSearch::displayWordSearch);

    connect(wordModel
            , &WordSearchModel::currentWordList
            , this
            , &WordSearch::displayWordList);

    connect(wordModel
            , &WordSearchModel::highlightCorrectWord
            , this
            , &WordSearch::highlightCorrectWord);

    connect(wordModel
            , &WordSearchModel::userHasWon
            , this
            , &WordSearch::displayWinScreen);

}

void WordSearch::closeGame(){
    ui->tableWidget->hide();
    ui->startButton->setText("Start");
    ui->comboBox->setEnabled(true);
    ui->difficultyWidget->show();

    QLabel *winText = this->findChild<QLabel*>("win");
    if(winText){
        ui->horizontalLayout->removeWidget(winText);
        winText->deleteLater();
    }

    QLayoutItem *item;
    while((item = ui->gridLayout->takeAt(0)) != 0){
        delete item->widget();
    }

    emit homeButtonPressed();
}

void WordSearch::displayWordSearch(QVector<QVector<QString>> letterGrid, bool isRunning) {
    if(!isRunning){
        ui->startButton->setText("Start");
        ui->comboBox->setEnabled(true);
        ui->difficultyWidget->show();

        ui->tableWidget->setEnabled(false);
        ui->tableWidget->viewport()->removeEventFilter(this); // disable mouseRelease as it isn't disabled when calling setEnabled(false)
        return;
    }

    // Only remove the win message when user starts a new game
    QLabel *winText = this->findChild<QLabel*>("win");
    if(winText){
        ui->horizontalLayout->removeWidget(winText);
        winText->deleteLater();
    }

    ui->startButton->setText("Stop");
    ui->comboBox->setEnabled(false);
    ui->difficultyWidget->hide();

    ui->tableWidget->viewport()->installEventFilter(this);
    ui->tableWidget->setEnabled(true);
    ui->tableWidget->show();
    ui->tableWidget->setRowCount(letterGrid.size());
    ui->tableWidget->setColumnCount(letterGrid.size());
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    for (int row = 0; row < letterGrid.size(); row++){
        for(int col = 0; col < letterGrid.size(); col++){
            QTableWidgetItem* letter = new QTableWidgetItem;
            QString letterText = letterGrid[row][col];
            letter->setText(letterText);

            QFont font = letter->font();
            font.setPointSize(16);
            letter->setFont(font);

            letter->setTextAlignment(Qt::AlignCenter);
            letter->setBackground(QBrush());
            ui->tableWidget->setItem(row, col, letter);
        }
    }
}

void WordSearch::displayWordList(QSet<QString> wordList, bool isMorseMode, bool isRunning) {
    if(!isRunning){
        for(const QString &word : wordList){
            QPushButton *wordButton = ui->scrollWidget->findChild<QPushButton*>(word);
            if(wordButton){
                wordButton->setText(word);
            }
        }
        return;
    }

    // Clears word list
    QLayoutItem *item;
    while((item = ui->gridLayout->takeAt(0)) != 0){
        delete item->widget();
    }

    int row = 0;
    int col = 0;
    for(const QString &word : wordList){
        if(isMorseMode){
            QLabel *wordLabel = new QLabel(word);
            wordLabel->setObjectName(word);
            ui->gridLayout->addWidget(wordLabel, row, col);
        }
        else{
            // TODO: Make the buttons play sound when clicked
            QPushButton *wordButton = new QPushButton();
            wordButton->setFixedHeight(50);
            wordButton->setObjectName(word);
            ui->gridLayout->addWidget(wordButton,row,col);

            connect(wordButton
                    , &QPushButton::clicked
                    , this
                    , [this, word](){
                        emit soundButtonClicked(word);
                    });
        }
        col++;
        if (col >= 5) {
            col = 0;
            row++;
        }
    }
}

void WordSearch::unhighlightCells(QVector<QPoint> cells){
    for(auto point : cells){
        int row = point.x();
        int col = point.y();
        QTableWidgetItem* cell = ui->tableWidget->item(row, col);

        bool isCorrect = cell->data(Qt::UserRole).toBool();
        if(isCorrect){
            cell->setBackground(QBrush(QColor("green")));
        }
        else{
            cell->setBackground(QBrush());
        }
    }
}

void WordSearch::highlightCorrectWord(QVector<QPoint> cells, QString word){
    for(auto point : cells){
        int row = point.x();
        int col = point.y();
        QTableWidgetItem* cell = ui->tableWidget->item(row, col);

        cell->setData(Qt::UserRole, true); // Assigns a boolean to the backend of the cell

        cell->setBackground(QBrush(QColor("green")));
        QFont gridFont = cell->font();
        gridFont.setBold(true);
        cell->setFont(gridFont);
    }
}

void WordSearch::crossOutWordList(QString word, bool isMorseMode){
    if(isMorseMode){
        QLabel *wordLabel = ui->scrollWidget->findChild<QLabel*>(word);
        if(wordLabel){
            QFont wordFont = wordLabel->font();
            wordFont.setStrikeOut(true);
            wordLabel->setFont(wordFont);
        }
    }
    else{
        QPushButton *wordButton = ui->scrollWidget->findChild<QPushButton*>(word);
        if(wordButton){
            wordButton->setStyleSheet(QString("QPushButton {background-color: green;} "
                                              "QPushButton:hover {background-color: rgb(50,200,50);}"
                                              "QPushButton:pressed {background-color: rgb(25,125,25);}"));
            wordButton->setText(word);
        }

    }
}
void WordSearch::highlightSingleCell(int row, int col){
    ui->tableWidget->item(row, col)->setBackground(QBrush(QColor("darkCyan")));
}

bool WordSearch::eventFilter(QObject *object, QEvent *event){
    if(event->type() == QEvent::MouseButtonRelease){
        if(object == ui->tableWidget->viewport()){
            wordModel->mouseReleaseLogic();
        }
    }
    return false;
}

void WordSearch::displayWinScreen(){
    QLabel *winText = new QLabel("You Win");
    winText->setObjectName("win");
    ui->horizontalLayout->addWidget(winText);
}

WordSearch::~WordSearch()
{
    delete ui;
}
