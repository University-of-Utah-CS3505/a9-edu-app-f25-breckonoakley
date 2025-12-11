/*
    Team Name: SwoleMates
    Date: 12/5/2025

    Assignment 9: Educational App: Morse Code
    GitHub Link: https://github.com/University-of-Utah-CS3505/a9-edu-app-f25-breckonoakley.git
    GitHub Names: Jaywix, BreckonOakley, u1470229, kennice-bby, jenna-dawson, u1514030

    Who checked file for code style: Jacob Wixom and Breckon Oakley
*/
#include "morsecodemodel.h"
#include <vector>
#include <QDebug>
#include <QDir>
#include <QTimer>

using std::vector;
using std::make_pair;
using MORSEENUM::Morse;
using MORSEENUM::dot;
using MORSEENUM::dash;
using MORSEENUM::space;
using MORSEENUM::period;

MorseCodeModel::MorseCodeModel(QObject *parent)
    : QObject{parent}
{
    this->buildMaps();

    this->morseDot = '.';
    this->morseDash = '-';
    this->morseSpace = ' ';
    this->morsePeriod = "   ";

    beepSound = new QSoundEffect(this);
    beepSound->setSource(QUrl("qrc:/soundFiles/beep.wav"));

    // 1. Define the resource path
    // QUrl resourceUrl("qrc:/soundFiles/beep.wav");

    // // 2. Define the temporary local file path
    // QString tempDir = QDir::tempPath();
    // QString tempFileName = QDir::temp().filePath("beep.wav");

    // // 3. Copy the resource file to the temp path
    // QFile::remove(tempFileName); // Remove previous temp file if it exists
    // if (QFile::copy(resourceUrl.toString(), tempFileName))
    // {
    //     qDebug() << "Successfully copied resource to temp file:" << tempFileName;
    //     // 4. Set the QSoundEffect source to the local file
    //     beepSound->setSource(QUrl::fromLocalFile(tempFileName));
    // }
    // else
    // {
    //     qCritical() << "Failed to copy resource to temp file!";
    //     // Fallback: Try the resource directly just in case
    //     beepSound->setSource(resourceUrl);
    // }

    // // Check loading status after this:
    // if (!beepSound->isLoaded()) {
    //     qCritical() << "QSoundEffect still failed to load, even from temp file.";
    // }
    beepSound->setVolume(1.0f);
}

QChar MorseCodeModel::getMorseDot(){
    return this->morseDot;
}
QChar MorseCodeModel::getMorseDash(){
    return this->morseDash;
}

void MorseCodeModel::setMorseDot(QChar dot)
{

    this->morseDot = dot;

    emit morseDotChanged(dot);
}


void MorseCodeModel::setMorseDash(QChar dash)
{

    this->morseDash = dash;

    emit morseDashChanged(dash);
}

bool MorseCodeModel::validMorseChar(const QString& morseChar){
    vector<Morse> morseVector;
    this->fillMorseCharVector(morseChar, morseVector);

    return this->validMorseCharVector(morseVector);
}

bool MorseCodeModel::validEnglishText(const QString& englishText){
    for (QChar c : englishText){
        // Letters are considered valid
        if ((c >= 'A' && c <= 'Z')){
            continue;
        }

        // Numbers are considered valid
        if (c >= '0' && c <= '9'){
            continue;
        }

        // Period or space are considered valid
        if (c == '.' || c == ' '){
            continue;
        }

        return false;
    }

    return true;
}

bool MorseCodeModel::validMorseCharVector(const vector<Morse>& morseCharVector){
    auto it = this->morseToEnglishMap.find(morseCharVector);

    if (it != this->morseToEnglishMap.end()){
        return true;
    }

    return false;
}

bool MorseCodeModel::checkEnglishInputMatchesMorseChar(const QString& englishChar, const QString& morseChar){
    if(!this->validEnglishText(englishChar)){
        return false;
    }

    vector<Morse> morseVector;
    this->fillMorseCharVector(morseChar, morseVector);

    return this->englishToMorseMap.at(englishChar) == morseVector;
}

bool MorseCodeModel::checkMorseInputMatchesEnglishChar(const QString& morse, const QString& englishChar){
    vector<Morse> morseVector;
    this->fillMorseCharVector(morse, morseVector);

    if (!this->validMorseCharVector(morseVector) || !this->validEnglishText(englishChar)){
        return false;
    }

    return this->englishToMorseMap.at(englishChar) == morseVector;
}

QString MorseCodeModel::translateEnglishTextToMorseText(const QString& englishText){
    vector<Morse> morseTextVector;

    for(int i = 0; i < englishText.size(); i++){
        this->fillMorseTextVectorFromEnglish(englishText[i], morseTextVector);

        if(morseTextVector.size() > 0 && (morseTextVector.back() == dash || morseTextVector.back() == dot)){
            morseTextVector.push_back(space);
        }
    }

    return convertMorseTextVectorToString(morseTextVector);
}

QString MorseCodeModel::translateMorseCharToEnglishChar(const QString& morseChar){
    vector<Morse> morseCharVector;
    this->fillMorseCharVector(morseChar, morseCharVector);

    if(!this->validMorseCharVector(morseCharVector)){
        return "";
    }

    return this->morseToEnglishMap.at(morseCharVector);
}

QString MorseCodeModel::convertMorseTextVectorToString(const vector<Morse>& morseTextVector){
    QString morseString;

    for(int i = 0; i < morseTextVector.size(); i++){
        if(morseTextVector[i] == period){
            morseString += this->morsePeriod;
        }
        else if(morseTextVector[i] == space){
            morseString += this->morseSpace;
        }
        else if(morseTextVector[i] == dot){
            // morseString += this->morseDot;
            morseString += '.';

        }
        else if(morseTextVector[i] == dash){
            // morseString += this->morseDash;
            morseString += '-';

        }
    }

    return morseString;
}

void MorseCodeModel::fillMorseCharVector(const QString& morseChar, vector<Morse>& morseVector){
    if(morseChar == " "){
        morseVector.push_back(space);
        return;
    }

    if(morseChar == "  "){
        morseVector.push_back(period);
        return;
    }

    for(int i = 0; i < morseChar.size(); i++){
        // if(morseChar[i] == this->morseDash){
        //     morseVector.push_back(dash);
        // }
        // else if(morseChar[i] == this->morseDot){
        //     morseVector.push_back(dot);
        // }
        if(morseChar[i] == "-"){
            morseVector.push_back(dash);
        }
        else if(morseChar[i] == "."){
            morseVector.push_back(dot);
        }
    }
}

void MorseCodeModel::playSound() {
    this->beepSound->play();
}

void MorseCodeModel::stopSound() {
    this->beepSound->stop();
}

void MorseCodeModel::playSoundFromMorseText(const QString& text, int timeUnit) {
    int time = 0;
    QTimer timer;
    timer.setTimerType(Qt::PreciseTimer);
    for (QChar c : text) {
        if (c == '.') {
            timer.singleShot(time, this, &MorseCodeModel::playSound);
            time += timeUnit;
            timer.singleShot(time, this, &MorseCodeModel::stopSound);
        }
        else if (c == '-') {
            timer.singleShot(time, this, &MorseCodeModel::playSound);
            time += timeUnit * 3;
            timer.singleShot(time, this, &MorseCodeModel::stopSound);
        }
        else if (c == ' ') {
            time += timeUnit * 2;
        }
        time += timeUnit;
    }
}

void MorseCodeModel::fillMorseTextVectorFromMorse(const QString& morseText, vector<Morse>& morseVector){
    for(int i = 0; i < morseText.size(); i++){
        if(morseText[i] == ' '){
            morseVector.push_back(space);
        }
        // else if(morseText[i] == '.'){
        //     morseVector.push_back(period);
        // }
        else if(morseText[i] == "-"){
            morseVector.push_back(dash);
        }
        else if(morseText[i] == "."){
            morseVector.push_back(dot);
        }
    }
}

void MorseCodeModel::fillMorseTextVectorFromEnglish(const QString& englishText, vector<Morse>& morseVector){
    for(int i = 0; i < englishText.size(); i++){
        if(this->validEnglishText(englishText[i])){
            for(Morse morse : this->englishToMorseMap.at(englishText[i])){
                morseVector.push_back(morse);
            }
        }
    }
}

void MorseCodeModel::buildMaps(){
    // ---------- ENGLISH TO MORSE/MORSE TO ENGLISH ----------
    // Period
    this->englishToMorseMap.insert(make_pair('.', vector<Morse> {period}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {period}, '.'));

    // Space
    this->englishToMorseMap.insert(make_pair(' ', vector<Morse> {space}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {space}, ' '));

    // ---------- Letters ----------
    // A
    this->englishToMorseMap.insert(make_pair('A', vector<Morse> {dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash}, 'A'));

    // B
    this->englishToMorseMap.insert(make_pair('B', vector<Morse> {dash, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dot, dot}, 'B'));

    // C
    this->englishToMorseMap.insert(make_pair('C', vector<Morse> {dash, dot, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dash, dot}, 'C'));

    // D
    this->englishToMorseMap.insert(make_pair('D', vector<Morse> {dash, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dot}, 'D'));

    // E
    this->englishToMorseMap.insert(make_pair('E', vector<Morse> {dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot}, 'E'));

    // F
    this->englishToMorseMap.insert(make_pair('F', vector<Morse> {dot, dot, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dash, dot}, 'F'));

    // G
    this->englishToMorseMap.insert(make_pair('G', vector<Morse> {dash, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dot}, 'G'));

    // H
    this->englishToMorseMap.insert(make_pair('H', vector<Morse> {dot, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dot}, 'H'));

    // I
    this->englishToMorseMap.insert(make_pair('I', vector<Morse> {dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot}, 'I'));

    // J
    this->englishToMorseMap.insert(make_pair('J', vector<Morse> {dot, dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dash, dash}, 'J'));

    // K
    this->englishToMorseMap.insert(make_pair('K', vector<Morse> {dash, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dash}, 'K'));

    // L
    this->englishToMorseMap.insert(make_pair('L', vector<Morse> {dot, dash, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dot, dot}, 'L'));

    // M
    this->englishToMorseMap.insert(make_pair('M', vector<Morse> {dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash}, 'M'));

    // N
    this->englishToMorseMap.insert(make_pair('N', vector<Morse> {dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot}, 'N'));

    // O
    this->englishToMorseMap.insert(make_pair('O', vector<Morse> {dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dash}, 'O'));

    // P
    this->englishToMorseMap.insert(make_pair('P', vector<Morse> {dot, dash, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dash, dot}, 'P'));

    // Q
    this->englishToMorseMap.insert(make_pair('Q', vector<Morse> {dash, dash, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dot, dash}, 'Q'));

    // R
    this->englishToMorseMap.insert(make_pair('R', vector<Morse> {dot, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dot}, 'R'));

    // S
    this->englishToMorseMap.insert(make_pair('S', vector<Morse> {dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot}, 'S'));

    // T
    this->englishToMorseMap.insert(make_pair('T', vector<Morse> {dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash}, 'T'));

    // U
    this->englishToMorseMap.insert(make_pair('U', vector<Morse> {dot, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dash}, 'U'));

    // V
    this->englishToMorseMap.insert(make_pair('V', vector<Morse> {dot, dot, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dash}, 'V'));

    // W
    this->englishToMorseMap.insert(make_pair('W', vector<Morse> {dot, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dash}, 'W'));

    // X
    this->englishToMorseMap.insert(make_pair('X', vector<Morse> {dash, dot, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dot, dash}, 'X'));

    // Y
    this->englishToMorseMap.insert(make_pair('Y', vector<Morse> {dash, dot, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dash, dash}, 'Y'));

    // Z
    this->englishToMorseMap.insert(make_pair('Z', vector<Morse> {dash, dash, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dot, dot}, 'Z'));


    // ---------- Numbers ----------
    // 0
    this->englishToMorseMap.insert(make_pair('0', vector<Morse> {dash, dash, dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dash, dash, dash}, '0'));

    // 1
    this->englishToMorseMap.insert(make_pair('1', vector<Morse> {dot, dash, dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dash, dash, dash, dash}, '1'));

    // 2
    this->englishToMorseMap.insert(make_pair('2', vector<Morse> {dot, dot, dash, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dash, dash, dash}, '2'));

    // 3
    this->englishToMorseMap.insert(make_pair('3', vector<Morse> {dot, dot, dot, dash, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dash, dash}, '3'));

    // 4
    this->englishToMorseMap.insert(make_pair('4', vector<Morse> {dot, dot, dot, dot, dash}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dot, dash}, '4'));

    // 5
    this->englishToMorseMap.insert(make_pair('5', vector<Morse> {dot, dot, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dot, dot, dot, dot, dot}, '5'));

    // 6
    this->englishToMorseMap.insert(make_pair('6', vector<Morse> {dash, dot, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dot, dot, dot, dot}, '6'));

    // 7
    this->englishToMorseMap.insert(make_pair('7', vector<Morse> {dash, dash, dot, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dot, dot, dot}, '7'));

    // 8
    this->englishToMorseMap.insert(make_pair('8', vector<Morse> {dash, dash, dash, dot, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dash, dot, dot}, '8'));

    // 9
    this->englishToMorseMap.insert(make_pair('9', vector<Morse> {dash, dash, dash, dash, dot}));
    this->morseToEnglishMap.insert(make_pair(vector<Morse> {dash, dash, dash, dash, dot}, '9'));
}



// ---------- SLOTS ----------
void MorseCodeModel::translatorTranslateMorseChar(const QString& morseChar){
    emit displayTranslation(translateMorseCharToEnglishChar(morseChar));
}

void MorseCodeModel::translatorTranslateEnglish(const QString& english){
    emit displayTranslation(this->translateEnglishTextToMorseText(english));
}

void MorseCodeModel::translatorIsValidEnglishInput(const QString& englishText){
    emit isValidEnglishInput(this->validEnglishText(englishText));
}

void MorseCodeModel::translatorIsValidMorseCharInput(const QString& morseChar){
    emit isValidMorseInput(this->validMorseChar(morseChar));
}

void MorseCodeModel::translatorMorseCharInputMatchesEnglish(const QString& morseChar, const QString& englishChar){
    emit inputsMatchCorrectTranslation(this->translateMorseCharToEnglishChar(morseChar) == englishChar);
}

void MorseCodeModel::translatorEnglishInputMatchesMorse(const QString& englishText, const QString& morseText){
    emit inputsMatchCorrectTranslation(this->translateEnglishTextToMorseText(englishText) == morseText);
}




