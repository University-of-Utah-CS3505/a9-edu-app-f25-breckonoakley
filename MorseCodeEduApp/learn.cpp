#include "learn.h"
#include "ui_learn.h"
#include <iostream>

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
    ui->currentMorseLettersLabel->setText("Characters for Morse Input: \nDash: " + (QString)model.getMorseDash() + "\nDot: " + (QString)model.getMorseDot());
    this->setupCharacterButtons();

    this->characterMorseMode = true;
    this->characterShowTranslation = false;
    //TODO delete these
    this->currentCharacterEnglish = "English";
    this->currentCharacterMorse = "Morse";

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , &Learn::onHomeButtonPressed);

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

    connect(this
            , &Learn::noCharactersSelected
            , this
            , &Learn::onNoCharactersSelected);

    connect(this
            , &Learn::charactersSelected
            , &this->learnModel
            , &LearnModel::charactersSelected);

    connect(ui->characterSwitchButton
            , &QPushButton::clicked
            , this
            , &Learn::characterOnSwitchModePressed);

    connect(ui->characterShowTranslationButton
            , &QPushButton::clicked
            , this
            , &Learn::characterOnShowTranslationButtonPressed);

    connect(this
            , &Learn::characterCheckForCorrectMorseInput
            , &this->learnModel
            , &LearnModel::translatorMorseCharInputMatchesEnglish);

    connect(&this->learnModel
            , &LearnModel::inputsMatchCorrectTranslation
            , this
            , &Learn::onInputsMatchCorrectTranslation);

    connect(this
            , &Learn::characterCorrectInput
            , &this->learnModel
            , &LearnModel::onCharacterCorrectInput);

    connect(&this->learnModel
            , &LearnModel::nextCharacters
            , this
            , &Learn::charactersUpdateCharacters);

    connect(ui->characterPracticeTextEdit
            , &MorsePlainTextEdit::spacePressed
            , this
            , &Learn::characterOnSpaceBarPressed);

    connect(ui->characterPracticeTextEdit
            , &MorsePlainTextEdit::letterKeyPressedEnglish
            , this
            , &Learn::characterOnLetterKeyPressedEnglish);
}

Learn::~Learn()
{
    delete ui;
}

void Learn::reset(){
    ui->stackedWidget->setCurrentWidget(ui->learnMainPage);

    emit resetLearnModel(this->model);
}

void Learn::resetUI(){
    ui->characterSelectionLabel->setText("Select the characters that you wish to practice, then press start.");
    ui->wordDifficultyLabel->setText("Choose the difficulty of words you would like to practice: \nEasy: 1-3 letters \nMedium: 4-7 letters \nHard: 8+ letters");

    emit

    if(this->characterMorseMode){
        ui->characterPracticeInstructionsLabel->setText("Enter the Morse translation of the English character below:");
        ui->characterSwitchButton->setText("Switch to English Input");
        ui->characterPracticeCharacterLabel->setText(this->currentCharacterEnglish);
    }
    else{
        ui->characterPracticeInstructionsLabel->setText("Enter the English translation of the Morse character below:");
        ui->characterSwitchButton->setText("Switch to Morse Input");
        ui->characterPracticeCharacterLabel->setText(this->currentCharacterMorse);
    }

    this->characterShowTranslation = false;

    if(this->characterMorseMode)
        std::cout << "MorseMode = true" << std::endl;
    else
        std::cout << "MorseMode = false" << std::endl;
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

void Learn::characterDisplayCurrentCharacter(){
    if(this->characterMorseMode){
        ui->characterPracticeCharacterLabel->setText(this->currentCharacterEnglish);
    }
    else{
        ui->characterPracticeCharacterLabel->setText(this->currentCharacterMorse);
    }
}

void Learn::handleCharacterCorrectInput(bool correct){
    if(correct){
        ui->characterPracticeInstructionsLabel->setText(ui->characterPracticeInstructionsLabel->text().append("\n\nCorrect!"));

        emit characterCorrectInput();
    }
    else{
        ui->characterPracticeInstructionsLabel->setText(ui->characterPracticeInstructionsLabel->text().append("\n\nThat was incorrect, please try again"));
    }
}
// TODO
void Learn::handleWordCorrectInput(bool correct){

}
// TODO
void Learn::handleSentenceCorrectInput(bool correct){

}



// --------------- SLOTS ---------------
void Learn::onHomeButtonPressed(){
    this->resetUI();

    emit homeButtonPressed();
}

void Learn::onInputsMatchCorrectTranslation(bool correctTranslation){
    if(this->learnModel.getInCharacterPracticeMode()){
        this->handleCharacterCorrectInput(correctTranslation);
    }
    else if(this->learnModel.getInWordPracticeMode()){
        this->handleWordCorrectInput(correctTranslation);
    }
    else if(this->learnModel.getInSentencePracticeMode()){
        this->handleSentenceCorrectInput(correctTranslation);
    }
}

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
    if(this->charactersSelectedSet.size() > 0){
        ui->stackedWidget->setCurrentWidget(ui->learnCharacterPracticePage);

        emit charactersSelected(this->charactersSelectedSet);
    }
    else{
        emit noCharactersSelected();
    }
}

void Learn::onNoCharactersSelected(){
    ui->characterSelectionLabel->setText("At least one character must be selected in order to start!");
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


// ---------- Character Practice Page ----------
void Learn::characterOnSpaceBarPressed(){
    std::cout << "On Space Pressed Reached" << std::endl;
    if(!this->characterMorseMode){
        return;
    }

    std::cout << "Current English Char: " << this->currentCharacterEnglish.toStdString() << std::endl;
    emit characterCheckForCorrectMorseInput(ui->characterPracticeTextEdit->toPlainText(), this->currentCharacterEnglish);
    ui->characterPracticeTextEdit->clear();
}
void Learn::characterOnLetterKeyPressedEnglish(){

}
// void Learn::characterOnIncorrectInput(){

// }
// void Learn::characterOnCorrectInput(){

// }

void Learn::characterOnShowTranslationButtonPressed(){
    if(!this->characterShowTranslation){
        if(!this->characterMorseMode){
            ui->characterPracticeCharacterLabel->setText(this->currentCharacterMorse + "   Translation: " + this->currentCharacterEnglish);
        }
        else{
            ui->characterPracticeCharacterLabel->setText(this->currentCharacterEnglish + "   Translation: " + this->currentCharacterMorse);
        }
    }
    else{
        this->characterDisplayCurrentCharacter();
    }

    this->characterShowTranslation = !this->characterShowTranslation;
}

void Learn::characterOnSwitchModePressed(){
    ui->characterPracticeTextEdit->clear();

    this->characterShowTranslation = false;
    this->characterMorseMode = !this->characterMorseMode;
    ui->characterPracticeTextEdit->setMode(!this->characterMorseMode);

    this->resetUI();
}

void Learn::charactersUpdateCharacters(const QString& morse, const QString& english){
    this->currentCharacterMorse = morse;
    this->currentCharacterEnglish = english;

    this->resetUI();
}





