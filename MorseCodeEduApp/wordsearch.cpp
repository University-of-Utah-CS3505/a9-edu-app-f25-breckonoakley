#include "wordsearch.h"
#include "ui_wordsearch.h"
#include <QDebug>

using namespace DIRECTIONENUM;

WordSearch::WordSearch(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WordSearch)
{
    ui->setupUi(this);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    mouseClicked = false;

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(ui->tableWidget
            , &QTableWidget::cellClicked
            , this
            , [this](int row, int col){emit cellPressed(row, col);});

    connect(ui->tableWidget
            , &QTableWidget::cellEntered
            , this
            , [this](int row, int col){emit cellEntered(row, col);});

    connect(this
            , &WordSearch::cellPressed
            , this
            , &WordSearch::displayCellPressed);

    connect(this
            , &WordSearch::cellEntered
            , this
            , &WordSearch::displayCellEntered);

    QStringList wordSearch = {
        "HAPPY",
        "ZEUNQ",
        "ASLPN",
        "QBLLY",
        "ENSZO"
    };

    for (int row = 0; row < wordSearch.size(); row++){
        for(int col = 0; col < wordSearch.size(); col++){
            QTableWidgetItem *letter = new QTableWidgetItem;
            letter->setText(QString(wordSearch[row][col]));
            letter->setTextAlignment(Qt::AlignCenter);

            ui->tableWidget->setItem(row, col, letter);
        }
    }
}

int startRow = 0;
int startCol = 0;
Direction currentDirection = none;

QVector<QTableWidgetItem*> items;

void WordSearch::mouseReleaseEvent(QMouseEvent *event){
    mouseClicked = false;
    qDebug() << "Mouse Released";
}

void WordSearch::displayCellPressed(int row, int col){
    mouseClicked = !mouseClicked;
    if(mouseClicked){
        letters.clear();
        items.clear();

        if(!items.contains(ui->tableWidget->item(row,col))){
            items.push_back(ui->tableWidget->item(row,col));
        }
        startRow = row;
        startCol = col;
        currentDirection = none;
    }
    else{
        for(auto item : items){
            letters.push_back(item->text());
        }
        qDebug() << letters;
    }
    qDebug() << "Cell Pressed: Row " << row << " Col " << col;
}

void WordSearch::displayCellEntered(int row, int col){
    if(mouseClicked){
        int dx = row - startRow;
        int dy = col - startCol;

        Direction direction;

        if(dx == 0 && dy != 0){
            direction = horizontal;
        }
        else if(dy == 0 && dx != 0){
            direction = vertical;
        }
        else if(abs(dx) == abs(dy)){
            direction = diagonal;
        }
        else
            return;

        if(currentDirection == none){
            currentDirection = direction;
        }

        if(currentDirection != none && currentDirection != direction){
            items.clear();
            items.push_back(ui->tableWidget->item(startRow,startCol));
            if(direction == horizontal){
                if(dy > 0){
                    for(int i = startRow+1; i < col; i++){
                        items.push_back(ui->tableWidget->item(row,i));
                    }
                }
                else{
                    for(int i = startRow-1; i >= 0; i--){
                        items.push_back(ui->tableWidget->item(row,i));
                    }
                }
            }
            else if(direction == vertical){
                if(dx > 0){
                    for(int i = startCol+1; i < row; i++){
                        items.push_back(ui->tableWidget->item(i,col));
                    }
                }
                else{
                    for(int i = startCol-1; i >= 0; i--){
                        items.push_back(ui->tableWidget->item(i,col));
                    }
                }
            }
            else if(direction == diagonal){
                if(dx > 0){
                    for(int i = startRow+1; i < row; i++){
                        items.push_back(ui->tableWidget->item(i,i));
                    }
                }
                else{
                    for(int i = startRow-1; i >= 0; i--){
                        items.push_back(ui->tableWidget->item(i,i));
                    }
                }
            }
            currentDirection = direction;
        }



        if(!items.contains(ui->tableWidget->item(row,col))){
            items.push_back(ui->tableWidget->item(row,col));
        }
    }

}
WordSearch::~WordSearch()
{
    delete ui;
}
