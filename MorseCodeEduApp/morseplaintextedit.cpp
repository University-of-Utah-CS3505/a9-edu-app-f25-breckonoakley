#include "morseplaintextedit.h"

MorsePlainTextEdit::MorsePlainTextEdit(QWidget *parent)
    : QPlainTextEdit(parent)
{
}

void MorsePlainTextEdit::keyPressEvent(QKeyEvent *event){
    if (event->key() == Qt::Key_Backspace || event->key() == Qt::Key_Delete){

        // handle delete of English Char
        if (mode){

            // 1. Perform the actual deletion
            QPlainTextEdit::keyPressEvent(event);

            // 2. Now get the UPDATED text
            QString updatedText = this->toPlainText();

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

            // emit DELETED CHARACTER ONLY
            emit deletePressedMorse(deletedText);

            // now perform the actual deletion
            QPlainTextEdit::keyPressEvent(event);

            return;
        }
    }

    QString text = event->text();

    if (!text.isEmpty())
    {
        QChar c = text.at(0);

        if (c == ' ') {
            // Handle english space
            if (mode){
                insertPlainText(" ");
                QString text = this->toPlainText();
                emit spacePressedEnglish(text);
                return;
            }
            // Handle morse space
            else{
                QString text = this->toPlainText();

                // Check for triple space BEFORE inserting another space
                if (text.endsWith("  ")) {
                    emit threeSpacesPressed();
                    return;
                }
                else if (text.endsWith(" ")){
                    emit twoSpacesPressed();
                    return;
                }
                else{
                    emit spacePressed();
                    insertPlainText(" ");
                    return;
                }
            }
        }

        // Handle Character
        if (c.isLetter()) {
            insertPlainText(QString(c).toUpper());
            emit letterKeyPressed(this->toPlainText());
            return;
        }

        // ignore everything else
        return;
    }

    // Non-text navigation keys
    QPlainTextEdit::keyPressEvent(event);
}


