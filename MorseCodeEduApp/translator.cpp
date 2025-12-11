/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Breckon Oakley
*/
#include "translator.h"
#include "ui_translator.h"
#include "styleloader.h"
#include <iostream>

Translator::Translator(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Translator)
    , model(model)
{
    this->inEnglishTypingMode = true;

    ui->setupUi(this);

    // Loaded css for .qss in resource files
    QString sharedCss = loadStyle(":/styleFiles/styles.qss");

    // Morse to English, English to Morse Button
    ui->switchTranslationsButton->setProperty("class", "SwitchButton");
    ui->switchTranslationsButton->setStyleSheet(sharedCss);

    // Home Button
    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(45,45));
    ui->homeButton->setProperty("class", "IconButton");
    ui->homeButton->setStyleSheet(sharedCss);

    // Sound Button
    ui->soundButton->setIcon(QIcon(":/imageFiles/SoundIcon.png"));
    ui->soundButton->setIconSize(QSize(45,45));
    ui->soundButton->setProperty("class", "IconButton");
    ui->soundButton->setStyleSheet(sharedCss);

    // Translator Labels
    ui->translatedLanguageLabel->setProperty("class", "LabelInstruction");
    ui->translatedLanguageLabel->setStyleSheet(sharedCss);
    ui->textEditorLabel->setProperty("class", "LabelInstruction");
    ui->textEditorLabel->setStyleSheet(sharedCss);

    // Set overflow policy output
    ui->translatedTextLabel->setWordWrap(true);
    ui->translatedTextLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
    ui->translatedTextLabel->setMaximumHeight(250);

    ui->translatedTextLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 20px;"
        "    color: #2e261d;"
        "    background: rgba(255, 255, 255, 0.25);"
        "    border-radius: 6px;"
        "    padding: 6px;"
        "}"
    );

    ui->translationTextEditor->setStyleSheet(
        "QPlainTextEdit {"
        "    background: rgba(255, 255, 255, 0.55);"
        "    border: 2px solid #6c5b47;"
        "    border-radius: 10px;"
        "    font-size: 18px;"
        "    padding: 10px;"
        "    color: #2b241c;"
        "}"
        "QPlainTextEdit:focus {"
        "    border: 2px solid #8b7256;"
        "    background: rgba(255, 255, 255, 0.75);"
        "}"
    );

    ui->translationTextEditor->setPlaceholderText("Type below...");

    ui->translationTextEditor->setMode(inEnglishTypingMode);

    // Button connect calls
    connect(ui->homeButton,
            &QPushButton::clicked,
            this,
            [this]() {

                // Clear input field
                ui->translationTextEditor->clear();

                // Clear output label
                ui->translatedTextLabel->clear();

                // Emit signal to MainWindow
                emit homeButtonPressed();
            });

    connect(ui->switchTranslationsButton
            , &QPushButton::clicked
            , this
            , &Translator::switchTextEditorLabel);

    connect(ui->soundButton
            , &QPushButton::clicked
            , this
            , [this](){this->model.playSoundFromMorseText(ui->translatedTextLabel->text());});

    // Translation connect calls
    connect(this
            , &Translator::translateMorseCharacter
            , &model
            , &MorseCodeModel::translatorTranslateMorseChar);

    connect(this
            , &Translator::translateEnglishText
            , &model
            , &MorseCodeModel::translatorTranslateEnglish);

    connect(&model
            , &MorseCodeModel::displayTranslation
            , this
            , &Translator::displayTranslation);

    connect(this
            , &Translator::tryToTranslateMorseCharacter
            , &model
            , &MorseCodeModel::translatorIsValidMorseCharInput);

    connect(&model
            , &MorseCodeModel::isValidMorseInput
            , this
            , &Translator::onValidMorseCharacter);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::letterKeyPressedEnglish
            , this
            , &Translator::onLetterKeyPressedEnglish);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::spacePressed
            , this
            , &Translator::onSpacePressed);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::twoSpacesPressed
            , this
            , &Translator::onTwoSpacesPressed);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::threeSpacesPressed
            , this
            , &Translator::onThreeSpacesPressed);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::deletePressedEnglish
            , this
            , &Translator::onDeletePressedEnglish);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::deletePressedMorse
            , this
            , &Translator::onDeletePressedMorse);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::letterKeyPressedMorse
            , this
            , &Translator::onLetterKeyPressedMorse);

    // On dot and dash key changed
    connect(&model
            , &MorseCodeModel::morseDotChanged
            , this
            , &Translator::onMorseDotChanged);

    connect(&model,
            &MorseCodeModel::morseDashChanged,
            this,
            &Translator::onMorseDashChanged);
}

Translator::~Translator()
{
    delete ui;
}

void Translator::onMorseDotChanged(QChar dot)
{
    qDebug() << "Translator::onMorseDotChanged RECEIVED dot =" << dot;

    ui->translationTextEditor->updateDot(dot);
}

void Translator::onMorseDashChanged(QChar dash)
{
    qDebug() << "Translator::onMorseDashChanged RECEIVED dash =" << dash;

    ui->translationTextEditor->updateDash(dash);
}

void Translator::switchTextEditorLabel()
{
    inEnglishTypingMode = !inEnglishTypingMode;
    ui->soundButton->setEnabled(inEnglishTypingMode);

    // Let the MorsePlainTextEditor know what mode we are in
    ui->translationTextEditor->setMode(inEnglishTypingMode);

    QString currentTranslation = ui->translatedTextLabel->text();
    ui->translatedTextLabel->setText(ui->translationTextEditor->toPlainText());
    ui->translationTextEditor->setPlainText(currentTranslation);

    if(inEnglishTypingMode){
        ui->textEditorLabel->setText("English");
        ui->translatedLanguageLabel->setText("Morse");

    }
    else{
        ui->textEditorLabel->setText("Morse");
        ui->translatedLanguageLabel->setText("English");
    }

    // On switch keep cursor at the end on the text edit box
    QTextCursor c = ui->translationTextEditor->textCursor();
    c.movePosition(QTextCursor::End);
    ui->translationTextEditor->setTextCursor(c);

    emit textEditorLabelChanged(inEnglishTypingMode);
}

void Translator::onDeletePressedEnglish(const QString& text){
    if(!this->inEnglishTypingMode){
        return;
    }

    emit translateEnglishText(ui->translationTextEditor->toPlainText());
}

void Translator::onDeletePressedMorse(const QString& text){
    if(this->inEnglishTypingMode){
        return;
    }

    if(text == " "){
        ui->translatedTextLabel->setText(ui->translatedTextLabel->text().left(ui->translatedTextLabel->text().length() - 1));
    }
}

void Translator::onThreeSpacesPressed(){
    if(this->inEnglishTypingMode){
        return;
    }

    ui->translatedTextLabel->setText(ui->translatedTextLabel->text() + ".");
}

void Translator::onTwoSpacesPressed(){
    if(this->inEnglishTypingMode){
        return;
    }

    ui->translatedTextLabel->setText(ui->translatedTextLabel->text() + " ");
}

void Translator::onSpacePressed(){
    if(this->inEnglishTypingMode){
        return;
    }

    QString morseText = ui->translationTextEditor->toPlainText();

    int lastSpaceIndex = morseText.lastIndexOf(' ', morseText.length() - 2);

    QString lastMorseChar;
    if (lastSpaceIndex == -1) {
        lastMorseChar = morseText;
    } else {
        lastMorseChar = morseText.mid(lastSpaceIndex + 1);
    }

    emit tryToTranslateMorseCharacter(lastMorseChar);
}

void Translator::onLetterKeyPressedEnglish(const QString& text){
    if(!this->inEnglishTypingMode){
        return;
    }

    emit translateEnglishText(ui->translationTextEditor->toPlainText());
}

void Translator::onLetterKeyPressedMorse(const QString& text) {
    this->model.playSoundFromMorseText(text);
}

void Translator::displayTranslation(const QString& translatedText){
    if(this->inEnglishTypingMode){
        ui->translatedTextLabel->setText(translatedText);
    }
    else{
        ui->translatedTextLabel->setText(ui->translatedTextLabel->text().append(translatedText));
    }
}

void Translator::onValidMorseCharacter(bool valid){
    QString morseText = ui->translationTextEditor->toPlainText();

    if(valid){
        int lastSpaceIndex = morseText.lastIndexOf(' ', morseText.length() - 2);

        QString lastMorseChar;
        if (lastSpaceIndex == -1) {
            lastMorseChar = morseText;
        } else {
            lastMorseChar = morseText.mid(lastSpaceIndex + 1);
        }
        emit translateMorseCharacter(lastMorseChar);
    }
    else{
        int lastSpaceIndex = morseText.lastIndexOf(' ', morseText.length() - 2);
        QString cleaned;

        if(lastSpaceIndex == -1) {
            cleaned = "";
        }
        else{
            cleaned = morseText.left(lastSpaceIndex + 1);
        }

        ui->translationTextEditor->setPlainText(cleaned);

        QTextCursor c = ui->translationTextEditor->textCursor();
        c.movePosition(QTextCursor::End);
        ui->translationTextEditor->setTextCursor(c);
    }
}
