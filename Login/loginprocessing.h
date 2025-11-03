#ifndef LOGINPROCESSING_H
#define LOGINPROCESSING_H

#include <QObject>
#include <QDebug>

class LoginProcessing : public QObject
{
    Q_OBJECT
public:
    explicit LoginProcessing(QObject *parent = nullptr);

signals:

public slots:
//    void slotLoginRequested(QString user, QString pw);

};

#endif // LOGINPROCESSING_H
