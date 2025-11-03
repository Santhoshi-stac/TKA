#ifndef VERIFICATIONIMAGELESS_H
#define VERIFICATIONIMAGELESS_H

#include <QWidget>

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
#include <vtkGlyph3DMapper.h>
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
#include "spdlog.h"
#include <vtkInteractorStyle.h>
#include <vtkSmartPointer.h>
#include <vtkSphereSource.h>
#include <vtkLineSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkRenderer.h>
#include <vtkPNGReader.h>
#include <vector>
#include <tuple>
#include "vtkInteractorStyleTrackballCamera.h"
#include <vtkImageMapper.h>
#include <vtkImageResize.h>
#include <vtkLineSource.h>
#include <vtkProperty2D.h>
#include <vtkPolyLine.h>
#include <vtkActor2D.h>
#include <vtkCellArray.h>
#include <vtkPolyData.h>
#include <vtkPolyDataMapper2D.h>
#include <vtkPoints.h>

struct LandmarkDataVerImgless {
    double direction[3];
    double anglex, angley, anglez;
};

struct AnatomyLandmarksVerImgless {
    QMap<QString, LandmarkDataVerImgless> femurLandmarksV;
    QMap<QString, LandmarkDataVerImgless> tibiaLandmarksV;
};


struct PointDataVerImgless {
    QString boneName;
    int anatomyID;
    QString anatomy;
    double x, y, z;
};





class VerificationImageless : public QWidget
{
    Q_OBJECT
public:
    explicit VerificationImageless(QWidget *parent = nullptr);
    ~VerificationImageless();
    vtkNew<vtkRenderer> m_verRenderer;
    vtkNew<vtkRenderer> m_verRenderer2;
    vtkNew<vtkRenderer> m_verRenderer3;
    vtkNew<vtkRenderer> m_verRenderer4;

    vtkSmartPointer<vtkTextActor> rmseTextActor = vtkSmartPointer<vtkTextActor>::New();

    vtkSmartPointer<vtkActor> m_surfaceGlyphActorT = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorF = vtkSmartPointer<vtkActor>::New();


    //    vtkNew<vtkRenderer> m_verRendererCrossSection;
    QVTKOpenGLNativeWidget* m_pvtkWidgetVerif;
    QMatrix4x4 transformMatGlobal;
    bool firstTrack=true;
    vtkSmartPointer<vtkSTLReader> m_stlReaderTool;
    vtkSmartPointer<vtkOpenGLPolyDataMapper> m_stlMappertool;
    vtkSmartPointer<vtkActor> m_stlActorToolV;

    Eigen::Matrix4d tMatPtFemur=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d tMatPtTibia=  Eigen::Matrix4d::Identity();

    QTimer* startRenderingTimerV;


    QVector<WorldLandmarkPoint> transformedLandmarks_verification;
    QVector<WorldLandmarkPoint> transformedLandmarks_verification_tibia;

    //femur
    std::vector<vtkSmartPointer<vtkActor>> sphereActors_F;
    std::vector<vtkSmartPointer<vtkActor>> sphereActors_T;

    std::vector<vtkSmartPointer<vtkActor>> axisActors_F;
    std::vector<vtkSmartPointer<vtkActor>> axisActors_T;



    vtkNew <vtkActor> m_verSurfaceActorF;
    vtkNew <vtkActor> m_verSurfaceActorT;


    vtkSmartPointer<vtkActor> sphereActor1 = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkActor> sphereActor2 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> sphereActor3 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> sphereActor4 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> sphereActorAC = vtkSmartPointer<vtkActor>::New();

    //tibia
    vtkSmartPointer<vtkActor> sphereActor5 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> sphereActor6 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> sphereActor7 = vtkSmartPointer<vtkActor>::New();
    QString femurpath;
    QString tibiapath;


    bool axesStatus_f = true;
    bool transStatus_f = true;

    bool axesStatus_t = true;
    bool transStatus_t = true;




protected:
    bool eventFilter(QObject* watched, QEvent* event) override;



private:
    void handlePinchGesture(QPinchGesture* gesture);
    std::vector<vtkRenderer*> m_renderers;






signals:
    //void signalClose();//
    void signaldicomDataLoaded(vtkSmartPointer<vtkPolyData> polyData, QString anatomy);
    void tibiaToolPositionComputed(QVector3D position);
    void femurToolPositionComputed(QVector3D position);
    void signalImagelessSTLpathTibia(QString);
    void signalImagelessSTLpathFemur(QString);
    void signalForPLaneload();
    void signalMarkItemDone();


public slots:

    void updateRMSEText(double rmse);
    void slotShowTransformedPoints(QString anatomy, int id, QString lndmarkname);
    void importstltool();
    //    void getLoadedDicomPathVer(const QString &qstrDcmFull, const QString &qstrDcmFemur, const QString qstrDcmTibia, const QString qstrselKnee);
    void slotToolOrientFemur(Eigen::Matrix4d m);
    void slotToolOrientTibia(Eigen::Matrix4d m);
    void landmarkpointsslot(QHash<int,  AnatomyData> landmarkData);
    void slotWinLevelWinWidth(int lvl, int wdt);

    void slotPath(QString a);
    void updateRender()
    {
        //        qDebug()<<" rendering verification... ";
        m_verRenderer->GetRenderWindow()->Render();
        m_pvtkWidgetVerif->GetRenderWindow()->Render();
    }

    void slotPolydata(QString a, vtkPolyData *p);
    void slotPatchPolydata(QString A, vtkPolyData *P);

    void slotImagelessSTLpathFemur(QString);
    void slotImagelessSTLpathTibia(QString);

    void storing_transformedLandmarks(QVector<WorldLandmarkPoint> transformedLandmarks);
    void storing_transformedLandmarks_tibia(QVector<WorldLandmarkPoint> transformedLandmarks_tibia)
    ;
    QVector<WorldLandmarkPoint> getFemurLandmarks() const;
    QVector<WorldLandmarkPoint> getTibiaLandmarks() const;
    void showHidebones(QString anatomy);


    void slotSelKnee(const QString qstrSelKnee);


    void onAxisButtonClicked();
    void onBoneopacityBtnClicked();




private:


    //--Custom ineteractor style to reset the rotation when mouse is released------
    class TKACustomInteractorStyle : public vtkInteractorStyleTrackballCamera
    {
    public:

        static TKACustomInteractorStyle* New()
        {
            return new  TKACustomInteractorStyle;
        }
        vtkTypeMacro(TKACustomInteractorStyle, vtkInteractorStyleTrackballCamera);

        virtual void OnLeftButtonUp() override
        {
            // Reset the camera position, focal point, and view up vector on mouse release
            this->GetCurrentRenderer()->ResetCamera();
            vtkCamera* camera = this->GetCurrentRenderer()->GetActiveCamera();
            //qDebug()<<"viewup = = "<< camera->GetViewUp()[0]<<camera->GetViewUp()[1]<<camera->GetViewUp()[2];
            //camera->SetViewUp(0, 0, 0);//patient data
            //camera->SetViewUp(0, 0, -1);//phantom data
            camera->SetViewUp(this->viewUpDir);//phantom data
            camera->SetFocalPoint(this->InitialFocalPoint);
            camera->SetPosition(this->InitialPosition);
            //            camera->Zoom(initialzoom);
            //            camera->Roll(initialRoll);
            //            camera->Elevation(initialElevation);
            //            camera->Azimuth(initialAzimuth);
            camera->SetClippingRange(initialnearclip,initialfarclip);

            if (useParallelProjection)
            {
                camera->ParallelProjectionOn();
                camera->SetParallelScale(initialScale);
            }
            else
            {
                camera->ParallelProjectionOff();
                camera->SetViewAngle(initialzoom);
            }

            camera->Modified();
            // Re-render the window to reflect changes
            this->GetCurrentRenderer()->GetRenderWindow()->Render();

            // Forward events
            vtkInteractorStyleTrackballCamera::OnLeftButtonUp();
        }

        //-------- dhanyasree 16-01-2025 for custom mouse interactions as per SRS --------//

        void OnMiddleButtonDown() override
        {
            //qDebug()<<"md";
            vtkInteractorStyleTrackballCamera::OnRightButtonDown();
        }

        void OnMiddleButtonUp() override
        {
            //qDebug()<<"mu";
            //vtkInteractorStyleTrackballCamera::OnRightButtonUp();
            this->GetCurrentRenderer()->ResetCamera();
            vtkCamera* camera = this->GetCurrentRenderer()->GetActiveCamera();
            //qDebug()<<"viewup = = "<< camera->GetViewUp()[0]<<camera->GetViewUp()[1]<<camera->GetViewUp()[2];
            //camera->SetViewUp(0, 0, 0);//patient data
            //camera->SetViewUp(0, 0, -1);//phantom data
            camera->SetViewUp(this->viewUpDir);
            camera->SetFocalPoint(this->InitialFocalPoint);
            camera->SetPosition(this->InitialPosition);
            //camera->Zoom(initialzoom);
            //camera->Roll(initialRoll);
            //camera->Elevation(initialElevation);
            //camera->Azimuth(initialAzimuth);
            camera->SetClippingRange(initialnearclip,initialfarclip);
            camera->ParallelProjectionOn();
            camera->SetParallelScale(initialScale);
            camera->Modified();
            this->GetCurrentRenderer()->GetRenderWindow()->Render();
            vtkInteractorStyleTrackballCamera::OnRightButtonUp();
        }

        void OnRightButtonDown() override
        {
            //qDebug()<<"rd";
            vtkInteractorStyleTrackballCamera::OnMiddleButtonDown();
        }

        void OnRightButtonUp() override
        {
            //qDebug()<<"ru";
            this->GetCurrentRenderer()->ResetCamera();
            vtkCamera* camera = this->GetCurrentRenderer()->GetActiveCamera();
            //               camera->SetViewUp(0, 0, -1);//phantom data
            camera->SetViewUp(this->viewUpDir);
            camera->SetFocalPoint(this->InitialFocalPoint);
            camera->SetPosition(this->InitialPosition);
            //               camera->Zoom(initialzoom);
            //               camera->Roll(initialRoll);
            //               camera->Elevation(initialElevation);
            //               camera->Azimuth(initialAzimuth);
            camera->SetClippingRange(initialnearclip,initialfarclip);
            camera->ParallelProjectionOn();
            camera->SetParallelScale(initialScale);
            camera->Modified();
            this->GetCurrentRenderer()->GetRenderWindow()->Render();
            vtkInteractorStyleTrackballCamera::OnMiddleButtonUp();
        }




    public:
        double InitialPosition[3];       // Camera position
        double InitialFocalPoint[3];     // Camera focal point
        double viewUpDir[3];             // ViewUp vector

        float initialRoll;               // Camera roll
        float initialElevation;          // Camera elevation
        float initialAzimuth;            // Camera azimuth

        float initialnearclip;           // Near clipping plane
        float initialfarclip;            // Far clipping plane

        float initialzoom;               // View angle (for perspective projection)
        double initialScale;             // Parallel scale (for orthographic projection)

        bool useParallelProjection;      // Flag to restore projection type



    };

    vtkSmartPointer<TKACustomInteractorStyle> customstyle[3];
    vtkSmartPointer<vtkRenderWindowInteractor> interactor_tka[3];
    vtkSmartPointer<vtkInteractorStyleTrackballCamera>  style_1[3];




    vtkNew<vtkPolyData> patchPolydataFem;
    vtkNew<vtkPolyData> patchPolydataTib;

    void loadSTL(QString a, vtkPolyData *poly);
    vtkSmartPointer<vtkSTLReader> m_vtkstlReadertib = vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSTLReader> m_vtkstlReaderFemur = vtkSmartPointer<vtkSTLReader>::New();
    bool isDataSent = false;
    bool isDataSentT = false;
    vtkNew<vtkPolyData> femurPoly;
    vtkNew<vtkPolyData> tibiaPoly;

    QString  m_fem ;
    QString m_tib ;
  QString kneeSide = "L";
    int   m_winLvl;
    int m_winwdt;
    int m_verLandmarkid;
    QString m_anatomy = "Femur";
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
    vtkNew <vtkOpenGLPolyDataMapper> m_verSurfaceMapperF;


    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothpd= vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkPolyDataNormals> normalGenerator = vtkSmartPointer<vtkPolyDataNormals>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothpdF= vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkPolyDataNormals> normalGeneratorF = vtkSmartPointer<vtkPolyDataNormals>::New();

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

    vtkSmartPointer<vtkActor> m_verSphereActorSlice = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkImageActor> imgActorCross = vtkSmartPointer<vtkImageActor>::New();
    vtkSmartPointer<vtkImageReslice> planeWidgetReslice = vtkSmartPointer<vtkImageReslice>::New();
    vtkSmartPointer<vtkImageSliceMapper> planeWidgetResliceMapper = vtkSmartPointer<vtkImageSliceMapper>::New();
    vtkSmartPointer<vtkImageSlice> planeSlice2D = vtkSmartPointer<vtkImageSlice>::New();

    void calculateRMSE(double points[3], const QVector3D& referencePoint);
    vtkSmartPointer<vtkActor> m_verMinRMSESphereActor = vtkSmartPointer<vtkActor>::New();


    vtkSmartPointer<vtkTextActor> MedialActor_1 = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> LateralActor_1 = vtkSmartPointer<vtkTextActor>::New();

    vtkSmartPointer<vtkTextActor> MedialActor_2 = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> LateralActor_2 = vtkSmartPointer<vtkTextActor>::New();

    vtkSmartPointer<vtkTextActor> MedialActor_3 = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> LateralActor_3 = vtkSmartPointer<vtkTextActor>::New();

    vtkSmartPointer<vtkTextActor> MedialActor_4 = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> LateralActor_4 = vtkSmartPointer<vtkTextActor>::New();

    void PlaceTextInRenderer(vtkTextActor* actor,
                             vtkRenderer* renderer,
                             const std::string& text,
                             bool isLeft,
                             double yOffset,
                             double xOffset);


    vtkSmartPointer <vtkSphereSource> m_VerLndSph =  vtkSmartPointer <vtkSphereSource>::New();
    vtkSmartPointer <vtkActor> m_VerLndSphActor =  vtkSmartPointer <vtkActor>::New();
    double m_verAnnotationPt[3];
    double initialPosition[3];
    double initialFocalPoint[3];
    double initialViewUp[3];

    QString textAct;






};

#endif // VERIFICATIONIMAGELESS_H
