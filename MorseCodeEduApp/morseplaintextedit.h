#ifndef MORSEPLAINTEXTEDIT_H
#define MORSEPLAINTEXTEDIT_H

#include <QPlainTextEdit>
#include <QKeyEvent>
#include "morsecodemodel.h"

class MorsePlainTextEdit : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit MorsePlainTextEdit(QWidget *parent = nullptr);
    void setMode(bool englishMode);
    void updateDot(QChar dot);
    void updateDash(QChar dash);

private:
    bool inEnglishMode;

    MorseCodeModel* model = nullptr;

    // Keys the user presses
    QChar dotKey = '.';
    QChar dashKey = '-';

    // The actual Morse symbols printed
    const QChar dotSymbol = '.';
    const QChar dashSymbol = '-';


protected:
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

signals:
    void deletePressedEnglish(const QString& text);
    void deletePressedMorse(const QString& text);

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

