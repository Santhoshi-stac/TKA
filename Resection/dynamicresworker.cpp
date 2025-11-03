#include "dynamicresworker.h"

DynamicResWorker::DynamicResWorker(QObject *parent) : QObject(parent)
{
    qDebug()<<" dynamic worker thread "<<QThread::currentThreadId();
    SPDLOG_INFO("dynamic worker thread - resection {}", QThread::currentThreadId());

    m_objDynamicRes = new DynamicResection () ;
    m_objDynamicRes->moveToThread(&workerThread);

    workerThread.start();
}

DynamicResWorker::~DynamicResWorker()
{
    workerThread.quit();
    workerThread.wait();
    delete m_objDynamicRes;
}

void DynamicResWorker::slotCutPolyDataLoaded(vtkSmartPointer<vtkPolyData> polyData, QString anatomy)
{
    qDebug() << "RMSE resection calculation received DICOM data for:" << anatomy;

    if (anatomy == "Femur") {
        m_objDynamicRes->m_polyDataFemur = polyData;
    } else if (anatomy == "Tibia") {
        m_objDynamicRes->m_polyDataTibia = polyData;
    }
}
