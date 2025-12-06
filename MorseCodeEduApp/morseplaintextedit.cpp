#include "morseplaintextedit.h"

MorsePlainTextEdit::MorsePlainTextEdit(QWidget *parent)
    : QPlainTextEdit(parent)
{
}

void MorsePlainTextEdit::setMode(bool englishMode)
{
    inEnglishMode = englishMode;
    qDebug() << "inEnglishTypingMode =" << englishMode;
}

void MorsePlainTextEdit::updateDot(QChar dot)
{
    dotChar = dot.toUpper();
    qDebug() << "dotChar updated to" << dotChar;
}

void MorsePlainTextEdit::updateDash(QChar dash)
{
    dashChar = dash.toUpper();
    qDebug() << "dashChar updated to" << dashChar;
}


void MorsePlainTextEdit::keyPressEvent(QKeyEvent *event){
    if (isReadOnly()) {
        event->ignore();
        return;
    }
    if (event->key() == Qt::Key_Backspace || event->key() == Qt::Key_Delete){

        qDebug() << "english mode =" << inEnglishMode;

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

            if (!before.isEmpty())
            {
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

        // Handle Character
        if (c.isLetter() || c == dotChar || c == dashChar)
        {
            QString upperChar = QString(c).toUpper();

            insertPlainText(upperChar);  // Inserts A–Z, ".", "-"

            if (inEnglishMode)
            {
                // Send ONLY the typed English char (already uppercase)
                emit letterKeyPressedEnglish(upperChar);
            }
            else
            {
                // Send ONLY the typed Morse character ('.' or '-')
                // emit letterKeyPressedMorse(upperChar);
            }

            return;
        }
        // ignore everything else
        return;
    }

    // Non-text navigation keys
    QPlainTextEdit::keyPressEvent(event);

    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    c.clearSelection();
    setTextCursor(c);
}

void MorsePlainTextEdit::mousePressEvent(QMouseEvent *event)
{
    QPlainTextEdit::mousePressEvent(event);

    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    c.clearSelection();
    setTextCursor(c);
}

void MorsePlainTextEdit::mouseMoveEvent(QMouseEvent *event)
{
    // Ignore selecting text
    QPlainTextEdit::mouseMoveEvent(event);

    // Always force cursor to end with NO selection
    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    c.clearSelection();
    setTextCursor(c);
}

void MorsePlainTextEdit::mouseDoubleClickEvent(QMouseEvent *event)
{
    // Call base class just to maintain normal event flow
    QPlainTextEdit::mouseDoubleClickEvent(event);

    // Force cursor to end and clear any selection
    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    c.clearSelection();
    setTextCursor(c);
}
