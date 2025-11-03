#ifndef IMAGESELECTIONPROCESS_H
#define IMAGESELECTIONPROCESS_H

#include <QWidget>
#include <QThread>
#include <QDebug>
#include <QDir>


class ImageSelectionProcess : public QWidget
{
    Q_OBJECT
public:
    explicit ImageSelectionProcess(QWidget *parent = nullptr);

    QString m_qstrDcmFull; //full dicom dir
    QString m_qstrDcmFemur; //femur dir
    QString m_qstrDcmTibia; //tibia dir



    QString m_qstrStlFull; //full knee stl
    QString m_qstrStlFemur; //femur stl
    QString m_qstrStlTibia; //tibia stl
    QString m_qstrmultMaskFemur;//multmask femur dir
    QString m_qstrmultMaskTibia;//multmask Tibia dir

    QString m_qsSelectedKnee;

signals:
    void signalLoadedDicom(const QString& qstrDcmFull, const QString& qstrDcmFemur, const QString qstrDcmTibia,const QString qstrselKnee);
    void signalLoadedStl(const QString& m_qstrStlFemur, const QString& m_qstrStlTibia);
    void signalKnee(const QString qselKnee);
    void signalSurgeryDetailsSave(QStringList selectedPatientDetails);

    void signalShowManualSeg(QString femmask, QString tibmask, QString browsepath);


public slots:
    void onWorkFinished(QString m_qsimagePath, QString qstrImageMode, QString m_qsSelectedknee);
    void setStlPaths(/*const QString& qstrStlFull,*/ const QString &qstrStlFemur, const QString qstrStlTibia) ;
    void setDicomDirectories(const QString& qstrDcmFull, const QString& qstrDcmFemur, const QString& qstrDcmTibia);
};

#endif // IMAGESELECTIONPROCESS_H
