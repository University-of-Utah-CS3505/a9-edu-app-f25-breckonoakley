#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>

namespace Ui {
class Homepage;
}

class Homepage : public QWidget
{
    Q_OBJECT

public:
    explicit Homepage(QWidget *parent = nullptr);
    ~Homepage();

private:
    Ui::Homepage *ui;

signals:
    void learnButtonClicked();
    void translatorButtonClicked();
    void gamesButtonClicked();
};

#endif // HOMEPAGE_H
