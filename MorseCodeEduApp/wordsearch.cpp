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

    ui->tableWidget->viewport()->installEventFilter(this);
    mouseClicked = false;

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(ui->tableWidget
            , &QTableWidget::cellPressed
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
            letter->setBackground(QBrush(QColor("darkGray")));
            ui->tableWidget->setItem(row, col, letter);
        }
    }
}

int startRow;
int startCol;

QVector<QTableWidgetItem*> items;

void WordSearch::mouseReleaseEvent(QMouseEvent *event){
    mouseClicked = false;
    qDebug() << "Mouse Released";
}

void WordSearch::displayCellPressed(int row, int col){
    mouseClicked = true;
    QColor highLightColor = QColor("lightblue");
    resetColors(QColor("darkGray"));
    letters.clear();
    items.clear();

    if(!items.contains(ui->tableWidget->item(row,col))){
        items.push_back(ui->tableWidget->item(row,col));
        highlightCell(row, col, highLightColor);
    }
    startRow = row;
    startCol = col;

}

void WordSearch::displayCellEntered(int row, int col){
    QColor highLightColor = QColor("lightblue");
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

        resetColors(QColor("darkGray"));

        items.clear();
        highlightCell(startRow, startCol, highLightColor);

        if(direction == horizontal){
            if(dy > 0){
                for(int i = startCol+1; i <= col; i++){
                    highlightCell(row, i, highLightColor);
                }
            }
            else{
                for(int i = startCol-1; i >= col; i--){
                    highlightCell(row, i, highLightColor);
                }
            }
        }
        else if(direction == vertical){
            if(dx > 0){
                for(int i = startRow+1; i <= row; i++){
                    highlightCell(i, col, highLightColor);
                }
            }
            else{
                for(int i = startRow-1; i >= row; i--){
                    highlightCell(i, col, highLightColor);
                }
            }
        }
        else if(direction == diagonal){
            int colIndex = startCol;
            if(dx > 0 && dy > 0){
                for(int i = startRow+1; i <= row; i++){
                    colIndex++;
                    highlightCell(i, colIndex, highLightColor);
                }
            }
            else if(dx > 0 && dy < 0){
                for(int i = startRow+1; i <= row; i++){
                    colIndex--;
                    highlightCell(i, colIndex, highLightColor);
                }
            }
            else if(dx < 0 && dy > 0){
                for(int i = startRow-1; i >= row; i--){
                    colIndex++;
                    highlightCell(i, colIndex, highLightColor);
                }
            }
            else{
                for(int i = startRow-1; i >= row; i--){
                    colIndex--;
                    highlightCell(i, colIndex, highLightColor);
                }
            }
        }
    }

}

void WordSearch::resetColors(QColor color){
    for(auto item : std::as_const(items)){
        item->setBackground(QBrush(QColor("darkGray")));
    }
}

void WordSearch::highlightCell(int row, int col, QColor color){
    QTableWidgetItem* letterBox = ui->tableWidget->item(row, col);
    items.push_back(letterBox);
    letterBox->setBackground(QBrush(color));
}

bool WordSearch::eventFilter(QObject *object, QEvent *event){
    if(event->type() == QEvent::MouseButtonRelease){
        if(object == ui->tableWidget->viewport()){
            for(auto item : items){
                letters.push_back(item->text());
            }

            qDebug() << letters;
            mouseClicked = false;
        }
    }
    return false;
}
WordSearch::~WordSearch()
{
    delete ui;
}
