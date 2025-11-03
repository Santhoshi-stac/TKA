#ifndef CHECKPOINTCALLER_H
#define CHECKPOINTCALLER_H

#include <QObject>
#include <qnetworkaccessmanager.h>
#include <QUrlQuery>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <qmessagebox.h>
#include <qtimer.h>
#include <QQuaternion>
#include <QMatrix4x4>
#include <QMatrix3x3>
#include <QVector4D>
#include <QVector3D>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QNetworkAccessManager>
#include <QUrl>
#include <QDebug>


class CheckpointCaller : public QObject
{
    Q_OBJECT
public:
    explicit CheckpointCaller(QObject *parent = nullptr);
    //void sendRequest(QString serverIP, int serverPort, int toolID, int RefernceID);
	    void sendRequest(QString serverIP, int serverPort, int toolID, int RefernceID, const QString& checkPointType);
																			
    void handleResponse(QNetworkReply *reply);
			 void handleResponse1(QNetworkReply *reply);
    void setCheckPointType(const QString& type);								   
    bool m_chkptStatus = false;
				    QString m_checkPointType ; // Default
						 
  //void fetchFemurCheckpointFromCamera();
    //void onCameraDataReceived(QNetworkReply *reply);

signals:
    void signalCheckPointPos(QVector<double> checkpointPosVector);
    void signalRefPos(QVector<QVector<double> > refPosVector);
    void signalCheckPointStatus(bool st);

private:
    QNetworkAccessManager *networkManager;
QString m_serverIP;
int m_serverPort;

QString m_refID;
};

#endif // CHECKPOINTCALLER_H
