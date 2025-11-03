#include "imageselectionprocess.h"

ImageSelectionProcess::ImageSelectionProcess(QWidget *parent) : QWidget(parent)
{


}


void ImageSelectionProcess::onWorkFinished(QString m_qsimagePath, QString qstrImageMode, QString m_qsSelectedknee)
{
    qDebug() << "onWorkFinished";

    //progressDialog->setValue(98); //commented by anagha

    m_qstrDcmFull = m_qsimagePath;
    m_qsSelectedKnee = m_qsSelectedknee;

    qDebug()<<"m_qstrDcmFull in onWorkFinished "<<m_qstrDcmFull;

//    m_qstrDcmFemur = QDir::currentPath() + "/MLSegmentation_v4/output/mask/Femur";
//    m_qstrDcmTibia = QDir::currentPath() + "/MLSegmentation_v4/output/mask/Tibia";
//    setDicomDirectories(m_qstrDcmFull,m_qstrDcmFemur,m_qstrDcmTibia);
//    //sneha
//    m_qstrmultMaskFemur = QDir::currentPath() + "/MLSegmentation_v4/output/multmask/Femur";
//    m_qstrmultMaskTibia = QDir::currentPath() + "/MLSegmentation_v4/output/multmask/Tibia";

    m_qstrDcmFemur = QDir::currentPath() + "/MLSegmentation_v4/output/Femur_Mask";
    m_qstrDcmTibia = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Mask";
    setDicomDirectories(m_qstrDcmFull,m_qstrDcmFemur,m_qstrDcmTibia);
    //sneha
    m_qstrmultMaskFemur = QDir::currentPath() + "/MLSegmentation_v4/output/Femur";
    m_qstrmultMaskTibia = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia";


    QString  m_qstrDcmFemurBlend = QDir::currentPath() + "/MLSegmentation_v4/output/Femur_Blend";
    QString m_qstrDcmTibiaBlend = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Blend";



    qDebug()<<"seg output initial folder"<<m_qstrDcmFemur<<m_qstrDcmTibia<<m_qstrmultMaskFemur<<m_qstrmultMaskTibia;



    //
    m_qstrStlFemur = QDir::currentPath() + "/BoneModel/FemurModel.stl";
    m_qstrStlTibia = QDir::currentPath() + "/BoneModel/TibiaModel.stl";
    setStlPaths(/*m_qstrStlFull,*/ m_qstrStlFemur, m_qstrStlTibia);

    // Once work is finished, close the dialog
    //QMetaObject::invokeMethod(progressDialog, "cancel", Qt::QueuedConnection);


    //Save surgery details to database
    QString m_qsKneeSide;
    if(m_qsSelectedKnee =="Left Knee")
        m_qsKneeSide = "0";
    else
        m_qsKneeSide = "1";

    QStringList selectedPatientDetails;
    selectedPatientDetails.append(qstrImageMode);
    selectedPatientDetails.append(m_qsKneeSide);
    selectedPatientDetails.append(m_qstrDcmFull); //m_qsimagePath
    selectedPatientDetails.append(m_qstrmultMaskFemur);
    selectedPatientDetails.append(m_qstrmultMaskTibia);
    selectedPatientDetails.append(m_qstrDcmFemur);
    selectedPatientDetails.append(m_qstrDcmTibia);
    //qDebug()<<"selectedPatientDetails"<<selectedPatientDetails;

    emit signalSurgeryDetailsSave(selectedPatientDetails);

 //   QMetaObject::invokeMethod(progressDialog, "cancel", Qt::QueuedConnection);


    //emit signalShowManualSeg(m_qstrDcmFemur,m_qstrDcmTibia,m_qstrDcmFull); //show the seg popup

    emit signalShowManualSeg(m_qstrDcmFemurBlend,m_qstrDcmTibiaBlend,m_qstrDcmFull); //show the seg popup

}

void ImageSelectionProcess::setStlPaths(/*const QString& qstrStlFull,*/ const QString &qstrStlFemur, const QString qstrStlTibia)
{
    qDebug()<<"setStlPaths"<<qstrStlFemur<<qstrStlTibia;

    //m_qstrStlFull = qstrStlFull;
    m_qstrStlFemur = qstrStlFemur;
    m_qstrStlTibia = qstrStlTibia;

    emit signalLoadedStl(/*m_qstrStlFull,*/ m_qstrStlFemur, m_qstrStlTibia);
}

void ImageSelectionProcess::setDicomDirectories(const QString& qstrDcmFull, const QString& qstrDcmFemur, const QString& qstrDcmTibia)
{
    //qDebug()<<"setDicomDirectories in imageselection class";
    QString selKnee = m_qsSelectedKnee.left(1);

    m_qstrDcmFull = qstrDcmFull;
    m_qstrDcmFemur = qstrDcmFemur;
    m_qstrDcmTibia = qstrDcmTibia;

    emit signalLoadedDicom(m_qstrDcmFull, m_qstrDcmFemur, m_qstrDcmTibia,m_qsSelectedKnee);
    emit signalKnee(selKnee);
}
