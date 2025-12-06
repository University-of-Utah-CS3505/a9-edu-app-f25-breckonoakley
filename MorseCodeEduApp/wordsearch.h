/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Quang Nguyen
*/
#ifndef WORDSEARCH_H
#define WORDSEARCH_H

#include <QWidget>
#include <qtablewidget.h>
#include <morsecodemodel.h>
#include <wordsearchmodel.h>

namespace Ui {
class WordSearch;
}

///
/// \brief The WordSearch class that holds the UI elements. Sends signals to the model when user interacts with the word search
///        WordSearch has two distinct modes to be played in. One is a normal wordSearch where the user is given a list of strings
///        and has to find the morse letters on the grid. The other mode instead of strings uses buttons that playbacks a word in morse
///        when clicked by the user and the user has to find the corresponding english letters on the grid.
///
class WordSearch : public QWidget
{
    Q_OBJECT

public:
    ///
    /// \brief WordSearch constructor that creates both the UI and the model
    /// \param model is a reference of the morseCodelModel P
    /// \param parent is the Parent Widget
    ///
    explicit WordSearch(MorseCodeModel& model, QWidget *parent = nullptr);
    ~WordSearch();

private:
    Ui::WordSearch *ui;
    WordSearchModel *wordModel;

protected:
    ///
    /// \brief eventFilter is used so the wordSearch table knows when the mouse is released
    /// \param object is the wordSearch Table
    /// \param event is the MouseRelease
    /// \return True is mouse is released, false otherwise
    ///
    bool eventFilter(QObject *object, QEvent *event) override;

signals:
    void homeButtonPressed();
    void mouseRelease();
    void soundButtonClicked(QString word);

public slots:
    ///
    /// \brief closeGame Resets the UI to how it was originally initialized. Called when the homeButton is pressed
    ///
    void closeGame();

    ///
    /// \brief displayWinScreen Shows the user the win screen page.
    /// \param word is used to find how long to wait/stall for the highlight animation to finish before displaying
    ///
    void displayWinScreen(QString word);

    ///
    /// \brief unhighlightCells Resets highlighted cells to their original color, if the cell belonged to
    ///        a found word reset it back to the color that's used to highlight correct words(green in this case)
    /// \param cells that need to be restored
    ///
    void unhighlightCells(QVector<QPoint> cells);

    ///
    /// \brief highlightSingleCell Highlights a single cell at a time to give users feedback as they drag their mouse
    /// \param row is the row to highlight in the table
    /// \param col is the col to highlight in the cable
    ///
    void highlightSingleCell(int row, int col);

    ///
    /// \brief displayWordSearch Fills out the table with letters/morseLetters or resets the wordSearch table if it isn't running
    /// \param letterGrid is a 2D array containing the letters
    /// \param isRunning used to determine whether to display the wordSearch or not
    ///
    void displayWordSearch(QVector<QVector<QString>> letterGrid, bool isRunning);

    ///
    /// \brief displayWordList Fills the wordList with the current words or buttons that playback sound if the user clicks on them.
    ///        Also clears the word if the game isn't running
    /// \param wordList is the list of words to find in the wordSearch
    /// \param isMorseMode is used to determine whether to dislpay strings of buttons
    /// \param isRunning used to determine whether to display the wordList or not
    ///
    void displayWordList(QSet<QString> wordList, bool isMorseMode, bool isRunning);

    ///
    /// \brief highlightCorrectWord Highlights the cells that contain the word from the wordList.
    /// \param cells are the letters on the table that create the words
    ///
    void highlightCorrectWord(QVector<QPoint> cells);

    ///
    /// \brief crossOutWordList Crosses out words that the user has found or changes the button that corresponds to the word to green
    /// \param word is the word the user has found
    /// \param isMorseMode is used to determine whether to cross out a string or change the color of the button
    ///
    void crossOutWordList(QString word, bool isMorseMode);

    ///
    /// \brief shakeCells Shakes the cells left to right on the grid
    /// \param cells are the cells to shake
    ///
    void shakeCells(QVector<QPoint> cells);
};

#endif // WORDSEARCH_H
