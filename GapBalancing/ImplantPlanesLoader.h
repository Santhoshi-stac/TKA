#ifndef IMPLANTPLANESLOADER_H
#define IMPLANTPLANESLOADER_H

#include <QWidget>

#include <QObject>
#include <QWidget>
#include <qdebug.h>
#include <qdir.h>
#include <iostream>
#include <array>
#include "vtkAxesActor.h"
#include <vtkSmartPointer.h>
#include <vtkSTLReader.h>
#include <vtkPlaneSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkMath.h>
#include <vtkAxesActor.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <qjsonobject.h>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <vtkCutter.h>
#include <vtkOutlineSource.h>
#include <vtkNamedColors.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkMatrix4x4.h>
#include <vtkplane.h>
#include <vtkPropCollection.h>
#include <vtkProp3DCollection.h>
#include <vtkAssembly.h>
#include <vtkAbstractPropPicker.h>  // Or any other relevant VTK headers
#include <vtkTransformPolyDataFilter.h>
#include <vtkCubeSource.h>
#include <math.h>
#include "vtkClipPolyData.h"
#include "KinematicsGapBal.h"
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <vtkAppendPolyData.h>
#define DEG2RAD (M_PI / 180.0)
#include <vtkCleanPolyData.h>
#include <vtkTransformPolyDataFilter.h>
#include <AppCommon/fiducialstruct.h>
#include "spdlog.h"


class ImplantPlanesLoader : public QWidget
{
    Q_OBJECT
public:
    explicit ImplantPlanesLoader(QWidget *parent = nullptr);


    KinematicsGapBal *m_objKinematics;
    std::vector<vtkSmartPointer<vtkActor>>LoadImplant(double* femoralhipcenter,double* femoralkneecenter ,
                                                                     double* f_LatDisCon ,double* f_MedDisCon,
                                                                     double* tibialkneecenter, double* tib_lateralmalleolus, double* tib_medialmalleolus);

    void AssiginingSTLReaders_Fem(QString Femurpath);
    void AssiginingSTLReaders_Tib(QString Tibiapath);

    std::vector<vtkSmartPointer<vtkAssembly>>LoadImplantPlanes();
    bool m_bisplanningplanes= false;
    bool m_ImplantcreationAndLoadingNotFirstTime = false;

    vtkSmartPointer<vtkPoints> femur_plane_bb= vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkTransform> femurplane_transform= vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkPoints> Tibia_plane_bb= vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkTransform> tibiaplane_transform = vtkSmartPointer<vtkTransform>::New();

    vtkSmartPointer<vtkPoints>   edgePointsbb_fem = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkPoints> edgePointsbb_tib = vtkSmartPointer<vtkPoints>::New();

signals:
    void sigImplantCreationAndLoading();

public slots:
    void slotplanningplanes(vtkPoints *edgesfem , vtkTransform *transformdataFem,vtkPoints *edgestib , vtkTransform *transformdataTib,  double implthick_post, double implthick_ant);//resection plane details from planning
    void slotfemurplanedB(QMap<int, double> femurDetails);



public:

    vtkSmartPointer<vtkPolyData> transformPolydata(vtkMatrix4x4* mat, vtkPolyData* poly);

    FemurPlanes LoadFemurPlanes(double femoralHipCenter[3],double femoralKneeCenter[3],
    double meddistalcondyle[3],double latdistalcondyle[3], vtkMatrix4x4* femMat, vtkMatrix4x4 *finalMatrixOut );

    vtkSmartPointer<vtkPolyData> LoadTibiaPlanes(double tibialKneeCenter[3],double medMalleolus[3],double latMalleolus[3],
    double medPlateau[3],double latPlateau[3], vtkMatrix4x4* tibMat, vtkMatrix4x4* finalMatrixOut);

    vtkSmartPointer<vtkActor> CreateFemurPlanesActor(const FemurPlanes& planes);


    FemurPlanes LoadFemurPlanningPlanes(vtkMatrix4x4* mat);
    vtkSmartPointer<vtkPolyData> LoadTibiaPlanningPlanes(vtkMatrix4x4* mat);


    //new
    void DynamicupdationofPlanes(QString btn_nm, vtkPolyData* implant_sourcedata, vtkTransform* transformdata);
    QString Femur_lateralDistalResectionDepth_load = "";
    QString Femur_medialDistalResectionDepth_load = "";

    vtkSmartPointer<vtkPolyData> transformData(vtkSmartPointer<vtkPolyData> poly,double centerX, double centerY, double centerZ, QString m_part);

    double calulateRotAngle(double p1[3], double p2[3]);

    vtkSmartPointer<vtkActor> createPlanes(double length, double width);

    vtkSmartPointer<vtkPlaneSource> drawAnteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1, vtkSmartPointer<vtkPlaneSource> plane2, double implantXlength, double implantYlength);

    vtkSmartPointer<vtkPlaneSource> drawPosteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1, vtkSmartPointer<vtkPlaneSource> plane2);

    std::array<double, 3> CalculatePoint(double point1[3], double point2[3], double distance);

    vtkSmartPointer<vtkActor> createActorsPlane(vtkPlaneSource * p , double opacity);


    std::vector<vtkSmartPointer<vtkActor>> LoadImagelessPlanes(double femoralHipCenter[3],double femoralKneeCenter[3],
    double meddistalcondyle[3],double latdistalcondyle[3],double tibialKneeCenter[3],double latMalleolus[3],double medMalleolus[3],
    double medPlateau[3],double latPlateau[3],vtkMatrix4x4* femMat, vtkMatrix4x4* tibMat);

    // implant planes data provided by madhu
    double length_ml = 71.513;
    double width_ap = 66.019;
    double height_ant = 56.523;
    double height_pos = 39.129;

    double ant_dis_theta = 96.5;
    double pos_dis_theta = 90.0;
    double ant_cham_theta = 135.2;
    double pos_cham_theta = 136.6;

    double pos_thick = 10.718;
    double ant_thick = 10.343;


    //    double AP_dimension = 66.019;
    //    double ML_dimension = 71.513;
    double tib_AP_dimension = 74.966;
    double tib_ML_dimension = 51.327;
    //    double L1 = 25.101, L2 = 19.264, L3 = 10.343, L4 = 10.343;
    //    double Posterior_thickness = 10.718;
    //    double Posterior_sideheight = 39.129;
    //    double slant_sideheight = 45.129;
    //    double distal_thickness = 10.32;
    //    double Theta1 = 96.5, Theta2 = 90, Theta3 = 135.2, Theta4 = 136.6;

    //mehnaz added
    double AP_dimension = 0.0; // 66.019;
    double ML_dimension = 0.0; //71.513;
    double L1 = 0.0; //25.101;
    double L2 = 0.0; //19.264;
    double L3 = 0.0; //10.343;
    double L4 = 0.0; //10.343;
    double Posterior_thickness = 0.0; //10.718;
    double Posterior_sideheight = 0.0; //39.129;
    double anterior_sideheight = 0.0; //45.129;
    double distal_thickness = 0.0; //10.32;
    double Theta1 = 0.0; //96.5;
    double Theta2 = 0.0; //90;
    double Theta3 = 0.0; //135.2;
    double Theta4 = 0.0; //136.6;

    vtkSmartPointer<vtkSTLReader> stlReader_Femur = vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSTLReader> stlReader_Tibia = vtkSmartPointer<vtkSTLReader>::New();

    QString m_direc_femoralimplant = QDir::currentPath() + "/Femur_Tibia_dicom/implant/Femur_F_L.stl";
    QString m_direc_tibialimplant = QDir::currentPath() + "/Femur_Tibia_dicom/implant/Tibia_6_17mm Poly.stl";

    double implantBounds_femur[6];
    double implantBounds_tibia[6];
    double stlbounds_femur[6];
    double stlbounds_tibia[6];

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

    double centerX_fem ;
    double centerY_fem ;
    double centerZ_fem ;

    std::vector<vtkSmartPointer<vtkActor>>m_ImplantActors;
    std::vector<vtkSmartPointer<vtkAssembly>>m_ImplantPlaneActors;
    std::vector<vtkSmartPointer<vtkActor>>m_PlaneActors;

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
    vtkSmartPointer<vtkProperty> Actproperty =vtkSmartPointer<vtkProperty>::New();

    vtkSmartPointer<vtkAxesActor> axesActor_femur = vtkSmartPointer<vtkAxesActor>::New();
    vtkSmartPointer<vtkAxesActor> axesActor_tib = vtkSmartPointer<vtkAxesActor>::New();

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

    vtkSmartPointer<vtkPlaneSource> distalPlaneSource_fem2 = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> distalPlaneSource_tib2 = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> anteriorPlaneSource2 = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> posteriorPlaneSource2 = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> anteriorDistalChamferPlaneSource2  =  vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> posteriorDistalChamferPlaneSource2 =  vtkSmartPointer<vtkPlaneSource>::New();

    //aamir
    vtkSmartPointer<vtkAssembly> implantPlanesFemur = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> implantPlanesFemur2 = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> implantPlanesFemur3 = vtkSmartPointer<vtkAssembly>::New();

    vtkSmartPointer<vtkAssembly> implantPlanesTibia1 = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> implantPlanesTibia2 = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> implantPlanesTibia3 = vtkSmartPointer<vtkAssembly>::New();


};

#endif // IMPLANTPLANESLOAD_H
