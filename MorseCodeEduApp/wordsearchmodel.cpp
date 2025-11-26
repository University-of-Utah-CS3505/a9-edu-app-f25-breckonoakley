#include "wordsearchmodel.h"

using namespace DIRECTIONENUM;

WordSearchModel::WordSearchModel(MorseCodeModel &model, QObject *parent)
    : QObject{parent}
    , morseModel(model)
{
    connect(&morseModel
            , &MorseCodeModel::displayTranslation
            , this
            , &WordSearchModel::createMorseGrid);
}


void WordSearchModel::createWordSearch(){
    QStringList defaultGrid = {
        "HAPPYA",
        "ZEUNQB",
        "ASLPNC",
        "QBLLYD",
        "ENSZOE",
        "YOUNGF"
    };

    letterGrid.resize(defaultGrid.size());

    for(int row = 0; row < defaultGrid.size(); row++){
        letterGrid[row].resize(defaultGrid[row].size());
        QString rowAsString = defaultGrid[row];
        morseModel.translatorTranslateEnglish(rowAsString);

        for(int col = 0; col < defaultGrid.size(); col++){
            letterGrid[row][col] = defaultGrid[row][col];
        }
    }

    wordList = {"HAPPY", "YOUNG", "PULLS", "HELLO"};
    // emit currentLetterGrid(letterGrid);
    emit currentWordList(wordList);
}

void WordSearchModel::createMorseGrid(QString morseStringRow){
    QVector<QString> row = morseStringRow.split(" ");
    morseGrid.append(row);

    if(morseGrid.size() == letterGrid.size()){
        emit currentLetterGrid(morseGrid);
    }
}

void WordSearchModel::mouseReleaseLogic(){
    mouseClicked = false;
    emit unhighlightCells(currentSelectedCells);
    emit selectedCells(currentSelectedCells);

    QString selectedWord;
    for(auto point : std::as_const(currentSelectedCells)){
        int row = point.x();
        int col = point.y();
        selectedWord += letterGrid[row][col];
    }
    qDebug() << "Word: " << selectedWord;
    if(wordList.contains(selectedWord)){
        emit highlightCorrectWord(currentSelectedCells, selectedWord);
    }
}

void WordSearchModel::cellPressedLogic(int row, int col){
    mouseClicked = true;
    startRow = row;
    startCol = col;

    currentSelectedCells.clear();
    currentSelectedCells.append(QPoint(row,col));
    emit highlightCell(row, col); // Highlights the cell if the user doesn't move the mouse after clicking
}

void WordSearchModel::cellEnteredLogic(int row, int col){
    if(!mouseClicked)
        return;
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
    else{
        return;
    }

    emit unhighlightCells(currentSelectedCells);
    currentSelectedCells.clear();
    currentSelectedCells.append(QPoint(startRow, startCol));
    emit highlightCell(startRow, startCol);

    if(direction == horizontal){
        if(dy > 0){
            for(int i = startCol+1; i <= col; i++){
                currentSelectedCells.append(QPoint(row, i));
                emit highlightCell(row, i);
            }
        }
        else{
            for(int i = startCol-1; i >= col; i--){
                currentSelectedCells.append(QPoint(row, i));
                emit highlightCell(row, i);
            }
        }
    }
    else if(direction == vertical){
        if(dx > 0){
            for(int i = startRow+1; i <= row; i++){
                currentSelectedCells.append(QPoint(i, col));
                emit highlightCell(i, col);
            }
        }
        else{
            for(int i = startRow-1; i >= row; i--){
                currentSelectedCells.append(QPoint(i, col));
                emit highlightCell(i, col);
            }
        }
    }
    else if(direction == diagonal){
        int colIndex = startCol;
        if(dx > 0 && dy > 0){
            for(int i = startRow+1; i <= row; i++){
                colIndex++;
                currentSelectedCells.append(QPoint(i, colIndex));
                emit highlightCell(i, colIndex);
            }
        }
        else if(dx > 0 && dy < 0){
            for(int i = startRow+1; i <= row; i++){
                colIndex--;
                currentSelectedCells.append(QPoint(i, colIndex));
                emit highlightCell(i, colIndex);
            }
        }
        else if(dx < 0 && dy > 0){
            for(int i = startRow-1; i >= row; i--){
                colIndex++;
                currentSelectedCells.append(QPoint(i, colIndex));
                emit highlightCell(i, colIndex);
            }
        }
        else{
            for(int i = startRow-1; i >= row; i--){
                colIndex--;
                currentSelectedCells.append(QPoint(i, colIndex));
                emit highlightCell(i, colIndex);
            }
        }
    }
}
