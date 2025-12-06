#ifndef LISTEN_H
#define LISTEN_H

#include <QWidget>
#include <morsecodemodel.h>
#include <listenmodel.h>

namespace Ui {
class Listen;
}

class Listen : public QWidget
{
    Q_OBJECT

public:
    explicit Listen(MorseCodeModel& model, QWidget *parent = nullptr);
    ~Listen();

private:
    Ui::Listen *ui;
    ListenModel *listenModel;

signals:
    void homeButtonPressed();
    void soundButtonPressed();
    void checkButtonePressed();
    void nextButtonPressed();
};

#endif // LISTEN_H
