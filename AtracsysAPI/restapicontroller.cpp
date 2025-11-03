#include "restapicontroller.h"


restAPIController::restAPIController(QObject *parent) : QObject(parent)
{
    objcameraData = new cameraData;
    networkManager = new QNetworkAccessManager(this);

}


void restAPIController::sendAPIreq()
{
    QElapsedTimer timer;
    timer.start();  // Start the timer before sending the request

    QNetworkReply *reply = networkManager->get(request);

    QString endpoint = reply->url().path();
    //     qDebug() << "endpoint:" << endpoint;

    connect(reply, &QNetworkReply::finished, this, [this, reply, timer]() {
        qint64 elapsedTime = timer.elapsed();

        if (reply->error() == QNetworkReply::NoError)
        {
            QJsonDocument jsonResponse = QJsonDocument::fromJson(reply->readAll());
            emit apiResponseReceived(jsonResponse.object());          
            emit signalPopupClose();


        }
        else
        {
            emit signalPopup();
            qDebug() << "restAPIWorker Error:" << reply->errorString();
            qDebug() << "Request failed after" << elapsedTime << "ms";



        }

        reply->deleteLater();  // Ensure reply is deleted properly

        if (running) {
          sendAPIreq();
        }


    });
}

void restAPIController::InitializedataFetchFromRestAPI()
{
    currentUrl = QString("http://%1:%2/GetCameraData") .arg(serverIP) .arg(serverPort);
    request.setUrl(QUrl(currentUrl));
    request.setRawHeader("Connection", "keep-alive");  // Keep the connection alive

    running = true;

    sendAPIreq();

}



void restAPIController::stopApi()
{
    qDebug()<<" stopping camera api";
    running = false;
}

void restAPIController::handleAPIResponse(const QJsonObject &response)
{
    objcameraData->fromJson(response);

    if(boneTracking){
        objcameraData->initBoneTracking(response);
    }

}

restAPIController::~restAPIController()
{
    delete objcameraData;

}


/*

#include "restapicontroller.h"

restAPIController::restAPIController(QObject *parent) : QObject(parent)
{
    objcameraData = new cameraData;
    networkManager = new QNetworkAccessManager(this);

    // Initialize timer
    requestTimer = new QTimer(this);
    connect(requestTimer, &QTimer::timeout, this, &restAPIController::sendAPIreq);
}

void restAPIController::sendAPIreq()
{
    QElapsedTimer timer;
    timer.start();

    QNetworkReply *reply = networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply, timer]() {
        qint64 elapsedTime = timer.elapsed();

        if (reply->error() == QNetworkReply::NoError)
        {
            QJsonDocument jsonResponse = QJsonDocument::fromJson(reply->readAll());
            emit apiResponseReceived(jsonResponse.object());
            qDebug() << "API request completed successfully in" << elapsedTime << "ms";
        }
        else
        {
            qDebug() << "restAPIWorker Error:" << reply->errorString();
            qDebug() << "Request failed after" << elapsedTime << "ms";
        }

        reply->deleteLater();  // Proper cleanup
    });
}

void restAPIController::InitializedataFetchFromRestAPI()
{
    currentUrl = QString("http://%1:%2/GetCameraData").arg(serverIP).arg(serverPort);
    request.setUrl(QUrl(currentUrl));
    request.setRawHeader("Connection", "keep-alive");

//    running = true;

    // Start periodic API requests (e.g., every 1000ms)
    requestTimer->start(15);  // Adjust interval as needed
}

void restAPIController::stopTimer()
{
//    running = false;
    requestTimer->stop();
}

void restAPIController::handleAPIResponse(const QJsonObject &response)
{
    objcameraData->fromJson(response);
}

restAPIController::~restAPIController()
{
    delete objcameraData;
}

*/
