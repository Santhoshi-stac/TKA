#ifndef LASERCALLER_H
#define LASERCALLER_H


#include <QObject>
#include <QTimer>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QUrlQuery>

class lasercaller : public QObject
{
    Q_OBJECT
public:
    explicit lasercaller(QObject *parent = nullptr);
    void makeCall(QString serverIP, int serverPort);

    void stopLasers(QString serverIP, int serverPort);

    void statuslaser(QString serverIP, int serverPort);
    QString globallaser_response;



    private slots:
        void handleResponse(QNetworkReply *reply);

    private:
        QNetworkAccessManager *networkManager;

};

#endif // LASERCALLER_H
