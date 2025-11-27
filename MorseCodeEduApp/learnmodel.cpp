#include "learnmodel.h"
#include <random>
#include <iostream>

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

// TODO
void LearnModel::fillWordsToLearnSet(const QString& filePath){

}
// TODO
void LearnModel::fillSentencesToLearnSet(){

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
}

// ---------- Character Selection Page ----------
void LearnModel::charactersSelected(const QSet<QChar>& characters){
    this->charactersToLearn = characters.values();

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
void LearnModel::easyWordButtonPressed(){
    this->easyWordMode = true;
    this->fillWordsToLearnSet("easy");
}
void LearnModel::mediumWordButtonPressed(){
    this->mediumWordMode = true;
    this->fillWordsToLearnSet("medium");
}
void LearnModel::hardWordButtonPressed(){
    this->hardWordMode = false;
    this->fillWordsToLearnSet("hard");
}

// ---------- Character Practice Page ----------
void LearnModel::onCharacterCorrectInput(){
    if(this->charactersToLearnIndex >= this->charactersToLearn.size()){
        static std::random_device rd;
        static std::mt19937 gen(rd());

        std::shuffle(this->charactersToLearn.begin(), this->charactersToLearn.end(), gen);
        this->charactersToLearnIndex = 0;
    }
    std::cout << "emitting next characters" << std::endl;
    emit nextCharacters(this->translateEnglishTextToMorseText(this->charactersToLearn[this->charactersToLearnIndex]), this->charactersToLearn[this->charactersToLearnIndex]);

    this->charactersToLearnIndex++;
}







