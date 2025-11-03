#ifndef RESECTIONVISUALIZATION_H
#define RESECTIONVISUALIZATION_H

#include <QObject>
#include <QWidget>
#include <QDir>
#include <QDebug>
#include <QElapsedTimer>
#include "AppCommon/vtkincludes.h"
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkLinearExtrusionFilter.h>
#include <vtkAssembly.h>
#include <vtkBoundingBox.h>
#include <Eigen/Dense>
#include <Resection/dynamicresworker.h>
#include "spdlog.h"
#include <AppCommon/fiducialstruct.h>
#include <vtkGlyph3DMapper.h>
#include <QVector3D>
#include "vtkInteractorStyleTrackballCamera.h"
#include <vtkDiskSource.h>
#include <QShortcut>
#include <vtkCylinderSource.h>
#include <QPinchGesture>

class ResectionVisualization : public QWidget
{
    Q_OBJECT
public:
    explicit ResectionVisualization(QWidget *parent = nullptr);
    ~ResectionVisualization();

    DynamicResWorker *m_objDynamicResWorker;

    bool m_patientfirsttime = false;
    bool imagelessregdone = false;

    QVTKOpenGLWidget* qvtkLeftWidget;
    QVTKOpenGLWidget* qvtkRightWidget;

    vtkSmartPointer<vtkGenericOpenGLRenderWindow> renderWindow[2];
    vtkSmartPointer<vtkRenderer> renderer[2];
    vtkSmartPointer<vtkRenderWindowInteractor> interactor[2];

    vtkSmartPointer<vtkCamera> cameraDistalFemur;
    vtkSmartPointer<vtkCamera> cameraPosteriorFemur;
    vtkSmartPointer<vtkCamera> cameraProximalTibia;
    vtkSmartPointer<vtkCamera> cameraDistalFemurR2;
    vtkSmartPointer<vtkCamera> cameraPosteriorFemurR2;
    vtkSmartPointer<vtkCamera> cameraProximalTibiaR2;

    QTimer* renderingTimer;

    //declarations for femur and tibia stl
    QString m_direc_femur /*= QDir::currentPath() + "/BoneModel/FemurModel.stl"*/;
    QString m_direc_tibia /*= QDir::currentPath() + "/BoneModel/TibiaModel.stl"*/;

    vtkSmartPointer<vtkSTLReader> m_tkaReaderFemur = vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSTLReader> m_tkaReaderTibia = vtkSmartPointer<vtkSTLReader>::New();

    vtkSmartPointer<vtkProperty> BonePropertyFemur_distal = vtkSmartPointer<vtkProperty>::New();
    vtkSmartPointer<vtkProperty> BonePropertyTibia = vtkSmartPointer<vtkProperty>::New();

    vtkSmartPointer<vtkPolyDataMapper> mapperFemur[2];
    vtkSmartPointer<vtkPolyDataMapper> mapperTibia[2];

    vtkSmartPointer<vtkActor> actorFemur[2];
    vtkSmartPointer<vtkActor> actorTibia[2];

    vtkSmartPointer<vtkActor> actorFemur_clip[2];
    vtkSmartPointer<vtkActor> actorTibia_clip[2];

    vtkSmartPointer<vtkActor> m_surfaceGlyphActorF = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorF1 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorT = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorT1 = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkActor> m_surfaceGlyphActorF_clip = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorF1_clip = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorT_clip = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorT1_clip = vtkSmartPointer<vtkActor>::New();

    //declarations for tool STL
    vtkSmartPointer<vtkSTLReader> m_stlReaderTool = vtkSmartPointer<vtkSTLReader>::New();
    //QString stlpath = QDir::currentPath()+"/Plan/Viewer/NeedleTracker.stl";
    QString stlpath =   QDir::currentPath()+"/Plan/Viewer/ResectionTracker.stl";

    double bounds[6];
    double toolScaleFactor;
    double actualToolLength;
    double desiredToolLength = 300;

    vtkSmartPointer<vtkTransformPolyDataFilter> toolTransformFilter =
            vtkSmartPointer<vtkTransformPolyDataFilter>::New();

    vtkSmartPointer<vtkPlaneSource> planeSource = vtkSmartPointer<vtkPlaneSource>::New();
    vtkSmartPointer<vtkPlaneSource> planeSource_aamir = vtkSmartPointer<vtkPlaneSource>::New();

    Eigen::Matrix4d alignSTLtool;
    Eigen::Matrix4d alignSTLtool2;
    Eigen::Matrix4d alignPlane;
    Eigen::Matrix4d t_stlImg;
    Eigen::Matrix4d t_stlImg2;
    Eigen::Matrix4d trasnformationmatrix_point_femur=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d trasnformationmatrix_point_tibia=  Eigen::Matrix4d::Identity();
    // These are needed for clipping later
    Eigen::Vector3d m_distalFemurOrigin, m_distalFemurPoint1, m_distalFemurPoint2;
    Eigen::Vector3d m_posteriorFemurOrigin, m_posteriorFemurPoint1, m_posteriorFemurPoint2;
    Eigen::Vector3d m_proximalTibiaOrigin, m_proximalTibiaPoint1, m_proximalTibiaPoint2;

    vtkSmartPointer<vtkPlaneSource> distalCutPlane = vtkSmartPointer<vtkPlaneSource>::New();


    double planeScaleFactor = 100;

    vtkSmartPointer<vtkActor> planeActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> planeActor1 = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkAssembly> toolPlaneAssembly[2];

    vtkSmartPointer<vtkPolyDataMapper> customPlaneMapper[6];
    vtkSmartPointer<vtkActor> customPlaneActor[6];

    vtkPolyData* polyData;
    vtkSmartPointer<vtkPolyDataNormals> normalGenerator =
            vtkSmartPointer<vtkPolyDataNormals>::New();
    vtkDataArray* normals;
    double localNormal[3];

    double distalFemurPlaneNormal[3];
    double distalFemurPlaneCenter[3];

    double posteriorFemurPlaneNormal[3];
    double posteriorFemurPlaneCenter[3];

    double tibiaPlaneNormal[3];
    double tibiaPlaneCenter[3];

    QString anatomy;

    void loadSTL();

    vtkSmartPointer<vtkPolyDataAlgorithm> createExtrudedPlane(const Eigen::Vector3d& origin,
                                                              const Eigen::Vector3d& point1, const Eigen::Vector3d& point2);


    void updateRender()
    {
        //        qDebug() << "Calling update render";
        qvtkLeftWidget->GetRenderWindow()->Render();
        qvtkRightWidget->GetRenderWindow()->Render();
    }

    //aamir
    vtkSmartPointer<vtkPolyData> LoadSTL(const std::string& filename);
    double* FindDivotPoint(vtkSmartPointer<vtkPolyData> polydata);
    void NeedleTrackerRenderer(std::string& stlFilePath);
    void InitializeScene();
    void StartInteraction();
    void UpdateCameraPose(double quat[4], double position[3]); // real-time pose update
    Eigen::MatrixXd getTransform(const Eigen::Vector3d& divotPosition, const Eigen::Quaterniond& divotRotation, const Eigen::Vector3d &refPosition, const Eigen::Quaterniond &refRotation);
    vtkSmartPointer<vtkPolyData> ShiftSTLToOrigin(vtkSmartPointer<vtkPolyData> polydata, const double* divot);
    void UpdateTransform(const Eigen::Matrix4d& transformMatrix);
    vtkSmartPointer<vtkAssembly> assembly;
    double divotPoint[3];
    vtkSmartPointer<vtkActor> stlActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> devot_actor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> stlActor2 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> devot_actor2 = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkActor> stlActor3 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> devot_actor3 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> stlActor4 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> devot_actor4 = vtkSmartPointer<vtkActor>::New();

    QString femur_part = "";

    bool femurMarker_status_imageless;
    bool TibiaMarker_status_imageless;
    bool ToolMarker_status_imageless;
    bool isBalancingDone = false;
    vtkSmartPointer<vtkPolyData> workingFemurPolyData;
    vtkSmartPointer<vtkPolyData> workingFemurPatchPolyData;
    vtkSmartPointer<vtkPolyData> distalCutDoneFemurPolyData;
    vtkSmartPointer<vtkPolyData> distalCutDoneFemurPatchPolyData;
    //vtkSmartPointer<vtkPolyData> femurPolyData;
    vtkSmartPointer<vtkPolyData>  originalFemurPolyData;
    vtkSmartPointer<vtkPolyData> workingTibiaPatchPolyData;
    vtkSmartPointer<vtkPolyData> intermediateFemurPolyData = nullptr;
    std::set<std::string> appliedClips;

    int bonetype = 0;

    bool femurCutDone = false;
    bool tibiaCutDone = false;


	vtkSmartPointer<vtkAxesActor> axes = vtkSmartPointer<vtkAxesActor>::New();
    vtkSmartPointer<vtkAxesActor> axesRender2 = vtkSmartPointer<vtkAxesActor>::New();


    void check_femurmarker_visiblity_imageless(bool status);
    void check_Tibiamarker_visiblity_imageless(bool status);
    void check_Toolmarker_visiblity_imageless(bool status);


    bool femurMarker_status_imageless_res;
    bool TibiaMarker_status_imageless_res;
    bool ToolMarker_status_imageless_res;

    double m_posGap = 0.0;

    vtkSmartPointer<vtkMatrix4x4> FixPlaneOnAxis(int, vtkMatrix4x4* newVtkMatrix );


signals:
    void signalResInstruction(QString anatomy, bool isGapBalDone, bool isVerifyClicked, bool status);
    void tibiaToolPositionComputed(QVector3D position);
    void femurToolPositionComputed(QVector3D position);
    void signalForDisconFemur();
    void signalDisconTibia();
    void signalForReconFemur();
    void signalForReconTibia();
    void signalLogResection();
    void signalCutPolydata(vtkSmartPointer<vtkPolyData> polyData, QString anatomy);
    void resectionvalues();
    void sendfemurcheck(Eigen::Vector4d point);
    void sendtibiacheck(Eigen::Vector4d point);
    void signalDistalCutPlaneData(double *normal);

public slots:
    void onVerifyClicked();
    void onResetClicked();
    void showFemur(QString pos);
    void showTibia();
    void slotToolOrientFemur(Eigen::Matrix4d t, Eigen::Vector4d point);
    void slotToolOrientTibia(Eigen::Matrix4d t,Eigen::Vector4d point);
    void generatePlanes(const Eigen::Vector3d& distalFemurOrigin, const Eigen::Vector3d&
                        distalFemurPoint1, const Eigen::Vector3d& distalFemurPoint2, const Eigen::Vector3d&
                        proximalTibiaOrigin, const Eigen::Vector3d& proximalTibiaPoint1, const Eigen::Vector3d&
                        proximalTibiaPoint2, const Eigen::Vector3d& posteriorFemurOrigin, const Eigen::Vector3d&
                        posteriorFemurPoint1, const Eigen::Vector3d& posteriorFemurPoint2);
    void displayPlaneStatus(bool status);


    void slotDivotFemur(Eigen::Vector4d point, Eigen::Matrix4d d);
    void slotDivotTibia(Eigen::Vector4d point, Eigen::Matrix4d d);

    void slotpatientfirsttime(bool firsttime);
    void slotimagelessreg(bool firsttime);
    void slotImageBasedSTLPath(QString fem, QString tib);
    void slotImagelessSTLpathFemur(QString a);
    void slotImagelessSTLpathTibia(QString a);
    void slotItem(int i);

    void slotPatchPolydata(QString A, vtkPolyData *P);
    void clipBoneModelFemur(const Eigen::Vector3d& origin,
                            const Eigen::Vector3d& point1,
                            const Eigen::Vector3d& point2,const std::string& planeName);

    void clipBoneModelTibia(const Eigen::Vector3d& origin, const Eigen::Vector3d& point1, const Eigen::Vector3d& point2, vtkSmartPointer<vtkPolyData> inputPolyData, vtkSmartPointer<vtkActor>& actorSlot,int num);
    void resetFemurToOriginal();
    void slotSelKnee(const QString qstrSelKnee);
    void onaxisbuttonClicked();
    void onboneopacityClicked();
    void slotResetData();
    void slotSHowHideAxes();

    void slotPosGap(QString);

protected:

    bool eventFilter(QObject* watched, QEvent* event) override;





private:


  void handlePinchGesturewin1(QPinchGesture* gesture);
   void handlePinchGesturewin2(QPinchGesture* gesture);

    vtkSmartPointer<vtkSphereSource> m_sphereSourcePatch = vtkSmartPointer<vtkSphereSource>::New();

    //-- Custom interactor style that restores camera state after interaction
    class TKACustomInteractorStyle : public vtkInteractorStyleTrackballCamera
    {
    public:
        static TKACustomInteractorStyle* New()
        {
            return new TKACustomInteractorStyle;
        }
        vtkTypeMacro(TKACustomInteractorStyle, vtkInteractorStyleTrackballCamera);

        // ---- Reset helper ----
        void RestoreInitialCamera()
        {
            vtkCamera* camera = this->GetCurrentRenderer()->GetActiveCamera();
            camera->SetViewUp(this->viewUpDir);
            camera->SetFocalPoint(this->InitialFocalPoint);
            camera->SetPosition(this->InitialPosition);
            camera->SetClippingRange(initialnearclip, initialfarclip);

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

            // Optional roll restore
            camera->SetRoll(initialRoll);

            camera->Modified();
            this->GetCurrentRenderer()->GetRenderWindow()->Render();
        }

        // ---- Override mouse release events ----
        void OnLeftButtonUp() override
        {
            RestoreInitialCamera();
            vtkInteractorStyleTrackballCamera::OnLeftButtonUp();
        }

        void OnMiddleButtonDown() override
        {
            vtkInteractorStyleTrackballCamera::OnRightButtonDown();
        }

        void OnMiddleButtonUp() override
        {
            RestoreInitialCamera();
            vtkInteractorStyleTrackballCamera::OnRightButtonUp();
        }

        void OnRightButtonDown() override
        {
            vtkInteractorStyleTrackballCamera::OnMiddleButtonDown();
        }

        void OnRightButtonUp() override
        {
            RestoreInitialCamera();
            vtkInteractorStyleTrackballCamera::OnMiddleButtonUp();
        }

    public:
        double InitialPosition[3];       // Camera position
        double InitialFocalPoint[3];     // Camera focal point
        double viewUpDir[3];             // ViewUp vector

        float initialRoll;               // Camera roll
        float initialElevation;          // (optional, if you save)
        float initialAzimuth;            // (optional, if you save)

        float initialnearclip;           // Near clipping plane
        float initialfarclip;            // Far clipping plane

        float initialzoom;               // View angle (perspective)
        double initialScale;             // Parallel scale (orthographic)

        bool useParallelProjection;      // Flag to restore projection type
    };


    vtkSmartPointer<TKACustomInteractorStyle> customstyle[6];
    vtkSmartPointer<vtkRenderWindowInteractor> interactor_tka[4];
    vtkSmartPointer<vtkInteractorStyleTrackballCamera>  style_1[4];

    vtkSmartPointer<vtkPolyData> patchPolydataFemur = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> patchPolydataTibia = vtkSmartPointer<vtkPolyData>::New();

    vtkSmartPointer<vtkTextActor> MedialActor_1 = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> LateralActor_1 = vtkSmartPointer<vtkTextActor>::New();

    vtkSmartPointer<vtkTextActor> MedialActor_2 = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> LateralActor_2 = vtkSmartPointer<vtkTextActor>::New();

    QString m_qstrSelKnee;

    void PlaceTextInRenderer(vtkTextActor* actor,
                             vtkRenderer* renderer,
                             const std::string& text,
                             bool isLeft,
                             double yOffset,
                             double xOffset);

    bool axesStatus_f = true;
    bool axesStatus_t = true;
    bool transStatus_f = true;
    bool transStatus_t = true;

    vtkSmartPointer<vtkPolyData> workingTibiaPolydata = vtkSmartPointer<vtkPolyData>::New();


};

#endif // RESECTIONVISUALIZATION_H
