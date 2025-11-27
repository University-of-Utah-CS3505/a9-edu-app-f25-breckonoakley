#include "wordsearch.h"
#include "ui_wordsearch.h"
#include <QDebug>
#include <qlabel.h>

WordSearch::WordSearch(MorseCodeModel &model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WordSearch)
{
    ui->setupUi(this);
    wordModel = new WordSearchModel(model);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    ui->tableWidget->viewport()->installEventFilter(this);
    ui->tableWidget->hide();

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , &WordSearch::homeButtonLogic);

    connect(ui->startButton
            , &QPushButton::clicked
            , wordModel
            , &WordSearchModel::createWordSearch);

    connect(ui->tableWidget
            , &QTableWidget::cellPressed
            , wordModel
            , &WordSearchModel::cellPressedLogic);

    connect(ui->tableWidget
            , &QTableWidget::cellEntered
            , wordModel
            , &WordSearchModel::cellEnteredLogic);

    connect(wordModel
            , &WordSearchModel::unhighlightCells
            , this
            , &WordSearch::unhighlightCells);

    connect(wordModel
            , &WordSearchModel::highlightCell
            , this
            , &WordSearch::highlightSingleCell);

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

void WordSearch::homeButtonLogic(){
    if(ui->startButton->text() == "Stop"){
        emit ui->startButton->clicked(true);
    }
    emit homeButtonPressed();
}

void WordSearch::displayWordSearch(QVector<QVector<QString>> letterGrid, bool isRunning) {
    if(!isRunning){
        ui->startButton->setText("Start");
        ui->tableWidget->clear();
        ui->tableWidget->hide();

        QLayoutItem *item;
        while((item = ui->gridLayout->takeAt(0)) != 0){
            delete item->widget();
        }

        QLabel *winText = this->findChild<QLabel*>("win");
        if(winText){
            ui->horizontalLayout->removeWidget(winText);
            winText->deleteLater();
        }
        return;
    }
    ui->startButton->setText("Stop");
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
            letter->setTextAlignment(Qt::AlignCenter);
            letter->setBackground(QBrush(QColor("black")));
            ui->tableWidget->setItem(row, col, letter);
        }
    }
}

void WordSearch::displayWordList(QSet<QString> wordList) {
    int row = 0;
    int col = 0;
    for(int i = 0; i < 3; i ++) {
        for(auto word : wordList){
            QLabel *wordLabel = new QLabel(word);
            wordLabel->setObjectName(word);
            ui->gridLayout->addWidget(wordLabel, row, col);

            // QPushButton *button = new QPushButton(word);
            // button->setFixedHeight(50);
            // ui->gridLayout->addWidget(button,row,col);

            col++;
            if (col >= 5) {
                col = 0;
                row++;
            }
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
            cell->setBackground(QBrush(QColor("black")));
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

    QLabel *wordLabel = ui->scrollWidget->findChild<QLabel*>(word);
    if(wordLabel){
        QFont wordFont = wordLabel->font();
        wordFont.setStrikeOut(true);
        wordLabel->setFont(wordFont);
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
