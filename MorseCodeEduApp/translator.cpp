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

    ui->homeButton->setIcon(QIcon(":/imageFiles/homeIcon.png"));
    ui->homeButton->setIconSize(QSize(35,35));
    ui->switchTranslationsButton->setIcon(QIcon(":/imageFiles/swap.png"));
    ui->switchTranslationsButton->setIconSize(QSize(35,35));

    ui->translationTextEditor->setPlaceholderText("Type below...");


    connect(ui->homeButton
            , &QPushButton::clicked
            , this
            , [this](){emit homeButtonPressed();});

    connect(ui->switchTranslationsButton
            , &QPushButton::clicked
            , this
            , &Translator::switchTextEditorLabel);

    connect(ui->translationTextEditor
             , &QPlainTextEdit::textChanged
             , this
             , &Translator::translateText);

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
            , &MorseCodeModel::invalidMorseInput
            , this
            , &Translator::deleteInvalidMorseCharacter);

    // Deletion Connect Calls
    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::deletePressedMorse
            , this
            , &Translator::deletePressed);

    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::deletePressedEnglish
            , &model
            , &MorseCodeModel::translatorTranslateEnglish);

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
            , &MorsePlainTextEdit::letterKeyPressed
            , &model
            , &MorseCodeModel::translatorTranslateEnglish);

}

Translator::~Translator()
{
    delete ui;
}

void Translator::switchTextEditorLabel()
{
    inEnglishTypingMode = !inEnglishTypingMode;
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
        if(text.back() == ' '){
            text = text.removeLast();
            if(text.lastIndexOf(' ') != -1){
                emit translateMorseChar(text.right(text.lastIndexOf(' ')));
            }
            else{
                emit translateMorseChar(text);
            }
        }
    }
}

void Translator::getTranslationCharSize(){
    int charSize;
}

void Translator::appendTranslation(QString translatedText){
    std::cout << "append translation start " << translatedText.toStdString() << std::endl;
    ui->translatedTextLabel->setText(ui->translatedTextLabel->text().append(translatedText));
}

void Translator::deleteInvalidMorseCharacter(){
    QString text = ui->translationTextEditor->toPlainText();

    text = text.left(text.lastIndexOf(' '));
    text = text.left(text.lastIndexOf(' '));

    ui->translationTextEditor->setPlainText(text);
}

void Translator::deletePressed(QString& text){
    if (text == "" || text != " "){
        return;
    }
    QString newText = ui->textEditorLabel->text();
    newText = newText.left(newText.size() - 1);
    ui->textEditorLabel->setText(newText);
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

