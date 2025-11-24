#include "translator.h"
#include "ui_translator.h"

Translator::Translator(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Translator)
{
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
    if(inEnglishTypingMode){
        emit translateEnlishChar(ui->translationTextEditor->toPlainText().back());
    }
    else{
        if(ui->translationTextEditor->toPlainText().back() != ' ')
        // TODO go grab until the last space
        {}

    }

}



