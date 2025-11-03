#ifndef COMMONDATACLASS_H
#define COMMONDATACLASS_H

#include <QObject>
#include <QMap>
#include <QString>
#include <QVariant>
#include "vtkPoints.h"
#include "AppCommon/vtkincludes.h"
#include "spdlog.h"
#include "Database/databaseclass.h"


class CommonDataClass: public QObject
{
    Q_OBJECT
public:
    explicit CommonDataClass(QObject *parent = nullptr);
    ~CommonDataClass() = default;
    DatabaseClass *m_objDatabaseclass;

    QMap<QString, QVariant> configData;
    QMap<QString, QVariant> cameraData;
    QMap<QString, QVariant> toolData;
    QMap<QString, QVariant> userData;

    QSqlDatabase m_qsqlPatientDb;
    QList<double*> resectionPlanesPlan;
    vtkPoints* m_vtkfemuredges ;
    vtkTransform* m_vtkfemtransform ;
    vtkPoints* m_vtktibedges ;
    vtkTransform* m_vtktibtransform ;
    double impthickfem_post =0;
    double   impthickfem_ant=0;

public slots:
    void slotConfigData(QMap<QString, QVariant> configurationData);
    void slotCameraData(QMap<QString, QVariant> camData);
    void slotToolData(QMap<QString, QVariant> toolsData);
    void slotUserData(QMap<QString, QVariant> usersData);
    void slotresectionPlanePlan(vtkPoints* edgesfem , vtkTransform* transformdataFem, vtkPoints* tibedges , vtkTransform* transformdataTib,double impthick_post, double impthick_ant);


signals:

    void signalGetConfigData(QMap<QString, QVariant> configData);
    void signalGetCameraData(QMap<QString, QVariant> cameraData);
    void signalGetToolData(QMap<QString, QVariant> toolData);
    void signalGetUserData(QMap<QString, QVariant> userData);
    void sigresectionPlanePlan(vtkPoints* femedges , vtkTransform* transformdataFem,vtkPoints* tibedges , vtkTransform* transformdataTib,  double impthick_post, double impthick_ant);

};

#endif // COMMONDATACLASS_H
