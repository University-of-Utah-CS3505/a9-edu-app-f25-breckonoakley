#ifndef EYESPY_H
#define EYESPY_H

#include <QWidget>
#include <morsecodemodel.h>
#include <eyespymodel.h>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QTime>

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
    QGraphicsScene *scene;
    bool inEnglishTypingMode;
    QTimer* countdownTimer;
    int remainingSeconds = 60;
    void gameOver();

signals:
    void homeButtonPressed();
    void startButtonPressed();

public slots:
    void toggleStartStop(bool isRunning);
    void spawnImageInScene(QString& imageName);
    void clearSceneContents();
    void handleThreeSpacesPressed();
    void removeItemFromScene(QGraphicsPixmapItem*);
};

#endif // EYESPY_H

