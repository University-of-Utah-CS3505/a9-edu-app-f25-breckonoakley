/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Quang Nguyen
*/

#ifndef WORDSEARCHMODEL_H
#define WORDSEARCHMODEL_H

#include <QObject>
#include <morsecodemodel.h>
#include <qcolor.h>
#include <qtablewidget.h>

///
/// Enum that determines which direction the user's mouse is relative to their where they first clicked the button
///
namespace DIRECTIONENUM {
    enum Direction{none, horizontalRight, horizontalLeft, verticalUp, verticalDown
                , diagonalUpRight, diagonalUpLeft, diagonalDownRight, diagonalDownLeft};
}

///
/// \brief The WordSearchModel class that holds all logic for the wordSearch. It inherits from MorseCodeModel to assist
///        in translating english words to their morse variant
///
class WordSearchModel : public MorseCodeModel
{
    Q_OBJECT

public:
    ///
    /// \brief WordSearchModel Constructor that creates the model
    /// \param parent is the parent object
    ///
    explicit WordSearchModel(QObject *parent = nullptr);

private:
    bool isRunning;
    bool isMorseMode;
    bool mouseClicked;
    int startRow;
    int startCol;
    int gridSize;
    int maxWordSize;
    int wordCount;

    QSet<QString> foundWords;
    QVector<QVector<QString>> letterGrid;
    QVector<QVector<QString>> morseGrid;
    QSet<QString> wordList;
    QList<QString> fileWordList;
    QVector<QPoint> currentSelectedCells;

    ///
    /// \brief fillEmptyCells Fills up the the empty cells with random letters after the words were placed on the grid
    ///
    void fillEmptyCells();

    ///
    /// \brief createFileWordList Reads from a .txt to create the word bank that our wordSearch uses
    ///
    void createFileWordList();

    ///
    /// \brief randomizeWordList Picks out random words from the FileWordList
    ///
    void randomizeWordList();

    ///
    /// \brief placeWord Places words on the wordSearch grid. If the word isn't placeable after 500 attempts it will return false
    /// \param word is the word to be placed
    /// \return True if the word was placed sucessfully, false if total attemps to place the word exceeded 500 attempts
    ///
    bool placeWord(QString word);

    ///
    /// \brief canPlaceWord Helper method for placeWord that checks if a word can be placed based on a random starting position and a random direction to expand from
    /// \param word is the word that's being tested
    /// \param randRow is the row we're starting from
    /// \param randCol is the col we're starting from
    /// \param randDir is the direction we're expanding towards
    /// \return True if it's possble, false otherwise
    ///
    bool canPlaceWord(QString word, int randRow, int randCol, DIRECTIONENUM::Direction randDir);

    ///
    /// \brief isWithinGrid Checks whether the given coordinate is within the boundaries of our current grid
    /// \param row is the row we're checking
    /// \param col is the col we're checking
    /// \return True if it's within the grid, false otherwise
    ///
    bool isWithinGrid(int row, int col);

    ///
    /// \brief findGridCoordinate Computes the grid coordinates by "traveling" from the starting position, using the offset and direction
    /// \param startRow is the row we're starting from
    /// \param startCol is the column we're starting from
    /// \param offset is how far away we're traveling from the start position
    /// \param dir is the direction we're going in
    /// \return a QPoint in the format of (row, col)
    ///
    QPoint findGridCoordinate(int startRow, int startCol, int offset, DIRECTIONENUM::Direction dir);

    ///
    /// \brief determineUserDirection Determines which direction the user's mouse is moving based on their current and starting mouse position
    /// \param dx is the change in their x direction
    /// \param dy is the change in their y direction
    /// \return
    ///
    DIRECTIONENUM::Direction determineUserDirection(int dx, int dy);

signals:
    void userHasWon(QString word);
    void closeGame();
    void highlightCell(int row, int col);
    void unhighlightCells(QVector<QPoint> cells);
    void incorrectWord(QVector<QPoint> cells);
    void highlightCorrectWord(QVector<QPoint> cells);
    void crossOutWordList(QString word, bool isMorseMode);
    void currentLetterGrid(QVector<QVector<QString>> letterGrid, bool isRunning);
    void currentWordList(QSet<QString> wordList, bool isMorseMode, bool isRunning);
    void playDotSound();
    void playDashSound();

public slots:
    ///
    /// \brief cellPressedLogic Assigns the startRow and startCol private variables and sends a signal to the UI to highlight this cell
    /// \param row is the row we're assigning to startRow
    /// \param col is the col we're assigning to startCol
    ///
    void cellPressedLogic(int row, int col);

    ///
    /// \brief cellEnteredLogic
    /// \param row is the current row we've entered
    /// \param col is the current col we've entered
    ///
    void cellEnteredLogic(int row, int col);

    ///
    /// \brief mouseReleaseLogic Checks if the currentSelected cells make up a word in the wordList and emits the corresponding signal(right/wrong word).
    ///        Also verifies if we've completed the wordSearch and sends a "win" signal to the UI.
    ///
    void mouseReleaseLogic();

    ///
    /// \brief createWordSearch Creates the wordSearch to be sent to the UI. Depending on the mode it'll send a grid of morse letters or a grid of english letters
    ///
    void createWordSearch();
    ///
    /// \brief createMorseGrid Creates the grid of morse letters. Due to how the morseModel translates it's best to extract a row in the english grid
    ///        and pass it as a string.
    /// \param morseStringRow is a string that contains the letters from an entire row in the grid of english letters
    ///
    void createMorseGrid(QString morseStringRow);

    ///
    /// \brief changeGameMode Changes whether to send the UI a morse or an english letter grid and other logic that involves that change
    /// \param gameMode is the name of the gameMode
    ///
    void changeGameMode(QString gameMode);

    ///
    /// \brief resetModel Resets the model back to its initialization state
    ///
    void resetModel();

    ///
    /// \brief setNormalMode Sets the difficulty to normal, this changes gridSize to be 7, wordCount to be 5 and maxWordSize to be 7
    ///
    void setNormalMode();

    ///
    /// \brief setHardMode Sets the difficulty to hard, this changes the gridSize to be 10, wordCount to be 10 and maxWordSize to be 10
    ///
    void setHardMode();

    ///
    /// \brief readSoundButton Translates the word into morse and tells the UI to play sounds corresponding to its spelling
    /// \param word is the word where it's morse spelling will be played
    ///
    void readSoundButton(QString word);
};

#endif // WORDSEARCHMODEL_H
