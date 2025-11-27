#include "learn.h"
#include "ui_learn.h"

Learn::Learn(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Learn)
    , model(model)
    , learnModel(model)
{
    ui->setupUi(this);

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));

    ui->stackedWidget->setCurrentWidget(ui->learnMainPage);
    this->setupCharacterButtons();

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(ui->easyWordButton
            , &QPushButton::clicked
            , this
            , &Learn::onEasyWordButtonPressed);

    connect(ui->chooseLearnCharacterButton
            , &QPushButton::clicked
            , this
            , &Learn::onCharacterPracticeButtonPressed);

    connect(ui->choosePracticeWordsButton
            , &QPushButton::clicked
            , this
            , &Learn::onWordPracticeButtonPressed);

    connect(ui->choosePracticeSentencesButton
            , &QPushButton::clicked
            , this
            , &Learn::onSentencePracticeButtonPressed);

    connect(ui->startCharacterButton
            , &QPushButton::clicked
            , this
            , &Learn::onCharacterSelectionStartButtonPressed);

    connect(ui->easyWordButton
            , &QPushButton::clicked
            , this
            , &Learn::onEasyWordButtonPressed);

    connect(ui->mediumWordButton
            , &QPushButton::clicked
            , this
            , &Learn::onMediumWordButtonPressed);

    connect(ui->hardWordButton
            , &QPushButton::clicked
            , this
            , &Learn::onHardWordButtonPressed);

    connect(ui->selectAllCharactersButton
            , &QPushButton::clicked
            , this
            , [this]() {
                for (auto it = characterButtons.begin(); it != characterButtons.end(); ++it) {
                    QPushButton* btn = it.value();
                    if (!btn->isChecked()){
                        btn->setChecked(true);
                    }
                }
    });

    connect(ui->unselectAllCharactersButton
            , &QPushButton::clicked
            , this
            , [this]() {
                for (auto it = characterButtons.begin(); it != characterButtons.end(); ++it) {
                    QPushButton* btn = it.value();
                    if (btn->isChecked()){
                        btn->setChecked(false);
                    }
                }
    });
}

Learn::~Learn()
{
    delete ui;
}

void Learn::reset(){
    ui->stackedWidget->setCurrentWidget(ui->learnMainPage);

    emit resetLearnModel(this->model);
}

void Learn::setupCharacterButtons(){
    QString validChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    int row = 0;
    int col = 0;

    for(QChar c : validChars) {

        QPushButton* btn = new QPushButton(QString(c), this);
        btn->setCheckable(true);
        btn->setMinimumSize(40, 40);

        ui->characterGridLayout->addWidget(btn, row, col);
        characterButtons[c] = btn;

        connect(btn
                , &QPushButton::toggled
                , this
                , [this, c](bool checked) {
                    if (checked){
                        charactersSelectedSet.insert(c);
                    }
                    else{
                        charactersSelectedSet.remove(c);
                    }
        });

        col++;
        if(col == 6){
            col = 0;
            row++;
        }
    }
}



// --------------- SLOTS ---------------
// ---------- Main Learn Page ---------
void Learn::onCharacterPracticeButtonPressed(){
    ui->stackedWidget->setCurrentWidget(ui->learnCharacterSelectionPage);

    emit characterPracticeButtonPressed();
}

void Learn::onWordPracticeButtonPressed(){
    ui->stackedWidget->setCurrentWidget(ui->learnWordDifficultyPage);

    emit wordPracticeButtonPressed();
}

void Learn::onSentencePracticeButtonPressed(){
    ui->stackedWidget->setCurrentWidget(ui->learnPracticePage);

    emit sentencePracticeButtonPressed();
}

// ---------- Character Selection Page ----------
void Learn::onCharacterSelectionStartButtonPressed(){
    ui->stackedWidget->setCurrentWidget(ui->learnPracticePage);

    emit charactersSelected(this->charactersSelectedSet);
}

// ---------- Words Difficulty Selection Page ----------
void Learn::onEasyWordButtonPressed(){
    ui->stackedWidget->setCurrentWidget(ui->learnPracticePage);

    emit easyWordButtonPressed();
}

void Learn::onMediumWordButtonPressed(){
    ui->stackedWidget->setCurrentWidget(ui->learnPracticePage);

    emit mediumWordButtonPressed();
}

void Learn::onHardWordButtonPressed(){
    ui->stackedWidget->setCurrentWidget(ui->learnPracticePage);

    emit hardWordButtonPressed();
}
