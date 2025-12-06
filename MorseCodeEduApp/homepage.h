#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>
#include "settingswindow.h"

namespace Ui {
class Homepage;
}

class Homepage : public QWidget
{
    Q_OBJECT
    MorseCodeModel model;

public:
    explicit Homepage(MorseCodeModel& model, QWidget *parent = nullptr);
    ~Homepage();

private:
    Ui::Homepage *ui;

public slots:
    void settingsButtonClicked();

signals:
    void learnButtonClicked();
    void translatorButtonClicked();
    void gamesButtonClicked();
    void openSettingsRequested();

};

#endif // HOMEPAGE_H
