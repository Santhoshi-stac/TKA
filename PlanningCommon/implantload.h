/*
 * File Name : ImplantLoad.h
 * Version Number: 1
 * Project Code : HTG060D
 * Description of the contents of the file : Header file of Class for loading the implant model
 * Developer :Divya N S
 * Revision History : 28-8-2024
 * Modified History : 15-1-2025
*/
#ifndef IMPLANTLOAD_H
#define IMPLANTLOAD_H

#include <QObject>
#include <QWidget>
#include <QDebug>
#include <QDir>
#include "Planning/HeaderIncludes.h"
#include "Planning/visaliseaxis.h"
//#include "Planning/boneresection.h"
#include "PlanningCommon/kinematicsclass.h"

#include <vtkLoopSubdivisionFilter.h>
#include <vtkStaticCleanPolyData.h>
#include <vtkTriangleFilter.h>
#include <vtkLinearSubdivisionFilter.h>
#include <vtkDelaunay3D.h>
#include <QCoreApplication> //divya added  ???
#include <vtkLinearExtrusionFilter.h>

class ImplantLoad : public QWidget
{
    Q_OBJECT
public:
    explicit ImplantLoad(QWidget *parent = nullptr);


    KinematicsClass *m_objKinematics;

    //std::vector<vtkSmartPointer<vtkActor>>m_ImplantActors;
    std::vector<vtkSmartPointer<vtkActor>>m_ImplantActors;

    vtkSmartPointer<vtkProperty> Actproperty =vtkSmartPointer<vtkProperty>::New();

    vtkSmartPointer<vtkSTLReader> stlReader_Femur = vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFemurImplant = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSTLReader> stlReader_Tibia = vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothTibiaImplant = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSTLReader> stlReader_TibiaSpacer = vtkSmartPointer<vtkSTLReader>::New();

    //Femur
    vtkSmartPointer<vtkPolyDataMapper> mapper_fem_Anter = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper_fem_Distal = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper_fem_Lateral = vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkActor> actor_fem_Anter = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> actor_fem_Distal = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> actor_fem_Lateral = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkAssembly> actorAssem_fem_Anter = vtkSmartPointer<vtkAssembly>::New();//added on 17-1-2025
    vtkSmartPointer<vtkAssembly> actorAssem_fem_Distal= vtkSmartPointer<vtkAssembly>::New();//added on 17-1-2025
    vtkSmartPointer<vtkAssembly> actorAssem_fem_Lateral = vtkSmartPointer<vtkAssembly>::New();//added on 17-1-2025

    //anter fem
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_ante_distalpl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_ante_posteripl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_ante_anteriorpl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_ante_Chamf1 =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_ante_Chamf2 =  vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkActor> m_ActorFEM_ante_distalpl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_ante_posteripl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_ante_anteriorpl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_ante_Chamf1 =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_ante_Chamf2=  vtkSmartPointer<vtkActor>::New();

    //distal fem
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_dist_distalpl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_dist_posteripl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_dist_anteriorpl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_dist_Chamf1 =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_dist_Chamf2 =  vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkActor> m_ActorFEM_dist_distalpl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_dist_posteripl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_dist_anteriorpl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_dist_Chamf1 =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_dist_Chamf2=  vtkSmartPointer<vtkActor>::New();

    //lateral femur
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_later_distalpl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_later_posteripl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_later_anteriorpl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_later_Chamf1 =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_MapperFEM_later_Chamf2 =  vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkActor> m_ActorFEM_later_distalpl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_later_posteripl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_later_anteriorpl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_later_Chamf1 =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_ActorFEM_later_Chamf2=  vtkSmartPointer<vtkActor>::New();



    //Tibia
    vtkSmartPointer<vtkPolyDataMapper> mapper_tib_Anter = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper_tib_Distal = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper_tib_Lateral = vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkActor> actor_tib_Anter = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> actor_tib_Distal = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> actor_tib_Lateral = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkAssembly> actorAssem_tib_Anter = vtkSmartPointer<vtkAssembly>::New();//added on 13-1-2025
    vtkSmartPointer<vtkAssembly> actorAssem_tib_Distal= vtkSmartPointer<vtkAssembly>::New();//added on 17-1-2025
    vtkSmartPointer<vtkAssembly> actorAssem_tib_Lateral = vtkSmartPointer<vtkAssembly>::New();//added on 17-1-2025
    vtkNew<vtkClipPolyData>bonetopClipper;
    vtkNew<vtkClipPolyData> bonetopClipper_fem;


    //tibia spacerimplant
    vtkSmartPointer<vtkPolyDataMapper> mapper_tibSpacer_Anter = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper_tibSpacer_Distal = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper_tibSpacer_Lateral = vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkActor> actor_tibSpacer_Anter = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> actor_tibSpacer_Distal = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> actor_tibSpacer_Lateral = vtkSmartPointer<vtkActor>::New();

    double centerX_fem ;
    double centerY_fem ;
    double centerZ_fem ;

    QString m_direc_femoralimplant ;
    QString m_direc_tibialimplant;


    QString m_FemImplant_1_Path = QDir::currentPath()+"/Femur_Tibia_dicom/implant/femoral_component.stl";
    QString m_TibImplant_1_Path = QDir::currentPath()+"/Femur_Tibia_dicom/implant/tibial_component v1.stl";
    QString m_SpcImplant_1_Path = QDir::currentPath()+"/Femur_Tibia_dicom/implant/spacer.stl";

    QString m_FemImplant_2_Path = QDir::currentPath()+"/Femur_Tibia_dicom/implant/femoral_component.stl";
    QString m_TibImplant_2_Path = QDir::currentPath()+"/Femur_Tibia_dicom/implant/tibial_component v1.stl";
    QString m_SpcImplant_2_Path = QDir::currentPath()+"/Femur_Tibia_dicom/implant/spacer.stl";

    int clickednumber_femur = 0;
    int clickednumber_tibia = 0;
    int clickednumber_poly = 0;
    bool onetime_load =  false;

    //--------added on 30-12-2024------------
    double implantBounds_femur[6];
    double implantBounds_tibia[6];
    double stlbounds_femur[6];
    double stlbounds_tibia[6];

    vtkSmartPointer<vtkTransform> m_dummytransformTest =  vtkSmartPointer<vtkTransform> ::New();//17-1-25
    vtkSmartPointer<vtkAxesActor> axesActor_femur = vtkSmartPointer<vtkAxesActor>::New();
    vtkSmartPointer<vtkAxesActor> axesActor_tib = vtkSmartPointer<vtkAxesActor>::New();
    vtkSmartPointer<vtkAppendPolyData> appendFilter_combined_femur = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkAppendPolyData> appendFilter_combined_tibia = vtkSmartPointer<vtkAppendPolyData>::New();

    VisaliseAxis *m_objVisualiseAxis;
    vtkSmartPointer<vtkPolyData> implantBoxdata_femur = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> implantBoxdata_tibia = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPoints> edgePoints_fem = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkPoints> edgePoints_tib = vtkSmartPointer<vtkPoints>::New();

    vtkSmartPointer<vtkPlaneSource> distalPlaneSource_fem = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> distalPlaneSource_tib = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> anteriorPlaneSource = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> posteriorPlaneSource = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> anteriorDistalChamferPlaneSource  =  vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> posteriorDistalChamferPlaneSource =  vtkSmartPointer<vtkPlaneSource>::New();


    vtkSmartPointer<vtkPolyData> FirstCutTib = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> UpdatedCuttibia = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> UpdatedCutfemur = vtkSmartPointer<vtkPolyData>::New();//added on 18-1-25


    vtkSmartPointer<vtkPolyData> FirstCutFem = vtkSmartPointer<vtkPolyData>::New(); //added on 17-1-25



    //--adde don 13-1-2025
    vtkSmartPointer<vtkPolyDataMapper> m_Mappertib_ante_distalpl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_Mappertib_dist_distalpl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_Mappertib_later_distalpl =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> m_Actortib_ante_distalpl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_Actortib_dist_distalpl =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_Actortib_later_distalpl =  vtkSmartPointer<vtkActor>::New();

    //---added on 17-1-25
     vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter_femPlanes = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
      vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter_TibiaPlanes = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    vtkSmartPointer<vtkImplicitPolyDataDistance> implicitDistance_obj1 = vtkSmartPointer<vtkImplicitPolyDataDistance>::New();
    vtkSmartPointer<vtkClipPolyData> clipper_Obj1 = vtkSmartPointer<vtkClipPolyData>::New();

    double impXLength_fem;
    double impYLength_fem;
    double impZLength_fem;

    double impXLength_tib;
    double impYLength_tib;
    double impZLength_tib;


    double impThick_ant = -8.1; // 10.1
    double impThick_antCham = -10.7;
    double impThick_dist = -9.9;
    double impThick_postCham = -10.7;
    double impThick_post = -11.1;

    double impLength_ant = 33;
    double impLength_antCham = 25;
    double impLength_dist = 21;
    double impLength_postCham = 12;
    double impLength_post = 23;

    double impAngle_ant = 45;
    double impAngle_dist = 45;

    double t_implantTopThick = 6.6;
    double t_implantWpolyThick = 14;
    double t_implantPolyThick = 44; // total 88

    bool m_tib_firsttime = true;
    bool m_fem_firsttime = true;

    //----------Added on 7-1-2025--------------
//    QString Femur_valgusVarusAngle = "";
//    QString Femur_internalExternalRotationAngle ="";
//    QString Femur_flexionExtensionAngle = "";
//    QString Femur_lateralDistalResectionDepth = "";
//    QString Femur_medialDistalResectionDepth = "";
//    QString Femur_lateralPosteriorResectionDepth = "";
//    QString Femur_medialPosteriorResectionDepth = "";
//    QString Femur_internalExternalRotationAnglePCA ="";


//    QString Tibia_valgusVarusAngle = "";
//    QString Tibia_internalExternalRotationAngle ="";
//    QString Tibia_Posteriorslope = "";
//    QString Tibia_lateralProximalResectionDepth = "";
//    QString Tibia_medialProximalResectionDepth = "";

    //----added on 15-1-2025----------
    vtkSmartPointer<vtkContourTriangulator> triangulator_distTib = vtkSmartPointer<vtkContourTriangulator>::New();
    vtkSmartPointer<vtkAppendPolyData> appendFilter_cut1_Tib = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkPolyData> clippedPolyData_tibia =  vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkFeatureEdges> featureEdgesdistTib = vtkSmartPointer<vtkFeatureEdges>::New();
    vtkSmartPointer<vtkPolyData> boundaryEdgesdistTib = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkCleanPolyData> cleanEdges_tib = vtkSmartPointer<vtkCleanPolyData>::New();
    vtkSmartPointer<vtkUnsignedCharArray> BoundaryfilledColorcut_tib =vtkSmartPointer<vtkUnsignedCharArray>::New();
    vtkSmartPointer<vtkUnsignedCharArray> BoundaryfilledOriData1_tib =vtkSmartPointer<vtkUnsignedCharArray>::New();

    //-20-1-25 femur cut1
    vtkSmartPointer<vtkContourTriangulator> triangulatorcut1_Fem = vtkSmartPointer<vtkContourTriangulator>::New();
    vtkSmartPointer<vtkAppendPolyData> appendFilter_cut1_Fem = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkPolyData> clippedPolyData_femur1 =  vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkFeatureEdges> featureEdgescut1Fem = vtkSmartPointer<vtkFeatureEdges>::New();
    vtkSmartPointer<vtkPolyData> boundaryEdgesFemcut1 = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkCleanPolyData> cleanEdgescut1_Fem = vtkSmartPointer<vtkCleanPolyData>::New();
    vtkSmartPointer<vtkUnsignedCharArray> Boundaryfilledcut1_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();
    vtkSmartPointer<vtkUnsignedCharArray> BoundaryfilledOriData1_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();
    //femur cut 2
    vtkSmartPointer<vtkContourTriangulator> triangulatorcut2_Fem = vtkSmartPointer<vtkContourTriangulator>::New();
    vtkSmartPointer<vtkAppendPolyData> appendFilter_cut2_Fem = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkPolyData> clippedPolyData_femur2 =  vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkFeatureEdges> featureEdgescut2Fem = vtkSmartPointer<vtkFeatureEdges>::New();
    vtkSmartPointer<vtkPolyData> boundaryEdgesFemcut2 = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkCleanPolyData> cleanEdgescut2_Fem = vtkSmartPointer<vtkCleanPolyData>::New();
    vtkSmartPointer<vtkUnsignedCharArray> Boundaryfilledcut2_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();
    vtkSmartPointer<vtkUnsignedCharArray> BoundaryfilledOriData2_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();

    //femur cut 3
    vtkSmartPointer<vtkContourTriangulator> triangulatorcut3_Fem = vtkSmartPointer<vtkContourTriangulator>::New();
    vtkSmartPointer<vtkAppendPolyData> appendFilter_cut3_Fem = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkPolyData> clippedPolyData_femur3 =  vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkFeatureEdges> featureEdgescut3Fem = vtkSmartPointer<vtkFeatureEdges>::New();
    vtkSmartPointer<vtkPolyData> boundaryEdgesFemcut3 = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkCleanPolyData> cleanEdgescut3_Fem = vtkSmartPointer<vtkCleanPolyData>::New();
    vtkSmartPointer<vtkUnsignedCharArray> Boundaryfilledcut3_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();
    vtkSmartPointer<vtkUnsignedCharArray> BoundaryfilledOriData3_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();

    //femur cut 4
    vtkSmartPointer<vtkContourTriangulator> triangulatorcut4_Fem = vtkSmartPointer<vtkContourTriangulator>::New();
    vtkSmartPointer<vtkAppendPolyData> appendFilter_cut4_Fem = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkPolyData> clippedPolyData_femur4 =  vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkFeatureEdges> featureEdgescut4Fem = vtkSmartPointer<vtkFeatureEdges>::New();
    vtkSmartPointer<vtkPolyData> boundaryEdgesFemcut4 = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkCleanPolyData> cleanEdgescut4_Fem = vtkSmartPointer<vtkCleanPolyData>::New();
    vtkSmartPointer<vtkUnsignedCharArray> Boundaryfilledcut4_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();
    vtkSmartPointer<vtkUnsignedCharArray> BoundaryfilledOriData4_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();

    //femur cut 5
    vtkSmartPointer<vtkContourTriangulator> triangulatorcut5_Fem = vtkSmartPointer<vtkContourTriangulator>::New();
    vtkSmartPointer<vtkAppendPolyData> appendFilter_cut5_Fem = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkPolyData> clippedPolyData_femur5 =  vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkFeatureEdges> featureEdgescut5Fem = vtkSmartPointer<vtkFeatureEdges>::New();
    vtkSmartPointer<vtkPolyData> boundaryEdgesFemcut5 = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkCleanPolyData> cleanEdgescut5_Fem = vtkSmartPointer<vtkCleanPolyData>::New();
    vtkSmartPointer<vtkUnsignedCharArray> Boundaryfilledcut5_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();
    vtkSmartPointer<vtkUnsignedCharArray> BoundaryfilledOriData5_Fem =vtkSmartPointer<vtkUnsignedCharArray>::New();

    //----------------for clipping and closing----------------

    vtkNew<vtkClipPolyData> clipperCutFem;
    vtkNew<vtkFillHolesFilter> holeFilleroutsideside;
    vtkSmartPointer<vtkFillHolesFilter> fillHolesFemur = vtkSmartPointer<vtkFillHolesFilter>::New();
    vtkSmartPointer<vtkPolyDataNormals> normalsFemur = vtkSmartPointer<vtkPolyDataNormals>::New();

    vtkSmartPointer<vtkFillHolesFilter> fillHolesFemur1 = vtkSmartPointer<vtkFillHolesFilter>::New();
    vtkSmartPointer<vtkPolyDataNormals> normalsFemur1 = vtkSmartPointer<vtkPolyDataNormals>::New();

    vtkSmartPointer<vtkFillHolesFilter> fillHolesFemur2 = vtkSmartPointer<vtkFillHolesFilter>::New();
    vtkSmartPointer<vtkPolyDataNormals> normalsFemur2= vtkSmartPointer<vtkPolyDataNormals>::New();

    vtkSmartPointer<vtkFillHolesFilter> fillHolesFemur3 = vtkSmartPointer<vtkFillHolesFilter>::New();
    vtkSmartPointer<vtkPolyDataNormals> normalsFemur3 = vtkSmartPointer<vtkPolyDataNormals>::New();

    vtkSmartPointer<vtkFillHolesFilter> fillHolesFemur4 = vtkSmartPointer<vtkFillHolesFilter>::New();
    vtkSmartPointer<vtkPolyDataNormals> normalsFemur4 = vtkSmartPointer<vtkPolyDataNormals>::New();

    vtkSmartPointer<vtkFillHolesFilter> fillHolesFemur5 = vtkSmartPointer<vtkFillHolesFilter>::New();
    vtkSmartPointer<vtkPolyDataNormals> normalsFemur5 = vtkSmartPointer<vtkPolyDataNormals>::New();


    vtkSmartPointer<vtkLinearExtrusionFilter> extrusiontib_ante_distalpl= vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusiontib_dist_distalpl= vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusiontib_later_distalpl= vtkSmartPointer<vtkLinearExtrusionFilter>::New();

    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_later_distalpl= vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_later_anteriorpl= vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_later_posteripl= vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_later_Chamf1= vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_later_Chamf2= vtkSmartPointer<vtkLinearExtrusionFilter>::New();

    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_dist_distalpl = vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_dist_anteriorpl = vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_dist_posteripl= vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_dist_Chamf1 = vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_dist_Chamf2 = vtkSmartPointer<vtkLinearExtrusionFilter>::New();


    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_ante_distalpl = vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_ante_anteriorpl= vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_ante_posteripl = vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_ante_Chamf1 = vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFEM_ante_Chamf2= vtkSmartPointer<vtkLinearExtrusionFilter>::New();

//-------------------------------------------------









    //---------testing-----------------
    int m_firsttimesetting = true;
     vtkSmartPointer<vtkExtractPolyDataGeometry> extractor = vtkSmartPointer<vtkExtractPolyDataGeometry>::New();
    vtkNew<vtkDecimatePro> decimator;
     vtkSmartPointer<vtkTriangleFilter> triangleFilter = vtkSmartPointer<vtkTriangleFilter>::New();
    vtkSmartPointer<vtkCleanPolyData> m_CleanPolyDatafilter = vtkSmartPointer<vtkCleanPolyData>::New();
    vtkSmartPointer<vtkTimerLog> timer = vtkSmartPointer<vtkTimerLog>::New();
 vtkSmartPointer<vtkLoopSubdivisionFilter> subdivider = vtkSmartPointer<vtkLoopSubdivisionFilter>::New();
    //---------------------------
signals:
    void SignalCutdata_femur1(vtkPolyData*); // 31-12-2024
    void SignalCutdata_tibia1(vtkPolyData*);

public slots:
    std::vector<vtkSmartPointer<vtkActor>> LoadedImplant(double*,double*,double*,double*,double*, double*, double*);
    void AssiginingSTLReaders_Fem(QString);
    void AssiginingSTLReaders_Tib(QString);
    //void AssiginingSTLReaders_TibSpc(QString);

    vtkSmartPointer<vtkSTLReader> LoadDifferentSizedImplant_Femur(QString);
    vtkSmartPointer<vtkSTLReader> LoadDifferentSizedImplant_Tibia(QString);
    vtkSmartPointer<vtkSTLReader> LoadDifferentSizedImplant_TibSpacer(QString);
    void getImplantStlPath(const QString &qstrStlFemur, const QString &qstrStlTibia, const QString &qsselKnee);

    //------added on 30-12-2024-------------------
    vtkSmartPointer<vtkPolyData> transformData(vtkSmartPointer<vtkPolyData> poly, double, double, double,QString);
    void cropStl_Femur(vtkPolyData*,vtkRenderer*,vtkRenderer*,vtkRenderer*, double*, double*);
    void cropStl_Tibia(vtkPolyData*,vtkRenderer*,vtkRenderer*,vtkRenderer*, double*, double*);

    void DynamicupdationofPlanes(QString,vtkPolyData*,vtkTransform*);

    //Added on 13-1-25
    vtkSmartPointer<vtkPolyData> ClippingFn_Tibia(vtkPolyData*,vtkPlaneSource*, int, vtkTransform*);
    vtkSmartPointer<vtkPolyData> ClippingFn_Femur(vtkPolyData*,vtkPlaneSource*,vtkPlaneSource*
                                                  ,vtkPlaneSource*,vtkPlaneSource*,vtkPlaneSource*, vtkTransform*);
    vtkSmartPointer<vtkPolyData> ClipPolyDataWithPlane(vtkSmartPointer<vtkPolyData> inputPolyData, vtkSmartPointer<vtkPlaneSource> planeSource, int side
                                                       , vtkSmartPointer<vtkTransform>,QString);




    void implantName(const QString qstrFem,const QString qstrTib,const QString FemurStringFolder, const QString TibiaStringPoly);


};

#endif // IMPLANTLOAD_H
