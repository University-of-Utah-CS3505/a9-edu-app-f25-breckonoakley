/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Jacob Wixom and Breckon Oakley
*/
#include "learn.h"
#include "ui_learn.h"
#include <QScrollArea>
#include "styleloader.h"
#include <QTimer>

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

    // Sound Buttons
    ui->characterSoundButton->setIcon(QIcon(":/imageFiles/SoundIcon.png"));
    ui->characterSoundButton->setIconSize(QSize(27, 27));
    ui->characterSoundButton->setProperty("class", "IconButton");
    ui->characterSoundButton->setStyleSheet(sharedCss);

    ui->wordSoundButton->setIcon(QIcon(":/imageFiles/SoundIcon.png"));
    ui->wordSoundButton->setIconSize(QSize(27, 27));
    ui->wordSoundButton->setProperty("class", "IconButton");
    ui->wordSoundButton->setStyleSheet(sharedCss);

    ui->sentenceSoundButton->setIcon(QIcon(":/imageFiles/SoundIcon.png"));
    ui->sentenceSoundButton->setIconSize(QSize(27, 27));
    ui->sentenceSoundButton->setProperty("class", "IconButton");
    ui->sentenceSoundButton->setStyleSheet(sharedCss);


    this->setupCharacterButtons();

    this->inMorseMode = true;
    this->showTranslation = false;

    // Helper to connect all editors to model changes
    auto connectMorse = [&](MorsePlainTextEdit* editor)
    {
        connect(&model, &MorseCodeModel::morseDotChanged,
                editor, &MorsePlainTextEdit::updateDot);

        connect(&model, &MorseCodeModel::morseDashChanged,
                editor, &MorsePlainTextEdit::updateDash);
    };

    // Connect ALL MorsePlainTextEdit widgets in Learn
    connectMorse(ui->characterPracticeTextEdit);
    connectMorse(ui->wordPracticeTextEdit);
    connectMorse(ui->sentencePracticeTextEdit);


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

    connect(ui->characterPracticeTextEdit
            , &MorsePlainTextEdit::letterKeyPressedMorse
            , this
            , [this](const QString& text){this->model.playSoundFromMorseText(text);});

    connect(ui->characterSoundButton
            , &QPushButton::clicked
            , this
            , [this]() {
        this->model.playSoundFromMorseText(this->currentCharacterMorse);
        ui->characterSoundButton->setEnabled(false);
        QTimer timer;
        timer.singleShot(1000, this, [this](){ui->characterSoundButton->setEnabled(true);});
    });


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

    connect(ui->wordPracticeTextEdit
            , &MorsePlainTextEdit::letterKeyPressedMorse
            , this
            , [this](const QString& text){this->model.playSoundFromMorseText(text);});

    connect(ui->wordSoundButton
            , &QPushButton::clicked
            , this
            , [this]() {
                this->model.playSoundFromMorseText(this->currentWordMorse);
                ui->wordSoundButton->setEnabled(false);
                QTimer timer;
                timer.singleShot(2000, this, [this](){ui->wordSoundButton->setEnabled(true);});
            });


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

    connect(ui->sentencePracticeTextEdit
            , &MorsePlainTextEdit::letterKeyPressedMorse
            , this
            , [this](const QString& text){this->model.playSoundFromMorseText(text);});

    connect(ui->sentenceSoundButton
            , &QPushButton::clicked
            , this
            , [this]() {
                this->model.playSoundFromMorseText(this->currentSentenceMorse);
                ui->sentenceSoundButton->setEnabled(false);
                QTimer timer;
                timer.singleShot(6000, this, [this](){ui->sentenceSoundButton->setEnabled(true);});
            });
}

Learn::~Learn()
{
    delete ui;
    delete this->instructionsOverlay;
    delete this->instructionsLabel;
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
    // This will create the overlay
    this->instructionsOverlay = new QWidget(this->ui->overlayWidget);
    this->instructionsOverlay->setStyleSheet("background-color: rgba(0,0,0,255);");
    this->instructionsOverlay->hide();

    // This sets the layout in the overlay
    QVBoxLayout *overlayLayout = new QVBoxLayout(this->instructionsOverlay);
    overlayLayout->setContentsMargins(24,24,24,24);
    overlayLayout->setSpacing(12);

    // This allows it to be scrollable
    QScrollArea *scrollArea = new QScrollArea(this->instructionsOverlay);
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("background: transparent; border: none;");


    QString instructions = this->getInstructionsString();

    // This will make the label to hold the instructions
    this->instructionsLabel = new QLabel(instructions);
    this->instructionsLabel->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    this->instructionsLabel->setStyleSheet("color: white; font-size: 18px;");
    this->instructionsLabel->setWordWrap(true);

    scrollArea->setWidget(this->instructionsLabel);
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

void Learn::resizeEvent(QResizeEvent *event){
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
    QString validChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    int row = 0;
    int col = 0;

    for(QChar c : validChars) {

        QPushButton* btn = new QPushButton(QString(c), this);
        btn->setCheckable(true);
        btn->setMinimumSize(40, 40);

        ui->characterGridLayout->addWidget(btn, row, col);
        this->characterButtons[c] = btn;

        // This is what allows the buttons to be clicked and adds the characters to the set. Do not delete
        connect(btn
                , &QPushButton::toggled
                , this
                , [this, c](bool checked) {
                    if (checked){
                        this->charactersSelectedSet.insert(c);
                    }
                    else{
                        this->charactersSelectedSet.remove(c);
                    }
        });

        col++;
        // You can set the size here. I think 6 looks good
        if(col == 6){
            col = 0;
            row++;
        }
    }
}

void Learn::characterDisplayCurrentCharacter(){
    if(this->inMorseMode){
        ui->characterPracticeCharacterLabel->setText(this->currentCharacterEnglish);
    }
    else{
        ui->characterPracticeCharacterLabel->setText(this->currentCharacterMorse);
    }
}

void Learn::wordDisplayCurrentWord(){
    if(this->inMorseMode){
        ui->wordPracticeWordLabel->setText(this->currentWordEnglish);
    }
    else{
        ui->wordPracticeWordLabel->setText(this->currentWordMorse);
    }
}

void Learn::sentenceDisplayCurrentSentence(){
    if(this->inMorseMode){
        ui->sentencePracticeSentenceLabel->setText(this->currentSentenceEnglish);
    }
    else{
        ui->sentencePracticeSentenceLabel->setText(this->currentSentenceMorse);
    }
}

void Learn::handleCharacterCorrectInput(bool correct){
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
}

void Learn::onWordPracticeButtonPressed(){
    ui->stackedWidget->setCurrentWidget(ui->learnWordDifficultyPage);
}

void Learn::onSentencePracticeButtonPressed(){
    ui->stackedWidget->setCurrentWidget(ui->learnSentencePracticePage);
    ui->sentencePracticeTextEdit->setMode(false);

    emit sentencePracticeButtonPressed();
}

// ---------- Character Selection Page ----------
void Learn::onCharacterSelectionStartButtonPressed(){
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
    ui->characterSelectionLabel->setText("At least one character must be selected in order to start!");
}

// ---------- Words Difficulty Selection Page ----------
void Learn::onEasyWordButtonPressed(){
    this->setupWordPractice();

    emit easyWordButtonPressed();
}

void Learn::onMediumWordButtonPressed(){
    this->setupWordPractice();

    emit mediumWordButtonPressed();
}

void Learn::onHardWordButtonPressed(){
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
    if(!this->inMorseMode){
        return;
    }

    emit characterCheckForCorrectMorseInput(ui->characterPracticeTextEdit->toPlainText(), this->currentCharacterEnglish);
    ui->characterPracticeTextEdit->clear();
}

void Learn::characterOnLetterKeyPressedEnglish(){
    if(this->inMorseMode){
        return;
    }

    emit characterCheckForCorrectEnglishInput(ui->characterPracticeTextEdit->toPlainText(), this->currentCharacterMorse);
    ui->characterPracticeTextEdit->clear();
}

void Learn::characterOnShowTranslationButtonPressed(){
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
    ui->characterPracticeTextEdit->clear();

    this->showTranslation = false;
    this->inMorseMode = !this->inMorseMode;
    ui->characterPracticeTextEdit->setMode(!this->inMorseMode);

    this->resetUI();
}

void Learn::charactersUpdateCharacters(const QString& morse, const QString& english){
    this->currentCharacterMorse = morse;
    this->currentCharacterEnglish = english;

    this->resetUI();
}


// ---------- Word Practice Page ----------
void Learn::wordOnSpaceBarPressed(){
    if(!this->inMorseMode){
        return;
    }

    // The logic below all until the emit is to get the last morse character entered including the space after it, but not before it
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

    if(totalSpaces > this->currentWordEnglish.size()){
        totalSpaces = currentWordEnglish.size();
    }

    emit wordCheckForCorrectMorseInput(morseInputSoFar, this->currentWordEnglish[totalSpaces - 1]);
}

void Learn::wordOnLetterKeyPressedEnglish(){
    if(this->inMorseMode){
        return;
    }

    if(ui->wordPracticeTextEdit->toPlainText().size() == this->currentWordEnglish.size()){
        emit wordCheckForCorrectEnglishInput(ui->wordPracticeTextEdit->toPlainText(), this->currentWordMorse);
        ui->wordPracticeTextEdit->clear();
    }
}

void Learn::wordOnShowTranslationButtonPressed(){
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
    ui->wordPracticeTextEdit->clear();

    this->showTranslation = false;
    this->inMorseMode = !this->inMorseMode;
    ui->wordPracticeTextEdit->setMode(!this->inMorseMode);

    this->resetUI();
}

void Learn::wordUpdateWord(const QString& morse, const QString& english){
    this->currentWordMorse = morse;
    this->currentWordEnglish = english;

    this->resetUI();
}


// ---------- Sentence Practice Page ----------
void Learn::sentenceOnSpaceBarPressed(){
    if(!this->inMorseMode){
        return;
    }

    // The logic below all until the emit is to get the last morse character entered including the space after it, but not before it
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

    if(totalSpaces > this->currentSentenceEnglish.size()){
        totalSpaces = currentSentenceEnglish.size();
    }

    emit sentenceCheckForCorrectMorseInput(morseInputSoFar, this->currentSentenceEnglish[totalSpaces - 1]);
}

void Learn::sentenceOnLetterKeyPressedEnglish(){
    if(this->inMorseMode){
        return;
    }

    if(ui->sentencePracticeTextEdit->toPlainText().size() == this->currentSentenceEnglish.size()){
        emit sentenceCheckForCorrectEnglishInput(ui->sentencePracticeTextEdit->toPlainText(), this->currentSentenceMorse);
        ui->sentencePracticeTextEdit->clear();
    }
}

void Learn::sentenceOnShowTranslationButtonPressed(){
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
    ui->sentencePracticeTextEdit->clear();

    this->showTranslation = false;
    this->inMorseMode = !this->inMorseMode;
    ui->sentencePracticeTextEdit->setMode(!this->inMorseMode);

    this->resetUI();
}

void Learn::sentenceUpdateSentence(const QString& morse, const QString& english){
    this->currentSentenceMorse = morse;
    this->currentSentenceEnglish = english;

    this->resetUI();
}





