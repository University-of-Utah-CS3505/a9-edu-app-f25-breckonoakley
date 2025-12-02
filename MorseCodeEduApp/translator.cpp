#include "translator.h"
#include "ui_translator.h"
#include <iostream>

Translator::Translator(MorseCodeModel& model, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Translator)
    , model(model)
{
    this->inEnglishTypingMode = true;

    ui->setupUi(this);

    this->setStyleSheet(
        // Background on the root widget
        "QWidget#Translator {"
        "    border-image: url(:/imageFiles/morseAppBG.png) 0 0 0 0 stretch stretch;"
        "}"
        // All internal containers transparent
        "QWidget#Translator QWidget {"
        "    background: transparent;"
        "}"
        );

    // Add softness to the entire layout
    ui->verticalLayout->setContentsMargins(20, 20, 20, 20);
    ui->verticalLayout->setSpacing(15);

    QString modernButtonStyle = R"(
    QPushButton {
        background: rgba(255, 255, 255, 0.45);
        border: 2px solid #5a4a3a;
        border-radius: 10px;
        padding: 6px 14px;
        font-size: 17px;
        color: #2b241c;
    }
    QPushButton:hover {
        background: rgba(255, 255, 255, 0.65);
    }
    QPushButton:pressed {
        background: rgba(255, 255, 255, 0.85);
    }
)";

    ui->switchTranslationsButton->setStyleSheet(modernButtonStyle);

    // Home button (icon-only clean)
    ui->homeButton->setFlat(true);
    ui->homeButton->setStyleSheet(
        "QPushButton {"
        "    background: transparent;"
        "    border: none;"
        "}"
        "QPushButton:hover {"
        "    background: rgba(255,255,255,0.2);"
        "    border-radius: 8px;"
        "}"
        );


    //-------------------------------------------------------------
    //  C. Display Label — big, clean title
    //-------------------------------------------------------------
    ui->displayLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 20px;"
        "    color: #2e261d;"
        "    background: rgba(255, 255, 255, 0.25);"
        "    border-radius: 6px;"
        "    padding: 8px;"
        "}"
        );

    ui->translatedTextLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 20px;"
        "    color: #2e261d;"
        "    background: rgba(255, 255, 255, 0.25);"
        "    border-radius: 6px;"
        "    padding: 8px;"
        "}"
        );

    ui->textEditorLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 18px;"
        "    font-weight: 600;"
        "    color: #3e3427;"
        "    padding-left: 5px;"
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

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));
    ui->switchTranslationsButton->setIcon(QIcon(":/imageFiles/swap.png"));
    ui->switchTranslationsButton->setIconSize(QSize(35,35));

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

    connect(this
            , &Translator::translateMorseChar
            , &model
            , &MorseCodeModel::translatorTranslateMorseChar);

    connect(this
            , &Translator::translateEnglishChar
            , &model
            , &MorseCodeModel::translatorTranslateEnglish);

    connect(&model
            , &MorseCodeModel::displayTranslation
            , this
            , &Translator::appendTranslation);

    connect(&model
            , &MorseCodeModel::isValidMorseInput
            , this
            , &Translator::deleteInvalidMorseCharacter);

    // Deletion Connect Calls
    // connect(ui->translationTextEditor
    //         , &MorsePlainTextEdit::deletePressedMorse
    //         , this
    //         , &Translator::translateText);

    connect(ui->translationTextEditor,
            &MorsePlainTextEdit::deletePressedEnglish,
            this,
            [this, &model](const QString &updatedText)
            {
                // 1. Clear the output label BEFORE translating
                ui->translatedTextLabel->clear();

                // 2. Now forward the updated English text to the model to translate it
                model.translatorTranslateEnglish(updatedText);
            });

    // Space Pressed Connect Calls
    // connect(ui->translationTextEditor
    //         , &MorsePlainTextEdit::threeSpacesPressed
    //         , this
    //         , &Translator::endSentence);

    // connect(ui->translationTextEditor
    //         , &MorsePlainTextEdit::twoSpacesPressed
    //         , this
    //         , &Translator::endWord);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::spacePressed
            , this
            , &Translator::endLetterMorse);


    // Letter + " " Pressed
    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::letterKeyPressedEnglish
            , &model
            , &MorseCodeModel::translatorTranslateEnglish);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::letterKeyPressedMorse
            , &model
            , &MorseCodeModel::translatorTranslateMorseChar);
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

    ui->translationTextEditor->clear();
    ui->translatedTextLabel->clear();

    if(inEnglishTypingMode){
        ui->textEditorLabel->setText("English");
        ui->displayLabel->setText("Morse");

    }
    else{
        ui->textEditorLabel->setText("Morse");
        ui->displayLabel->setText("English");
    }
    emit textEditorLabelChanged(inEnglishTypingMode);
}


void Translator::translateText(){
    QString text = ui->translationTextEditor->toPlainText();

    if(inEnglishTypingMode){
        std::cout << "emit translateEnglishChar" << std::endl;
        emit translateEnglishChar(text.back());
    }
    else{
        // if(text.back() == ' '){
        //     text = text.removeLast();
        //     if(text.lastIndexOf(' ') != -1){
        //         emit translateMorseChar(text.right(text.lastIndexOf(' ')));
        //     }
        //     else{
        //         emit translateMorseChar(text);
        //     }
        // }
    }
}

void Translator::getTranslationCharSize(){
    int charSize;
}

void Translator::appendTranslation(const QString translatedText){
    QString current = ui->translatedTextLabel->text();
    current.append(translatedText);
    ui->translatedTextLabel->setText(current);
}

void Translator::deleteInvalidMorseCharacter(){
    QString text = ui->translationTextEditor->toPlainText();

    text = text.left(text.lastIndexOf(' '));
    text = text.left(text.lastIndexOf(' '));

    ui->translationTextEditor->setPlainText(text);
}

void Translator::deletePressedEnglish(const QString& englishText){

    // qDebug() << "========== deletePressedEnglish() START ==========";
    // qDebug() << "Incoming updated English text:" << englishText;

    // // 1. Clear the current Morse output
    // qDebug() << "Clearing translatedTextLabel...";
    // ui->translatedTextLabel->clear();

    // // 2. Re-translate the entire remaining English text
    // qDebug() << "Beginning full string retranslation...";

    // for (QChar c : englishText)
    // {
    //     qDebug() << "Processing character:" << c;

    //     if (c.isLetter())
    //     {
    //         qDebug() << " -> Letter detected. Emitting translateEnglishChar:" << c;
    //         emit translateEnglishChar(c);
    //         qDebug() << "   Label after letter emit:" << ui->translatedTextLabel->text();
    //     }
    //     else if (c == ' ')
    //     {
    //         qDebug() << " -> Space detected. Appending space to label.";
    //         ui->translatedTextLabel->setText(ui->translatedTextLabel->text() + " ");
    //         qDebug() << "   Label after space append:" << ui->translatedTextLabel->text();
    //     }
    //     else
    //     {
    //         qDebug() << " -> Ignored non-letter, non-space character:" << c;
    //     }
    // }
}

void Translator::endLetterMorse(){
    QString text = ui->translationTextEditor->toPlainText();

    QString lastLetter;
    int i = text.length() - 1;

    // iterate backward until space or start
    while (i >= 0 && text[i] != ' ') {
        lastLetter.prepend(text[i]);
        i--;
    }

    qDebug() << "Last Morse letter:" << lastLetter;

    emit translateMorseChar(lastLetter);
}

