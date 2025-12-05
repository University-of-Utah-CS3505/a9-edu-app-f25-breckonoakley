/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Jacob Wixom
*/
#include "learnmodel.h"
#include <random>
#include <QFile>

LearnModel::LearnModel(const MorseCodeModel& source, QObject* parent)
    : MorseCodeModel(parent)
{
    this->resetLearnModel(source);
}

bool LearnModel::getInCharacterPracticeMode(){
    return this->characterPracticeMode;
}

bool LearnModel::getInWordPracticeMode(){
    return this->wordPracticeMode;
}

bool LearnModel::getInSentencePracticeMode(){
    return this->sentencePracticeMode;
}

void LearnModel::resetLearnModel(const MorseCodeModel& source){
    this->morseDash = source.morseDash;
    this->morseDot = source.morseDot;
    this->morsePeriod = source.morsePeriod;
    this->morseSpace = source.morseSpace;

    this->charactersToLearnIndex = 0;
    this->wordsToLearnIndex = 0;
    this->sentencesToLearnIndex = 0;
}

void LearnModel::setAllModesFalse(){
    this->characterPracticeMode = false;
    this->wordPracticeMode = false;
    this->easyWordMode = false;
    this->mediumWordMode = false;
    this->hardWordMode = false;
    this->sentencePracticeMode = false;
}

void LearnModel::fillVectorFromTextFile(const QString& filePath, QVector<QString>& vector){
    if(vector.size() > 0){
        vector.clear();
    }

    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        qWarning() << "Could not open file:" << filePath;
        return;
    }

    QTextStream in(&file);

    while(!in.atEnd()){
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) {
            vector.append(line);
        }
    }
}



// ---------------- SLOTS ----------------
// ---------- Main Learn Page ----------
void LearnModel::characterPracticeButtonPressed(){
    this->setAllModesFalse();
    this->characterPracticeMode = true;
}

void LearnModel::wordPracticeButtonPressed(){
    this->setAllModesFalse();
    this->wordPracticeMode = true;
}

void LearnModel::sentencePracticeButtonPressed(){
    this->setAllModesFalse();
    this->sentencePracticeMode = true;

    this->fillVectorFromTextFile(":/textFiles/Sentences.txt", this->sentencesToLearn);

    this->onSentenceCorrectInput();
}


// ---------- Character Selection Page ----------
void LearnModel::charactersSelected(const QSet<QChar>& characters){
    this->setAllModesFalse();
    this->characterPracticeMode = true;

    this->charactersToLearn = characters.values();

    // This will sort the vector of characters. Letters first, numbers last
    std::sort(this->charactersToLearn.begin(), this->charactersToLearn.end(), [](QChar a, QChar b) {

        bool aIsNumber = a.isDigit();
        bool bIsNumber = b.isDigit();

        if (aIsNumber != bIsNumber){
            return !aIsNumber;
        }

        return a < b;
    });

    this->onCharacterCorrectInput();
}


// ---------- Words Difficulty Selection Page ----------
void LearnModel::easyWordButtonPressedSlot(){
    this->setAllModesFalse();
    this->wordPracticeMode = true;
    this->easyWordMode = true;
    this->wordsToLearnIndex = 0;
    this->fillVectorFromTextFile(":/textFiles/EasyWords.txt", this->wordsToLearn);

    this->onWordCorrectInput();
}

void LearnModel::mediumWordButtonPressedSlot(){
    this->setAllModesFalse();
    this->wordPracticeMode = true;
    this->mediumWordMode = true;
    this->wordsToLearnIndex = 0;
    this->fillVectorFromTextFile(":/textFiles/MediumWords.txt", this->wordsToLearn);

    this->onWordCorrectInput();
}

void LearnModel::hardWordButtonPressedSlot(){
    this->setAllModesFalse();
    this->wordPracticeMode = true;
    this->hardWordMode = true;
    this->wordsToLearnIndex = 0;
    this->fillVectorFromTextFile(":/textFiles/HardWords.txt", this->wordsToLearn);

    this->onWordCorrectInput();
}


// ---------- Character Practice Page ----------
void LearnModel::onCharacterCorrectInput(){
    if(this->charactersToLearnIndex >= this->charactersToLearn.size()){
        static std::random_device rd;
        static std::mt19937 gen(rd());

        std::shuffle(this->charactersToLearn.begin(), this->charactersToLearn.end(), gen);
        this->charactersToLearnIndex = 0;
    }

    emit nextCharacters(this->translateEnglishTextToMorseText(this->charactersToLearn[this->charactersToLearnIndex]), this->charactersToLearn[this->charactersToLearnIndex]);

    this->charactersToLearnIndex++;
}


// ---------- Word Practice Page ----------
void LearnModel::onWordCorrectInput(){
    if(this->wordsToLearnIndex >= this->wordsToLearn.size() || wordsToLearnIndex == 0){
        static std::random_device rd;
        static std::mt19937 gen(rd());

        std::shuffle(this->wordsToLearn.begin(), this->wordsToLearn.end(), gen);
        this->wordsToLearnIndex = 0;
    }

    emit nextWord(this->translateEnglishTextToMorseText(this->wordsToLearn[this->wordsToLearnIndex]), this->wordsToLearn[this->wordsToLearnIndex]);

    this->wordsToLearnIndex++;
}


// ---------- Sentence Practice Page ----------
void LearnModel::onSentenceCorrectInput(){
    if(this->sentencesToLearnIndex >= this->sentencesToLearn.size() || sentencesToLearnIndex == 0){
        static std::random_device rd;
        static std::mt19937 gen(rd());

        std::shuffle(this->sentencesToLearn.begin(), this->sentencesToLearn.end(), gen);
        this->sentencesToLearnIndex = 0;
    }

    emit nextSentence(this->translateEnglishTextToMorseText(this->sentencesToLearn[this->sentencesToLearnIndex]), this->sentencesToLearn[this->sentencesToLearnIndex]);

    this->sentencesToLearnIndex++;
}







