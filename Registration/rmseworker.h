#ifndef RMSEWORKER_H
#define RMSEWORKER_H

#include <QObject>
#include "rmsevcalculation.h"
#include <QThread>


class RMSEWorker: public QObject
{
    Q_OBJECT
public:
 explicit RMSEWorker(QObject *parent = nullptr);
    RMSEvcalculation *m_objrmsevcalculation;
    ~RMSEWorker();

public slots:
     void slotdicomDataLoaded(vtkSmartPointer<vtkPolyData> polyData, QString anatomy);

private:

    QThread worker;
};

#endif // RMSEWORKER_H
