#ifndef REGIMPLEMENTATION_H
#define REGIMPLEMENTATION_H
#include <QObject>
#include <QWidget>
#include <QVTKOpenGLWidget.h>
#include <QVTKOpenGLNativeWidget.h>
#include <QVector3D>
#include <QMatrix4x4>
#include <QHBoxLayout>
#include <QFile>
#include <QDebug>
#include <QDomDocument>
#include <iostream>
#include <vector>
#include <vtkKdTreePointLocator.h>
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

#include <vtkCoordinate.h>
#include <vtkOrientationMarkerWidget.h>
#include <vtkOBJReader.h>
#include <vtkCellArray.h>
#include <vtkPolyLine.h>
#include <vtkPolyDataMapper2D.h>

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

#include <vtkRegularPolygonSource.h>
#include <vtkLineSource.h>
#include <vtkIterativeClosestPointTransform.h>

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
//#include "Registration/fiducialswindow.h"

#include "vtkTextActor3D.h"
#include "vtkAnnotatedCubeActor.h"		   

#include <Eigen/Dense>
#include "Registration/rmseworker.h"
#include "Registration/verificationui.h"
#include "AtracsysAPI/jsondatafetchotherdetails.h"
#include "spdlog.h"
#include "AtracsysAPI/restapicontroller.h"
#include "Registration/regtransformation.h"
#include "Registration/hipcenterapi.h"
#include "Registration/hipcenterui.h"
#include "Registration/Hipcenter.h"
#include <DataStorage/landmarkpoints.h>
#include <AtracsysAPI/checkpointcaller.h>
#include <AtracsysAPI/lasercaller.h>
#include <AtracsysAPI/jsondatasurface.h>
#include <vtkSampleFunction.h>
#include <vtkContourFilter.h>
#include <vtkPlane.h>
#include <vtkRenderer.h>						


class RegImplementation : public QWidget
{
    Q_OBJECT

public:
    explicit RegImplementation(QWidget *parent = nullptr);
    ~RegImplementation();

//aamir
     bool femurMarker_status;
     bool TibiaMarker_status;
     bool ToolMarker_status;

     //santhoshi
     Eigen::Vector4d m_lastToolPoint_Femur;
     bool m_toolPointReceived_Femur = false;
     Eigen::Vector4d m_lastToolPoint_Tibia;
     bool m_toolPointReceived_Tibia = false;

     // In RegImplImageless.h
     QVector<double> m_receivedCheckpointPositions;
     Eigen::Vector3d m_latestRefPoint;
     bool m_refPointReceived = false;					   
											
    //    restAPIController *objrestAPIController;
    regTransformation objregTransformation ;
    jsondatafetchOtherDetails objjsonOtherData;
    CheckpointCaller *m_objCheckpointCaller;
    lasercaller *m_objLaserCaller;
    jsonDataSurface *m_objJsonDataSurface;
    HipCenterUI *m_objHipCenterUI;
    Hipcenter *m_objHipcenter;

    QString serverIP;
    int serverPort;
    int femurRef;
    int tibiaRef;
    int toolId;

    QStackedWidget *stack;
    QWidget* m_qwImage;
     QLabel *imageLabel;
	QLabel* imageTextLabel;				   
    void displayImage(QString img_path);



    bool bool_dataLoaded = false;
    vtkNew <vtkActor> m_REGSurfaceActorFemur;
    vtkNew <vtkActor> m_REGSurfaceActorTibia;
     vtkNew <vtkActor> m_REGSurfaceActorAnkle;// Parvathy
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

    //rupika
    vtkSmartPointer<vtkActor> m_stlActorTool;
    QTimer* startRenderingTimerR;

    int m_landmarkIndex = 1;
    int m_newlandmarkIndex = 1;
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
    Eigen::Matrix4d icpEigenMatrixF=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d icpEigenMatrixT=  Eigen::Matrix4d::Identity();

    Eigen::Matrix4d previcpEigenMatrixF=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d previcpEigenMatrixT=  Eigen::Matrix4d::Identity();

    QVector<WorldLandmarkPoint> worldlandmarkPointsFemur;
    QVector<WorldLandmarkPoint> worldlandmarkPointsTibia;
    QVector<ImageLandmarkPoint> imageLandmarkPointsFemur;
    QVector<ImageLandmarkPoint> imageLandmarkPointsTibia;

    //anu
    vtkSmartPointer<vtkTextActor> m_femPointCounterText;
    vtkSmartPointer<vtkTextActor> m_tibPointCounterText;
    int lastAppendCountFemur;
    int lastAppendCountTibia = 0;
    void DeleteLatestAppend(std::vector<std::array<double, 3>>& pointVec, int& countToDelete);

    QString m_qstrPatientmode;

    vtkSmartPointer<vtkSTLReader> m_tkaReaderFemur /*= vtkSmartPointer<vtkSTLReader>::New()*/;
    vtkSmartPointer<vtkSTLReader> m_tkaReaderTibia /*=vtkSmartPointer<vtkSTLReader>::New()*/;
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFilterFemur = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFilterTibia = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();

            QString m_direc_femur = QDir::currentPath() + "/BoneModel/FemurModel.stl";
            QString m_direc_tibia = QDir::currentPath() + "/BoneModel/TibiaModel.stl";
            void writeWorldCoordinatesToStruct(double pt[3], int m_thumbnailID, QString landmrkNme);
            void writeImageCoordinatesToStruct(double pt[3], int m_thumbnailID, QString landmarkName);



signals:																				   
    void signalChkPtWindow(QString anatomy, int windowID, int m_landmarkIndex);//rupika
    void signalVerificationUi(QString anatomy, int id, QString lndmarkname);
    void signalDrawBoundingBox(std::vector<int> m_landmarkindexVec, std::vector<std::array<double, 3>> m_annotPtsSelected);
    void signalToolLocation(double pt[3]);
    void signalRegVals(int m_landmarkIndex, QString m_anatomy, QString m_regUiLandmarkName);
    void signalCheckptCaptureClicked(double m_checkpoint[3], QString anatomy);
    void signalNumHipPtsCollected(int );
    void signalHipSelected(int );
    void signalRegInstruction(int m_windowID, int m_landmarkIndex, QString anatomy, bool done);
    void signalShowFemur(bool status, int t );
    void signalCurrentURL(QString currentUrl, QString m_anatomy, int m_landmarkIndex);

    void signalshowdelete();
    //santhoshi
    void signalEnableRMSECalculation(bool enable);
	 void signalhidedelete();
     void signalSurfaceThumbnail(bool status); //pass surface collecfion status


      void rmsecalculated(double value);

public slots:

    //aamir
    void check_femurmarker_visiblity(bool status);
    void check_Tibiamarker_visiblity(bool status);
    void check_Toolmarker_visiblity(bool status);

    void slotCheckpointPosReceivedimg(const QVector<double> &chkptPos);
    void onVerifyCheckptClicked();															




    void slotShowFemur(bool status, int t);
    void slotCheckPointStatus(bool status);
    void thumbnailSelected(QString from,QString item, int landmarkIndex);
    void onCaptureClicked();
    void onCapturePressed();
    void onCaptureReleased();
    void drawBB(std::vector<int> m_landmarkindexVec, std::vector<std::array<double, 3>> m_annotPtsSelected);
    void getLoadedDicomPath(const QString& qstrDcmFull, const QString& qstrDcmFemur, const QString qstrDcmTibia, const QString qsselKnee);
    void getLoadedStlPath(/*const QString& qstrStlFull,*/ const QString& qstrStlFemur, const QString qstrStlTibia);
    void slotIsToolFound(bool);
    void slotRefSpaceCoords_Femur(Eigen::Vector4d pt);
    void slotRefSpaceCoords_Tibia(Eigen::Vector4d pt);
    void slotToolOrientFemur(Eigen::Matrix4d t, Eigen::Vector4d point);
    void slotToolOrientTibia(Eigen::Matrix4d t, Eigen::Vector4d point);
    void landmarkpointsslot(QHash<int,  AnatomyData> landmarkData);
    void configValues(const QStringList &values);

    void updateRender()
    {
        m_pvtkRenderer->GetRenderWindow()->Render();
        m_objHipCenterUI->m_hipvtkWidget->GetRenderWindow()->Render();
    }

    void onDeleteClicked();
void getHUValueFromTags(int contourNo, double contourValue);

    void externalslotforHideDelete();void slotChkboxSelected(QString modeselected);
     void slotclipsliceno(int femslice, int tibslice, int femurhip,int tibankle);


     void slotSelKnee(const QString qstrSelKnee);

private:					 
//    vtkSmartPointer<vtkBox> cubebb = vtkSmartPointer<vtkBox>::New();

    AnatomyData landmarkannoatateddata;
    QHash<int, AnatomyData> annotationlandmarkPoints;

    double xLength ;
    double yLength ;
    double zLength ;

    int m_iContourNum; double m_iContourValue;

    std::vector<int> m_femurCaptured;
    std::vector<int> m_tibiaCaptured;

    QString isAllThumbailsDone(std::vector<int> vecotr);

    bool isFirstICPdoneFemur = false;
    bool isFirstICPdoneTibia = false;

    std::vector<vtkSmartPointer<vtkActor>> m_surfPtActorsF;
    std::vector<vtkSmartPointer<vtkActor>> m_surfPtActorsT;

    void readDirectionConfigFile();

    AnatomyLandmarks m_annotatedLandmarks;


    void adjustRendererCamera( QString anatomy, double annPt[3]);
    vtkSmartPointer<vtkBoxWidget2> boxWidget = vtkSmartPointer<vtkBoxWidget2>::New();
    int pickedPointsV1 =0;
    int pickedPointsV2 =0;
    vtkNew<vtkLandmarkTransform> landmarkTransform;
    vtkNew<vtkPoints> sourcePoints; //vol 1
    vtkNew<vtkPoints> targetPoints; //vol 2
    vtkNew <vtkTransform> newTransform;
    vtkSmartPointer<vtkMatrix4x4> M;
    //    jsondatacameraforsurface objjsondatacameraforsurface;
    //regTransformation objregTransformation ;
    vtkSmartPointer<vtkPoints> m_filteredPointsimagespace = vtkSmartPointer<vtkPoints>::New();
    void landmarkCollection(QString landmarkname);
    double m_regAnnotationPt[3];

    vtkNew <vtkActor> m_pvtkSurfaceActor;
    vtkSmartPointer<vtkPolyDataNormals> boneNormalGeneratorF = vtkSmartPointer<vtkPolyDataNormals>::New();
    vtkSmartPointer<vtkPolyDataNormals> boneNormalGeneratorT = vtkSmartPointer<vtkPolyDataNormals>::New();
     vtkSmartPointer<vtkPolyDataNormals> boneNormalGeneratorA = vtkSmartPointer<vtkPolyDataNormals>::New();

    QString configpath;
    Eigen::Matrix4d transform_otp;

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
    //vtkNew<vtkRenderer> m_pvtkRenderer;
    vtkNew<vtkRenderer> m_pvtkRendererCrossSection;
    vtkSmartPointer<vtkTextActor> actorL = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> actorM = vtkSmartPointer<vtkTextActor>::New();

    vtkNew<vtkPolyDataConnectivityFilter> connectivityFilter;
    vtkNew<vtkLookupTable> boneLut;
    vtkNew<vtkNamedColors> colors;

    vtkSmartPointer<vtkSphereSource> m_pvtkSphereSource;
    vtkSmartPointer<vtkActor> m_pvtkSphereActor;
    vtkSmartPointer<vtkOpenGLPolyDataMapper> m_pvtkSphereMapper;

    vtkNew<vtkAssembly> m_pvtkAssembly1;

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

    std::vector<PointData> annotationPoints ;
    vtkSmartPointer <vtkOpenGLPolyDataMapper> lndmrk_sphereMapper =  vtkSmartPointer <vtkOpenGLPolyDataMapper>::New();
    vtkSmartPointer <vtkSphereSource> lndmrk_sphere =  vtkSmartPointer <vtkSphereSource>::New();
    vtkSmartPointer <vtkActor> lndmrk_sphereActor =  vtkSmartPointer <vtkActor>::New();

    double initialPosition[3];
    double initialFocalPoint[3];
    double initialViewUp[3];
    QString kinematicsPath;

    bool CheckPointsInGridRegion(const std::vector<vtkSmartPointer<vtkPoints>>& points, double gridRadiusStart, double gridRadiusEnd, double angleStart, double angleEnd);
    void AddYellowBackground(vtkSmartPointer<vtkAssembly> gridAssembly, double gridRadiusStart, double gridRadiusEnd, double angleStart, double angleEnd);
    std::vector<vtkSmartPointer<vtkActor>> circleActors;


    //dhanyasree
    QMap<QString, QString> valueMap;



    std::vector<PointData> parseXMLFile(const QString& filePath) {
        std::vector<PointData> pointsList;
        QFile file(filePath);

        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Failed to open file";
            return pointsList;
        }

        QDomDocument doc;
        if (!doc.setContent(&file)) {
            qDebug() << "Failed to parse XML";
            file.close();
            return pointsList;
        }
        file.close();

        QDomElement root = doc.documentElement(); // <PickedPoints> element
        QDomNodeList pointNodes = root.childNodes(); // All child nodes (Point1, Point2, ...)

        // Iterate through each point node (Point1, Point2, ..., PointN)
        for (int i = 0; i < pointNodes.count(); ++i) {
            QDomElement pointElem = pointNodes.at(i).toElement();
            if (!pointElem.isNull()) {
                PointData point;
                point.boneName = pointElem.attribute("bone_name");
                point.anatomyID = pointElem.attribute("anatomyid").toInt();
                point.anatomy = pointElem.attribute("anatomy");
                point.x = pointElem.attribute("x").toDouble();
                point.y = pointElem.attribute("y").toDouble();
                point.z = pointElem.attribute("z").toDouble();

                // Add point to the list
                pointsList.push_back(point);
            }
        }

        return pointsList;
    }


    /// surface rupika
    void loadStlTool();
    vtkSmartPointer<vtkSTLReader> m_stlReaderTool;
    vtkSmartPointer<vtkOpenGLPolyDataMapper> m_stlMappertool;
    void readPointBasedTransformationMatrixFemur();
    void readPointBasedTransformationMatrixTibia();



    vtkSmartPointer<vtkTransform> transformMatinImgSpace;


    QTimer* timerSurface;
    void executeSurfaceCollection();
    double m_toolLocation[3];
    std::vector<std::array<double, 3>> m_ptStorageFemur; // Vector to store the points
    std::vector<std::array<double, 3>> m_ptStorageTibia; // Vector to store the points

    bool m_isCapturing = false; // Flag to indicate capture state
    void pointCloudTransformation();
    vtkSmartPointer<vtkMatrix4x4> icpMatrix;
    bool icpComputed = false; // Flag to check if ICP is done
    void calculateRMSE(double testPoint[3], double toolLoc[3]);
    QString textAct;
    vtkSmartPointer<vtkTextActor> rmseTextActor = vtkSmartPointer<vtkTextActor>::New();

    std::vector<vtkSmartPointer<vtkPolyData>> m_imgPolydataList;
    vtkSmartPointer<vtkActor> bbActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkMatrix4x4> matrixICP = vtkSmartPointer<vtkMatrix4x4>::New();
    double resultH[4] = {0.0, 0.0, 0.0, 0.0};

    std::vector<std::array<double, 3>> noiseFiltering(std::vector<std::array<double, 3>> m_ptStorage);
    std::vector<std::array<double, 3>> filtered_ptStorageFemur;
    std::vector<std::array<double, 3>> filtered_ptStorageTibia;
    vtkSmartPointer<vtkPolyData> m_refimg_PolyData; // Add this to your header file (RegImplementation.h)
    void rigidAlign(const Eigen::MatrixXd& A, const Eigen::MatrixXd& B, Eigen::Matrix3d& R, Eigen::Vector3d& t);


    vtkSmartPointer<vtkOpenGLPolyDataMapper> mapperbb = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    vtkSmartPointer<vtkOpenGLPolyDataMapper> clippedMapperf = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> clippedActorf = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkOpenGLPolyDataMapper> clippedMappert = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> clippedActort = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkPolyData> m_imgPolydataAllFemur = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> m_imgPolydataAllTibia = vtkSmartPointer<vtkPolyData>::New();

    vtkSmartPointer<vtkAppendPolyData> appendPolydata = vtkSmartPointer<vtkAppendPolyData>::New();
    std::vector<std::array<double, 3>> accumulatedPointsVec;

    std::vector<int> m_landmarkindexVecFemur;
    std::vector<int> m_landmarkindexVecTibia;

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



    void WriteMatrixToFile(const Eigen::Matrix4d& matrix, const std::string& filename)
    {
        std::ofstream outFile(QDir::currentPath().toStdString() + "/RegistrationFiles/" + filename+"surf.txt");

        if (!outFile.is_open()) {
            std::cerr << "Unable to open file: " << filename << std::endl;
            return;
        }

        outFile << std::fixed;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                outFile << matrix(i, j);
                if (j < 3) outFile << " ";
            }
            outFile << "\n";
        }

        outFile.close();
        qDebug()<<" SAVING DONE ";
    }




    bool m_boolisSurfaceClickedFemur = false;
    bool m_boolisSurfaceClickedTibia = false;
    bool m_renderScheduled = false;

    int femsliceno, tibsliceno;
    int femurhipno , tibankleno;


    //fem, tib display image paths
    QString m_qstrFemImgPath;
    QString m_qstrTibImgPath;



};

#endif // REGIMPLEMENTATION_H
