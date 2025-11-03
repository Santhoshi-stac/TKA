#ifndef GAPBALINTERFACE_H
#define GAPBALINTERFACE_H

//class created 02-05-2025
#include <QWidget>
#include <QHBoxLayout>
#include <QDebug>

#include "GapBalancing/gapbalancingui.h"
#include "GapBalancing/gapbalvisualisation.h"
#include "GapBalancing/gapbalprocessing.h"


#include "Imageless/CommonDataStorage.h"


class GapBalInterface : public QWidget
{
    Q_OBJECT
public:
    explicit GapBalInterface(QWidget *parent = nullptr);



    GapBalancingUI* m_objGapBalUI;
    GapBalVisualisation* m_objGapBalViz;
    GapBalProcessing* m_objGapBalProc;


    QString mode;
    int currentIndex =0;
    QStringList m_qsFemurSize;
    void  updateButtons();
   void set_text_afterInitialvalues(  double  varus_deg, double varus_deg_tibia, double medial_laxity, double lateral_laxity, double medial_laxity_flex, double lateral_laxity_flex , double femur_rot , double tibia_rot ,QString femur_varusvalgus_Type , QString tibia_varusvalgus_Type,QString femur_rot_type ,QString tibia_rot_type  );

    QMap<QString, QVariant> femurPlaneDetails ;
    void getFemurplanedetails(QString femurSize);


public slots:
    void initializegapbalslot();
	void resetUI();			   
    void slotResDepths(double medialDistalResectionDepth, double lateralDistalResectionDepth,double medialPosteriorResectionDepth,double lateralPosteriorResectionDepth,
                        double medialProximalResectionDepth,double lateralProximalResectionDepth);
    void  slotimplantPlaneDb(QMap<QString, QVariant> femurPlaneData);
    void setResectionDepthsInitially(double  varus_deg, double varus_deg_tibia , double medial_laxity, double lateral_laxity, double medial_laxity_flex, double lateral_laxity_flex , double femur_rot , double tibia_rot);
    void slotFemurSize(double length, double width, double height);

signals:

//    void whichMode(QString mode);
       void  signalFemurSize(QStringList femursize) ;
       void  sigFemurPlaneDetails(QMap<int, double> femurDetails);

private slots:
    void on_pushButton_6_clicked();



private:
    void sidebar();
   void setupLayout_overall(   double  varus_deg, double varus_deg_tibia, double medial_laxity, double lateral_laxity, double medial_laxity_flex,
    double lateral_laxity_flex , double femur_rot , double tibia_rot,QString femur_varusvalgus_Type , QString tibia_varusvalgus_Type,QString femur_rot_type , QString tibia_rot_type  );




};

#endif // GAPBALINTERFACE_H
