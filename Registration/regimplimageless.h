#ifndef REGIMPLIMAGELESS_H
#define REGIMPLIMAGELESS_H


#include <QWidget>
#include <QObject>
#include <QDebug>
#include <QLabel>
#include <QHBoxLayout>
#include <QObject>
#include <QWidget>
#include <QVTKOpenGLWidget.h>
#include <QVTKOpenGLNativeWidget.h>
#include <QVector3D>
#include <QMatrix4x4>
#include <QHBoxLayout>
#include <QFile>
#include <QDebug>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <array>
#include <cmath>

#include <QDialog>
#include <QLabel>
#include <QVBoxLayout>
#include <QMovie>

#include <QDomDocument>
#include <iostream>
#include <vector>
#include <vtkOBBTree.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkSmartPointer.h>
#include <vtkDICOMImageReader.h>
#include <vtkMarchingCubes.h>
#include <vtkActor.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkProperty.h>
#include <vtkStripper.h>
#include <vtkDataSetMapper.h>
#include <vtkPolyDataConnectivityFilter.h>
#include <vtkLookupTable.h>
#include <vtkNamedColors.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkSphereSource.h>
#include <vtkLandmarkTransform.h>
#include <vtkPolygon.h>
#include <vtkAxesActor.h>
#include <vtkCoordinate.h>
#include <vtkOrientationMarkerWidget.h>
#include <vtkOBJReader.h>
#include <vtkCellArray.h>
#include <vtkPolyLine.h>
#include <vtkPolyDataMapper2D.h>
#include <vtkImplicitPolyDataDistance.h>
#include <vtkCommand.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkAssembly.h>
#include <vtkPropPicker.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkSTLReader.h>
#include <vtkXMLDataElement.h>
#include <vtkXMLUtilities.h>

#include <vtkTriangleFilter.h>
#include <vtkCleanPolyData.h>
#include <vtkFillHolesFilter.h>
#include <vtkAssembly.h>
#include <vtkTransformPolyDataFilter.h>

#include <vtkStructuredGridGeometryFilter.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkLine.h>
#include <vtkStructuredGrid.h>

#include <vtkGlyph3D.h>
#include <vtkSphereSource.h>
#include <QMatrix4x4>
#include <vtkPCANormalEstimation.h>
#include <vtkRegularPolygonSource.h>
#include <vtkLineSource.h>
#include <vtkIterativeClosestPointTransform.h>
#include <vtkQuadric.h>
#include <vtkClipPolyData.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>
//deepak
#include <vtkBoundingBox.h>
#include <vtkCubeSource.h>
#include <vtkBoxWidget2.h>
#include <vtkBoxRepresentation.h>

#include <vtkExtractGeometry.h>
#include <vtkBox.h>
#include <vtkGeometryFilter.h>
#include <vtkClipPolyData.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkAppendPolyData.h>
#include <vtkPointLocator.h>
#include <vtkCleanPolyData.h>
#include <vtkImplicitBoolean.h>
#include <vtkCamera.h>

#include <vtkDoubleArray.h>
#include <vtkCellData.h>
#include <vtkPointData.h>
#include <vtkCellLocator.h>
#include <vtkCellLocator.h>
#include <vtkOpenGLPolyDataMapper.h>
#include "vtkPolyDataNormals.h"
#include "AppCommon/fiducialstruct.h"

#include "vtkTextActor3D.h"
#include "vtkAnnotatedCubeActor.h"

#include <Eigen/Dense>

#include "AtracsysAPI/jsondatafetchotherdetails.h"
#include "spdlog.h"
#include "AtracsysAPI/restapicontroller.h"
#include "Registration/regtransformation.h"
#include "Registration/hipcenterapi.h"
#include "Registration/hipcenterui.h" //added

#include <DataStorage/landmarkpoints.h>
#include <AtracsysAPI/checkpointcaller.h>
#include <AtracsysAPI/lasercaller.h>
#include <AtracsysAPI/jsondatasurface.h>
#include <vtkSampleFunction.h>
#include <vtkContourFilter.h>
#include <Registration/bonescaling.h>
#include <vtkDelaunay2D.h>
#include <vtkSphere.h>
#include <vtkExtractPolyDataGeometry.h>
#include <vtkWindowedSincPolyDataFilter.h>
#include <vtkKdTreePointLocator.h>
#include <vtkThinPlateSplineTransform.h>
#include <vtkDelaunay3D.h>
#include <vtkUnstructuredGrid.h>
#include <vtkSurfaceReconstructionFilter.h>
#include <vtkReverseSense.h>
#include <vtkPlane.h>
#include "Registration/hipcenterui_imgless.h"
#include "bonesizecalculation.h"
#include <vtkDecimatePro.h>
#include <vtkTextureMapToPlane.h>
#include <vtkJPEGReader.h>
#include <vtkTexture.h>
#include <vtkSphereSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <QApplication>
#include <QSurfaceFormat>
#include <vtkBox.h>
#include <vtkClipPolyData.h>
#include <QVTKOpenGLNativeWidget.h>
#include <vtkClipPolyData.h>
#include <vtkNew.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkSphereSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkSTLReader.h>
#include <vtkSphereSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkNamedColors.h>
#include <vtkProperty.h>
#include <vtkRadiusOutlierRemoval.h>
#include <vtkPCANormalEstimation.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <fstream>
#include <vtkSmartPointer.h>
#include <vtkPoints.h>
#include <vtkPolyData.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkVoxelModeller.h>
#include <vtkImageData.h>
#include <vtkSurfaceReconstructionFilter.h>
#include <vtkContourFilter.h>
#include <vtkPolyData.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkSmartVolumeMapper.h>
#include <vtkVolume.h>
#include <vtkVolumeProperty.h>
#include <vtkColorTransferFunction.h>
#include <vtkPiecewiseFunction.h>
#include <vtkSphere.h>
#include <vtkSphereSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <QApplication>
#include <QSurfaceFormat>
#include <vtkBox.h>
#include <vtkClipPolyData.h>
#include <QVTKOpenGLNativeWidget.h>
#include <vtkClipPolyData.h>
#include <vtkNew.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkSphereSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkSTLReader.h>
#include <vtkSphereSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkNamedColors.h>
#include <vtkProperty.h>
#include <vtkRadiusOutlierRemoval.h>
#include <vtkPCANormalEstimation.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <fstream>
#include <vtkSmartPointer.h>
#include <vtkPoints.h>
#include <vtkPolyData.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkVoxelModeller.h>
#include <vtkImageData.h>
#include <vtkSurfaceReconstructionFilter.h>
#include <vtkContourFilter.h>
#include <vtkPolyData.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkSmartVolumeMapper.h>
#include <vtkVolume.h>
#include <vtkVolumeProperty.h>
#include <vtkColorTransferFunction.h>
#include <vtkPiecewiseFunction.h>
#include <vtkSphere.h>
#include <vtkDelaunay3D.h>
#include <vtkDataSetSurfaceFilter.h>
#include <vtkGeometryFilter.h>
#include <vtkTriangleFilter.h>
#include <vtkImplicitPolyDataDistance.h>
#include "Imageless/CommonDataStorage.h"
// VTK glyphing
#include <vtkSphereSource.h>
#include <vtkGlyph3DMapper.h>
#include <vtkOpenGLPolyDataMapper.h>
#include "spdlog.h"
#include <vtkPlaneSource.h>
#include "vtkInteractorStyleTrackballCamera.h"
#include "Registration/bonesynthesisthread.h"
#include <unordered_map>
#include <queue>
#include <vtkInteractorStyleMultiTouchCamera.h>


class RegImplImageless : public QWidget
{
    Q_OBJECT
public:
    explicit RegImplImageless(QWidget *parent = nullptr);
    ~RegImplImageless();

double minimumHipError;
int minimumRequiredFrames;


    vtkNew<vtkRenderer> m_verRendererCrossSection;


    double distanceThreshold;

    double neighbourhood_raidus;
    double minPts;

    bool isellipse;
    bool CheckSurfaceCoverage(vtkSmartPointer<vtkPolyData> surfacePolyData,
                              const double landmark[3],
    double radius,
    int minRequiredPoints); // configurable

    inline double distance3D(const double a[3], const double b[3]) {
        return std::sqrt((a[0]-b[0])*(a[0]-b[0]) +
                (a[1]-b[1])*(a[1]-b[1]) +
                (a[2]-b[2])*(a[2]-b[2]));
    }

    std::vector<std::array<double, 3>> clusterFilter(
            const std::vector<std::array<double, 3>>& points,
            double eps,                // neighborhood radius
            int minPts);              // minimum cluster size



    bool isEllipseLike(vtkSmartPointer<vtkPoints> pts);

    bool missing_check;
    BoneSynthesisThread *m_objBoneSynthesisThread;

    QString type_knee = "L";
    //santhoshi
    Eigen::Vector4d m_lastToolPoint_Femur;
    bool m_toolPointReceived_Femur = false;
    Eigen::Vector4d m_lastToolPoint_Tibia;
    bool m_toolPointReceived_Tibia = false;

    std::vector<vtkSmartPointer<vtkActor>> femurTextureActors;
    std::vector<vtkSmartPointer<vtkActor>> tibiaTextureActors;
    Eigen::Matrix4d icpEigenMatrixF=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d icpEigenMatrixT=  Eigen::Matrix4d::Identity();

    QVector<WorldLandmarkPoint> transformedLandmarks;
    QVector<WorldLandmarkPoint> transformedLandmarks_tibia;

    QString getLandmarkLabelText() const;
    void displayImage(QString img_path);
    QLabel *imageLabel;
    QWidget* m_qwImage;
    QLabel *imageTextLabel;
    QLabel *errorTextLabel;
    QLabel *m_surfaceLabel;

    HipCenterUI_imgless *m_objHipCenterUI_imgless; //added
    BoneScaling *m_objBoneScaling;
    boneSizeCalculation* m_objBoneSizeCalculation = nullptr;

    QString serverIP;
    int serverPort;
    int femurRef;
    int tibiaRef;
    int toolId;

    QString femurpath;
    QString tibiapath;

    bool readDone = false;
    QStackedWidget *stack;

    bool bool_dataLoaded = false;
    vtkNew <vtkActor> m_REGSurfaceActorFemur;
    vtkNew <vtkActor> m_REGSurfaceActorTibia;
    //added 22-10-2024
    QString m_qstrLoadedDcm;     //dicom path
    QString m_qstrLoadedStl;      //sel path

    QString m_qstrFemurDcm;
    QString m_qstrTibiaDcm;
    QString m_qstrSelKnee;  //Selected knee

    bool isToolVisible = false;

    QString m_qstrFemurStl;
    QString m_qstrTibiaStl;


    void switchData();
    void switchData_f();
    double origin[3] = {0,0,0};

    std::vector<vtkSmartPointer<vtkActor>> sphereActors_F;
    std::vector<vtkSmartPointer<vtkActor>> sphereActors_T;

    std::vector<vtkSmartPointer<vtkActor>> axisActors_F;
    std::vector<vtkSmartPointer<vtkActor>> axisActors_T;



    //rupika
    vtkSmartPointer<vtkActor> m_stlActorTool;
    QTimer* startRenderingTimerR;

    int m_landmarkIndex = 1;
    QString m_anatomy = "Femur";
    int m_windowID = 0;
    QString m_regUiLandmarkName = "Checkpoint";
    void onRegistrationClicked();
    QStringList LandmarkNames;
    QString femurLandmarklist = QDir::currentPath() + "/RegistrationLandmarks_Femur.txt";
    QString TibiaLandmarklist = QDir::currentPath() + "/RegistrationLandmarks_Tibia.txt";
    QString femurLandmarklistVer = QDir::currentPath() + "/VerificationLandmarks_Femur.txt";
    QString TibiaLandmarklistVer = QDir::currentPath() + "/VerificationLandmarks_Tibia.txt";
    QString m_verUiLandmarkName;

    int m_FemurLastThumbnailIndex = 1;
    int m_TibiaLastThumbnailIndex = 1;
    bool m_boolCaptureClicked;
    QStringList LandmarkNamesVer;

    vtkNew<vtkRenderer> m_pvtkRenderer;

    QStringList readLandmarkNamesFromFile(const QString &filePath);

    Eigen::Matrix4d trasnformationmatrix_point_femur=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d trasnformationmatrix_point_tibia=  Eigen::Matrix4d::Identity();


    QString m_qstrImageMode;//SavePointsToFileImgless

    bool femurMarker_status_imageless;
    bool TibiaMarker_status_imageless;
    bool ToolMarker_status_imageless;

    vtkSmartPointer<vtkSTLReader> m_vtkstlReaderFemur =vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSTLReader> m_vtkstlReaderTibia =vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSTLReader> m_vtkstlimglessFemur =vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSTLReader> m_vtkstlimglessTibia =vtkSmartPointer<vtkSTLReader>::New();

    vtkNew <vtkActor> m_dummyActorFemur;
    vtkSmartPointer<vtkPolyData> applySplineTransform(vtkPoints* sourcepoints, vtkPoints* targetpoints, QString m_anatomy);
    vtkSmartPointer <vtkOpenGLPolyDataMapper> m_dummyMapperfem = vtkSmartPointer <vtkOpenGLPolyDataMapper>::New();
    void saveTooltipPoint(const QString& filePath, double x, double y, double z);


    QVector<double> m_receivedCheckpointPositions;
    QVector<double> m_receivedCheckpointPositions_tibia;

    Eigen::Vector3d m_latestRefPoint;

    bool m_refPointReceived = false;

    bool onceAPPEND = false;
    bool onceAPPENDt = false;
    vtkSmartPointer<vtkPoints> regtransfromedpts =vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkPoints> regtransfromedpts_tibia =vtkSmartPointer<vtkPoints>::New();

    void setFemurCamera_Surface(int value);
    void setTibiaCamera_Surface(int value);

    QVector<double> chkpt;

    //    void runMatlabEXE();
    std::map<int, vtkSmartPointer<vtkPolyData>> m_landmarkMeshesFem;
    std::map<int, vtkSmartPointer<vtkPolyData>> m_landmarkMeshesTib;

    std::vector<vtkSmartPointer<vtkPolyData>> femurGeneratedPatches;
    std::vector<vtkSmartPointer<vtkPolyData>> tibiaGeneratedPatches;

    std::vector<vtkSmartPointer<vtkPolyData>> femurGeneratedPatches_md;
    std::vector<vtkSmartPointer<vtkPolyData>> femurGeneratedPatches_ld;
    std::vector<vtkSmartPointer<vtkPolyData>> femurGeneratedPatches_mp;
    std::vector<vtkSmartPointer<vtkPolyData>> femurGeneratedPatches_lp;
    std::vector<vtkSmartPointer<vtkPolyData>> femurGeneratedPatches_ac;

    std::vector<vtkSmartPointer<vtkPolyData>> tibiaGeneratedPatches_mp;
    std::vector<vtkSmartPointer<vtkPolyData>> tibiaGeneratedPatches_lp;
    std::vector<vtkSmartPointer<vtkPolyData>> tibiaGeneratedPatches_tr;

    vtkSmartPointer<vtkActor> distalActor = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkPoints> m_allSurfacePoints;
    vtkSmartPointer<vtkPolyData> m_surfacePointsPolyData;
    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper;
    vtkSmartPointer<vtkActor> m_surfaceGlyphActor;
    vtkSmartPointer<vtkSphereSource> m_sphereSource;

    vtkSmartPointer<vtkPoints> m_allSurfacePoints_MedialDistal;
    vtkSmartPointer<vtkPolyData> m_surfacePointsPolyData_MedialDistal;
    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper_MedialDistal;
    vtkSmartPointer<vtkActor> m_surfaceGlyphActor_MedialDistal;
    vtkSmartPointer<vtkSphereSource> m_sphereSource_MedialDistal;

    vtkSmartPointer<vtkPoints> m_allSurfacePoints_LateralDistal;
    vtkSmartPointer<vtkPolyData> m_surfacePointsPolyData_LateralDistal;
    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper_LateralDistal;
    vtkSmartPointer<vtkActor> m_surfaceGlyphActor_LateralDistal;
    vtkSmartPointer<vtkSphereSource> m_sphereSource_LateralDistal;

    vtkSmartPointer<vtkPoints> m_allSurfacePoints_MedialPos;
    vtkSmartPointer<vtkPolyData> m_surfacePointsPolyData_MedialPos;
    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper_MedialPos;
    vtkSmartPointer<vtkActor> m_surfaceGlyphActor_MedialPos;
    vtkSmartPointer<vtkSphereSource> m_sphereSource_MedialPos;

    vtkSmartPointer<vtkPoints> m_allSurfacePoints_LateralPos;
    vtkSmartPointer<vtkPolyData> m_surfacePointsPolyData_LateralPos;
    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper_LateralPos;
    vtkSmartPointer<vtkActor> m_surfaceGlyphActor_LateralPos;
    vtkSmartPointer<vtkSphereSource> m_sphereSource_LateralPos;

    vtkSmartPointer<vtkPoints> m_allSurfacePoints_AntCortex;
    vtkSmartPointer<vtkPolyData> m_surfacePointsPolyData_AntCortex;
    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper_AntCortex;
    vtkSmartPointer<vtkActor> m_surfaceGlyphActor_AntCortex;
    vtkSmartPointer<vtkSphereSource> m_sphereSource_AntCortex;

    //tibia
    vtkSmartPointer<vtkPoints> m_allSurfacePoints_MedialPlat;
    vtkSmartPointer<vtkPolyData> m_surfacePointsPolyData_MedialPlat;
    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper_MedialPlat;
    vtkSmartPointer<vtkActor> m_surfaceGlyphActor_MedialPlat;
    vtkSmartPointer<vtkSphereSource> m_sphereSource_MedialPlat;

    vtkSmartPointer<vtkPoints> m_allSurfacePoints_LateralPlat;
    vtkSmartPointer<vtkPolyData> m_surfacePointsPolyData_LateralPlat;
    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper_LateralPlat;
    vtkSmartPointer<vtkActor> m_surfaceGlyphActor_LateralPlat;
    vtkSmartPointer<vtkSphereSource> m_sphereSource_LateralPlat;

    vtkSmartPointer<vtkPoints> m_allSurfacePoints_Tuberosity;
    vtkSmartPointer<vtkPolyData> m_surfacePointsPolyData_Tuberosity;
    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper_Tuberosity;
    vtkSmartPointer<vtkActor> m_surfaceGlyphActor_Tuberosity;
    vtkSmartPointer<vtkSphereSource> m_sphereSource_Tuberosity;

    vtkNew<vtkAppendPolyData> appendPatchFemur ;
    vtkNew<vtkAppendPolyData> appendPatchTibia;

    std::vector<std::array<double, 3>> m_ptStorageFemur; // Vector to store the points
    std::vector<std::array<double, 3>> m_ptStorageTibia; // Vector to store the points

    bool glyph_condition = false;
    void calculateFemurLengths(const QVector<double>& hipCenter,
                               const QVector<double>& kneeCenter,
                               const QVector<double>& medialEpi,
                               const QVector<double>& lateralEpi);



    double MechnicalAxisLengthFemur;
    double TransEpiCondylarAxisFemur;
    QString FemurdummyDBstlpath;
    //    QString getClosestSTLPath(double measuredMA, double measuredTEA);
    vtkSmartPointer<vtkPoints> getImagePointsFromSTL(const QString& stlPath);
    vtkSmartPointer<vtkPoints> FemurImagePoints;
    void convertAsciiSTLtoBinary(const QString& inputAsciiPath, const QString& outputBinaryPath);



    double MechnicalAxisLengthTibia;
    double PlateauAxisTibia;
    void calculateTibiaLengths(const QVector<double>& TibialCenter,
                               const QVector<double>& AnkleCenter,
                               const QVector<double>& MedialPlat,
                               const QVector<double>& LateralPlat);

    //    QString getClosestSTLPathTibia(double measuredMA, double measuredPA);
    QString TibiadummyDBstlpath;
    vtkSmartPointer<vtkPoints> TibiaImagePoints;
    vtkSmartPointer<vtkPoints> getImagePointsFromSTL_Tibia(const QString& stlPath);

    void mostDistalFemur();
    void mostDistalTibia();

    vtkSmartPointer<vtkActor> clippedActort = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> clippedActorf = vtkSmartPointer<vtkActor>::New();

    Eigen::Matrix4d eigenMatFem = Eigen::Matrix4d::Identity();
    Eigen::Matrix4d eigenMatTib = Eigen::Matrix4d::Identity();

    bool isFemCheckPtDone = false;
    bool isTibCheckPtDone = false;

    vtkSmartPointer<vtkPolyData> femurdata = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> tibData = vtkSmartPointer<vtkPolyData>::New();

    double rmse;

    void addSphereAxis();
    void addSphereAxis_Tibia();
    QString Gender;

    bool isRe_regDoneFem = false;
    bool isRe_regDoneTib = false;


    QString m_direc_femur =QDir::currentPath() + "/BoneModel/dummyfemur.stl"; //FemurModel
    QString m_direc_tibia =QDir::currentPath() + "/BoneModel/dummytibia.stl"; // TibiaModel

    bool checkpointdone = false;
    int minnoofsurfpts;

    bool transStatus_f = true;
    bool transStatus_t = true;

    double whitesideStart[3];
    double whitesideEnd[3];
    double aplineStart[3];
    double aplineEnd[3];

    vtkSmartPointer<vtkAnnotatedCubeActor> cubeActor;
protected:
    bool eventFilter(QObject* watched, QEvent* event) override;




private:
    void handlePinchGesture(QPinchGesture* gesture);
   
signals:
    void signalChkPtWindow(QString anatomy, int windowID, int m_landmarkIndex);//rupika
    void signalVerificationUi(QString anatomy, int id, QString lndmarkname);
    void signalDrawBoundingBox(std::vector<int> m_landmarkindexVec, std::vector<std::array<double, 3>> m_annotPtsSelected);
    void signalToolLocation(double pt[3]);
    void signalRegVals(int m_landmarkIndex, QString m_anatomy, QString m_regUiLandmarkName);
    void signalCheckptCaptureClicked(double m_checkpoint[3], QString anatomy);
    // void signalNumHipPtsCollected(int );
    void signalHipSelected_imless(int );
    void boneipacitybtn(int );
    void signalRegInstruction(int m_windowID, int m_landmarkIndex, QString anatomy, bool done);
    void signalShowFemur(bool status, int t );
    void signalCurrentURL(QString currentUrl, QString m_anatomy, int m_landmarkIndex);
    void signalPath(QString);

    void signalSendCheckpointreq(QString serverIP, int serverPort, int toolId, int femurRef, QString);
    void signalPointCollectreq(QString currentUrl, QString m_anatomy);
    void signalCollectLine(QString currentUrl, QString m_anatomy);

    //    void signalImagelessSTLpathTibia(QString);
    void signalPolydata(QString a, vtkPolyData *p);
    void signalHipCollect(int);

    void signalRunMatlabExe(QString);
    //santhoshi
    void signalEnableRMSECalculation(bool enable);
    void signalshowdelete();
    void signalhidedelete();

    void transformedlandmark_transfer(QVector<WorldLandmarkPoint> transformedLandmarks);
    void transformedlandmark_transfer_tibia(QVector<WorldLandmarkPoint> transformedLandmarks_tibia);

    void signalSurfacePtCount(int );
    void rmsecalculated(double value);

    void signalSurfaceThumbnail(bool status); //pass surface collecfion status
    void signalPatchPolydata(QString a, vtkPolyData *p);
    void signalMarkItemDone();

    void signalMissingElementSelection(QString, QStringList);


public slots:

    void check_femurmarker_visiblity_imageless(bool status);
    void check_Tibiamarker_visiblity_imageless(bool status);
    void check_Toolmarker_visiblity_imageless(bool status);

    void slotCheckpointPosReceivedimgless(const QVector<double> &chkptPos);

    void onVerifyCheckptClicked();
    void slotCheckPointStatus(bool status);
    void thumbnailSelected(QString from,QString item, int landmarkIndex);
    void onCaptureClicked();
    void onCapturePressed();
    void onCaptureReleased();
    void getLoadedStlPath(/*const QString& qstrStlFull,*/ const QString& qstrStlFemur, const QString qstrStlTibia);
    void slotIsToolFound(bool);
    void slotRefSpaceCoords_Femur(Eigen::Vector4d pt);
    void slotRefSpaceCoords_Tibia(Eigen::Vector4d pt);
    void slotToolOrientFemur(Eigen::Matrix4d t, Eigen::Vector4d point);
    void slotToolOrientTibia(Eigen::Matrix4d t, Eigen::Vector4d point);
    void landmarkpointsslot(QHash<int,  AnatomyData> landmarkData);
    void configValues(const QStringList &values);
    void slotHipCenterDone( QList<double> hipcenter);
    void slotSHowHideAxes();

    void updateRender()
    {
        m_pvtkRenderer->GetRenderWindow()->Render();
        m_objHipCenterUI_imgless->m_hipvtkWidget->GetRenderWindow()->Render();
    }


    void slotWorkflowMode(QString qstrImageMode); //anagha
    void slotSelKnee(const QString qstrSelKnee);
    void storing_typeOfknee(QString knee);



    /// rupika
    void slotLineFemur(Eigen::Matrix4d t, Eigen::Vector4d point);
    void slotLineTibia(Eigen::Matrix4d t, Eigen::Vector4d point);

    void getResectionCheckpoint(Eigen::Vector4d femurtoolpos);
    void getResectionCheckpoint_tibia(Eigen::Vector4d tibiatoolpos);

    void slotPatientGender(QString qstrPatGender);

    //bhavya
    void deleteFiles(const QString &folderPath, const QString &keyword);
    void onBoneopacityBtnClickedreg();

    vtkSmartPointer <vtkAnnotatedCubeActor> setOrientationMarker();
    void orientationmarker(QString m_anatomy);
    void slotErrorHip(double error);

     void slotProgressbarcompletioninstruction();

private:
    vtkSmartPointer<vtkActor> m_sphereActor;
    //  void selectBoneSTL();
    vtkSmartPointer<vtkActor> AxislineActor = vtkSmartPointer<vtkActor>::New();

    void missingCheck();
    QWidget* gifContainer = nullptr;
    QLabel* gifLabels = nullptr;
    QMovie* movie = nullptr;

    vtkSmartPointer<vtkTransform> finalTransformFemur = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransform> finalTransformTibia = vtkSmartPointer<vtkTransform>::New();
    double m_toolLocPrev[3];
    double m_toolLocPrevT[3];


    void ConvertCordinateSys();
    double bounds[6];
    vtkSmartPointer<vtkActor> CLIPactor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkPolyDataMapper> CLIPmapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkSphereSource> CLIPsphereSource = vtkSmartPointer<vtkSphereSource>::New();

    void boneGeneration(std::vector<std::array<double, 3>> m_ptStorage);
    void delunay3D(vtkPoints* pts);
    vtkNew<vtkActor> surfaceActorT;
    vtkNew<vtkPolyDataMapper> mapT;
    vtkNew<vtkActor> surfaceActorF;
    vtkNew<vtkPolyDataMapper> mapF;

    vtkSmartPointer<vtkPolyData> patchPolyData = vtkSmartPointer<vtkPolyData>::New();

    vtkSmartPointer<vtkPoints> patchPoints = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkPoints> patchPointsTib = vtkSmartPointer<vtkPoints>::New();


    vtkSmartPointer <vtkOpenGLPolyDataMapper> m_REGSurfaceMapperfem = vtkSmartPointer <vtkOpenGLPolyDataMapper>::New();
    vtkSmartPointer <vtkOpenGLPolyDataMapper> m_REGSurfaceMappertib = vtkSmartPointer <vtkOpenGLPolyDataMapper>::New();

    vtkSmartPointer<vtkPolyData> femScaled = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> tibScaled = vtkSmartPointer<vtkPolyData>::New();

    vtkSmartPointer<vtkAxesActor> axes = vtkSmartPointer<vtkAxesActor>::New();

    AnatomyData landmarkannoatateddata;
    QHash<int, AnatomyData> annotationlandmarkPoints;
    int numberofCollectedPtsHip = 0;
    QString m_hipConnectStat;




    double xLength ;
    double yLength ;
    double zLength ;

    std::vector<int> m_femurCaptured;
    std::vector<int> m_tibiaCaptured;

    QString isAllThumbailsDone(std::vector<int> vecotr);

    bool isFirstICPdoneFemur = false;
    bool isFirstICPdoneTibia = false;

    std::vector<vtkSmartPointer<vtkActor>> m_surfPtActorsF;
    std::vector<vtkSmartPointer<vtkActor>> m_surfPtActorsT;

    vtkSmartPointer <vtkActor> m_hipMarkerActor2 =  vtkSmartPointer <vtkActor>::New();
    vtkSmartPointer<vtkBoxWidget2> boxWidget = vtkSmartPointer<vtkBoxWidget2>::New();
    int pickedPointsV1 =0;
    int pickedPointsV2 =0;
    vtkNew<vtkLandmarkTransform> landmarkTransform;
    vtkNew<vtkPoints> sourcePoints; //vol 1
    vtkNew<vtkPoints> targetPoints; //vol 2
    vtkNew <vtkTransform> femurScaleTransform;
    vtkNew <vtkTransform> tibiaScaleTransform;

    vtkSmartPointer<vtkMatrix4x4> M;

    vtkSmartPointer<vtkPoints> m_filteredPointsimagespace = vtkSmartPointer<vtkPoints>::New();
    double m_regAnnotationPt[3];

    vtkNew <vtkActor> m_pvtkSurfaceActor;
    vtkSmartPointer<vtkPolyDataNormals> boneNormalGeneratorF = vtkSmartPointer<vtkPolyDataNormals>::New();
    vtkSmartPointer<vtkPolyDataNormals> boneNormalGeneratorT = vtkSmartPointer<vtkPolyDataNormals>::New();

    QString configpath;

    void colorHipCenterpoint(double x, double y, double z);
    vtkSmartPointer<vtkActor> greenCircle = vtkSmartPointer<vtkActor>::New();
    Eigen::Matrix4d transform_otp;
    QMap<int, int> selectedCellsHip;


    void showMarkers();

    vtkSmartPointer<vtkTransform> vtkTransformToolFemur = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransform> vtkTransformToolTibia = vtkSmartPointer<vtkTransform>::New();

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrixF = vtkSmartPointer<vtkMatrix4x4>::New();

    vtkSmartPointer<vtkSphereSource> ts = vtkSmartPointer<vtkSphereSource>::New();
    vtkSmartPointer<vtkPolyDataMapper> tsm = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer <vtkActor> tsa =  vtkSmartPointer <vtkActor>::New();

    QVTKOpenGLNativeWidget *m_pvtkWidget;
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_openGlRenWin = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();


    vtkSmartPointer<vtkDICOMImageReader> m_pvtkDcmReader;
    vtkNew<vtkMarchingCubes> m_pvtkSurface;
    vtkNew <vtkOpenGLPolyDataMapper> m_pvtkSurfaceMapper;

    vtkNew<vtkRenderer> m_pvtkRendererCrossSection;
    vtkSmartPointer<vtkTextActor> actorL = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> actorM = vtkSmartPointer<vtkTextActor>::New();

    vtkNew<vtkPolyDataConnectivityFilter> connectivityFilter;
    vtkNew<vtkLookupTable> boneLut;
    vtkNew<vtkNamedColors> colors;

    //vtkSmartPointer <vtkAnnotatedCubeActor> setOrientationMarker();
    vtkSmartPointer<vtkOrientationMarkerWidget> orienMarkerWdgt;
    //vtkNew <vtkAnnotatedCubeActor> orienCubeActor;


    vtkSmartPointer<vtkSphereSource> m_pvtkSphereSource;
    vtkSmartPointer<vtkActor> m_pvtkSphereActor;
    vtkSmartPointer<vtkOpenGLPolyDataMapper> m_pvtkSphereMapper;

    vtkNew<vtkAssembly> m_pvtkAssembly1;
    vtkNew<vtkDoubleArray> cellValues;
    vtkSmartPointer<vtkCellLocator> cellLocator = vtkSmartPointer<vtkCellLocator>::New();
    vtkNew<vtkLookupTable> lut;

    //rupika
    QVector<QVector3D> readCoordinatesFromFile(const QString &filePath);

    vtkSmartPointer<vtkXMLDataElement> root;
    vtkSmartPointer<vtkXMLUtilities> xmlUtilities = vtkSmartPointer<vtkXMLUtilities>::New();
    QVector3D landmarkPoint;

    QString stlFilePath;

    vtkSmartPointer<vtkDICOMImageReader> m_chkDcmReader= vtkSmartPointer<vtkDICOMImageReader>::New();
    vtkNew<vtkMarchingCubes> m_chkSurface;
    vtkNew <vtkOpenGLPolyDataMapper> m_chkSurfaceMapper;
    vtkNew <vtkActor> m_chkSurfaceActor;

    vtkNew<vtkActor> floorActor;
    vtkSmartPointer<vtkActor> fillActor = vtkSmartPointer<vtkActor>::New();

    void clipBone(vtkPolyData* poly, int landmark, QString anatomy);

    std::vector<PointData> annotationPoints ;
    vtkSmartPointer <vtkOpenGLPolyDataMapper> lndmrk_sphereMapper =  vtkSmartPointer <vtkOpenGLPolyDataMapper>::New();
    vtkSmartPointer <vtkSphereSource> lndmrk_sphere =  vtkSmartPointer <vtkSphereSource>::New();
    vtkSmartPointer <vtkActor> lndmrk_sphereActor =  vtkSmartPointer <vtkActor>::New();

    double initialPosition[3];
    double initialFocalPoint[3];
    double initialViewUp[3];
    QString kinematicsPath;

    double m_hipError; // hip center error value
    double m_hipMarkerPos[3]; // hip center marker position;
    QTimer* timerHip;
    bool m_isFirstValueReceived = false;
    QList<double> m_firstPositionHip;  // To store the first received position
    // void drawHipCenterUI();
    vtkSmartPointer<vtkTextActor> textActorhip = vtkSmartPointer<vtkTextActor>::New();
    bool CheckPointsInGridRegion(const std::vector<vtkSmartPointer<vtkPoints>>& points, double gridRadiusStart, double gridRadiusEnd, double angleStart, double angleEnd);
    void AddYellowBackground(vtkSmartPointer<vtkAssembly> gridAssembly, double gridRadiusStart, double gridRadiusEnd, double angleStart, double angleEnd);
    std::vector<vtkSmartPointer<vtkActor>> circleActors;

    bool bonegenerationoutputcheck(const QString &folderPath, const QString &keyword);
    bool boneGenExefail = false;

    //dhanyasree
    QMap<QString, QString> valueMap;

    void saveLandmarksToFileImg(const QVector<ImageLandmarkPoint> &points, const QString &filePath)
    {
        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qWarning() << "Could not open file for writing:" << filePath;
            return;
        }

        QTextStream out(&file);
        out.setRealNumberNotation(QTextStream::FixedNotation);
        out.setRealNumberPrecision(6); // number of decimal places

        for (const auto &point : points) {
            out << point.thumbnailID << "\t"
                << point.coordinates[0] << "\t"
                << point.coordinates[1] << "\t"
                << point.coordinates[2] << "\n";
        }

        file.close();
    }

    void saveLandmarksToFile(const QVector<WorldLandmarkPoint> &points, const QString &filePath)
    {
        qDebug()<<" here --- ";
        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qWarning() << "Could not open file for writing:" << filePath;
            return;
        }

        QTextStream out(&file);
        out.setRealNumberNotation(QTextStream::FixedNotation);
        out.setRealNumberPrecision(6); // number of decimal places

        for (const auto &point : points) {
            out << point.thumbnailID << "\t"
                << point.coordinates[0] << "\t"
                << point.coordinates[1] << "\t"
                << point.coordinates[2] << "\n";
        }

        file.close();
    }

    /// surface rupika
    void loadStlTool();
    vtkSmartPointer<vtkSTLReader> m_stlReaderTool;
    vtkSmartPointer<vtkOpenGLPolyDataMapper> m_stlMappertool;
    void readPointBasedTransformationMatrixFemur();
    void readPointBasedTransformationMatrixTibia();


    vtkSmartPointer<vtkTransform> transformMatinImgSpace;


    QTimer* timerSurface;
    double m_toolLocation[3];

    bool m_isCapturing = false; // Flag to indicate capture state
    vtkSmartPointer<vtkMatrix4x4> icpMatrix;
    bool icpComputed = false; // Flag to check if ICP is done
    QString textAct;
    vtkSmartPointer<vtkTextActor> rmseTextActor = vtkSmartPointer<vtkTextActor>::New();

    std::vector<vtkSmartPointer<vtkPolyData>> m_imgPolydataList;
    vtkSmartPointer<vtkActor> bbActor = vtkSmartPointer<vtkActor>::New();
    double resultH[4] = {0.0, 0.0, 0.0, 0.0};

    void saveSTL(QString anatomy, vtkPolyData* poly);
    std::vector<std::array<double, 3>> filtered_ptStorageFemur;
    std::vector<std::array<double, 3>> filtered_ptStorageTibia;

    vtkSmartPointer<vtkOpenGLPolyDataMapper> mapperbb = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    vtkSmartPointer<vtkOpenGLPolyDataMapper> clippedMapperf = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    vtkSmartPointer<vtkOpenGLPolyDataMapper> clippedMappert = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();


    vtkSmartPointer<vtkPolyData> m_imgPolydataAllFemur = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> m_imgPolydataAllTibia = vtkSmartPointer<vtkPolyData>::New();

    vtkSmartPointer<vtkAppendPolyData> appendPolydata = vtkSmartPointer<vtkAppendPolyData>::New();
    std::vector<std::array<double, 3>> accumulatedPointsVec;

    std::vector<int> m_landmarkindexVecFemur;
    std::vector<int> m_landmarkindexVecTibia;
    std::vector<int> m_ptIndexVecFemur;
    std::vector<int> m_ptIndexVecTibia;
    std::vector<int> m_collectedSurfaceVecFemur;
    std::vector<int> m_collectedSurfaceVecTibia;

    std::vector<std::array<double, 3>> m_annotPtsSelectedFemur;
    std::vector<std::array<double, 3>> m_annotPtsSelectedTibia;


    Eigen::Matrix4d alignSTLtool;
    Eigen::Matrix4d t_stlImgF;
    Eigen::Matrix4d t_stlImgT;

    //    void loadConfig();
    vtkSmartPointer<vtkImplicitBoolean> combinedBBf = vtkSmartPointer<vtkImplicitBoolean>::New();
    vtkSmartPointer<vtkImplicitBoolean> combinedBBt = vtkSmartPointer<vtkImplicitBoolean>::New();


    double DegreesToRadians(double degrees) {
        return degrees * vtkMath::Pi() / 180.0;
    }

    void RotateVector(double* vector, double angleX, double angleY, double angleZ) {
        double radX = DegreesToRadians(angleX);
        double radY = DegreesToRadians(angleY);
        double radZ = DegreesToRadians(angleZ);

        // Rotation around X-axis
        double tempY = vector[1] * cos(radX) - vector[2] * sin(radX);
        double tempZ = vector[1] * sin(radX) + vector[2] * cos(radX);
        vector[1] = tempY;
        vector[2] = tempZ;

        // Rotation around Y-axis
        double tempX = vector[0] * cos(radY) + vector[2] * sin(radY);
        tempZ = -vector[0] * sin(radY) + vector[2] * cos(radY);
        vector[0] = tempX;
        vector[2] = tempZ;

        // Rotation around Z-axis
        tempX = vector[0] * cos(radZ) - vector[1] * sin(radZ);
        tempY = vector[0] * sin(radZ) + vector[1] * cos(radZ);
        vector[0] = tempX;
        vector[1] = tempY;
    }

    bool m_boolisSurfaceClickedFemur = false;
    bool m_boolisSurfaceClickedTibia = false;
    bool m_renderScheduled = false;


    //fem, tib display image paths
    QString m_qstrFemImgPath;
    QString m_qstrTibImgPath;


    void insertSortedUnique(std::vector<int>& vec, int value)
    {
        auto it = std::lower_bound(vec.begin(), vec.end(), value);
        if (it == vec.end() || *it != value)
        {
            vec.insert(it, value);
        }
    }



    Eigen::Matrix4d vtkToEigenMatrix(vtkMatrix4x4* vtkMat) {
        Eigen::Matrix4d eigenMat;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                eigenMat(i, j) = vtkMat->GetElement(i, j);
            }
        }
        return eigenMat;
    }





    void writePointsToCSV(const QVector<WorldLandmarkPoint>& points,
                          const QString& filePath,
                          const QString& type_knee,
                          const QString& Gender)
    {
        qDebug() << "Writing to CSV file:" << filePath<<points.size();

        QFile inFile(filePath);
        if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning("Could not open file for reading");
            return;
        }

        QTextStream in(&inFile);
        QStringList lines;
        while (!in.atEnd()) {
            lines << in.readLine();
        }
        inFile.close();

        QFile outFile(filePath);
        if (!outFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            qWarning("Could not open file for writing");
            return;
        }

        QTextStream out(&outFile);

        int rowIndex = 0;
        for (QString& line : lines) {
            qDebug()<<"Lines"<<lines.size();
            QStringList cols = line.split(",");

            if (rowIndex == 1) {
                while (cols.size() < 3)
                    cols << "";

                cols[0] = Gender;
                cols[1] = type_knee;

                qDebug() << "Row 1 updated => Gender:" << Gender
                         << "Side:" << type_knee;

            }



            // Landmark rows
            if (rowIndex >= 2 && (rowIndex - 2) < points.size()) {
                qDebug()<<"rowIndex - 2"<<rowIndex - 2;
                const auto& p = points[rowIndex - 2];



                while (cols.size() < 6)
                    cols << "";

                cols[3] = QString::number(p.coordinates[0], 'f', 6);
                cols[4] = QString::number(p.coordinates[1], 'f', 6);
                cols[5] = QString::number(p.coordinates[2], 'f', 6);

            }

            out << cols.join(",") << "\n";
            rowIndex++;
        }

        outFile.close();

        qDebug() << "CSV writing complete.";
    }



    QDialog *loadingDialog;















};


#endif // REGIMPLIMAGELESS_H
