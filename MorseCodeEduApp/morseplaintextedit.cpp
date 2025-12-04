#include "morseplaintextedit.h"

MorsePlainTextEdit::MorsePlainTextEdit(QWidget *parent)
    : QPlainTextEdit(parent)
{
}

void MorsePlainTextEdit::setMode(bool englishMode)
{
    mode = englishMode;
    qDebug() << "inEnglishTypingMode =" << englishMode;
}

void MorsePlainTextEdit::keyPressEvent(QKeyEvent *event){
    if (isReadOnly()) {
        event->ignore();
        return;
    }
    if (event->key() == Qt::Key_Backspace || event->key() == Qt::Key_Delete){

        qDebug() << "mode =" << mode;

        // handle delete of English Char
        if (mode){

            // 1. Perform the actual deletion
            QPlainTextEdit::keyPressEvent(event);

            // 2. Now get the UPDATED text
            QString updatedText = this->toPlainText();

            qDebug() << "emit deletePressedEnglish" << mode;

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
        if (c.isLetter() || c == '-' || c == '.')
        {
            QString upperChar = QString(c).toUpper();

            insertPlainText(upperChar);  // Inserts A–Z, ".", "-"

            if (mode)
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
}


