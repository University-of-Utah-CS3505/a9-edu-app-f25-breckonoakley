#ifndef WORDSEARCHMODEL_H
#define WORDSEARCHMODEL_H

#include <QObject>
#include <morsecodemodel.h>

class WordSearchModel : public QObject
{
    Q_OBJECT
public:
    explicit WordSearchModel(MorseCodeModel &model, QObject *parent = nullptr);

signals:
};

#endif // WORDSEARCHMODEL_H
