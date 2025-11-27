#include "learnmodel.h"

LearnModel::LearnModel(const MorseCodeModel& source, QObject* parent)
    : MorseCodeModel(parent)
{
    this->resetLearnModel(source);
}

void LearnModel::resetLearnModel(const MorseCodeModel& source){
    this->morseDash = source.morseDash;
    this->morseDot = source.morseDot;
    this->morsePeriod = source.morsePeriod;
    this->morseSpace = source.morseSpace;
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
    this->characterPracticeMode = true;
}

void LearnModel::wordPracticeButtonPressed(){
    this->wordPracticeMode = true;
}

void LearnModel::sentencePracticeButtonPressed(){
    this->sentencePracticeMode = true;
}

// ---------- Character Selection Page ----------
void LearnModel::charactersSelected(const QSet<QChar>& characters){
    this->charactersToLearn = characters;
}

// ---------- Words Difficulty Selection Page ----------
void LearnModel::easyWordButtonPressed(){
    this->fillWordsToLearnSet("easy");
}
void LearnModel::mediumWordButtonPressed(){
    this->fillWordsToLearnSet("medium");
}
void LearnModel::hardWordButtonPressed(){
    this->fillWordsToLearnSet("hard");
}
