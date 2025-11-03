#ifndef MANUALINTERFACECLASS_H
#define MANUALINTERFACECLASS_H

#include <QWidget>
#include <QHBoxLayout>
#include <QStackedWidget>

#include "manualsegui.h"
#include "manualsegfemurproc.h"
#include "manualsegtibiaproc.h"
#include "testcallback.h"



class ManualInterfaceClass : public QWidget
{
    Q_OBJECT
public:
    explicit ManualInterfaceClass(QWidget *parent = nullptr);

    ManualSegUI* m_objManualUI;
    ManualSegFemurProc* m_objSegFemur;
    ManualSegTibiaProc* m_objSegTibia;

signals:
    void signalLoadMPRDone();
    void signalDicomBlend(QString femblend, QString tibblend);

public slots:
    void getBlendedDcmPath(QString femblend, QString tibblend, QString browsepath);
    void changeMPRData(QString qstrFem, QString qstrTib);
    void onSegmentClicked();

    //femur slider
    void sliderAxialF(int value);
    void sliderCorF(int value);
    void sliderSagF(int value);
    //tibia slider
    void sliderAxialT(int value);
    void sliderCorT(int value);
    void sliderSagT(int value);

private:
    //void getBlendedDcmPath(QString femblend, QString tibblend, QString browsepath);

    int m_tabIndex =0;
    QStackedWidget* m_qswMPR;
    QString m_qstrMPRFemur;
    QString m_qstrMPRTibia;
    bool m_blLoad = true;
    QHBoxLayout* qhblMain;
    bool m_isFemurSelected = true; // default selection

    vtkSmartPointer<vtkDICOMImageReader> m_readerFemur ;
    vtkSmartPointer<vtkDICOMImageReader> m_readerTibia;

    void updateMPRFemur();
    void updateMPRTibia();

    vtkSmartPointer<TestCallback> cbk = vtkSmartPointer<TestCallback>::New();
    vtkSmartPointer<TestCallback> cbkTibia = vtkSmartPointer<TestCallback>::New();

    int dimsF[3];
    double spacingF[3];
    double originF[3];

    int dimsT[3];
    double spacingT[3];
    double originT[3];

};

#endif // MANUALINTERFACECLASS_H
