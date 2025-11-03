#include "bonesynthesisthread.h"

BoneSynthesisThread::BoneSynthesisThread(QObject *parent) : QObject(parent)
{

    qDebug()<<" bone syn thread class ";
    m_objBoneSynthesis = new BoneSynthesis();
    m_objBoneSynthesis->moveToThread(&workerThread);
    qDebug() << "runMatlabEXE Main thread ID:" << QThread::currentThreadId();

    workerThread.start();
}


BoneSynthesisThread::~BoneSynthesisThread()
{
    workerThread.quit();
    workerThread.wait();
    delete m_objBoneSynthesis;
}
