/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Breckon Oakley
*/
#ifndef MORSEPLAINTEXTEDIT_H
#define MORSEPLAINTEXTEDIT_H

#include <QPlainTextEdit>
#include <QKeyEvent>
#include "morsecodemodel.h"

///
/// \brief The MorsePlainTextEdit class
///        A custom QPlainTextEdit used for Morse and English input.
///        Supports dynamic dot/dash keys, controlled input modes,
///        and emits signals for translation logic.
///
class MorsePlainTextEdit : public QPlainTextEdit
{
    Q_OBJECT
public:
    ///
    /// \brief MorsePlainTextEdit the constructor for the MPTE, does not need reference
    ///        to the model
    /// \param parent referece to the parent
    ///
    explicit MorsePlainTextEdit(QWidget *parent = nullptr);

    ///
    /// \brief setMode set the mode to be typing in english or morse
    /// \param englishMode true if in english, false if in morse
    ///
    void setMode(bool englishMode);

    ///
    /// \brief updateDot update the key binding for the dot key
    /// \param dot the new key configuration
    ///
    void updateDot(QChar dot);

    ///
    /// \brief updateDash update the key binding for the dash key
    /// \param dash the new key configuration
    ///
    void updateDash(QChar dash);

private:
    bool inEnglishMode;

    // Keys the user presses
    QChar dotKey = '.';
    QChar dashKey = '-';

    // The actual Morse symbols printed
    const QChar dotSymbol = '.';
    const QChar dashSymbol = '-';


protected:
    ///
    /// \brief Handles all keyboard input for the MorsePlainTextEdit.
    ///        Intercepts typing to enforce English/Morse modes, emits translation
    ///        signals, and prevents invalid characters.
    ///
    void keyPressEvent(QKeyEvent *event) override;

    ///
    /// \brief Forces cursor to the end on mouse press.
    ///        Prevents the user from clicking elsewhere or selecting text.
    ///
    void mousePressEvent(QMouseEvent *event) override;

    ///
    /// \brief Disables text selection while dragging.
    ///        Always moves the cursor back to the end of the document.
    ///
    void mouseMoveEvent(QMouseEvent *event) override;

    ///
    /// \brief Overrides double-click behavior.
    ///        Ensures no text can be selected and cursor stays at the end.
    ///
    void mouseDoubleClickEvent(QMouseEvent *event) override;

signals:
    // Delete Signals
    void deletePressedEnglish(const QString& text);
    void deletePressedMorse(const QString& text);

    // Letter or Space pressed signals
    void englishSpacePressed();
    void spacePressedEnglish(const QString& text);
    void spacePressedMorse(const QString& text);
    void threeSpacesPressed();
    void twoSpacesPressed();
    void spacePressed();
    void letterKeyPressedEnglish(const QString& text);
    void letterKeyPressedMorse(const QString& text);

};

#endif // MORSEPLAINTEXTEDIT_H

