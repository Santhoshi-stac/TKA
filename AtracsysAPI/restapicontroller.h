#ifndef RESTAPICONTROLLER_H
#define RESTAPICONTROLLER_H

#include <QObject>
#include <QDebug>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QThread>
#include <QTimer>
#include "AtracsysAPI/cameradata.h"
#include <QNetworkReply>
#include <QSettings>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QCoreApplication>
#include <QtConcurrent>

class restAPIController : public QObject
{
    Q_OBJECT
public:
    explicit restAPIController(QObject *parent = nullptr);
    ~restAPIController();

    cameraData *objcameraData;
    QString serverIP;
    int serverPort;
    bool running = false;
    bool boneTracking = false;
    bool lastCameraAlive = false;


public slots:
    void sendAPIreq();
    void InitializedataFetchFromRestAPI();
    void stopApi();
    void handleAPIResponse(const QJsonObject &response);

signals:
    void apiResponseReceived(const QJsonObject &response);
    void signalPopup();
    void signalPopupClose();



private:
    QTimer *requestTimer;
    QNetworkAccessManager *networkManager;
    QString currentUrl;
    QNetworkRequest request;


};

#endif // RESTAPICONTROLLER_H
