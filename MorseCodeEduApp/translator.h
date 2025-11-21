#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <QWidget>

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

public slots:
    void switchTextEditorLabel();
};

#endif // TRANSLATOR_H
