/*
 * File Name : axisdisplayview.cpp
 * Version Number: 1
 * Project Code : HTG060D
 * Description of the contents of the file : Class for drawing  axes in Femur and Tibia
 * Developer :Divya N S
 * Revision History : 14-8-2024
*/
#include "axisdisplayview.h"

AxisDisplayView::AxisDisplayView(QWidget *parent)
    : QWidget{parent}
{

}

void AxisDisplayView::getPointsFromPlanningData(QHash<QString, QVector<double> > planningPts)
{
    dataHashAxisDisplay = planningPts;

    //qDebug()<<"getPointsFromPlanningData in AxisDisplayView";

    QVector<double> FHCvalues = dataHashAxisDisplay.value("Hip Centre");
    m_FemoralMechAxisP1_HipCen[0] = FHCvalues[0];
    m_FemoralMechAxisP1_HipCen[1] = FHCvalues[1];
    m_FemoralMechAxisP1_HipCen[2] = FHCvalues[2];

    //testing whether vales are returned
    //     qDebug()<<"testing whether vales are recievd in axisdisplay"<<m_FemoralMechAxisP1_HipCen[0]<<m_FemoralMechAxisP1_HipCen[1]
    //            <<m_FemoralMechAxisP1_HipCen[2];

     QVector<double> FeKneeCentr = dataHashAxisDisplay.value("Femoral Knee Centre");
     m_FemoralMechAxisP2_KneeCen[0] = FeKneeCentr[0];
     m_FemoralMechAxisP2_KneeCen[1] = FeKneeCentr[1];
     m_FemoralMechAxisP2_KneeCen[2] = FeKneeCentr[2];

     QVector<double> FLEvalues = dataHashAxisDisplay.value("Femoral Lateral Epicondyle");
     m_FemoralTEA_P1_FLE[0] = FLEvalues[0] ;
     m_FemoralTEA_P1_FLE[1] = FLEvalues[1];
     m_FemoralTEA_P1_FLE[2] = FLEvalues[2];

     QVector<double> FMEvalues = dataHashAxisDisplay.value("Femoral Medial Epicondyle");
     m_FemoralTEA_P2_FME[0]  =  FMEvalues[0];
     m_FemoralTEA_P2_FME[1]  =  FMEvalues[1];
     m_FemoralTEA_P2_FME[2]  =  FMEvalues[2];

     QVector<double> FLPCvalues = dataHashAxisDisplay.value("Femoral Lateral Posterior Condyle");
     m_FemoralPCA_P1_FLPC[0] = FLPCvalues[0];
     m_FemoralPCA_P1_FLPC[1] = FLPCvalues[1];
     m_FemoralPCA_P1_FLPC[2] = FLPCvalues[2];

     QVector<double> FMPCvalues = dataHashAxisDisplay.value("Femoral Medial Posterior Condyle");
     m_FemoralPCA_P2_FMPC[0] = FMPCvalues[0];
     m_FemoralPCA_P2_FMPC[1] = FMPCvalues[1];
     m_FemoralPCA_P2_FMPC[2] = FMPCvalues[2];

     //********Femoral component line *************
     int femimplant_posterior_width =13;
     double femcomponentcentrepoint[3] ={m_FemoralMechAxisP2_KneeCen[0] ,m_FemoralMechAxisP2_KneeCen[1]- femimplant_posterior_width,m_FemoralMechAxisP2_KneeCen[2]};

     // Set the length (1 cm on each side of p)
     double half_length = 50.0;


     double direction[3] = {1, 0, 0}; // Example direction vector//{0.9189, 0.3927, -0.0428}; ->for old

     // Normalize the direction vector
     double magnitude = std::sqrt(direction[0] * direction[0] +
             direction[1] * direction[1] +
             direction[2] * direction[2]);
     direction[0] /= magnitude;
     direction[1] /= magnitude;
     direction[2] /= magnitude;

     // Calculate start and end points of the line
     double femcomponentstartPoint[3] = {femcomponentcentrepoint[0] - half_length * direction[0],
                                         femcomponentcentrepoint[1]- half_length* direction[1],
                                         femcomponentcentrepoint[2]- half_length* direction[2]};
     double femcomponentendPoint[3] = {femcomponentcentrepoint[0] + half_length * direction[0],
                                       femcomponentcentrepoint[1]+ half_length* direction[1],
                                       femcomponentcentrepoint[2]+ half_length* direction[2]};


     m_FemoralComponentAxis_P1[0] = femcomponentstartPoint[0];
     m_FemoralComponentAxis_P1[1] = femcomponentstartPoint[1];
     m_FemoralComponentAxis_P1[2] = femcomponentstartPoint[2];

     m_FemoralComponentAxis_P2[0] = femcomponentendPoint[0];
     m_FemoralComponentAxis_P2[1] = femcomponentendPoint[1];
     m_FemoralComponentAxis_P2[2] = femcomponentendPoint[2];

     //--Anotomicalpoints-

     m_FemoralLateralPosteriorCondylePoint[0] =  m_FemoralPCA_P1_FLPC[0];
     m_FemoralLateralPosteriorCondylePoint[1] =  m_FemoralPCA_P1_FLPC[1];
     m_FemoralLateralPosteriorCondylePoint[2] =  m_FemoralPCA_P1_FLPC[2];

     m_FemoralMedialPosteriorCondylePoint[0] = m_FemoralPCA_P2_FMPC[0];
     m_FemoralMedialPosteriorCondylePoint[1] = m_FemoralPCA_P2_FMPC[1];
     m_FemoralMedialPosteriorCondylePoint[2] = m_FemoralPCA_P2_FMPC[2];

     QVector<double> FLDCvalues = dataHashAxisDisplay.value("Femoral Lateral Distal Condyle");
     m_femoralLateralDistalCondylePoint[0] = FLDCvalues[0];
     m_femoralLateralDistalCondylePoint[1] = FLDCvalues[1];
     m_femoralLateralDistalCondylePoint[2] = FLDCvalues[2];


     QVector<double> FMDCvalues = dataHashAxisDisplay.value("Femoral Medial Distal Condyle");
     m_femoralMedialDistalCondylePoint[0] = FMDCvalues[0];
     m_femoralMedialDistalCondylePoint[1] = FMDCvalues[1];
     m_femoralMedialDistalCondylePoint[2] = FMDCvalues[2];

     //-----------------------TIBIA------------------------------------------------------
     //*************Tibial plateau line********************

     //--commented for testing 17-1-25--
     QVector<double> LPalues = dataHashAxisDisplay.value("Tibial Lateral Plateau");
     m_TPL_P1_TlatPlat[0] = LPalues[0];
     m_TPL_P1_TlatPlat[1] = LPalues[1];
     m_TPL_P1_TlatPlat[2] = LPalues[2];
     m_TibialLateralPlateauPoint[0] = m_TPL_P1_TlatPlat[0];
     m_TibialLateralPlateauPoint[1] = m_TPL_P1_TlatPlat[1];
     m_TibialLateralPlateauPoint[2] = m_TPL_P1_TlatPlat[2];

     QVector<double> MPalues = dataHashAxisDisplay.value("Tibial Medial Plateau");
     m_TPL_P2_TMedPlat[0]  = MPalues[0];
     m_TPL_P2_TMedPlat[1]  = MPalues[1];
     m_TPL_P2_TMedPlat[2]  = MPalues[2];
     m_TibialMedialPlateauPoint[0] = m_TPL_P2_TMedPlat[0];
     m_TibialMedialPlateauPoint[1] = m_TPL_P2_TMedPlat[1];
     m_TibialMedialPlateauPoint[2] = m_TPL_P2_TMedPlat[2];

     //*************Tibial mechanical axis********************
     QVector<double> TKneecnetre = dataHashAxisDisplay.value("Tibial Knee Centre");
     m_TibialMechanicalAxis_P1_TKneCen[0] = TKneecnetre[0];
     m_TibialMechanicalAxis_P1_TKneCen[1] = TKneecnetre[1];
     m_TibialMechanicalAxis_P1_TKneCen[2] = TKneecnetre[2];

     QVector<double> ankle_center(3);  // To store the mean of the two points

     QVector<double> tibLatMall = dataHashAxisDisplay.value("Tibial Lateral Malleolus");
     m_tibiallateralmalleolus[0] = tibLatMall[0];
     m_tibiallateralmalleolus[1] = tibLatMall[1];
     m_tibiallateralmalleolus[2] = tibLatMall[2];

     QVector<double> tibMedMall = dataHashAxisDisplay.value("Tibial Medial Malleolus");
     m_tibialmedialmalleolus[0] = tibMedMall[0];
     m_tibialmedialmalleolus[1] = tibMedMall[1];
     m_tibialmedialmalleolus[2] = tibMedMall[2];

     // Calculate the mean for each coordinate
     for (int i = 0; i < 3; ++i) {
         ankle_center[i] = (m_tibiallateralmalleolus[i] + m_tibialmedialmalleolus[i]) / 2.0;
     }
     m_TibialMechanicalAxis_P2_TankleCen[0] =  ankle_center[0];
     m_TibialMechanicalAxis_P2_TankleCen[1] =  ankle_center[1];
     m_TibialMechanicalAxis_P2_TankleCen[2] =  ankle_center[2];

     QVector<double> TibiaTuberosity = dataHashAxisDisplay.value("Tibia Tuberosity");
     m_tibialtuberosity[0] = TibiaTuberosity[0];
     m_tibialtuberosity[1] = TibiaTuberosity[1];
     m_tibialtuberosity[2] = TibiaTuberosity[2];




}

void AxisDisplayView::DisplayFemoralMechanicalAxis()
{

    //    //----Mechanical Axis----
//    vtkSmartPointer<vtkLineSource> m_femurMechAxis =  vtkSmartPointer<vtkLineSource>::New();
//    m_femurMechAxis->SetPoint1(m_objKinematicsClass->m_FemoralMechAxisP1_HipCen);
//    m_femurMechAxis->SetPoint2(m_objKinematicsClass->m_FemoralMechAxisP2_KneeCen);
//    m_femurMechAxis->Update();


//    //----Trans Epicondylar axis(TEA)-----
//    vtkSmartPointer<vtkLineSource> m_Fem_TEA =  vtkSmartPointer<vtkLineSource>::New();
//    m_Fem_TEA->SetPoint1(m_objKinematicsClass->m_FemoralTEA_P1_FLE);
//    m_Fem_TEA->SetPoint2(m_objKinematicsClass->m_FemoralTEA_P2_FME);
//    m_Fem_TEA->Update();


//    //----Posterior Condyle Axis(PCA)----
//    vtkSmartPointer<vtkLineSource> m_Fem_PCA =  vtkSmartPointer<vtkLineSource>::New();
//    m_Fem_PCA->SetPoint1(m_objKinematicsClass->m_FemoralPCA_P1_FLPC);
//    m_Fem_PCA->SetPoint2(m_objKinematicsClass->m_FemoralPCA_P2_FMPC);
//    m_Fem_PCA->Update();

//    //----Femoral Component Axis----( line passing through the centre of the femroral component)
//    vtkSmartPointer<vtkLineSource> m_Fem_Compo_axis =  vtkSmartPointer<vtkLineSource>::New();
//    m_Fem_Compo_axis->SetPoint1(m_objKinematicsClass->m_FemoralComponentAxis_P1);
//    m_Fem_Compo_axis->SetPoint2(m_objKinematicsClass->m_FemoralComponentAxis_P2);
//    m_Fem_Compo_axis->Update();


//    qDebug()<<"-----DisplayFemoralMechanicalAxis in axisdisplay"<<m_FemoralMechAxisP1_HipCen[0]<<m_FemoralMechAxisP1_HipCen[1]
//           <<m_FemoralMechAxisP1_HipCen[2];


    //----Mechanical Axis----
    vtkSmartPointer<vtkLineSource> m_femurMechAxis =  vtkSmartPointer<vtkLineSource>::New();
    m_femurMechAxis->SetPoint1(m_FemoralMechAxisP1_HipCen);
    m_femurMechAxis->SetPoint2(m_FemoralMechAxisP2_KneeCen);
    m_femurMechAxis->Update();


    //----Trans Epicondylar axis(TEA)-----
    vtkSmartPointer<vtkLineSource> m_Fem_TEA =  vtkSmartPointer<vtkLineSource>::New();
    m_Fem_TEA->SetPoint1(m_FemoralTEA_P1_FLE);
    m_Fem_TEA->SetPoint2(m_FemoralTEA_P2_FME);
    m_Fem_TEA->Update();


    //----Posterior Condyle Axis(PCA)----
    vtkSmartPointer<vtkLineSource> m_Fem_PCA =  vtkSmartPointer<vtkLineSource>::New();
    m_Fem_PCA->SetPoint1(m_FemoralPCA_P1_FLPC);
    m_Fem_PCA->SetPoint2(m_FemoralPCA_P2_FMPC);
    m_Fem_PCA->Update();

    //----Femoral Component Axis----( line passing through the centre of the femroral component)
    vtkSmartPointer<vtkLineSource> m_Fem_Compo_axis =  vtkSmartPointer<vtkLineSource>::New();
    m_Fem_Compo_axis->SetPoint1(m_FemoralComponentAxis_P1);
    m_Fem_Compo_axis->SetPoint2(m_FemoralComponentAxis_P2);
    m_Fem_Compo_axis->Update();

    //emit signal to update the axes in the render window
    emit SignalFemoralMechanicalAxis(m_femurMechAxis->GetOutput(),m_Fem_TEA,m_Fem_PCA->GetOutput(),m_Fem_Compo_axis);
}

void AxisDisplayView::DisplayTibialMechanicalAxis()
{
//    qDebug()<<"-----DisplayTibialMechanicalAxis in axisdisplay"<<m_TibialMechanicalAxis_P1_TKneCen[0]<<m_TibialMechanicalAxis_P1_TKneCen[1]
//           <<m_TibialMechanicalAxis_P1_TKneCen[2];

    //----Mechanical Axis----
    vtkSmartPointer<vtkLineSource> m_tibiaMechAxis =  vtkSmartPointer<vtkLineSource>::New();
    m_tibiaMechAxis->SetPoint1(m_TibialMechanicalAxis_P1_TKneCen/*73.7578, 140.215, 65.7644*/);
    m_tibiaMechAxis->SetPoint2(m_TibialMechanicalAxis_P2_TankleCen/*73.7578, 140.215, -4.65979*/);
    m_tibiaMechAxis->Update();


    //----Tibial Plateau plane----
    vtkSmartPointer<vtkLineSource> m_TPL =  vtkSmartPointer<vtkLineSource>::New();
    m_TPL->SetPoint1(m_TPL_P1_TlatPlat/*52.1094, 106.006, 0*/);
    m_TPL->SetPoint2(m_TPL_P2_TMedPlat/*105.633, 160.27, 0*/);
    m_TPL->Update();

    emit SignalTibialMechanicalAxis(m_tibiaMechAxis->GetOutput(),m_TPL->GetOutput());
}

std::vector<vtkSmartPointer<vtkActor>> AxisDisplayView::DisplayAnotPoints_Slot()
{
//    qDebug()<<"-----DisplayAnotPoints_Slot in axisdisplay"<<m_FemoralLateralPosteriorCondylePoint[0]<<m_FemoralLateralPosteriorCondylePoint[1]
//           <<m_FemoralLateralPosteriorCondylePoint[2];

    // Create sphere sources Femoral Lateral Posterior Condyle

    m_FLPC->SetCenter(m_FemoralLateralPosteriorCondylePoint/*90.8008, 100.182, 52*/);
    m_FLPC->SetRadius(3);

    // Create sphere sources Femoral Medial Posterior Condyle

    m_FMPC->SetCenter(m_FemoralMedialPosteriorCondylePoint/*130.273, 120.275, 57*/);
    m_FMPC->SetRadius(3);

    // Create sphere sources Femoral Lateral Distal Condyle

    m_FLDC->SetCenter(m_femoralLateralDistalCondylePoint/*82.6133, 113.238, 56.7029*/);
    m_FLDC->SetRadius(3);

    // Create sphere sources Femoral Medial Distal Condyle

    m_FMDC->SetCenter(m_femoralMedialDistalCondylePoint/*110.754, 140.0, 56.9043*/);
    m_FMDC->SetRadius(3);

    //append all these points to a single polydata
    appendFilter_F->AddInputConnection(m_FLPC->GetOutputPort());
    appendFilter_F->AddInputConnection(m_FMPC->GetOutputPort());
    //--commenetd for now----
    appendFilter_F->AddInputConnection(m_FLDC->GetOutputPort());
    appendFilter_F->AddInputConnection(m_FMDC->GetOutputPort());
    //---------------------
    appendFilter_F->Update();

    //Anterior Femur
    F_anotpointMapper_Ant->SetInputData(appendFilter_F->GetOutput());
    F_anotpointMapper_Ant->ScalarVisibilityOff();
    F_anotpointMapper_Ant->Update();

    F_anotpointActor_Ant->SetMapper(F_anotpointMapper_Ant);
    F_anotpointActor_Ant->GetProperty()->SetColor(1,0,1);

    //Distal Femur
    F_anotpointMapper_Dis->SetInputData(appendFilter_F->GetOutput());
    F_anotpointMapper_Dis->ScalarVisibilityOff();
    F_anotpointMapper_Dis->Update();

    F_anotpointActor_Dist->SetMapper(F_anotpointMapper_Dis);
    F_anotpointActor_Dist->GetProperty()->SetColor(1,0,1);

    //Laetral Femur
    F_anotpointMapper_Lat->SetInputData(appendFilter_F->GetOutput());
    F_anotpointMapper_Lat->ScalarVisibilityOff();
    F_anotpointMapper_Lat->Update();

    F_anotpointActor_Lat->SetMapper(F_anotpointMapper_Lat);
    F_anotpointActor_Lat->GetProperty()->SetColor(1,0,1);


    // Create sphere sources Tibial Lateral Plateau

    m_LP->SetCenter(m_TibialLateralPlateauPoint/*82.207, 106.465, 4.19409*/);
    m_LP->SetRadius(3);

    // Create sphere sources Tibial Medial Plateau

    m_MP->SetCenter(m_TibialMedialPlateauPoint/*114.124, 136.541, 4.44063*/);
    m_MP->SetRadius(3);

    //---commented for now--------
    appendFilter_T->AddInputConnection(m_LP->GetOutputPort());
    appendFilter_T->AddInputConnection(m_MP->GetOutputPort());
    appendFilter_T->Update();


    //Anterior Tibia
    T_anotpointMapper_Ant->SetInputData(appendFilter_T->GetOutput());
    T_anotpointMapper_Ant->ScalarVisibilityOff();
    T_anotpointMapper_Ant->Update();

    T_anotpointActor_Ant->SetMapper(T_anotpointMapper_Ant);
    T_anotpointActor_Ant->GetProperty()->SetColor(1,0,1);

    //Distal Tibia
    T_anotpointMapper_Dis->SetInputData(appendFilter_T->GetOutput());
    T_anotpointMapper_Dis->ScalarVisibilityOff();
    T_anotpointMapper_Dis->Update();

    T_anotpointActor_Dist->SetMapper(T_anotpointMapper_Dis);
    T_anotpointActor_Dist->GetProperty()->SetColor(1,0,1);

    //Laetral Tibia
    T_anotpointMapper_Lat->SetInputData(appendFilter_T->GetOutput());
    T_anotpointMapper_Lat->ScalarVisibilityOff();
    T_anotpointMapper_Lat->Update();

    T_anotpointActor_Lat->SetMapper(T_anotpointMapper_Lat);
    T_anotpointActor_Lat->GetProperty()->SetColor(1,0,1);


    //Adding actors
    m_anotpointActors.push_back(F_anotpointActor_Ant);
    m_anotpointActors.push_back(F_anotpointActor_Dist);
    m_anotpointActors.push_back(F_anotpointActor_Lat);
    m_anotpointActors.push_back(T_anotpointActor_Ant);
    m_anotpointActors.push_back(T_anotpointActor_Dist);
    m_anotpointActors.push_back(T_anotpointActor_Lat);


    return m_anotpointActors;
}
