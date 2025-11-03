#include "jsondatasurface.h"

jsonDataSurface::jsonDataSurface(QObject *parent) : QObject(parent)
{

    qDebug() << "Main thread ID:" << QThread::currentThreadId();

    m_objRestAPIController = new restAPIController();
    m_objRestAPIController->moveToThread(&workerThread);

    connect(m_objRestAPIController, &restAPIController::apiResponseReceived, m_objRestAPIController, &restAPIController::handleAPIResponse);

    workerThread.start();
}



jsonDataSurface::~jsonDataSurface()
{
    workerThread.quit();
    workerThread.wait();
    delete m_objRestAPIController;
}
