#ifndef BONETRACKING_H
#define BONETRACKING_H



#include <QObject>
#include <QWidget>
#include <AppCommon/vtkincludes.h>
#include <QHBoxLayout>
#include <qdebug.h>
#include <qdir.h>
#include <Eigen/Dense>
#include <QMatrix4x4>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkAxesActor.h>
#include <vtkCubeSource.h>
#include "AppCommon/fiducialstruct.h"
#include <vtkVertexGlyphFilter.h>
#include <QDomDocument>
#include <vtkLine.h>
#include <iostream>
#include <array>
#include <cmath>
#include <string>
#include <vector>
#include <vtkSelectionNode.h>
#include <vtkSelection.h>
#include <vtkExtractSelection.h>
#include <vtkGeometryFilter.h>
#include <vtkCleanPolyData.h>
#include <vtkTriangleFilter.h>
#include <vtkOBBTree.h>
#include <vtkCellArray.h>
#include <vtkOutlineFilter.h>
#include <vtkBox.h>
#include <vtkCellLocator.h>
#include <GapAssessment/calculationsworker.h>
#include <vtkContourTriangulator.h>
#include "Imageless/CommonDataStorage.h"
#include <vtkPolygon.h>
#include <spdlog.h>
#include <vtkGlyph3DMapper.h>



class BoneTracking : public QWidget
{
    Q_OBJECT
public:
    explicit BoneTracking(QWidget *parent = nullptr);

    CalculationsWorker *m_objCalculationsWorker;

    vtkSmartPointer<vtkRenderer> m_qvtkRenderer;
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_qvtkRendererWin;

    Eigen::Matrix4d ptRegmatrixF=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d ptRegmatrixT=  Eigen::Matrix4d::Identity();

    QTimer *startRenderingTimer;

    void transformFemurActor();
    void clearPreviousRegValues();
    bool isGapBalDone = false;

    QVector<WorldLandmarkPoint> m_worldlandmarkPointsFemur;
    QVector<WorldLandmarkPoint> m_worldlandmarkPointsTibia;
    QVector<ImageLandmarkPoint> m_camPointsFemur;
    QVector<ImageLandmarkPoint> m_camPointsTibia;
    void initialise();

    QString m_wfMode = "0";

    vtkSmartPointer<vtkPoints> Tibia_plane_bb= vtkSmartPointer<vtkPoints>::New();
    QString m_qstratientselected = "Test";

    vtkSmartPointer<vtkActor> m_vtkfemurActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_vtktibiaActor = vtkSmartPointer<vtkActor>::New();
    bool isPlaneLoaded = false;

    bool isFinalGap = false;
    vtkSmartPointer<vtkActor> actorTplane = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkPolyDataMapper> newtibiba_mapper = vtkSmartPointer<vtkPolyDataMapper>::New();


    vtkSmartPointer<vtkSTLReader> m_vtkstlReaderFemur = vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSTLReader> m_vtkstlReaderTibia = vtkSmartPointer<vtkSTLReader>::New();


signals:

    void signalStartWorker();
    void signalFemurPolydata(vtkPolyData * fem);


public slots:

    void setCamera(double angle);
    void slotTrackTibiaBone(Eigen::Matrix4d m);
    void slotStlPaths(const QString& qstrFemurStl, const QString& qstrTibiaStl);
    void slotplanningplanes(vtkPoints *edgesfem , vtkTransform *transformdataFem,vtkPoints *edgestib ,
                            vtkTransform *transformdataTib, double implthick_post, double implthick_ant);
    void slotFemPlaneNormal(QVector3D planeNormal);

    void updateRender()
    {
        m_qvtkRenderer->GetRenderWindow()->Render();
    }

    void slotImagelessSTLpathFemur(QString);
    void slotImagelessSTLpathTibia(QString);

    void slotLoadResectedBone();
    void slotgeneratePlanes(const Eigen::Vector3d &distalFemurOrigin, const Eigen::Vector3d &distalFemurPoint1, const Eigen::Vector3d &distalFemurPoint2, const Eigen::Vector3d &proximalTibiaOrigin, const Eigen::Vector3d &proximalTibiaPoint1, const Eigen::Vector3d &proximalTibiaPoint2, const Eigen::Vector3d &posteriorFemurOrigin, const Eigen::Vector3d &posteriorFemurPoint1, const Eigen::Vector3d &posteriorFemurPoint2);
    void slotIntersection(double medial_start[3], double medial_point[3], double lateral_start[3], double lateral_point[3]);
    void slotpatientChkboxSelected(QString modesel);
    void slotclipsliceno(int femslice, int tibslice, int femhip, int tibankle);

    void slotPlanesforBoneCut(  double ant_origin[3],double ant_point1[3],double ant_point2[3],
    double antC_origin[3],double antC_point1[3],double antC_point2[3],
    double postC_origin[3],double postC_point1[3],double postC_point2[3],
    double dist_origin[3],double dist_point1[3],double dist_point2[3],
    double post_origin[3], double post_point1[3],double post_point2[3],
    double tib_origin[3],double tib_point1[3],double tib_point2[3] );
    void slotforplaneload();

    void slotPatchPolydata(QString A, vtkPolyData *P);
    void slotLines(vtkLineSource* a, vtkLineSource *b);


private:

    vtkSmartPointer<vtkPolyDataMapper> medialLineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> lateralLineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkActor> lateralLineActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> medialLineActor = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkPolyData> patchPolydataFemur = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> patchPolydataTibia = vtkSmartPointer<vtkPolyData>::New();


    vtkSmartPointer<vtkActor> actorDummy = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> actorDummy2 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> actorDummy3 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> projActor = vtkSmartPointer<vtkActor>::New();


    vtkSmartPointer<vtkPlaneSource> plane = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPolyDataMapper> planeMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkLineSource> line2 = vtkSmartPointer<vtkLineSource>::New();
    vtkSmartPointer<vtkLineSource> line3 = vtkSmartPointer<vtkLineSource>::New();
    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> lineMapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> planeActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();



    vtkSmartPointer<vtkClipPolyData> femurheadClipper = vtkSmartPointer<vtkClipPolyData>::New();
    vtkSmartPointer<vtkClipPolyData> femurRemainingClipper = vtkSmartPointer<vtkClipPolyData>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorT = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorF = vtkSmartPointer<vtkActor>::New();


    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
    vtkSmartPointer<vtkCellArray> lines = vtkSmartPointer<vtkCellArray>::New();
    vtkSmartPointer<vtkPolyData> linePolyData = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> actor21 = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkPoints> points22 = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkLine> line22 = vtkSmartPointer<vtkLine>::New();
    vtkSmartPointer<vtkCellArray> lines22 = vtkSmartPointer<vtkCellArray>::New();
    vtkSmartPointer<vtkPolyData> linePolyData22 = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper22 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> actor22 = vtkSmartPointer<vtkActor>::New();


    vtkSmartPointer<vtkSphereSource> sphereSource1 = vtkSmartPointer<vtkSphereSource>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> actor1 = vtkSmartPointer<vtkActor>::New();


    vtkSmartPointer<vtkSphereSource> sphereSource2 = vtkSmartPointer<vtkSphereSource>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper2 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> actor2 = vtkSmartPointer<vtkActor>::New();


    vtkSmartPointer<vtkSphereSource> sphereSource3 = vtkSmartPointer<vtkSphereSource>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> actor3 = vtkSmartPointer<vtkActor>::New();


    vtkSmartPointer<vtkSphereSource> sphereSource4 = vtkSmartPointer<vtkSphereSource>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper4 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> actor4 = vtkSmartPointer<vtkActor>::New();

    // functions
    void readCTValues( QVector<ImageLandmarkPoint> fem, QVector<ImageLandmarkPoint> tib);
    void readRegValues( QVector<WorldLandmarkPoint> fem, QVector<WorldLandmarkPoint> tib);
    vtkSmartPointer<vtkActor> PlotLandmarksWithSpheres(std::array<double, 3> d) ;
    void readWorldLandmarkFile(QVector<Point3D> &femurPoints, QVector<Point3D> &tibiaPoints, QString string) ;
    void LoadFemurSTL();
    void LoadTibiaSTL();
    std::array<double, 3> transformPoint(std::array<double, 3> input, const Eigen::Matrix4d& transformMatrix);
    void plotPoints(const QVector<Point3D>& points, double r, double g, double b);
    void loadTibiaImplant(); // 3d implant case
    QStringList readLandmarkNamesFromFile(const QString &filePath);
    void LoadTibiaPlanes(std::array<double, 3> a,std::array<double, 3> b,std::array<double, 3> c,std::array<double, 3> d);


    // variables (replace later with current annotated pts)
    std::array<double, 3> hipCenter = {0,0,0};
    std::array<double, 3> f_kneecenter = {0,0,0};
    std::array<double, 3> t_kneecenter = {0,0,0};
    std::array<double, 3> t_medMall = {0,0,0};
    std::array<double, 3> t_latMall = {0,0,0};
    std::array<double, 3> t_medPlat = {0,0,0};
    std::array<double, 3> t_latPlat = {0,0,0};
    std::array<double, 3> t_tub = {0,0,0};
    std::array<double, 3> f_medDistCond = {0,0,0};
    std::array<double, 3> f_latDistCond = {0,0,0};
    std::array<double, 3> t_anklecenter = {0,0,0};
    std::array<double, 3> f_medEpicondyle = {0,0,0};
    std::array<double, 3> f_latEpicondyle = {0,0,0};
    std::array<double, 3> f_medPos = {0,0,0};
    std::array<double, 3> f_latPos = {0,0,0};

    double t_implantAP = 51.327;
    double t_implantML = 74.966;


    QString m_direc_femur/* = QDir::currentPath() + "/BoneModel/FemurImageLess.stl"*/; //FemurModel
    QString m_direc_tibia/* = QDir::currentPath() + "/BoneModel/TibiaImageLess.stl"*/; // TibiaModel
    QString femurLandmarklist = QDir::currentPath() + "/RegistrationLandmarks_Femur.txt";
    QString TibiaLandmarklist = QDir::currentPath() + "/RegistrationLandmarks_Tibia.txt";

    QStringList LandmarkNamesFemur;
    QStringList LandmarkNamesTibia;

    vtkSmartPointer<vtkPolyDataMapper> m_vtkmapperfemur =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_vtkmappertibia =  vtkSmartPointer<vtkPolyDataMapper>::New();
    //vtkSmartPointer<vtkActor> m_vtkfemurActor = vtkSmartPointer<vtkActor>::New();
    //vtkSmartPointer<vtkActor> m_vtktibiaActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> m_vtksmoothFilterFemur = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> m_vtksmoothFilterTibia = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    std::vector<PointData> annotationPoints ;

    QVector<Point3D> tibpointsCT2Cam;
    vtkSmartPointer<vtkActor> anklActor = vtkSmartPointer<vtkActor>::New();

    std::array<double, 3> anklCenterNew = {0,0,0};
    std::array<double, 3> tkneeCenterNew = {0,0,0};
    std::array<double, 3> t_medMallNew = {0,0,0};
    std::array<double, 3> t_latMallNew = {0,0,0};
    std::array<double, 3> t_medPlatNew = {0,0,0};
    std::array<double, 3> t_latPlatNew = {0,0,0};
    std::array<double, 3> hipCenterOld = {0,0,0};

    QString m_tibialimplant = QDir::currentPath() + "/Implants/Tibia with Poly/Tibia_6/Tibia_6_10mm Poly.stl";

    double impXLength_tib;
    double impYLength_tib;
    double impZLength_tib;

    double implantBounds_tibia[6];
    double stlbounds_tibia[6];

    vtkSmartPointer<vtkPolyDataMapper> mapper_tib_Anter = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> actor_tib_Anter = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkAxesActor> axesActor_tib = vtkSmartPointer<vtkAxesActor>::New();
    vtkSmartPointer<vtkPolyData> implantBoxdata_tibia = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkActor> tibialMechAxisActor = vtkSmartPointer<vtkActor>::New();


    double t_implantTopThick = 44; // was 6.6 so added 5 for tib imp thickness
    double t_impWithoutPolythick = 3;


    vtkSmartPointer<vtkTransform> tibiaplane_transform = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkPlaneSource> tibiaPlane = vtkSmartPointer<vtkPlaneSource>::New();


    vtkSmartPointer<vtkPlaneSource> distalPlane = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> posteriorPlane = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> tibiaPlaneR = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> disChamPlane = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> posChamPlane = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> antfemurPlane = vtkSmartPointer<vtkPlaneSource>::New();


    vtkSmartPointer<vtkActor> clipTibiaWithPlanes(vtkSmartPointer<vtkPlaneSource> planes, vtkPolyData* femur);

    //    vtkSmartPointer<vtkActor> clipFemurWithPlanes(const std::vector<vtkSmartPointer<vtkPlaneSource>>& planes, vtkPolyData* femur);


    vtkSmartPointer<vtkPolyData> clippingTibia(vtkSmartPointer<vtkPolyData> tibiaPolyData,  vtkSmartPointer<vtkPlaneSource> planeSource_tibial);

    vtkSmartPointer<vtkPolyData> clippingFemur(vtkSmartPointer<vtkPolyData> femurPolyData,
                                               vtkSmartPointer<vtkPlaneSource> planeSource_Distal,
                                               vtkSmartPointer<vtkPlaneSource> planeSource_Post,
                                               vtkSmartPointer<vtkPlaneSource> planeSource_Ant,
                                               vtkSmartPointer<vtkPlaneSource> planeSource_AntDistChamfer,
                                               vtkSmartPointer<vtkPlaneSource> planeSource_AntPostChamfer, QString wfmode);


    vtkSmartPointer<vtkPolyData> clipFemurWithPlanes(
            vtkSmartPointer<vtkPlaneSource> planeSource_Distal,
            vtkSmartPointer<vtkPlaneSource> planeSource_Post,
            vtkSmartPointer<vtkPlaneSource> planeSource_Ant,
            vtkSmartPointer<vtkPlaneSource> planeSource_AntDistChamfer,
            vtkSmartPointer<vtkPlaneSource> planeSource_AntPostChamfer
            );

    vtkSmartPointer<vtkPolyData> clipTibiaPLane(vtkSmartPointer<vtkPlaneSource> tibiaPlane);



    // replace later
    double calulateRotAngle(std::array<double, 3> p1, std::array<double, 3> p2)
    {
        // Compute the direction vector
        double direction[3];
        direction[0] = p2[0] - p1[0];
        direction[1] = p2[1] - p1[1];
        direction[2] = p2[2] - p1[2];

        // Normalize the direction vector
        vtkMath::Normalize(direction);

        // Compute the rotation axis and angle
        double zAxis[3] = {0, 0, 1}; // Default Z-axis
        double rotationAxis[3];
        vtkMath::Cross(zAxis, direction, rotationAxis); // Find rotation axis
        double angle = vtkMath::DegreesFromRadians(acos(vtkMath::Dot(zAxis, direction)));

        return angle ;
    }

    vtkSmartPointer<vtkPolyData> transformData(vtkSmartPointer<vtkPolyData> poly,double centerX, double centerY, double centerZ, QString m_part)
    {

        vtkNew<vtkTransform> transform;
        transform->RotateX(180);

        vtkNew<vtkTransformPolyDataFilter> transformFilter;
        transformFilter->SetTransform(transform);
        transformFilter->SetInputData(poly);
        transformFilter->Update();

        vtkNew<vtkTransform> t;
        t->Translate(centerX, centerY, centerZ); //tibial knee centre

        vtkNew<vtkTransformPolyDataFilter> tf;
        tf->SetTransform(t);
        tf->SetInputConnection(transformFilter->GetOutputPort());
        tf->Update();

        vtkNew<vtkTransform> t0;
        t0->Translate(0, 0, t_implantTopThick);

        vtkSmartPointer<vtkTransformPolyDataFilter> implantTransformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        implantTransformFilter->SetTransform(t0);
        implantTransformFilter->SetInputConnection(tf->GetOutputPort());
        implantTransformFilter->Update();

        return implantTransformFilter->GetOutput();
    }

    vtkSmartPointer<vtkActor> tempActor = vtkSmartPointer<vtkActor>::New();
    int femsliceno,    tibsliceno, femurhipno, tibankleno;
};

#endif // BONETRACKING_H
