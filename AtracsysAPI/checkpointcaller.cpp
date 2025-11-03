#include "checkpointcaller.h"

CheckpointCaller::CheckpointCaller(QObject *parent) : QObject(parent)
{
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished, this, &CheckpointCaller::handleResponse);
}

void CheckpointCaller::sendRequest(QString serverIP, int serverPort, int toolID, int RefernceID, const QString& checkPointType)
{


    m_checkPointType = checkPointType;

    qDebug()<<" Type of Checkpoint"<<checkPointType;
    QString typeValue = (checkPointType == "FemurCheckPoint") ? "1" : "2";

    QString jsonData = QString("{\"ToolMarker\":\"%1\",\"ReferenceMarker\":\"%2\",\"Type\":\"%3\",\"StartDelay\":\"0\",\"Fiducialless\":true}")
            .arg(toolID)
            .arg(RefernceID)
            .arg(typeValue);  // Use dynamic type

    QUrl url = QString("http://%1:%2/CheckPoint")
            .arg(serverIP)
            .arg(serverPort);

    QUrlQuery query;
    query.addQueryItem("data", QString::fromUtf8(QUrl::toPercentEncoding(jsonData)));
    url.setQuery(query);

    QNetworkRequest request(url);
    networkManager->get(request);

    qDebug() << "Making request to:" << url.toString();

    m_serverIP = serverIP;
    m_serverPort = serverPort;

    m_refID = QString::number(RefernceID);
}



void CheckpointCaller::setCheckPointType(const QString& type)
{
    m_checkPointType = type;
    qDebug()<<"Status of Checkpoint:"<<type;
}

void CheckpointCaller::handleResponse(QNetworkReply *reply)
{
    qDebug() << "Inside handleResponse";

    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << "CheckpointCaller::Error:" << reply->errorString();
        reply->deleteLater();
        return;
    }

    QByteArray responseData = reply->readAll();
    QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);
    QJsonObject jsonObj = jsonDoc.object();

    QString status = jsonObj.value("Status").toString();
    reply->deleteLater();

    if (status != "1") {
        m_chkptStatus = false;
        emit signalCheckPointStatus(m_chkptStatus);
        qDebug() << "Checkpoint failed:" << jsonObj.value("ErrorMessage").toString();
        return;
    }

    m_chkptStatus = true;
    emit signalCheckPointStatus(m_chkptStatus);

    QJsonArray chkptArray = jsonObj.value("CheckPointPos").toArray();
    if (chkptArray.size() != 3) {
        qDebug() << "Invalid CheckPointPos format.";
        return;
    }

    QVector4D checkpointCam(chkptArray[0].toDouble(),
                            chkptArray[1].toDouble(),
                            chkptArray[2].toDouble(), 1.0);

    QUrl camUrl = QString("http://%1:%2/GetCameraData").arg(m_serverIP).arg(m_serverPort);
    QNetworkRequest camReq(camUrl);
    QNetworkAccessManager* camManager = new QNetworkAccessManager(this);

    connect(camManager, &QNetworkAccessManager::finished, this, [=](QNetworkReply* camReply) {
        if (camReply->error() != QNetworkReply::NoError) {
            qDebug() << "Camera data error:" << camReply->errorString();
            camReply->deleteLater();
            return;
        }

        QJsonDocument camDoc = QJsonDocument::fromJson(camReply->readAll());
        QJsonObject camObj = camDoc.object();
        camReply->deleteLater();

        QJsonArray markers = camObj.value("RegisteredMarkersList").toArray();
        QString refMarkerName = (m_checkPointType == "TibiaCheckPoint") ? m_refID : m_refID;

        qDebug() << "checkpoint refernce id value is " << m_refID;

        for (const QJsonValue& markerVal : markers) {
            QJsonObject marker = markerVal.toObject();
            if (marker["MarkerName"].toString() == refMarkerName) {
                QJsonObject rot = marker["Top"].toObject()["rotation"].toObject();
                QJsonObject pos = marker["Top"].toObject()["point"].toObject();

                double qx = rot["x"].toDouble();
                double qy = rot["y"].toDouble();
                double qz = rot["z"].toDouble();
                double qw = rot["w"].toDouble();

                double tx = pos["x"].toDouble();
                double ty = pos["y"].toDouble();
                double tz = pos["z"].toDouble();

                QQuaternion q(qw, qx, qy, qz);
                QMatrix3x3 rotMat = q.toRotationMatrix();

                QMatrix4x4 refTransform;
                refTransform.setToIdentity();
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        refTransform(i, j) = rotMat(i, j);

                refTransform.setColumn(3, QVector4D(tx, ty, tz, 1.0));

                QMatrix4x4 camToRef = refTransform.inverted();
                QVector4D checkpointRef = camToRef * checkpointCam;

                qDebug() << "CheckPointPos (Camera):" << checkpointCam.toVector3D();
                qDebug() << "CheckPointPos (" << refMarkerName << " Ref):" << checkpointRef.toVector3D();

                emit signalCheckPointPos(QVector<double>{checkpointRef.x(), checkpointRef.y(), checkpointRef.z()});
                return;
            }
        }

        qDebug() << "Reference marker" << refMarkerName << "not found in camera data.";

    });

    camManager->get(camReq);
}






