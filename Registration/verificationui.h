#ifndef VERIFICATIONUI_H
#define VERIFICATIONUI_H

#include <QWidget>
#include <QDebug>
#include <QDir>
#include <QHBoxLayout>
#include <QMatrix4x4>
#include <vtkSphereSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkRenderer.h>
#include <vtkDICOMImageReader.h>
#include <vtkMarchingCubes.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkStripper.h>
#include <vtkPolyDataConnectivityFilter.h>
#include <vtkLookupTable.h>
#include <vtkNamedColors.h>
#include <QVTKOpenGLWidget.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkImageData.h>
#include <vtkImageReslice.h>
#include <vtkImageActor.h>
#include <vtkImageMapper3D.h>
#include <vtkImageMapToWindowLevelColors.h>
#include <vtkCamera.h>
#include <Eigen/Dense>
#include "AtracsysAPI/restapicontroller.h"
#include <vtkSphereWidget.h>
#include <vtkSTLReader.h>
#include <vtkAxesActor.h>
#include <vtkImagePlaneWidget.h>
#include <vtkImageViewer2.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkMatrix4x4.h>
#include <vtkExtractVOI.h>
#include <vtkPlaneSource.h>
#include <vtkTexture.h>
#include <vtkProperty.h>
#include <vtkTransform.h>
#include <vtkImageSliceMapper.h>
#include <vtkImageProperty.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkPolyDataNormals.h>
#include <QDir>
#include <QDomDocument>
#include <DataStorage/landmarkpoints.h>
#include <QVTKOpenGLNativeWidget.h>


#include "vtkImageMathematics.h"
//#include <AppCommon/itkincludes.h>
#include <vtkImageThreshold.h>
#include <itkVTKImageToImageFilter.h>
#include <itkImageSeriesWriter.h>
#include <itkNumericSeriesFileNames.h>
#include <itkImageSeriesReader.h>
#include <itkGDCMImageIO.h>
#include <itkGDCMSeriesFileNames.h>
#include <itkFlipImageFilter.h>


#include "vtkImageShiftScale.h"
#include "vtkPlane.h"
#include "vtkClipPolyData.h"

struct LandmarkDataVer {
    double direction[3];
    double anglex, angley, anglez;
};

struct AnatomyLandmarksVer {
    QMap<QString, LandmarkDataVer> femurLandmarksV;
    QMap<QString, LandmarkDataVer> tibiaLandmarksV;
};


struct PointDataVer {
    QString boneName;
    int anatomyID;
    QString anatomy;
    double x, y, z;
};

class verificationui : public QWidget
{
    Q_OBJECT
public:
    explicit verificationui(QWidget *parent = nullptr);
    ~verificationui();

    vtkNew<vtkRenderer> m_verRenderer;
    vtkNew<vtkRenderer> m_verRendererCrossSection;
    QVTKOpenGLNativeWidget* m_pvtkWidgetVerif;
    QMatrix4x4 transformMatGlobal;
    bool firstTrack=true;
    vtkSmartPointer<vtkSTLReader> m_stlReaderTool;
    vtkSmartPointer<vtkOpenGLPolyDataMapper> m_stlMappertool;
    vtkSmartPointer<vtkActor> m_stlActorToolV;

    Eigen::Matrix4d tMatSurfaceFemur=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d tMatSurfaceTibia=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d tMatPtFemur=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d tMatPtTibia=  Eigen::Matrix4d::Identity();

    QTimer* startRenderingTimerV;
    void loadDicomData(QString anatomy);
    void loadDicomData(vtkImageData* vtkstitchData, QString anatomy);
     //santhoshi
    //void setEmitDicomSignal(bool value);


QString browseddcmPath;
    QString m_qstratientselected;signals:
    void signalClose();//
    void signaldicomDataLoaded(vtkSmartPointer<vtkPolyData> polyData, QString anatomy);
    void tibiaToolPositionComputed(QVector3D position);
    void femurToolPositionComputed(QVector3D position);


public slots:

    void updateRMSEText(double rmse);
    void slotShowTransformedPoints(QString anatomy, int id, QString lndmarkname);
    void importstltool();
    void getLoadedDicomPathVer(const QString &qstrDcmFull, const QString &qstrDcmFemur, const QString qstrDcmTibia, const QString qstrselKnee);
    void slotToolOrientFemur(Eigen::Matrix4d m);
    void slotToolOrientTibia(Eigen::Matrix4d m);
    void landmarkpointsslot(QHash<int,  AnatomyData> landmarkData);
    void slotWinLevelWinWidth(int lvl, int wdt);

    void updateRender()
    {
//        qDebug()<<" rendering verification... ";
        m_verRenderer->GetRenderWindow()->Render();
        m_pvtkWidgetVerif->GetRenderWindow()->Render();
    }
    void slotpatientChkboxSelected(QString modesel);

    void getHUValueFromTags(int contourNo, double contourValue);
    void slotDcmStitchData(vtkSmartPointer<vtkImageData> stitchFemdata,vtkSmartPointer<vtkImageData> stitchTibdata);
       void slotclipsliceno(int femslice, int tibslice, int femurhip,int tibankle);

private:
    int m_iContourNum; double m_iContourValue;

    int   m_winLvl;
    int m_winwdt;
    int m_verLandmarkid;
    QString m_anatomy;
    vtkSmartPointer<vtkSphereSource> m_verSphereSource;
    vtkSmartPointer<vtkSphereSource> m_verSphereSourceTrack;
    vtkSmartPointer<vtkTransform> vtkTransformToolFemur = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransform> vtkTransformToolTibia = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_verSphereMapper;
    vtkSmartPointer<vtkActor> m_verSphereActor;
    AnatomyData landmarkannoatateddata;
    QHash<int, AnatomyData> annotationlandmarkPoints;

    vtkSmartPointer<vtkDICOMImageReader> m_verDcmReader= vtkSmartPointer<vtkDICOMImageReader>::New();
    vtkNew<vtkMarchingCubes> m_verSurface;
    vtkNew <vtkOpenGLPolyDataMapper> m_verSurfaceMapper;
    vtkNew <vtkActor> m_verSurfaceActorF;
    vtkNew <vtkActor> m_verSurfaceActorT;

    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothpd= vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkPolyDataNormals> normalGenerator = vtkSmartPointer<vtkPolyDataNormals>::New();

    vtkNew<vtkPolyDataConnectivityFilter> connectivityFilter;
    vtkNew<vtkLookupTable> boneLut;
    vtkNew<vtkNamedColors> colors;

    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_openGlRenWinVerif = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    void showCrossSection(QVector3D coord);
    QMatrix4x4 transformMat;
    QVector4D transformedPoint;
    QString m_verstrDcmDir;
    vtkSmartPointer<vtkSphereWidget> sphereWidget;
    vtkSmartPointer<vtkAxesActor> stlToolAxes;
    vtkSmartPointer<vtkMatrix4x4> matrixtool;
    Eigen::Matrix4d stlEigenMatrixTool;
    Eigen::Matrix4d refSpaceTransformationMatrix;
    vtkSmartPointer<vtkTransform> transformMatstlinRef;
    Eigen::Matrix4d transformMatStlFemur;
    Eigen::Matrix4d transformMatStlTibia;
    vtkMatrix4x4* transformMatrix ;
    vtkSmartPointer<vtkImagePlaneWidget> planeWidget = vtkSmartPointer<vtkImagePlaneWidget>::New();

    QString m_qstrVerFemur;
    QString m_qstrVerTibia;
    void landmarkCollection(QString m_regUiLandmarkName);

    std::vector<PointDataVer> annotationPointsVer ;
    vtkSmartPointer <vtkPolyDataMapper> m_VerLndSphMapper =  vtkSmartPointer <vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> m_verSphereActorSlice = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkImageActor> imgActorCross = vtkSmartPointer<vtkImageActor>::New();
    vtkSmartPointer<vtkImageReslice> planeWidgetReslice = vtkSmartPointer<vtkImageReslice>::New();
    vtkSmartPointer<vtkImageSliceMapper> planeWidgetResliceMapper = vtkSmartPointer<vtkImageSliceMapper>::New();
    vtkSmartPointer<vtkImageSlice> planeSlice2D = vtkSmartPointer<vtkImageSlice>::New();

    void calculateRMSE(double points[3], const QVector3D& referencePoint);
    vtkSmartPointer<vtkActor> m_verMinRMSESphereActor = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkTextActor> rmseTextActor = vtkSmartPointer<vtkTextActor>::New();

    vtkSmartPointer <vtkSphereSource> m_VerLndSph =  vtkSmartPointer <vtkSphereSource>::New();
    vtkSmartPointer <vtkActor> m_VerLndSphActor =  vtkSmartPointer <vtkActor>::New();
    double m_verAnnotationPt[3];
    //void loadDicomData(QString anatomy);
    double initialPosition[3];
    double initialFocalPoint[3];
    double initialViewUp[3];

    //santhoshi
    //bool m_shouldEmitDicomSignal = false;
    //santhoshi
    QString textAct;

    int femsliceno, tibsliceno;
    int femurhipno , tibankleno;


    //Parvathy
    vtkSmartPointer<vtkImageData> m_vtkSFemData;
     vtkSmartPointer<vtkImageData> m_vtkSTibData;

    std::vector<PointDataVer> parseXMLFile(const QString& filePath) {
        std::vector<PointDataVer> pointsList;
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
                PointDataVer point;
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


};

#endif // VERIFICATIONUI_H
