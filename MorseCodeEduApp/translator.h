#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <QWidget>
#include "morsecodemodel.h"
#include <vector>

using MORSEENUM::Morse;
using std::vector;

namespace Ui {
class Translator;
}

class Translator : public QWidget
{
    Q_OBJECT

public:
    explicit Translator(QWidget *parent = nullptr);
    ~Translator();
    bool inEnglishTypingMode = true;

private:
    Ui::Translator *ui;

signals:
    void homeButtonPressed();
    void textEditorLabelChanged(bool inEnglishMode);
    void translateEnlishChar(QChar englishChar);
    void translateMorseChar(std::vector<MORSEENUM::Morse> morse);

public slots:
    void switchTextEditorLabel();

    void translateText();
};

#endif // TRANSLATOR_H
