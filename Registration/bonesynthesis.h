#ifndef BONESYNTHESIS_H
#define BONESYNTHESIS_H

#include <QObject>
#include <QDebug>
#include <QProcess>
#include <QDir>
#include <QElapsedTimer>
#include <qthread.h>

#include "spdlog.h"



class BoneSynthesis : public QObject
{
    Q_OBJECT
public:
    explicit BoneSynthesis(QObject *parent = nullptr);


signals:
    void finishedFem();
    void finishedTib();


public slots:

    void runMatlabEXE(QString );

};

#endif // BONESYNTHESIS_H
