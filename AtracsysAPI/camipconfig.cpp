#include "camipconfig.h"

camIPConfig::camIPConfig(QObject *parent) : QObject(parent)
{

}
void camIPConfig::getIpAddressFromIni()
{
    //set from config file in build
    //        QSettings settings(QDir::currentPath() +"/Config_TKA/config_restAPI.ini", QSettings::IniFormat); // "D:\Robotic Surgery\POC_FIN\Build\Config_TKA\config_restAPI.INI"

    //        m_serverIP = settings.value("Network/IP").toString();
    //        m_serverPort = settings.value("Network/Port").toInt();
    //        m_femurRef = settings.value("Network/FemurReferenceMarker").toInt();
    //        m_tibiaRef = settings.value("Network/TibiaReferenceMarker").toInt();
    //        m_toolID = settings.value("Network/ToolID").toInt();
    //        m_toolFiducialNos = settings.value("Network/NumToolFiducials").toInt();
    //        m_FRefFiducialNos = settings.value("Network/NumFemurReferenceFiducials").toInt();
    //        m_TRefFiducialNos = settings.value("Network/NumTibiaReferenceFiducials").toInt();


    //        qDebug() << "SERVER IP:" << m_serverIP;
    //        qDebug() << "SERVER PORT:" << m_serverPort;
    //        qDebug() << "Tool ID:" << m_toolID;
    //        qDebug() << "NumToolFiducials:" << m_toolFiducialNos;
    //        qDebug() << "FemurReferenceMarker:" << m_femurRef;
    //        qDebug() << "NumFemurReferenceFiducials:" << m_FRefFiducialNos;
    //        qDebug() << "TibiaReferenceMarker:" << m_tibiaRef;
    //        qDebug() << "NumTibiaReferenceFiducials:" << m_TRefFiducialNos;


    //_____________________________bhavya______________________________//
    ////reading camera data from database
    QVariantList list = cameraData.begin().value().toList();
    qDebug()<<"Reading camera data from Database";
     SPDLOG_INFO("Reading camera data from Database");
    if (list.size() >= 3)
    {
        m_serverIP = list[1].toString().trimmed();
        m_serverPort = list[2].toInt();
        qDebug() << "SERVER IP:" << m_serverIP;   SPDLOG_INFO("SERVER IP: {}", m_serverIP.toUtf8().constData());
        qDebug() << "SERVER PORT:" << m_serverPort; SPDLOG_INFO("SERVER PORT: {}", m_serverPort);

        if (m_serverIP.isEmpty() || m_serverPort == 0)
        {
            SPDLOG_INFO("Server IP or Port is missing from camera data");
            //QMessageBox::warning(nullptr, "Missing Server Info","Server IP or Port is missing from camera data. Please update the value in settings");

            QString msg = "Server IP or Port is missing from camera data. Please update the value in settings. " ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Missing Server Info", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        }
    }

    //// reading tooldata from database
    qDebug()<<"Reading tooldata from Database";
     SPDLOG_INFO("Reading tooldata details from Database");

    for (auto it = toolData.begin(); it != toolData.end(); ++it)
    {
        QVariantList toolList = it.value().toList();

        qDebug()<<"camconfig"<<toolList;

        if (toolList.size() < 4) continue; // sanity check

        int index= toolList[0].toInt();
        int toolID = toolList[1].toInt();
        QString toolName = toolList[2].toString();
        int fiducialNo = toolList[3].toInt();

        //qDebug()<<"camconfig ...."<<index<<toolID<<toolName<<fiducialNo;

        if (toolName == "Probe")
        {
            m_toolID = toolID;
            m_toolFiducialNos = fiducialNo;
            //qDebug()<<"Probe"<<m_toolID<<m_toolFiducialNos;
        }
        else if (toolName == "FemurReferenceMarker")
        {
            m_femurRef = toolID;
            m_FRefFiducialNos = fiducialNo;
            //qDebug()<<"FemurMarker"<<m_femurRef<<m_FRefFiducialNos;
        }
        else if (toolName == "TibiaReferenceMarker")
        {
            m_tibiaRef = toolID;
            m_TRefFiducialNos = fiducialNo;
            //qDebug()<<"FemurMarker"<<m_tibiaRef<<m_TRefFiducialNos;
        }
    }

    qDebug() << "Tool ID:" << m_toolID;SPDLOG_INFO("Tool ID: {}", m_toolID);
    qDebug() << "NumToolFiducials:" << m_toolFiducialNos;SPDLOG_INFO("NumToolFiducials: {}", m_toolFiducialNos);
    qDebug() << "FemurReferenceMarker:" << m_femurRef;SPDLOG_INFO("FemurReferenceMarker: {}", m_femurRef);
    qDebug() << "NumFemurReferenceFiducials:" << m_FRefFiducialNos;SPDLOG_INFO("NumFemurReferenceFiducials: {}", m_FRefFiducialNos);
    qDebug() << "TibiaReferenceMarker:" << m_tibiaRef;SPDLOG_INFO("TibiaReferenceMarker: {}", m_tibiaRef);
    qDebug() << "NumTibiaReferenceFiducials:" << m_TRefFiducialNos;SPDLOG_INFO("NumTibiaReferenceFiducials: {}", m_TRefFiducialNos);
}

void camIPConfig::onCameraDataReceivedfromDB(QMap<QString, QVariant> cameraData)
{
    this->cameraData = cameraData;
    qDebug() << "RECEIVED CAMERA DATA:" << cameraData;

    SPDLOG_INFO("Received camera details from dB");
}

void camIPConfig::onToolDataReceivedfromDB(QMap<QString, QVariant> toolData)
{
    this->toolData=toolData;
    qDebug() << "RECEIVED TOOL DATA:" << toolData;
    SPDLOG_INFO("Received tool details from dB");
}
