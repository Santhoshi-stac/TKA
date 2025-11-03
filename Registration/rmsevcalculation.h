#ifndef RMSEVCALCULATION_H
#define RMSEVCALCULATION_H

#include <QObject>
#include <vtkPolydata.h>
#include <QVector3D>
#include <vtkTextActor.h>
#include <QDebug>
#include <QString>
#include <vtkTextProperty.h>
#include <qthread.h>
#include <QTimer>
#include <QFile>

class RMSEvcalculation : public QObject
{
    Q_OBJECT
public:
    explicit RMSEvcalculation(QObject *parent = nullptr);

    void setEnableRMSECalculation(bool enable);
    vtkSmartPointer<vtkPolyData> m_polyDataFemur;
    vtkSmartPointer<vtkPolyData> m_polyDataTibia;
    void startRMSELoop(QString anatomy, int intervalMs);
    QTimer* m_rmseTimer = nullptr;
    void stopRMSELoop();

    QString m_anatomy;
signals:
     void rmseCalculated(double rmse);

public slots:


    void receiveTibiaToolPosition(QVector3D position);
    void receiveFemurToolPosition(QVector3D position);
    void calculateRMSE(QString anatomy);


private:
    bool m_enableRMSECalculation = false;

    QVector3D m_toolTibiaCoord;
    QVector3D m_toolFemurCoord;

    QString textAct;

};

#endif // RMSEVCALCULATION_H
