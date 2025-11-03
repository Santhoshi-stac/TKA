#include "hipcenterapi.h"

hipcenterapi::hipcenterapi(QObject *parent) : QObject(parent)
{
    hipCenterApiManager = new QNetworkAccessManager(this);
    m_objHipCenterApiPoints = new hipcenterapipoints;
    connect(hipCenterApiManager, &QNetworkAccessManager::finished, this, &hipcenterapi::onFinished);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &hipcenterapi::sendReq);

}


void hipcenterapi::getHipUrl(const QString &url)
{
    m_url = url;
    timer->start(25);
}

void hipcenterapi::sendReq()
{
    QNetworkRequest hipRequest;
    hipRequest.setUrl(QUrl(m_url));
    hipCenterApiManager->get(hipRequest);
}


void hipcenterapi::onFinished(QNetworkReply *reply) {
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << "hipcenterapi::Error:" << reply->errorString();
        return;
    }

    QByteArray responseData = reply->readAll();
    QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);
    QJsonObject jsonObj = jsonDoc.object();
    QString connectionStatus = jsonObj.value("ConnectionStatus").toString();

    if (connectionStatus == "1") {
    qDebug()<<" collecting hipcenterapi ++++ collection status is 1";
    }

    else {
        qDebug()<<" collection status is not 1:: recheck connection";
    }

    emit signalConnectionStatus(connectionStatus);
    reply->deleteLater();
}
