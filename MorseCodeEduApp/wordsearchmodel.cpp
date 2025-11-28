#include "wordsearchmodel.h"
#include <QFile>
#include <QTimer>

using namespace DIRECTIONENUM;
using namespace DIFFICULTYENUM;

WordSearchModel::WordSearchModel(MorseCodeModel& model, QObject *parent)
    : MorseCodeModel(parent)
{
    isRunning = false;
    isMorseMode = true;
    difficulty = normal;
    createFileWordList();
}


void WordSearchModel::createWordSearch(){
    isRunning = !isRunning;

    if(!isRunning){
        emit currentLetterGrid(letterGrid, isRunning);
        emit currentWordList(wordList, isMorseMode, isRunning);
        return;
    }

    foundWords.clear();
    letterGrid.clear();
    morseGrid.clear();

    randomizeWordList();
    emit currentWordList(wordList, isMorseMode, isRunning);

    switch(difficulty){
        case(normal):
            gridSize = 7;
            break;
        case(hard):
            gridSize = 13;
            break;
    }

    letterGrid.resize(gridSize);
    for(int row = 0; row < gridSize; row++){
        letterGrid[row].resize(gridSize);
    }

    for(QString word : wordList){
        placeWord(word);
    }

    fillEmptyCells();

    if(isMorseMode){
        for(int row = 0; row < gridSize; row++){
            QString rowAsString;
            for(int col = 0; col < gridSize; col++){
                rowAsString += letterGrid[row][col];
            }
            createMorseGrid(rowAsString);
        }
        // emit currentLetterGrid(letterGrid, isRunning); // REMOVE WHEN FINISHED. I CAN'T READ MORSE
    }
    else{
        emit currentLetterGrid(letterGrid, isRunning);
    }
}

void WordSearchModel::placeWord(QString word){
    bool successfullyPlaced = false;

    while(!successfullyPlaced){
        int randRow = std::rand() % gridSize;
        int randCol = std::rand() % gridSize;
        Direction randDir = Direction(std::rand() % 8 + 1); // +1 is so we don't get none as a direction
        if (canPlaceWord(word, randRow, randCol, randDir)) {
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

bool WordSearchModel::canPlaceWord(QString word, int randRow, int randCol, Direction randDir){
    for(int i = 0; i < word.length(); i++){
        QPoint coord = findGridCoordinate(randRow, randCol, i, randDir);
        int row = coord.x();
        int col = coord.y();

        if(row >= gridSize || col >= gridSize || row < 0 || col < 0 || !letterGrid[row][col].isEmpty()){
            return false;
        }
    }
    return true;
}

QPoint WordSearchModel::findGridCoordinate(int row, int col, int offset, Direction dir){
    switch (dir) {
        case horizontalRight:
            col += offset;
            break;
        case horizontalLeft:
            col -= offset;
            break;
        case verticalUp:
            row -= offset;
            break;
        case verticalDown:
            row += offset;
            break;
        case diagonalUpRight:
            row -= offset;
            col += offset;
            break;
        case diagonalUpLeft:
            row -= offset;
            col -= offset;
            break;
        case diagonalDownRight:
            row += offset;
            col += offset;
            break;
        case diagonalDownLeft:
            row += offset;
            col -= offset;
            break;
        default:
            break;
    }
    return QPoint(row, col);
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

void WordSearchModel::createMorseGrid(QString rowAsString){
    QString morseString = this->translateEnglishTextToMorseText(rowAsString);
    QVector<QString> row = morseString.split(" ");
    morseGrid.append(row);

    if(morseGrid.size() == letterGrid.size()){
        emit currentLetterGrid(morseGrid, isRunning);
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
        foundWords.insert(selectedWord);
        emit highlightCorrectWord(currentSelectedCells, selectedWord);
        emit crossOutWordList(selectedWord, isMorseMode);

        if(foundWords.size() == wordList.size()){
            createWordSearch(); // Used to update isRunning, shouldn't run anything besides modify UI.
            emit userHasWon();
        }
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
    int dx = col - startCol;
    int dy = row - startRow;

    Direction direction = determineUserDirection(dx, dy);

    // Allows the UI to "remember" the last valid line the user has drawn if they do an illegal move
    if(direction == none && startRow != row){
        return;
    }

    emit unhighlightCells(currentSelectedCells);
    currentSelectedCells.clear();
    currentSelectedCells.append(QPoint(startRow, startCol));
    emit highlightCell(startRow, startCol);

    int colIndex;
    switch(direction) {
    case horizontalRight:
        for(int i = startCol+1; i <= col; i++){
            currentSelectedCells.append(QPoint(row, i));
            emit highlightCell(row, i);
        }
        break;
    case horizontalLeft:
        for(int i = startCol-1; i >= col; i--){
            currentSelectedCells.append(QPoint(row, i));
            emit highlightCell(row, i);
        }
        break;
    case verticalDown:
        for(int i = startRow+1; i <= row; i++){
            currentSelectedCells.append(QPoint(i, col));
            emit highlightCell(i, col);
        }
        break;
    case verticalUp:
        for(int i = startRow-1; i >= row; i--){
            currentSelectedCells.append(QPoint(i, col));
            emit highlightCell(i, col);
        }
        break;
    case diagonalUpRight:
        colIndex = startCol;
        for(int i = startRow+1; i <= row; i++){
            colIndex++;
            currentSelectedCells.append(QPoint(i, colIndex));
            emit highlightCell(i, colIndex);
        }
        break;
    case diagonalUpLeft:
        colIndex = startCol;
        for(int i = startRow+1; i <= row; i++){
            colIndex--;
            currentSelectedCells.append(QPoint(i, colIndex));
            emit highlightCell(i, colIndex);
        }
        break;
    case diagonalDownRight:
        colIndex = startCol;
        for(int i = startRow-1; i >= row; i--){
            colIndex++;
            currentSelectedCells.append(QPoint(i, colIndex));
            emit highlightCell(i, colIndex);
        }
        break;
    case diagonalDownLeft:
        colIndex = startCol;
        for(int i = startRow-1; i >= row; i--){
            colIndex--;
            currentSelectedCells.append(QPoint(i, colIndex));
            emit highlightCell(i, colIndex);
        }
        break;
    default:
        break;
    }
}

Direction WordSearchModel::determineUserDirection(int dx, int dy){
    if(dy == 0 && dx != 0) {
        if(dx > 0) {
            return horizontalRight;
        } else {
            return horizontalLeft;
        }
    }
    else if(dx == 0 && dy != 0) {
        if(dy > 0) {
            return verticalDown;
        } else {
            return verticalUp;
        }
    }
    // absolute value is used to determine if it's a perfectly straight diagonal
    else if(abs(dx) == abs(dy)) {
        if(dx > 0 && dy > 0) {
            return diagonalUpRight;
        }
        else if(dx > 0 && dy < 0) {
            return diagonalDownRight;
        }
        else if(dx < 0 && dy > 0) {
            return diagonalUpLeft;
        }
        else if(dx < 0 && dy < 0) {
            return diagonalDownLeft;
        }
    }
    return none;
}

void WordSearchModel::changeSearchType(QString option){
    if(option == "Morse Word Search")
        isMorseMode = true;
    else{
        isMorseMode = false;
    }
}

void WordSearchModel::homeButtonLogic(){
    isRunning = false;
    emit closeGame();
}

void WordSearchModel::createFileWordList(){
    QStringList filePaths = {
        ":/textFiles/MediumWords.txt",
        ":/textFiles/HardWords.txt"
    };

    for(QString filePath : filePaths){
        QFile file(filePath);
        QTextStream in(&file);

        if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
            fileWordList = {"HAPPY", "YOUNG", "PULLS", "HELLO"};
            return;
        }

        while(!in.atEnd()){
            QString line = in.readLine();
            fileWordList.append(line);
        }
    }
}

void WordSearchModel::randomizeWordList(){
    int wordCount;
    int maxWordSize;
    switch(difficulty){
        case normal:
            maxWordSize = 7;
            wordCount = 3;
            break;
        case hard:
            maxWordSize = 10;
            wordCount = 6;
            break;
    }

    wordList.clear();
    while(wordList.size() != wordCount){
        QString word = fileWordList.at(std::rand() % fileWordList.size());
        if(word.size() < maxWordSize){
            wordList.insert(word);
        }
    }
}

void WordSearchModel::setNormalMode(){
    difficulty = normal;
}

void WordSearchModel::setHardMode(){
    difficulty = hard;
}

void WordSearchModel::readSoundButton(QString word){
    qDebug() << "Button Pressed: " << word;
    QString morseVersion = this->translateEnglishTextToMorseText(word);
    qDebug() << "Morse Variant: " << morseVersion;

    // Referencing this website for timings: https://www.codebug.org.uk/learn/step/541/morse-code-timing-rules/
    // Dot = 1 unit
    // Dash = 3 unit
    // Space between symbols within a letter = 1 unit
    // Space between letters = 3 unit
    // Space between words = 7 unit
    int delay = 0;
    int timeUnit = 300;
    for (QChar c : morseVersion) {
        if (c == '.') {
            QTimer::singleShot(delay, this, [this](){
                emit playDotSound();
            });

            delay += timeUnit;
            delay += timeUnit;
        }
        else if (c == '-') {
            QTimer::singleShot(delay, this, [this](){
                emit playDashSound();
            });

            delay += timeUnit * 3;
            delay += timeUnit;
        }
        else if (c == ' '){
            delay -= timeUnit; // Removes the extra time from symbol gap since this is a letter gap
            delay += timeUnit * 3;
        }
    }
}
