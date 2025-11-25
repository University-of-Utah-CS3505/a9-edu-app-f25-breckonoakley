#ifndef MORSEPLAINTEXTEDIT_H
#define MORSEPLAINTEXTEDIT_H

#include <QPlainTextEdit>
#include <QKeyEvent>

class MorsePlainTextEdit : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit MorsePlainTextEdit(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;

signals:
    void deletePressed();
};

#endif // MORSEPLAINTEXTEDIT_H

