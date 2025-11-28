#ifndef EYESPY_H
#define EYESPY_H

#include <QWidget>
#include <morsecodemodel.h>
#include <eyespymodel.h>

namespace Ui {
class EyeSpy;
}

class EyeSpy : public QWidget
{
    Q_OBJECT

public:
    explicit EyeSpy(MorseCodeModel& model, QWidget *parent = nullptr);
    ~EyeSpy();

private:
    Ui::EyeSpy *ui;
    EyeSpyModel *eyeSpyModel;

signals:
    void homeButtonPressed();

public slots:
};

#endif // EYESPY_H
