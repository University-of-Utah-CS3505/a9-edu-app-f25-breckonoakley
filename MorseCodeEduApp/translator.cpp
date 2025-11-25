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

    // I changed this to morse cause my code wouldn't compile. You can change later
    connect(ui->translationTextEditor
            , &MorsePlainTextEdit::deletePressedMorse
            , this
            , &Translator::deletePressed);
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
    ui->translatedTextLabel->setText(ui->translatedTextLabel->text().append(translatedText));
}

void Translator::deleteInvalidMorseCharacter(){
    QString text = ui->translationTextEditor->toPlainText();

    text = text.left(text.lastIndexOf(' '));
    text = text.left(text.lastIndexOf(' '));

    ui->translationTextEditor->setPlainText(text);
}

void Translator::deletePressed(){
    if(!inEnglishTypingMode){
        QString text = ui->translationTextEditor->toPlainText();
        if (text[text.size()] == ' '){
            emit translateMorseChar(text.right(text.lastIndexOf(' ')));
        }
    }else{
        // emit translateFullText();
    }
}

