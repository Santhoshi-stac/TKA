#ifndef CAMIPCONFIG_H
#define CAMIPCONFIG_H

#include <QObject>
#include <QSettings>
#include <QString>
#include <QDebug>
#include <QDir>
#include <QMessageBox>
#include "spdlog.h"

class camIPConfig : public QObject
{
    Q_OBJECT
public:
    explicit camIPConfig(QObject *parent = nullptr);
    void getIpAddressFromIni() ;

    QString m_serverIP;
    int m_serverPort;
    int m_femurRef;
    int m_tibiaRef;
    int m_toolID;
    int m_toolFiducialNos;
    int m_FRefFiducialNos;
    int m_TRefFiducialNos;
    //bhavya
    QMap<QString, QVariant> cameraData;
    QMap<QString, QVariant> toolData;

public slots:
    void onCameraDataReceivedfromDB(QMap<QString, QVariant> cameraData);
    void onToolDataReceivedfromDB(QMap<QString, QVariant> toolData);
};

#endif // CAMIPCONFIG_H
