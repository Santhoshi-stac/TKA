#include "commondataclass.h"

CommonDataClass::CommonDataClass(QObject *parent) : QObject(parent)
{
     SPDLOG_INFO("CommonDataClass");
    m_objDatabaseclass = DatabaseClass::getInstance();  // Use Singleton

    connect(m_objDatabaseclass,&DatabaseClass::signalConfigData,this,&CommonDataClass::slotConfigData);
    emit m_objDatabaseclass->signalConfigData(m_objDatabaseclass->configData);
    connect(m_objDatabaseclass,&DatabaseClass::signalCameraData,this,&CommonDataClass::slotCameraData);
    emit m_objDatabaseclass->signalCameraData(m_objDatabaseclass->cameraData);
    connect(m_objDatabaseclass,&DatabaseClass::signalToolData,this,&CommonDataClass::slotToolData);
    emit m_objDatabaseclass->signalToolData(m_objDatabaseclass->toolData);
    connect(m_objDatabaseclass,&DatabaseClass::signalUserData,this,&CommonDataClass::slotUserData);
    emit m_objDatabaseclass->signalUserData(m_objDatabaseclass->userData);

    m_vtkfemuredges = vtkPoints::New();
    m_vtktibedges = vtkPoints::New();
    m_vtkfemtransform = vtkTransform::New();
    m_vtktibtransform = vtkTransform::New();

    // Insert 8 points, all at (0, 0, 0)
    for (int i = 0; i < 8; ++i) {
        m_vtkfemuredges->InsertNextPoint(0.0, 0.0, 0.0);
        m_vtktibedges->InsertNextPoint(0.0, 0.0, 0.0);
    }
    m_vtkfemtransform->Identity();
    m_vtktibtransform->Identity();

}
void CommonDataClass::slotConfigData(QMap<QString, QVariant> configurationData){
    configData=configurationData;
    qDebug()<<"configdata inside commondata"<<configData;
    SPDLOG_INFO("slotConfigData");
    emit signalGetConfigData(configData);

}

void CommonDataClass::slotCameraData(QMap<QString, QVariant> camData){
    qDebug()<<"slotCameraData";
     SPDLOG_INFO("slotCameraData");
    cameraData=camData;
    emit signalGetCameraData(cameraData);

}

void CommonDataClass::slotToolData(QMap<QString, QVariant> toolsData){
     SPDLOG_INFO("slotToolData");
    toolData=toolsData;
    emit signalGetToolData(toolData);
}

void CommonDataClass::slotUserData(QMap<QString, QVariant> usersData){
     SPDLOG_INFO("slotUserData");
    userData=usersData;
    emit signalGetUserData(userData);
}

void CommonDataClass::slotresectionPlanePlan(vtkPoints* edgesfem , vtkTransform* transformdataFem, vtkPoints* tibedges , vtkTransform* transformdataTib,double impthick_post, double impthick_ant)
{

    m_vtkfemuredges= edgesfem;
    m_vtkfemtransform = transformdataFem;
    m_vtktibedges= tibedges;
    m_vtktibtransform = transformdataTib;
    impthickfem_ant = impthick_ant;
    impthickfem_post = impthickfem_post;
    qDebug()<<"Plane details saved";
     SPDLOG_INFO("slotresectionPlane planning details saved");

}
