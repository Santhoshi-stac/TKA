#ifndef KINEMATICSGAPBAL_H
#define KINEMATICSGAPBAL_H

#include <QObject>
#include <QWidget>
#include <QDebug>
#include <QFile>
#include <QDomDocument>
#include <QDomElement>
#include <QVector>
#include <QDebug>

// vtk includes
#include <vtkSmartPointer.h>
#include <vtkAxesActor.h>
#include <vtkPlane.h>
#include <vtkTransform.h>
#include <vtkMath.h>
#include <vtkLine.h>
#include <vtkLineSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkAssembly.h>
#include <vtkProperty.h>
#include <vtkPlaneSource.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkSphereSource.h>
#include <vtkNamedColors.h>
#include <array>
#include <AppCommon/fiducialstruct.h>
#include "spdlog.h"

class KinematicsGapBal : public QObject
{
    Q_OBJECT

    struct PlaneData {
          std::string name;
          double origin[3];
          double point1[3];
          double point2[3];
      };


public:
    explicit KinematicsGapBal(QObject *parent = nullptr);



    void findResectionDepthTibia_polydata(vtkPolyData* distalPlanePolyData, vtkAxesActor* axesActor_tib);

    vtkSmartPointer<vtkActor> DrawParallelLineToPlane_poly( double inputPoints[3],
    double mainLineP1[3],
    double mainLineP2[3],
    vtkSmartPointer<vtkPolyData> planePolyData,
    QString bone);

    //femur
    double m_FemoralMechAxisP1_HipCen[3] ;
    double m_FemoralMechAxisP2_KneeCen[3] ;
    double m_FemoralTEA_P1_FLE[3]  ;
    double m_FemoralTEA_P2_FME[3]   ;
    double m_FemoralPCA_P1_FLPC[3] ;
    double m_FemoralPCA_P2_FMPC[3] ;
    double m_femoralLateralDistalCondylePoint[3] ;
    double m_femoralMedialDistalCondylePoint[3] ;
    double m_FemoralComponentAxis_P1[3]  ;
    double m_FemoralComponentAxis_P2[3] ;
    double m_FemoralLateralPosteriorCondylePoint[3] ;
    double m_FemoralMedialPosteriorCondylePoint[3] ;

    //tibia
    double m_TibialMechanicalAxis_P1_TKneCen[3] ;
    double m_tibiallateralmalleolus[3] ;
    double m_tibialmedialmalleolus[3] ;
    double m_TPL_P1_TlatPlat[3] ;
    double m_TPL_P2_TMedPlat[3] ;
    double m_TibialLateralPlateauPoint[3];
    double m_TibialMedialPlateauPoint[3] ;
    double m_TibialMechanicalAxis_P2_TankleCen[3];
    double m_tibialtuberosity[3] ;

//------------------------------------------------//

    //[copied from boneresection class]
    void findResectionDepth_Femur( vtkSmartPointer<vtkPlaneSource> postPlane,  vtkSmartPointer<vtkPlaneSource> distPlane, double landmarks_Ex[14][3] , int mode);
    void computeVarusValgus(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3]);
    void computeInternalExternal(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3]);
    void computeFlexionExtension(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3]);
    vtkSmartPointer<vtkActor> DrawPerpendicularLineToPlane(vtkSmartPointer<vtkPlaneSource> planeSource, double point[3]);
    vtkSmartPointer<vtkActor> DrawParallelLineToPlane(double inputPoints[3], double mainLineP1[3], double mainLineP2[3], vtkSmartPointer<vtkPlaneSource> plane, QString bone/*,bool touching*/);


    vtkSmartPointer<vtkActor> DrawFemurLineToPlane(
        double inputPoints[3],
        double mainLineP1[3],
        double mainLineP2[3],
        vtkSmartPointer<vtkPlaneSource> plane);

    vtkSmartPointer<vtkActor> DrawTibiaLineToPlane(
        double inputPoints[3],
        double mainLineP1[3],
        double mainLineP2[3],
        vtkSmartPointer<vtkPlaneSource> plane);

    vtkSmartPointer<vtkActor> DrawFemurLineToPlane_imagebased(
        double inputPoints[3],
        double mainLineP1[3],
        double mainLineP2[3],
        vtkSmartPointer<vtkPlaneSource> plane);

    double f_hipCentre[3] ;
    double f_CanalCentre[3] ;
    double f_KneeCentre[3] ;
    double f_MedialEpicondyle[3] ;
    double f_LateralEpicondyle[3] ;
    double f_MedialDistalCondyle[3] ;
    double f_LateralDistalCondyle[3];
    double f_MedialPosteriorCondyle[3] ;
    double f_LateralPosteriorCondyle[3] ;
    double f_AnteriorCortex[3];

    double t_KneeCentre[3] ;
    double t_MedialPlateau[3] ;
    double t_LateralPlateau[3] ;
    double t_Tuberosity[3] ;
    double t_MedialMalleolus[3];
    double t_LateralMalleolus[3];

    QString Femur_valgusVarusAngle = "";
    QString Femur_internalExternalRotationAngle ="";
    QString Femur_flexionExtensionAngle = "";
    QString Femur_lateralDistalResectionDepth = "";
    QString Femur_medialDistalResectionDepth = "";
    QString Femur_lateralPosteriorResectionDepth = "";
    QString Femur_medialPosteriorResectionDepth = "";
    QString Femur_internalExternalRotationAnglePCA ="";

    QString Tibia_valgusVarusAngle = "";
    QString Tibia_internalExternalRotationAngle ="";
    QString Tibia_Posteriorslope = "";
    QString Tibia_lateralProximalResectionDepth = "";
    QString Tibia_medialProximalResectionDepth = "";

    void dynamicPlanesFemur(vtkPoints *edges , vtkTransform *transformdataFem, double d, double w , double x , double y , double z , double a , double b);
    void dynamicPlanesTibia(vtkPoints *edges , vtkTransform *transformdataFem, double d);

    void findResectionDepthTibia(vtkPlaneSource *distalPlaneSource_tib, double landmarks_Ex[14][3]);

    void computeVarusValgus_Tibia(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3]);
    void computeInternalExternal_Tibia(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3]);
    void computeFlexionExtension_Tibia(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3]);

    bool depth_parallel_femur,depth_perp ,depth_parallel_tibia;
    bool tibiaMedialDepth, tibiaLateralDepth, femurMedialDepth, femurLateralDepth;

    void GetPointsFRomImplantLandmarks();



    QVector<Point3D> femurPoints3D_imp;
    QVector<Point3D> tibiaPoints3D_imp;

    //Santhoshi
    vtkSmartPointer<vtkActor> DrawParallelLineToPlane1(
        double inputPoints[3],
        double mainLineP1[3],
        double mainLineP2[3],
        vtkSmartPointer<vtkPlaneSource> plane,
        QString bone);
    vtkSmartPointer<vtkActor> DrawPerpendicularLineToPlane1(
        vtkSmartPointer<vtkPlaneSource> planeSource,
        double point[3],
        double hipCenter[3],
        double femurKneeCenter[3]);
    vtkSmartPointer<vtkActor>PMedialline;
    vtkSmartPointer<vtkActor>PLateralline;
    vtkSmartPointer<vtkActor> DMedialline;
    vtkSmartPointer<vtkActor>DLateralline;
     vtkSmartPointer<vtkActor> distalMedialLine;
    vtkSmartPointer<vtkActor> distalLateralLine;
    vtkSmartPointer<vtkActor> posteirorPlaneResultMedial;
     vtkSmartPointer<vtkActor> posteirorPlaneResultLateral;
     // To store transformed femur and tibia landmark points after applyTransformationToPoints
     QVector<Point3D> transformedFemurPoints_mode0;
     QVector<Point3D> transformedTibiaPoints_mode0;
     QVector<Point3D> transformedFemurPoints_mode1;
     QVector<Point3D> transformedTibiaPoints_mode1;


public slots:


signals:

//    void femurResectionPlanesReady(vtkSmartPointer<vtkActor> medialPost,
//                                     vtkSmartPointer<vtkActor> lateralPost,
//                                     vtkSmartPointer<vtkActor> medialDistal,
//                                     vtkSmartPointer<vtkActor> lateralDistal);

public:


    vtkSmartPointer<vtkPoints> transformedEdgePointsFemur = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkPlaneSource> distalPlaneTransformed = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> posteriorPlaneTransformed = vtkSmartPointer<vtkPlaneSource>::New();
     vtkSmartPointer<vtkPlaneSource> anteriorPlaneTransformed = vtkSmartPointer<vtkPlaneSource>::New();

     vtkSmartPointer<vtkPlaneSource> anteriorDistalChamferTransformed = vtkSmartPointer<vtkPlaneSource>::New();
      vtkSmartPointer<vtkPlaneSource> PosteriorDistalChamferTransformed = vtkSmartPointer<vtkPlaneSource>::New();



    vtkSmartPointer<vtkPoints> transformedEdgePointsTibia = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkPlaneSource> distalPlaneTransformedTibia = vtkSmartPointer<vtkPlaneSource>::New();




    vtkSmartPointer<vtkPlaneSource> drawAnteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1,
                                                                                 vtkSmartPointer<vtkPlaneSource> plane2,
                                                                                 double implantXlength, double implantYlength , double impThick_ant , double impLength_antCham , double impLength_ant);

    vtkSmartPointer<vtkPlaneSource> drawPosteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1, vtkSmartPointer<vtkPlaneSource> plane2);

    std::array<double, 3> CalculatePoint(double point1[3], double point2[3], double distance);




};

#endif // KINEMATICSGAPBAL_H
