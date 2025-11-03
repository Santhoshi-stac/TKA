#ifndef IMAGESELECTIONINTERFACE_H
#define IMAGESELECTIONINTERFACE_H

#include "imageselectionprocess.h"
#include "imageselection.h"

#include "ManualSeg/manualinterfaceclass.h"
#include <QDebug>
#include <QDialog>
#include <QMessageBox>

#include "vtkImageMathematics.h"
#include <vtkImageThreshold.h>
#include <itkVTKImageToImageFilter.h>
#include <itkImageSeriesWriter.h>
#include <itkNumericSeriesFileNames.h>
#include <itkImageSeriesReader.h>
#include <itkGDCMImageIO.h>
#include <itkGDCMSeriesFileNames.h>
#include <itkFlipImageFilter.h>
#include "vtkImageShiftScale.h"


class ImageSelectionInterface : public QObject
{
    Q_OBJECT

public:
    explicit ImageSelectionInterface(QObject *parent = nullptr);

    ImageSelectionProcess *m_objImageSelectionProcess;
    imageselection *m_objImageSelection;
    ManualInterfaceClass* m_objManualSeg;

    void setSegmentedPath(const QString& qstrDcmFull, const QString& qstrDcmFemur,
                          const QString qstrDcmTibia, const QString m_qsselknee);

    QString m_qstrSegFemur;
    QString m_qstrSegTibia;

    void getSegFemur(QString qstrSegFemur);
    void getSegTibia(QString qstrSegTibia);

    bool blfem = false; bool bltib = false;
    void checkBoolStatus();
    void slottest();
    QString m_qstrFull;
    QString m_qstrSelknee;
    //void startManual();
    //QDialog *m_initDialog = nullptr;
    QDialog *m_loadDialog = nullptr;

    QString writeDcmMultMask(const QString& qstrDcmMask, const QString& bonename);


    QString m_qstrDcmFemAI;
    QString m_qstrDcmTibAI;

    QString m_qstrDcmFemAI_Mult;
    QString m_qstrDcmTibAI_Mult;


    QString m_qstrDcmFemManual;
    QString m_qstrDcmTibManual;

    QString m_qstrDcmFemManual_Mult;
    QString m_qstrDcmTibManual_Mult;

        bool copyAndReplaceDirectory( QString &multFem, QString &dstfem);


signals:
    void signalLoadedSeg(QString m_qstrDcmFull, QString m_qstrDcmFemur, QString m_qstrDcmTibia,QString m_qsSelectedKnee);
    void signalLoadedMultmask(QString m_qstrDcmFull, QString multFem, QString multTib,QString m_qsSelectedKnee);
    void signaldataforstitch(QString m_qstrDcmFemAI,QString m_qstrDcmTibAI, QString m_qstrDcmFemAI_Mult,QString m_qstrDcmTibAI_Mult);


    void signaltest();

    void signalManual(bool);
    void signalAI(bool);



    void signalFemurSeg();//QString m_qstrDcmFem);
    void signalTibiaSeg();//QString m_qstrDcmTib);


public slots:
    void showsegui();
    void slotclose();
    void slotdcmDir(QString st);
    void useManualOut();
    void useAIOut();

    void slotcopyfilesdcm(QString m_qstrDcmFull, QString multFem, QString multTib,QString m_qsSelectedKnee);

private:
    QString m_qstrBrowsedPath;


    void showManualUI();
    void slotFemurSeg();//QString m_qstrDcmFem);
    void slotTibiaSeg();//QString m_qstrDcmTib);


        bool m_blManualout = false;
};
#endif // IMAGESELECTIONINTERFACE_H
