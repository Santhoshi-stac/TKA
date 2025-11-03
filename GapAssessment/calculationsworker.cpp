#include "calculationsworker.h"

CalculationsWorker::CalculationsWorker(QObject *parent) : QObject(parent)
{
    // constructor
    m_objCalculations = new Calculations ();
    m_objCalculations->moveToThread(&workerThread);
    SPDLOG_INFO("CalculationsWorker");
}

CalculationsWorker::~CalculationsWorker()
{
    // destructor
    workerThread.quit();
    workerThread.wait();

    delete m_objCalculations;
}

void CalculationsWorker::slotStartWorker()
{
    SPDLOG_INFO("slotStartWorker");
    qDebug()<<" starting worker thread for caluclations ";
    workerThread.start();
}
