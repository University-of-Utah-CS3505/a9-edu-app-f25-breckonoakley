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

    QString sharedCss = loadStyle(":/styleFiles/styles.qss");

    // ---- Morse to English, English to Morse Button ----
    ui->switchTranslationsButton->setProperty("class", "SwitchButton");
    ui->switchTranslationsButton->setStyleSheet(sharedCss);

    // ---- Home Button ----
    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(45,45));
    ui->homeButton->setProperty("class", "IconButton");
    ui->homeButton->setStyleSheet(sharedCss);

    // ---- Translator Labels ----
    ui->translatedLanguageLabel->setProperty("class", "LabelInstruction");
    ui->translatedLanguageLabel->setStyleSheet(sharedCss);

    ui->textEditorLabel->setProperty("class", "LabelInstruction");
    ui->textEditorLabel->setStyleSheet(sharedCss);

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

    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(ui->switchTranslationsButton
            , &QPushButton::clicked
            , this
            , &Translator::switchTextEditorLabel);

    // connect(this
    //         , &Translator::translateMorseChar
    //         , &model
    //         , &MorseCodeModel::translatorTranslateMorseChar);

    // connect(this
    //         , &Translator::translateEnglishChar
    //         , &model
    //         , &MorseCodeModel::translatorTranslateEnglish);

    // connect(&model
    //         , &MorseCodeModel::displayTranslation
    //         , this
    //         , &Translator::appendTranslation);

    // connect(&model
    //         , &MorseCodeModel::isValidMorseInput
    //         , this
    //         , &Translator::deleteInvalidMorseCharacter);

    // Deletion Connect Calls
    // connect(ui->translationTextEditor
    //         , &MorsePlainTextEdit::deletePressedMorse
    //         , this
    //         , &Translator::translateText);

    // connect(ui->translationTextEditor,
    //         &MorsePlainTextEdit::deletePressedEnglish,
    //         this,
    //         [this, &model](const QString &updatedText)
    //         {
    //             // 1. Clear the output label BEFORE translating
    //             ui->translatedTextLabel->clear();

    //             // 2. Now forward the updated English text to the model to translate it
    //             model.translatorTranslateEnglish(updatedText);
    //         });

    // Space Pressed Connect Calls
    // connect(ui->translationTextEditor
    //         , &MorsePlainTextEdit::threeSpacesPressed
    //         , this
    //         , &Translator::endSentence);

    // connect(ui->translationTextEditor
    //         , &MorsePlainTextEdit::twoSpacesPressed
    //         , this
    //         , &Translator::endWord);

    // connect(ui->translationTextEditor
    //         , &MorsePlainTextEdit::spacePressed
    //         , this
    //         , &Translator::endLetterMorse);

    // Letter + " " Pressed
    // connect(ui->translationTextEditor
    //         , &MorsePlainTextEdit::letterKeyPressedEnglish
    //         , &model
    //         , &MorseCodeModel::translatorTranslateEnglish);

    // connect(ui->translationTextEditor
    //         , &MorsePlainTextEdit::letterKeyPressedMorse
    //         , &model
    //         , &MorseCodeModel::translatorTranslateMorseChar);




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


}

Translator::~Translator()
{
    delete ui;
}

void Translator::switchTextEditorLabel()
{
    inEnglishTypingMode = !inEnglishTypingMode;

    // Let the MorsePlainTextEditor know what mode we are in
    ui->translationTextEditor->setMode(inEnglishTypingMode);

    // ui->translationTextEditor->clear();
    // ui->translatedTextLabel->clear();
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

    emit textEditorLabelChanged(inEnglishTypingMode);
}


// void Translator::translateText(){
//     QString text = ui->translationTextEditor->toPlainText();

//     if(inEnglishTypingMode){
//         std::cout << "emit translateEnglishChar" << std::endl;
//         emit translateEnglishChar(text.back());
//     }
//     else{
//         // if(text.back() == ' '){
//         //     text = text.removeLast();
//         //     if(text.lastIndexOf(' ') != -1){
//         //         emit translateMorseChar(text.right(text.lastIndexOf(' ')));
//         //     }
//         //     else{
//         //         emit translateMorseChar(text);
//         //     }
//         // }
//     }
// }

// void Translator::getTranslationCharSize(){
//     int charSize;
// }

// void Translator::appendTranslation(const QString& translatedText){
//     QString current = ui->translatedTextLabel->text();
//     current.append(translatedText);
//     ui->translatedTextLabel->setText(current);
// }

// void Translator::deleteInvalidMorseCharacter(){
//     QString text = ui->translationTextEditor->toPlainText();

//     text = text.left(text.lastIndexOf(' '));
//     text = text.left(text.lastIndexOf(' '));

//     ui->translationTextEditor->setPlainText(text);
// }

// void Translator::deletePressedEnglish(const QString& englishText){

//     // qDebug() << "========== deletePressedEnglish() START ==========";
//     // qDebug() << "Incoming updated English text:" << englishText;

//     // // 1. Clear the current Morse output
//     // qDebug() << "Clearing translatedTextLabel...";
//     // ui->translatedTextLabel->clear();

//     // // 2. Re-translate the entire remaining English text
//     // qDebug() << "Beginning full string retranslation...";

//     // for (QChar c : englishText)
//     // {
//     //     qDebug() << "Processing character:" << c;

//     //     if (c.isLetter())
//     //     {
//     //         qDebug() << " -> Letter detected. Emitting translateEnglishChar:" << c;
//     //         emit translateEnglishChar(c);
//     //         qDebug() << "   Label after letter emit:" << ui->translatedTextLabel->text();
//     //     }
//     //     else if (c == ' ')
//     //     {
//     //         qDebug() << " -> Space detected. Appending space to label.";
//     //         ui->translatedTextLabel->setText(ui->translatedTextLabel->text() + " ");
//     //         qDebug() << "   Label after space append:" << ui->translatedTextLabel->text();
//     //     }
//     //     else
//     //     {
//     //         qDebug() << " -> Ignored non-letter, non-space character:" << c;
//     //     }
//     // }
// }

// void Translator::endLetterMorse(){
//     QString text = ui->translationTextEditor->toPlainText();

//     QString lastLetter;
//     int i = text.length() - 1;

//     // iterate backward until space or start
//     while (i >= 0 && text[i] != ' ') {
//         lastLetter.prepend(text[i]);
//         i--;
//     }

//     qDebug() << "Last Morse letter:" << lastLetter;

//     emit translateMorseChar(lastLetter);
// }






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
    std::cout << "On Space Pressed Reached" << std::endl;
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

    std::cout << "Last morse char: " << lastMorseChar.toStdString() << std::endl;

    emit tryToTranslateMorseCharacter(lastMorseChar);
}

void Translator::onLetterKeyPressedEnglish(const QString& text){
    if(!this->inEnglishTypingMode){
        return;
    }

    emit translateEnglishText(ui->translationTextEditor->toPlainText());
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










