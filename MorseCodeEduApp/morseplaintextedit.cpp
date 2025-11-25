#include "morseplaintextedit.h"

MorsePlainTextEdit::MorsePlainTextEdit(QWidget *parent)
    : QPlainTextEdit(parent)
{
}

void MorsePlainTextEdit::keyPressEvent(QKeyEvent *event)
{
    // Detect Backspace or Delete BEFORE anything else
    if (event->key() == Qt::Key_Backspace || event->key() == Qt::Key_Delete)
    {
        emit deletePressed();
        // still let the base class handle the deletion
        QPlainTextEdit::keyPressEvent(event);
        return;
    }

    QString text = event->text();

    if (!text.isEmpty())
    {
        QChar c = text.at(0);

        // Allow space explicitly
        if (c == ' ') {
            insertPlainText(" ");
            return;
        }

        // Accept only alphabetic letters A–Z
        if (c.isLetter()) {
            insertPlainText(QString(c).toUpper());
            return;
        }

        // ignore everything else
        return;
    }

    // Non-text navigation keys
    QPlainTextEdit::keyPressEvent(event);
}
