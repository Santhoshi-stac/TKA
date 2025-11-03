#ifndef JSONDATASURFACE_H
#define JSONDATASURFACE_H

#include <QObject>
#include <qthread.h>
#include <AtracsysAPI/restapicontroller.h>


class jsonDataSurface : public QObject
{
    Q_OBJECT
public:
    explicit jsonDataSurface(QObject *parent = nullptr);
    ~jsonDataSurface();

    restAPIController *m_objRestAPIController;

signals:

public slots:


private:
    QThread workerThread;

};

#endif // JSONDATASURFACE_H
