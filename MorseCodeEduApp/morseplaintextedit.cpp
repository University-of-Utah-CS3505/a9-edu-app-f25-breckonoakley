/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Breckon Oakley
*/
#include "morseplaintextedit.h"

MorsePlainTextEdit::MorsePlainTextEdit(QWidget *parent)
    : QPlainTextEdit(parent)
{
}

void MorsePlainTextEdit::setMode(bool englishMode){
    inEnglishMode = englishMode;
}

void MorsePlainTextEdit::updateDot(QChar dot){
    dotKey = dot;
}

void MorsePlainTextEdit::updateDash(QChar dash){
    dashKey = dash;
}


void MorsePlainTextEdit::keyPressEvent(QKeyEvent *event){
    if (isReadOnly()) {
        event->ignore();
        return;
    }
    if (event->key() == Qt::Key_Backspace || event->key() == Qt::Key_Delete){

        // handle delete of English Char
        if (inEnglishMode){
            // 1. Perform the actual deletion
            QPlainTextEdit::keyPressEvent(event);

            // 2. Now get the UPDATED text
            QString updatedText = this->toPlainText();

            qDebug() << "emit deletePressedEnglish" << inEnglishMode;

            // 3. Emit the updated text
            emit deletePressedEnglish(updatedText);

            return;
        }
        // handle delete of Morse Char
        else{
            QString before = this->toPlainText();
            QString deletedText;

            if (!before.isEmpty()){
                // last character before deletion
                deletedText = QString(before.back());
            }
            else{
                deletedText = "";
            }

            // now perform the actual deletion
            QPlainTextEdit::keyPressEvent(event);

            // emit DELETED CHARACTER ONLY
            emit deletePressedMorse(deletedText);

            return;
        }
    }

    QString text = event->text();

    if (!text.isEmpty())
    {
        QChar c = text.at(0);

        if (c == ' ') {
            // Handle english space
            if (inEnglishMode){
                insertPlainText(" ");
                emit englishSpacePressed();
                emit letterKeyPressedEnglish(this->toPlainText());
                return;
            }
            // Handle morse space
            else{
                QString text = this->toPlainText();

                // Check for triple space BEFORE inserting another space
                if (text.endsWith("   ")) {
                    insertPlainText(" ");
                    emit threeSpacesPressed();
                    return;
                }
                else if (text.endsWith("  ")){
                    insertPlainText(" ");
                    emit twoSpacesPressed();
                    return;
                }
                else{
                    insertPlainText(" ");
                    emit spacePressed();
                    // emit letterKeyPressedMorse(this->toPlainText());
                    return;
                }
            }
        }

        // Handle Char
        if (inEnglishMode){
            // English: letters AND numbers
            if (c.isLetter() || c.isDigit()) {
                QString out = c.isLetter()
                ? QString(c).toUpper()
                : QString(c);

                insertPlainText(out);
                emit letterKeyPressedEnglish(out);
            }
            return;
        }
        else{
            // Morse mode
            if (c == dotKey){
                insertPlainText(QString(dotSymbol));
                emit letterKeyPressedMorse(QString(dotSymbol));
                return;
            }
            if (c == dashKey){
                insertPlainText(QString(dashSymbol));
                emit letterKeyPressedMorse(QString(dashSymbol));
                return;
            }
            // reject everything else
            return;
        }
    }

    // Non-text navigation keys
    QPlainTextEdit::keyPressEvent(event);

    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    c.clearSelection();
    setTextCursor(c);
}

void MorsePlainTextEdit::mousePressEvent(QMouseEvent *event){
    QPlainTextEdit::mousePressEvent(event);

    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    c.clearSelection();
    setTextCursor(c);
}

void MorsePlainTextEdit::mouseMoveEvent(QMouseEvent *event){
    // Ignore selecting text
    QPlainTextEdit::mouseMoveEvent(event);

    // Always force cursor to end with NO selection
    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    c.clearSelection();
    setTextCursor(c);
}

void MorsePlainTextEdit::mouseDoubleClickEvent(QMouseEvent *event){
    // Call base class just to maintain normal event flow
    QPlainTextEdit::mouseDoubleClickEvent(event);

    // Force cursor to end and clear any selection
    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    c.clearSelection();
    setTextCursor(c);
}
