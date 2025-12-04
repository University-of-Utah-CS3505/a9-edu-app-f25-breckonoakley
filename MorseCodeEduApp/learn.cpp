#include "learn.h"
#include "ui_learn.h"
#include <QScrollArea>
#include <iostream>
#include "styleloader.h"

Learn::Learn(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Learn)
    , model(model)
    , learnModel(model)
{
    ui->setupUi(this);

    QString sharedCss = loadStyle(":/styleFiles/styles.qss");

    this->setStyleSheet(sharedCss);

    this->setupInstructionsOverlay();
    this->instructionsVisible = false;


    // Home Button
    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));
    ui->homeButton->setProperty("class", "IconButton");
    ui->homeButton->setStyleSheet(sharedCss);

    // Instructions Button
    ui->showInstructionsButton->setProperty("class", "generalButton");
    ui->showInstructionsButton->setStyleSheet(sharedCss);

    ui->stackedWidget->setCurrentWidget(ui->learnMainPage);
    ui->currentMorseLettersLabel->setText("Characters for Morse Input: \nDash: " + (QString)model.getMorseDash() + "\nDot: " + (QString)model.getMorseDot());
    ui->currentMorseLettersForWordLabel->setText("Characters for Morse Input: \nDash: " + (QString)model.getMorseDash() + "\nDot: " + (QString)model.getMorseDot());

    this->setupCharacterButtons();

    this->inMorseMode = true;
    this->showTranslation = false;
    //TODO delete these
    this->currentCharacterEnglish = "English";
    this->currentCharacterMorse = "Morse";

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , &Learn::onHomeButtonPressed);

    connect(ui->showInstructionsButton,
            &QPushButton::clicked,
            this,
            &Learn::toggleInstructions);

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

    connect(this
            , &Learn::easyWordButtonPressed
            , &this->learnModel
            , &LearnModel::easyWordButtonPressedSlot);

    connect(ui->mediumWordButton
            , &QPushButton::clicked
            , this
            , &Learn::onMediumWordButtonPressed);

    connect(this
            , &Learn::mediumWordButtonPressed
            , &this->learnModel
            , &LearnModel::mediumWordButtonPressedSlot);

    connect(ui->hardWordButton
            , &QPushButton::clicked
            , this
            , &Learn::onHardWordButtonPressed);

    connect(this
            , &Learn::hardWordButtonPressed
            , &this->learnModel
            , &LearnModel::hardWordButtonPressedSlot);

    connect(this
            , &Learn::sentencePracticeButtonPressed
            , &this->learnModel
            , &LearnModel::sentencePracticeButtonPressed);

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


    // ---------- Character Practice Connects ----------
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

    connect(this
            , &Learn::characterCheckForCorrectEnglishInput
            , &this->learnModel
            , &LearnModel::translatorEnglishInputMatchesMorse);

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


    // ---------- Word Practice Connects ----------
    connect(ui->wordSwitchButton
            , &QPushButton::clicked
            , this
            , &Learn::wordOnSwitchModePressed);

    connect(ui->wordShowTranslationButton
            , &QPushButton::clicked
            , this
            , &Learn::wordOnShowTranslationButtonPressed);

    connect(this
            , &Learn::wordCheckForCorrectMorseInput
            , &this->learnModel
            , &LearnModel::translatorMorseCharInputMatchesEnglish);

    connect(this
            , &Learn::wordCheckForCorrectEnglishInput
            , &this->learnModel
            , &LearnModel::translatorEnglishInputMatchesMorse);

    connect(this
            , &Learn::wordCorrectInput
            , &this->learnModel
            , &LearnModel::onWordCorrectInput);

    connect(&this->learnModel
            , &LearnModel::nextWord
            , this
            , &Learn::wordUpdateWord);

    connect(ui->wordPracticeTextEdit
            , &MorsePlainTextEdit::spacePressed
            , this
            , &Learn::wordOnSpaceBarPressed);

    connect(ui->wordPracticeTextEdit
            , &MorsePlainTextEdit::letterKeyPressedEnglish
            , this
            , &Learn::wordOnLetterKeyPressedEnglish);


    // ---------- Sentence Practice Connects ----------
    connect(ui->sentenceSwitchButton
            , &QPushButton::clicked
            , this
            , &Learn::sentenceOnSwitchModePressed);

    connect(ui->sentenceShowTranslationButton
            , &QPushButton::clicked
            , this
            , &Learn::sentenceOnShowTranslationButtonPressed);

    connect(this
            , &Learn::sentenceCheckForCorrectMorseInput
            , &this->learnModel
            , &LearnModel::translatorMorseCharInputMatchesEnglish);

    connect(this
            , &Learn::sentenceCheckForCorrectEnglishInput
            , &this->learnModel
            , &LearnModel::translatorEnglishInputMatchesMorse);

    connect(this
            , &Learn::sentenceCorrectInput
            , &this->learnModel
            , &LearnModel::onSentenceCorrectInput);

    connect(&this->learnModel
            , &LearnModel::nextSentence
            , this
            , &Learn::sentenceUpdateSentence);

    connect(ui->sentencePracticeTextEdit
            , &MorsePlainTextEdit::spacePressed
            , this
            , &Learn::sentenceOnSpaceBarPressed);

    connect(ui->sentencePracticeTextEdit
            , &MorsePlainTextEdit::letterKeyPressedEnglish
            , this
            , &Learn::sentenceOnLetterKeyPressedEnglish);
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

    if(this->learnModel.getInCharacterPracticeMode()){
        if(this->inMorseMode){
            ui->characterPracticeInstructionsLabel->setText("Enter the Morse translation of the English character below:");
            ui->characterSwitchButton->setText("Switch to English Input");
            ui->characterPracticeCharacterLabel->setText(this->currentCharacterEnglish);
        }
        else{
            ui->characterPracticeInstructionsLabel->setText("Enter the English translation of the Morse character below:");
            ui->characterSwitchButton->setText("Switch to Morse Input");
            ui->characterPracticeCharacterLabel->setText(this->currentCharacterMorse);
        }
    }
    else if(this->learnModel.getInWordPracticeMode()){
        std::cout << "Reset UI For Word Reached" << std::endl;
        if(this->inMorseMode){
            ui->wordPracticeInstructionsLabel->setText("Enter the Morse translation of the English word below:");
            ui->wordSwitchButton->setText("Switch to English Input");
            ui->wordPracticeWordLabel->setText(this->currentWordEnglish);
        }
        else{
            ui->wordPracticeInstructionsLabel->setText("Enter the English translation of the Morse word below:");
            ui->wordSwitchButton->setText("Switch to Morse Input");
            ui->wordPracticeWordLabel->setText(this->currentWordMorse);
        }
    }
    else if(this->learnModel.getInSentencePracticeMode()){
        std::cout << "Reset UI For Sentence Reached" << std::endl;
        if(this->inMorseMode){
            ui->sentencePracticeInstructionsLabel->setText("Enter the Morse translation of the English sentence below:");
            ui->sentenceSwitchButton->setText("Switch to English Input");
            ui->sentencePracticeSentenceLabel->setText(this->currentSentenceEnglish);
        }
        else{
            ui->sentencePracticeInstructionsLabel->setText("Enter the English translation of the Morse sentence below:");
            ui->sentenceSwitchButton->setText("Switch to Morse Input");
            ui->sentencePracticeSentenceLabel->setText(this->currentSentenceMorse);
        }
    }

    this->showTranslation = false;
}

void Learn::setupInstructionsOverlay(){
    // Create the overlay as a child of overlayWidget
    this->instructionsOverlay = new QWidget(this->ui->overlayWidget);
    this->instructionsOverlay->setStyleSheet("background-color: rgba(0,0,0,255);");
    this->instructionsOverlay->hide();

    // Make a layout inside the overlay
    QVBoxLayout *overlayLayout = new QVBoxLayout(this->instructionsOverlay);
    overlayLayout->setContentsMargins(24,24,24,24);
    overlayLayout->setSpacing(12);

    // Create the scroll area
    QScrollArea *scrollArea = new QScrollArea(this->instructionsOverlay);
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("background: transparent; border: none;");

    // Get instructions text
    QString instructions = this->getInstructionsString();

    // Create the label to hold the instructions
    this->instructionsLabel = new QLabel(instructions);
    this->instructionsLabel->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    this->instructionsLabel->setStyleSheet("color: white; font-size: 18px;");
    this->instructionsLabel->setWordWrap(true);

    // Add the label to the scroll area
    scrollArea->setWidget(this->instructionsLabel);

    // Add the scroll area to the overlay layout
    overlayLayout->addWidget(scrollArea);
}

QString Learn::getInstructionsString(){
    QString instructions;
    instructions.append("INSTRUCTIONS:\n\n");

    instructions.append("----- For Morse Input -----\n");
    instructions.append("1. The valid morse characters to type will be shown on the right hand side\n");
    instructions.append("2. After typing a full morse character, press space. This will check to see if the input was correct (Ex: For the letter A, type .- followed by a space.)\n");
    instructions.append("3. If you finish a word, press space to check the final character of the word. If there is a space that follows the English word in the translation above, you must type another space.\n");
    instructions.append("4. If you press space and the morse character you typed does not match the English translation above, you will be asked to retry the entire word/sentence\n\n");

    instructions.append("----- For English Input -----\n");
    instructions.append("1. English words should be typed like normal English with no space in between letters. Adding a space will result in an incorrect answer.\n");
    instructions.append("2. To check if the English translation is correct, type out the entire text shown above. Once the number of characters entered matches the number of Morse characters, the program will let you know if you've typed the correct translation.\n\n");

    instructions.append("----- Other Information -----\n");
    instructions.append("1. Pressing the Home Button will return you to the Main Screen\n");
    instructions.append("2. If you get stuck on a character, you can press \"Show Translation\", which will show the translation of the entire text until you enter the next character. It will then hide the translation again to promote learning.\n");
    instructions.append("3. You can switch between English and Morse input by pressing the \"Switch Input\" button\n");

    return instructions;
}

void Learn::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    if (this->instructionsOverlay) {
        this->instructionsOverlay->setGeometry(ui->overlayWidget->rect());
    }
}

void Learn::toggleInstructions(){
    this->instructionsVisible = !this->instructionsVisible;

    if (this->instructionsVisible) {
        this->instructionsOverlay->setGeometry(ui->overlayWidget->rect());
        this->instructionsOverlay->raise();
        this->instructionsOverlay->show();

        ui->showInstructionsButton->setText("Hide Instructions");
    } else {
        this->instructionsOverlay->hide();

        ui->showInstructionsButton->setText("Show Instructions");
    }
}

void Learn::setupCharacterButtons(){
    std::cout << "Setup Character Buttons Reached" << std::endl;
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
    std::cout << "Character Display Current Character Reached" << std::endl;
    if(this->inMorseMode){
        ui->characterPracticeCharacterLabel->setText(this->currentCharacterEnglish);
    }
    else{
        ui->characterPracticeCharacterLabel->setText(this->currentCharacterMorse);
    }
}

void Learn::wordDisplayCurrentWord(){
    std::cout << "Word Display Current Word Reached" << std::endl;
    if(this->inMorseMode){
        ui->wordPracticeWordLabel->setText(this->currentWordEnglish);
    }
    else{
        ui->wordPracticeWordLabel->setText(this->currentWordMorse);
    }
}

void Learn::sentenceDisplayCurrentSentence(){
    std::cout << "Sentence Display Current Sentence Reached" << std::endl;
    if(this->inMorseMode){
        ui->sentencePracticeSentenceLabel->setText(this->currentSentenceEnglish);
    }
    else{
        ui->sentencePracticeSentenceLabel->setText(this->currentSentenceMorse);
    }
}

void Learn::handleCharacterCorrectInput(bool correct){
    std::cout << "Handle Character Correct Input Reached" << std::endl;
    if(correct){
        ui->characterPracticeInstructionsLabel->setText(ui->characterPracticeInstructionsLabel->text().append("\n\nCorrect!"));

        emit characterCorrectInput();
    }
    else{
        this->resetUI();
        ui->characterPracticeInstructionsLabel->setText(ui->characterPracticeInstructionsLabel->text().append("\n\nThat was incorrect, please try again"));
    }
}

void Learn::handleWordCorrectInput(bool correct){
    std::cout << "Handle Word Correct Input Reached" << std::endl;

    if(this->inMorseMode){
        QString currentMorseInput = ui->wordPracticeTextEdit->toPlainText();
        int totalSpacesSoFar = currentMorseInput.count(" ");

        if(correct){
            if(totalSpacesSoFar == this->currentWordEnglish.size()){
                this->resetUI();
                ui->wordPracticeInstructionsLabel->setText(ui->wordPracticeInstructionsLabel->text().append("\n\nCorrect!"));

                emit wordCorrectInput();
                ui->wordPracticeTextEdit->clear();
            }
            else{
                this->resetUI();
                ui->wordPracticeInstructionsLabel->setText(ui->wordPracticeInstructionsLabel->text().append("\n\nCorrect character entered"));
            }
        }
        else{
            this->resetUI();
            ui->wordPracticeInstructionsLabel->setText(ui->wordPracticeInstructionsLabel->text().append("\n\nCharacter incorrect, please try again"));

            // This is to delete the most recent morse character
            // if (!currentMorseInput.isEmpty() && currentMorseInput.back() == ' ')
            // {
            //     currentMorseInput.chop(1);
            // }

            // while (!currentMorseInput.isEmpty() && currentMorseInput.back() != ' ')
            // {
            //     currentMorseInput.chop(1);
            // }

            // ui->wordPracticeTextEdit->setPlainText(currentMorseInput);

            ui->wordPracticeTextEdit->clear();
        }
    }
    else{
        if(correct){
            this->resetUI();
            ui->wordPracticeInstructionsLabel->setText(ui->wordPracticeInstructionsLabel->text().append("\n\nCorrect!"));

            emit wordCorrectInput();
            ui->wordPracticeTextEdit->clear();
        }
        else{
            this->resetUI();
            ui->wordPracticeInstructionsLabel->setText(ui->wordPracticeInstructionsLabel->text().append("\nWord entered incorrect, please try again"));

            ui->wordPracticeTextEdit->clear();
        }
    }
}

void Learn::handleSentenceCorrectInput(bool correct){
    std::cout << "Handle Sentence Correct Input Reached" << std::endl;

    if(this->inMorseMode){
        QString currentMorseInput = ui->sentencePracticeTextEdit->toPlainText();
        int totalSpacesSoFar = currentMorseInput.count(" ");

        if(correct){
            if(totalSpacesSoFar == this->currentSentenceEnglish.size()){
                this->resetUI();
                ui->sentencePracticeInstructionsLabel->setText(ui->sentencePracticeInstructionsLabel->text().append("\n\nCorrect!"));

                emit sentenceCorrectInput();
                ui->sentencePracticeTextEdit->clear();
            }
            else{
                this->resetUI();
                ui->sentencePracticeInstructionsLabel->setText(ui->sentencePracticeInstructionsLabel->text().append("\n\nCorrect character entered"));
            }
        }
        else{
            this->resetUI();
            ui->sentencePracticeInstructionsLabel->setText(ui->sentencePracticeInstructionsLabel->text().append("\n\nCharacter incorrect, please try again"));

            ui->sentencePracticeTextEdit->clear();
        }
    }
    else{
        if(correct){
            this->resetUI();
            ui->sentencePracticeInstructionsLabel->setText(ui->sentencePracticeInstructionsLabel->text().append("\n\nCorrect!"));

            emit sentenceCorrectInput();
            ui->sentencePracticeTextEdit->clear();
        }
        else{
            this->resetUI();
            ui->sentencePracticeInstructionsLabel->setText(ui->sentencePracticeInstructionsLabel->text().append("\nSentence entered incorrect, please try again"));

            ui->sentencePracticeTextEdit->clear();
        }
    }
}



// --------------- SLOTS ---------------
void Learn::onHomeButtonPressed(){
    this->resetUI();

    emit homeButtonPressed();
}

void Learn::onInputsMatchCorrectTranslation(bool correctTranslation){
    std::cout << "Inputs Match Correct Translation Reached" << std::endl;
    if(this->learnModel.getInCharacterPracticeMode()){
        std::cout << "Inputs Match Correct Translation Character Reached" << std::endl;
        this->handleCharacterCorrectInput(correctTranslation);
    }
    else if(this->learnModel.getInWordPracticeMode()){
        std::cout << "Inputs Match Correct Translation Word Reached" << std::endl;
        this->handleWordCorrectInput(correctTranslation);
    }
    else if(this->learnModel.getInSentencePracticeMode()){
        std::cout << "Inputs Match Correct Translation Sentences Reached" << std::endl;
        this->handleSentenceCorrectInput(correctTranslation);
    }
}

// ---------- Main Learn Page ---------
void Learn::onCharacterPracticeButtonPressed(){
    std::cout << "On Character Practice Button Pressed Reached" << std::endl;
    ui->stackedWidget->setCurrentWidget(ui->learnCharacterSelectionPage);

    // emit characterPracticeButtonPressed();
}

void Learn::onWordPracticeButtonPressed(){
    std::cout << "On Word Practice Button Pressed Reached" << std::endl;
    ui->stackedWidget->setCurrentWidget(ui->learnWordDifficultyPage);

    // emit wordPracticeButtonPressed();
}

void Learn::onSentencePracticeButtonPressed(){
    std::cout << "On Sentence Practice Button Pressed Reached" << std::endl;
    ui->stackedWidget->setCurrentWidget(ui->learnSentencePracticePage);
    ui->sentencePracticeTextEdit->setMode(false);

    emit sentencePracticeButtonPressed();
}

// ---------- Character Selection Page ----------
void Learn::onCharacterSelectionStartButtonPressed(){
    std::cout << "On Character Selection Start Button Pressed Reached" << std::endl;
    if(this->charactersSelectedSet.size() > 0){
        ui->stackedWidget->setCurrentWidget(ui->learnCharacterPracticePage);
        ui->characterPracticeTextEdit->setMode(false);

        emit charactersSelected(this->charactersSelectedSet);
    }
    else{
        emit noCharactersSelected();
    }
}

void Learn::onNoCharactersSelected(){
    std::cout << "On No Characters Selected Reached" << std::endl;
    ui->characterSelectionLabel->setText("At least one character must be selected in order to start!");
}

// ---------- Words Difficulty Selection Page ----------
void Learn::onEasyWordButtonPressed(){
    std::cout << "On Easy Word Button Pressed Reached" << std::endl;
    this->setupWordPractice();

    emit easyWordButtonPressed();
}

void Learn::onMediumWordButtonPressed(){
    std::cout << "On Medium Word Button Pressed Reached" << std::endl;
    this->setupWordPractice();

    emit mediumWordButtonPressed();
}

void Learn::onHardWordButtonPressed(){
    std::cout << "On Hard Word Button Pressed Reached" << std::endl;
    this->setupWordPractice();

    emit hardWordButtonPressed();
}

void Learn::setupWordPractice(){
    ui->stackedWidget->setCurrentWidget(ui->learnWordPracticePage);
    this->inMorseMode = true;
    ui->wordPracticeTextEdit->setMode(false);
}


// ---------- Character Practice Page ----------
void Learn::characterOnSpaceBarPressed(){
    std::cout << "Character On Space Bar Pressed Reached" << std::endl;
    if(!this->inMorseMode){
        return;
    }

    emit characterCheckForCorrectMorseInput(ui->characterPracticeTextEdit->toPlainText(), this->currentCharacterEnglish);
    ui->characterPracticeTextEdit->clear();
}

void Learn::characterOnLetterKeyPressedEnglish(){
    std::cout << "Character On Letter Key Pressed English Reached" << std::endl;
    if(this->inMorseMode){
        return;
    }

    emit characterCheckForCorrectEnglishInput(ui->characterPracticeTextEdit->toPlainText(), this->currentCharacterMorse);
    ui->characterPracticeTextEdit->clear();
}

void Learn::characterOnShowTranslationButtonPressed(){
    std::cout << "Character On Show Translation Button Pressed Reached" << std::endl;
    if(!this->showTranslation){
        if(!this->inMorseMode){
            ui->characterPracticeCharacterLabel->setText(this->currentCharacterMorse + "   Translation: " + this->currentCharacterEnglish);
        }
        else{
            ui->characterPracticeCharacterLabel->setText(this->currentCharacterEnglish + "   Translation: " + this->currentCharacterMorse);
        }
    }
    else{
        this->characterDisplayCurrentCharacter();
    }

    this->showTranslation = !this->showTranslation;
}

void Learn::characterOnSwitchModePressed(){
    std::cout << "Character On Switch Mode Pressed Reached" << std::endl;
    ui->characterPracticeTextEdit->clear();

    this->showTranslation = false;
    this->inMorseMode = !this->inMorseMode;
    ui->characterPracticeTextEdit->setMode(!this->inMorseMode);

    this->resetUI();
}

void Learn::charactersUpdateCharacters(const QString& morse, const QString& english){
    std::cout << "Character Update Characters Reached" << std::endl;
    this->currentCharacterMorse = morse;
    this->currentCharacterEnglish = english;

    this->resetUI();
}


// ---------- Word Practice Page ----------
void Learn::wordOnSpaceBarPressed(){
    std::cout << "Word On Space Bar Pressed Reached" << std::endl;
    if(!this->inMorseMode){
        return;
    }

    QString morseInputSoFar = ui->wordPracticeTextEdit->toPlainText();
    int totalSpaces = morseInputSoFar.count(" ");

    int lastSpace = morseInputSoFar.lastIndexOf(" ");
    int prevSpace = morseInputSoFar.lastIndexOf(" ", lastSpace - 1);

    if (prevSpace == - 1){
        morseInputSoFar = morseInputSoFar.mid(0, lastSpace + 1);
    }
    else{
        morseInputSoFar = morseInputSoFar.mid(prevSpace + 1, lastSpace - prevSpace);
    }

    std::cout << "Morse Input So Far: " << morseInputSoFar.toStdString() << std::endl;
    std::cout << "Total Spaces: " << totalSpaces << std::endl;
    if(totalSpaces > this->currentWordEnglish.size()){
        totalSpaces = currentWordEnglish.size();
    }

    emit wordCheckForCorrectMorseInput(morseInputSoFar, this->currentWordEnglish[totalSpaces - 1]);
}

void Learn::wordOnLetterKeyPressedEnglish(){
    std::cout << "Word On Letter Key Pressed English Reached" << std::endl;
    if(this->inMorseMode){
        return;
    }

    if(ui->wordPracticeTextEdit->toPlainText().size() == this->currentWordEnglish.size()){
        emit wordCheckForCorrectEnglishInput(ui->wordPracticeTextEdit->toPlainText(), this->currentWordMorse);
        ui->wordPracticeTextEdit->clear();
    }
}

void Learn::wordOnShowTranslationButtonPressed(){
    std::cout << "Word On Show Translation Button Pressed Reached" << std::endl;
    if(!this->showTranslation){
        if(!this->inMorseMode){
            ui->wordPracticeWordLabel->setText(this->currentWordMorse + "   Translation: " + this->currentWordEnglish);
        }
        else{
            ui->wordPracticeWordLabel->setText(this->currentWordEnglish + "   Translation: " + this->currentWordMorse);
        }
    }
    else{
        this->wordDisplayCurrentWord();
    }

    this->showTranslation = !this->showTranslation;
}

void Learn::wordOnSwitchModePressed(){
    std::cout << "Word On Switch Mode Pressed Reached" << std::endl;
    ui->wordPracticeTextEdit->clear();

    this->showTranslation = false;
    this->inMorseMode = !this->inMorseMode;
    ui->wordPracticeTextEdit->setMode(!this->inMorseMode);

    this->resetUI();
}

void Learn::wordUpdateWord(const QString& morse, const QString& english){
    std::cout << "Word Update Word Reached" << std::endl;
    this->currentWordMorse = morse;
    this->currentWordEnglish = english;

    this->resetUI();
}


// ---------- Sentence Practice Page ----------
void Learn::sentenceOnSpaceBarPressed(){
    std::cout << "Sentence On Space Bar Pressed Reached" << std::endl;
    if(!this->inMorseMode){
        return;
    }

    QString morseInputSoFar = ui->sentencePracticeTextEdit->toPlainText();
    int totalSpaces = morseInputSoFar.count(" ");

    int lastSpace = morseInputSoFar.lastIndexOf(" ");
    int prevSpace = morseInputSoFar.lastIndexOf(" ", lastSpace - 1);

    if (prevSpace == - 1){
        morseInputSoFar = morseInputSoFar.mid(0, lastSpace + 1);
    }
    else{
        morseInputSoFar = morseInputSoFar.mid(prevSpace + 1, lastSpace - prevSpace);
    }

    std::cout << "Morse Input So Far: " << morseInputSoFar.toStdString() << std::endl;
    std::cout << "Total Spaces: " << totalSpaces << std::endl;
    if(totalSpaces > this->currentSentenceEnglish.size()){
        totalSpaces = currentSentenceEnglish.size();
    }

    emit sentenceCheckForCorrectMorseInput(morseInputSoFar, this->currentSentenceEnglish[totalSpaces - 1]);
}

void Learn::sentenceOnLetterKeyPressedEnglish(){
    std::cout << "Sentence On Letter Key Pressed English Reached" << std::endl;
    if(this->inMorseMode){
        return;
    }

    if(ui->sentencePracticeTextEdit->toPlainText().size() == this->currentSentenceEnglish.size()){
        emit sentenceCheckForCorrectEnglishInput(ui->sentencePracticeTextEdit->toPlainText(), this->currentSentenceMorse);
        ui->sentencePracticeTextEdit->clear();
    }
}

void Learn::sentenceOnShowTranslationButtonPressed(){
    std::cout << "Sentence On Show Translation Button Pressed Reached" << std::endl;
    if(!this->showTranslation){
        if(!this->inMorseMode){
            ui->sentencePracticeSentenceLabel->setText(this->currentSentenceMorse + "\nTranslation: " + this->currentSentenceEnglish);
        }
        else{
            ui->sentencePracticeSentenceLabel->setText(this->currentSentenceEnglish + "\nTranslation: " + this->currentSentenceMorse);
        }
    }
    else{
        this->sentenceDisplayCurrentSentence();
    }

    this->showTranslation = !this->showTranslation;
}

void Learn::sentenceOnSwitchModePressed(){
    std::cout << "Sentence On Switch Mode Pressed Reached" << std::endl;
    ui->sentencePracticeTextEdit->clear();

    this->showTranslation = false;
    this->inMorseMode = !this->inMorseMode;
    ui->sentencePracticeTextEdit->setMode(!this->inMorseMode);

    this->resetUI();
}

void Learn::sentenceUpdateSentence(const QString& morse, const QString& english){
    std::cout << "Sentence Update Sentence Reached" << std::endl;
    this->currentSentenceMorse = morse;
    this->currentSentenceEnglish = english;

    this->resetUI();
}





