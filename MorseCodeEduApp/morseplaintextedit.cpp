#include "morseplaintextedit.h"

MorsePlainTextEdit::MorsePlainTextEdit(QWidget *parent)
    : QPlainTextEdit(parent)
{
}

void MorsePlainTextEdit::keyPressEvent(QKeyEvent *event)
{
    QString text = event->text();

    if (!text.isEmpty())
    {
        QChar c = text.at(0);

        // Allow space explicitly
        if (c == ' ') {
            insertPlainText(" ");
            return;
        }

        // Accept only ASCII letters A–Z
        if (c.isLetter()) {

            // Insert uppercase version
            insertPlainText(QString(c).toUpper());
        }
        return;
    }

    // Non-text keys (arrows, delete, backspace, etc.)
    QPlainTextEdit::keyPressEvent(event);
}
