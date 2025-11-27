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
    letterGrid.clear();
    morseGrid.clear();

    QStringList defaultGrid = {
        "HAPPYA",
        "ZEUNQB",
        "ASLPNC",
        "QBLLYD",
        "ENSZOE",
        "YOUNGF"
    };

    wordList = {"HAPPY", "YOUNG", "PULLS", "HELLO"};
    int size = 6;

    letterGrid.resize(size);

    for(int row = 0; row < size; row++){
        letterGrid[row].resize(size);
    }

    for(auto word : wordList){
        placeWord(word, size);
    }

    fillEmptyCells();

    for(int row = 0; row < size; row++){
        QString rowAsString;
        for(int col = 0; col < size; col++){
            rowAsString += letterGrid[row][col];
        }
        // morseModel.translatorTranslateEnglish(rowAsString);
    }

    emit currentLetterGrid(letterGrid);
    emit currentWordList(wordList);
}

void WordSearchModel::placeWord(QString word, int size){
    bool successfullyPlaced = false;

    while(!successfullyPlaced){
        int randRow = std::rand() % size;
        int randCol = std::rand() % size;
        Direction randDir = horizontal;

        if (canPlaceWord(word, size, randRow, randCol, randDir)) {
            for(int i = 0; i < word.length(); i++){
                QPoint coord = findGridCoordinate(randRow, randCol, i, randDir);

                int row = coord.x();
                int col = coord.y();
                letterGrid[row][col] = QString(word[i]);
            }
            successfullyPlaced = true;
        }
    }
}

bool WordSearchModel::canPlaceWord(QString word, int size, int randRow, int randCol, Direction randDir){
    for(int i = 0; i < word.length(); i++){
        QPoint coord = findGridCoordinate(randRow, randCol, i, randDir);
        int row = coord.x();
        int col = coord.y();

        if(row >= size || col >=size || !letterGrid[row][col].isEmpty()){
            return false;
        }
    }
    return true;
}

QPoint WordSearchModel::findGridCoordinate(int startRow, int startCol, int offset, DIRECTIONENUM::Direction dir){
    switch (dir) {
        case horizontal:
            startCol += offset;
            break;
        case vertical:
            break;
        case diagonal:
            break;
        default:
            break;
    }

    return QPoint(startRow, startCol);
}

void WordSearchModel::fillEmptyCells(){
    for(int row = 0; row < letterGrid.size(); row++){
        for(int col = 0; col < letterGrid.size(); col ++){
            if(letterGrid[row][col].isEmpty()){
                char randomLetter = 'A' + (std::rand() % 26);
                letterGrid[row][col] = QString(randomLetter);
            }
        }

    }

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
