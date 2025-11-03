#ifndef BONESYNTHESISTHREAD_H
#define BONESYNTHESISTHREAD_H

#include <QObject>
#include "Registration/bonesynthesis.h"
#include <QThread>

class BoneSynthesisThread : public QObject
{
    Q_OBJECT
public:
    explicit BoneSynthesisThread(QObject *parent = nullptr);
    ~BoneSynthesisThread();

    BoneSynthesis *m_objBoneSynthesis;

signals:

public slots:

private:
    QThread workerThread;

};

#endif // BONESYNTHESISTHREAD_H
