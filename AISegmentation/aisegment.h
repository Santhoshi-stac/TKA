#ifndef AISEGMENT_H
#define AISEGMENT_H

#include <QObject>
#include <QDir>
#include <QDebug>
//#include <windows.h>
//#include <shellapi.h>
#include <QProcess>

class aiSegment: public QObject
{
    Q_OBJECT
public:
    explicit aiSegment(QObject *parent = nullptr);

    QProcess* process = nullptr;

signals:
    void signalSaksDone();
    void signalSaksFailed();

public slots:
    void doSAKS();
    void slotdcmDir(QString st);
    void slotPhantomPat(int value);

private:
    QString dcmPath;
    QString outputPath;
    QString m_qstrVal;// = "-800";

};

#endif // AISEGMENT_H
