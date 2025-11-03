#include "lasercaller.h"

lasercaller::lasercaller(QObject *parent) : QObject(parent)
{
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished, this, &lasercaller::handleResponse);
}


void lasercaller::makeCall(QString serverIP, int serverPort)
{
    QUrl url = QString("http://%1:%2/Lasers") .arg(serverIP) .arg(serverPort);

    QUrlQuery query;
    query.addQueryItem("data", "{\"Mode\":\"1\"}");

    url.setQuery(query);

    QNetworkRequest request;
    request.setUrl(QUrl(url));
    networkManager->get(request);
    qDebug() << "Making request to:" << url;


}



void lasercaller::stopLasers(QString serverIP, int serverPort)
{
    QUrl url  = QString("http://%1:%2/Lasers").arg(serverIP) .arg(serverPort);

    QUrlQuery query;
    query.addQueryItem("data", "{\"Mode\":\"0\"}");

    // Add the query to the URL
    url.setQuery(query);

    QNetworkRequest request;
    request.setUrl(QUrl(url));
    networkManager->get(request);
    qDebug() << "Making request to:" << url;
}


void lasercaller::statuslaser(QString serverIP, int serverPort)
{
    QUrl url  = QString("http://%1:%2/Lasers").arg(serverIP) .arg(serverPort);

    QUrlQuery query;
    query.addQueryItem("data", "{\"Mode\":\"2\"}");

    // Add the query to the URL
    url.setQuery(query);

    QNetworkRequest request;
    request.setUrl(QUrl(url));
    networkManager->get(request);
    qDebug() << "Making request to:" << url;
}




void lasercaller::handleResponse(QNetworkReply *reply)
{
    if (reply->error() == QNetworkReply::NoError) {
        globallaser_response = reply->readAll();
        qDebug() << "Response received:" << globallaser_response;
    } else {
        qDebug() << "Error:" << reply->errorString();
    }
    reply->deleteLater();
}
