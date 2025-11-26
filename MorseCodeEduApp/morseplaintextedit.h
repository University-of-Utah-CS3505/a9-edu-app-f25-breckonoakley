#ifndef MORSEPLAINTEXTEDIT_H
#define MORSEPLAINTEXTEDIT_H

#include <QPlainTextEdit>
#include <QKeyEvent>

class MorsePlainTextEdit : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit MorsePlainTextEdit(QWidget *parent = nullptr);
    void setMode(bool englishMode);

private:
    bool mode;

protected:
    void keyPressEvent(QKeyEvent *event) override;

signals:
    void deletePressedEnglish(QString text);
    void deletePressedMorse(QString& text);

    void spacePressedEnglish(QString text);
    void spacePressedMorse(QString text);

    void threeSpacesPressed();
    void twoSpacesPressed();
    void spacePressed();

    void letterKeyPressedEnglish(QString text);
    void letterKeyPressedMorse(QString text);

};

#endif // MORSEPLAINTEXTEDIT_H

