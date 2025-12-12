#ifndef LISTEN_H
#define LISTEN_H

#include <QWidget>
#include <morsecodemodel.h>
#include <listenmodel.h>
#include <QButtonGroup>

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

    QList<QString> options;

    void displayQuestion();
    void checkAnswer();
    void nextQuestion();
    QButtonGroup buttonGroup;
signals:
    void homeButtonPressed();
    void soundButtonPressed();
    void checkButtonPressed();
    void nextButtonPressed();

public slots:
};

#endif // LISTEN_H
