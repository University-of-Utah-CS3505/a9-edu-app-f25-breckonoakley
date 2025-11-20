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

private:
    Ui::Translator *ui;

signals:
    void homeButtonPressed();
};

#endif // TRANSLATOR_H
