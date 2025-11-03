#ifndef HIPCENTERAPI_H
#define HIPCENTERAPI_H

#include <QObject>
#include <qnetworkaccessmanager.h>
#include <qjsonarray.h>
#include <QJsonDocument>
#include <qnetworkreply.h>
#include <qjsonobject.h>
#include <qdebug.h>
#include <qnetworkrequest.h>
#include <Registration/hipcenterapipoints.h>
#include <qsettings.h>
#include <qdir.h>
#include <QTimer>


class hipcenterapi : public QObject
{
    Q_OBJECT
public:
    explicit hipcenterapi(QObject *parent = nullptr);
    hipcenterapipoints* m_objHipCenterApiPoints;
//    void loadConfig();
    void getHipUrl(const QString &url);
    QString  serverIP ;
    int  serverPort;
    QTimer* timer;

signals:
    void signalConnectionStatus(QString c);

public slots:
    void sendReq();

private:
    QNetworkAccessManager *hipCenterApiManager;
    void onFinished(QNetworkReply *reply);
    QString m_url;

};

#endif // HIPCENTERAPI_H
