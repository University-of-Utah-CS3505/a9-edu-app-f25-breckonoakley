#include "wordsearch.h"
#include "ui_wordsearch.h"
#include <QDebug>

using namespace DIRECTIONENUM2;

WordSearch::WordSearch(MorseCodeModel &model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WordSearch)
{
    ui->setupUi(this);
    wordModel = new WordSearchModel(model);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    ui->tableWidget->viewport()->installEventFilter(this);

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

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
            , &WordSearchModel::highlightCorrectWord
            , this
            , &WordSearch::highlightCorrectWord);

}

void WordSearch::displayWordSearch(QStringList letterGrid) {
    ui->tableWidget->setRowCount(letterGrid.size());
    ui->tableWidget->setColumnCount(letterGrid.size());
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    for (int row = 0; row < letterGrid.size(); row++){
        for(int col = 0; col < letterGrid.size(); col++){
            QTableWidgetItem *letter = new QTableWidgetItem;
            letter->setText(QString(letterGrid[row][col]));
            letter->setTextAlignment(Qt::AlignCenter);
            letter->setBackground(QBrush(QColor("darkGray")));
            ui->tableWidget->setItem(row, col, letter);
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
            cell->setBackground(QBrush(QColor("darkGray")));
        }
    }
}

void WordSearch::highlightCorrectWord(QVector<QPoint> cells){
    for(auto point : cells){
        int row = point.x();
        int col = point.y();
        QTableWidgetItem* cell = ui->tableWidget->item(row, col);

        cell->setData(Qt::UserRole, true); // Assigns a boolean to the backend of the cell

        cell->setBackground(QBrush(QColor("green")));
        QFont font = cell->font();
        font.setBold(true);
        cell->setFont(font);
    }
}

void WordSearch::highlightSingleCell(int row, int col){
    ui->tableWidget->item(row, col)->setBackground(QBrush(QColor("lightblue")));
}

bool WordSearch::eventFilter(QObject *object, QEvent *event){
    if(event->type() == QEvent::MouseButtonRelease){
        if(object == ui->tableWidget->viewport()){
            wordModel->mouseReleaseLogic();
        }
    }
    return false;
}
WordSearch::~WordSearch()
{
    delete ui;
}
