#ifndef DYNAMICRESWORKER_H
#define DYNAMICRESWORKER_H

#include <QObject>
#include <QThread>
#include <QTimer>
#include "Resection/dynamicresection.h"
#include "spdlog.h"

class DynamicResWorker : public QObject
{
    Q_OBJECT
public:
    explicit DynamicResWorker(QObject *parent = nullptr);
    ~DynamicResWorker();

    DynamicResection *m_objDynamicRes;

signals:

public slots:
    void slotCutPolyDataLoaded(vtkSmartPointer<vtkPolyData> polyData, QString anatomy);

private:
    QThread workerThread;

};

#endif // DYNAMICRESWORKER_H
