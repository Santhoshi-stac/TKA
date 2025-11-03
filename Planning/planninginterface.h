/*
 * File Name : TKAmainwindow.h
 * Version Number: 1
 * Project Code : HTG060D
 * Description of the contents of the file : Header of Main Class of planning module
 * Developer :Divya N S
 * Revision History : 1-8-2024
*/
#ifndef PLANNINGINTERFACE_H
#define PLANNINGINTERFACE_H

#include <QObject>
#include <QWidget>
#include <QMainWindow>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QObject>
#include <QProcess>
#include <QDir>
#include <QVariantList>

#include <string>
#include <iostream>
#include <Windows.h>

#include "vtkAutoInit.h"
#include <vtkProp3DCollection.h>
#include "planningthreedview.h"
#include "sliceview.h"
#include "planningdatabase.h"

class PlanningInterface : public QWidget
{
    Q_OBJECT
public:
    explicit PlanningInterface(QWidget *parent = nullptr);

    //Variables
    QString config_filename = QDir::currentPath()+"//Config_TKA//config_3D.ini";
    std::vector<vtkSmartPointer<vtkActor>> m_ImplantsLoaded;
    QPushButton *m_qpbSavePlan;

    planningDatabase *m_planingData;
    PlanningThreeDView m_ThreeDView;
  SliceView *m_objSliceView;
signals:
    void signalFemTibPolsize(QString femurSize,QString tibiaSize,QString polySize);
    void signalTibPolsize(QString tibiaSize,QString polySize);
    //   void signalPolysize(double polySize);

    void signalpatientfirsttime(bool val);
    void signalResectionPlaneDetails(vtkSmartPointer<vtkPoints> edgesfem , vtkSmartPointer<vtkTransform> transformdataFem,vtkPoints* tibedges , vtkTransform* transformdataTib, double impthick_post, double impthick_ant);

private:
    //Variables

  
    //QPushButton *pushButton_Boneopacity;
    QPushButton *pushButton_Implantopacity;
    QWidget *centralwidget;
    QGridLayout *Main_gridLayout;
    QStackedWidget *stackedWidget;
    QGridLayout *gridLayout_3;
    QFrame *frame_centerpanel;
    QFrame *frame_rightpanel;
    QFrame *frame_bottompanel;
    QSpacerItem *verticalSpacer_2;
    QSpacerItem *verticalSpacer_3;
    QSpacerItem *verticalSpacer_4;
    QSpacerItem *verticalSpacer_5;
    QSpacerItem *verticalSpacer_6;
    QSpacerItem *verticalSpacer_7;
    QSpacerItem *verticalSpacer_8;
    QSpacerItem *verticalSpacer_9;
    QHBoxLayout *horizontalLayout;
    QPushButton *pushButton_8;
    QPushButton *pushButton_9;
    QPushButton *pushButton_10;
    QPushButton *pushButton_11;
    QPushButton *pushButton_12;
    QPushButton *pushButton_13;
    QPushButton *pushButton_14;
    QPushButton *pushButton_15;
    QVBoxLayout *verticalLayout;
    QPushButton *pushButton_2D;
    //QPushButton *pushButton_3D;
    QPushButton *pushButton_cut;
    QPushButton *pushButton_axis;
    QPushButton *pushButton_AnotPoint;
    QPushButton *pushButton_implant;
    QComboBox *comboBox_Models;
    QLabel *label_TibiaSize;
    QLabel *label_FemurSize;
    QSpacerItem *horizontalSpacer;
    QSpacerItem *horizontalSpacer_3;
    QSpacerItem *horizontalSpacer_2;
    QSpacerItem *horizontalSpacer_5;
    QSpacerItem *horizontalSpacer_6;
    QSpacerItem *horizontalSpacer_4;
    QDoubleSpinBox *doubleSpinBox_Femur;
    QDoubleSpinBox *doubleSpinBo_Poly;
    QLabel *label_PolySize;
    QDoubleSpinBox *doubleSpinBox_Tibia;
    QComboBox *comboBox_Manufacturer;
    QSpacerItem *verticalSpacer;
    QStatusBar *statusbar;
    QComboBox *m_comboManfacturer;

    QVBoxLayout *m_qvbrightpanel;
    bool spacerVisible = true;



    //---------------------
    bool Planningclicked_onetime = false;  //testing  true for now, change back to false



    QLabel *m_qlfemursizeAP;
    QLabel *m_qlfemursizeML;
    QLabel *m_qltibiasizeAP;
    QLabel *m_qltibiasizeML;
    QLabel *m_qlpolysize;
    QMap<QString, QVariantList> uniqueTibiaData;
    QMap<QString, QVariantList> polySize;
    QMap<QString, QVariantList> matchSizeMap;




    QString currentFemurSize /*="1"*/ ;
    QString currentTibiaSize /*="1"*/ ;
    QString currentPolySize="1";
    QString femurSize;
    double poly;
    void updateFemurSizeLabels();
    void updateTibiaSizeLabels();
    void updatePolySizeLabels();
    void updateTibiaSizesBasedOnFemur();


     int noofpointsannotated=0;
  //  int noofpointsannotated=15;

    bool implantbtnenabled;
    bool cutbtnenabled;

    bool m_bpatientfirsttime =false;
    bool m_isimplantchanged =false;

    double* tibia_distalP_org;
    double* tibia_distalP_point1;
    double* tibia_distalP_point2;
    double* femur_distalP_org;
    double* femur_distalP_point1;
    double* femur_distalP_point2;
    double* femur_PostP_org;
    double* femur_PostP_point1;
    double* femur_PostP_point2;
    double* femur_AntP_org;
    double* femur_AntP_point1;
    double* femur_AntP_point2;
    double* femur_AntDistalChamferP_org;
    double* femur_AntDistalChamferP_point1;
    double* femur_AntDistalChamferP_point2;
    double* femur_PosDistalChamferP_org;
    double* femur_PosDistalChamferP_point1;
    double* femur_PosDistalChamferP_point2;
    QList<double*> planeDetails;



public slots:
    void Switch2DViewSlot();
    void Switch3DViewSlot();
    void SliceViewSlot(bool clicked);

    // void EnableSpinboxes(bool);
    void SlotForFemurTibiaPaths(const QString& qstrFemurStl, const QString& qstrTibiaStl);//added on 26-9-24
    void PlanningButtonclickedSlot();//added on 17-10-2024
    void Displaykinematicsvalue();


    void IsSliceViewClicked(bool clkd);
    void AdjustImplantOpacity(bool);

    void noofannotationsSlot(int pointsannotated);


    //void labelDefault();
    void labelDefault(double ap, double ml, QString fsize,double ap2, double ml2, QString tsize );
    void incrementFemurSize();
    void decrementFemurSize();
    void incrementTibiaSize();
    void decrementTibiaSize();
    void incrementPolySize();
    void decrementPolySize();

    void tibiastlpathslot(QString stlpath);
    void femurstlpathslot(QString stlpath);

    void  slotpatientfirsttime(bool firsttime);

    void Slotforimplantstchanged(QString femoralimplant, QString tibialimplant);

    void SlotPlandetailsSave();

signals:
    void signalSliceViewClicked();

public:
    QPushButton *m_qpbfemurin;
    QPushButton *m_qpbfemurde;
    QPushButton *m_qpbtibiain;
    QPushButton *m_qpbtibiade;
    QPushButton *m_qpbpolyin ;
    QPushButton *m_qpbpolyde;

    //---Added on 5-9-2024-----
    QPushButton *pushButton_Next;
    QPushButton *pushButton_Back;
    QString defaultFemurSize = "B";QString defaulttibiaSize = "1";

    void setupFemurTibiaLogic(QPushButton* m_qpbfemurin, QPushButton* m_qpbfemurde, QLabel* m_qlfemursizeAP, QLabel* m_qlfemursizeML, QLabel* m_qltibiasizeAP, QLabel* m_qltibiasizeML, QString& currentFemurSize, QString& currentTibiaSize, const QVariantMap& femurImplantData1, const QVariantMap& tibiaImplantData1, const QVariantMap& implantMatchingData1);

    void setDefaultValues(QLabel* m_qlfemursizeAP, QLabel* m_qlfemursizeML, const QMap<QString, QVariant>& dataMap) {
        QString defaultFemurSize = "B"; // Default size is B
        double femurAP = 0.0;
        double femurML = 0.0;

        // Iterate through the QMap to find the default Femur_AP and Femur_ML for Femur_size = 'B'
        for (const auto& key : dataMap.keys()) {
            QVariantList dataList = dataMap.value(key).toList();
            if (dataList.size() >= 4 && dataList[1].toString() == defaultFemurSize) {
                femurAP = dataList[2].toDouble(); // Femur_AP
                femurML = dataList[3].toDouble(); // Femur_ML
                break; // Found the default size, no need to continue
            }
        }
        m_qlfemursizeAP->setText(QString::number(femurAP));
        m_qlfemursizeML->setText(QString::number(femurML));
    }};

#endif // PLANNINGINTERFACE_H
