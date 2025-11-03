#include "rmseworker.h"

RMSEWorker::RMSEWorker(QObject *parent) : QObject(parent)
{
    qDebug() << "Main thread ID:" << QThread::currentThreadId();

    m_objrmsevcalculation = new RMSEvcalculation;
    m_objrmsevcalculation->moveToThread(&worker);
    worker.start();
}

RMSEWorker::~RMSEWorker()
{
    worker.quit();
    worker.wait();
    delete m_objrmsevcalculation;
}
void RMSEWorker::slotdicomDataLoaded(vtkSmartPointer<vtkPolyData> polyData, QString anatomy)
{

    qDebug() << "RMSEvcalculation received DICOM data for:" << anatomy;

    if (anatomy == "Femur") {
   m_objrmsevcalculation->m_polyDataFemur = polyData;
    } else if (anatomy == "Tibia") {
         m_objrmsevcalculation->m_polyDataTibia = polyData;
    }
}
