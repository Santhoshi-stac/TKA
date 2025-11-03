#ifndef GAPBALPROCESSING_H
#define GAPBALPROCESSING_H

//Qt headers
#include <QObject>
#include <QVTKOpenGLNativeWidget.h>
#include <QWidget>
#include <QVector>
#include <QFile>
#include <QRegularExpression>
#include <QDir>
#include <QDebug>
#include <Eigen/Dense>


//vtk headers
#include <vtkGlyph3DMapper.h>
#include <vtkActor.h>
#include <vtkAxesActor.h>
#include <vtkCamera.h>
#include <vtkMarchingCubes.h>
#include <vtkProperty.h>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkSTLReader.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkLine.h>
#include <vtkSphereSource.h>
#include <vtkTransform.h>
#include <vtkPointSource.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkVoxelModeller.h>
#include <vtkImplicitModeller.h>
#include <vtkTransformFilter.h>
#include <vtkBooleanOperationPolyDataFilter.h>
#include <vtkSurfaceReconstructionFilter.h>
#include <vtkCenterOfMass.h>
#include <vtkLineSource.h>
#include <vtkTriangleFilter.h>
#include <vtkCleanPolyData.h>
#include <vtkFillHolesFilter.h>
#include <vtkPolyDataMapper2D.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkPoints.h>
#include <vtkCellArray.h>
#include <vtkPolyLine.h>
#include <vtkPolyData.h>
#include <vtkActor2D.h>
#include <vtkProperty2D.h>
#include <vtkCoordinate.h>
#include <qtemporaryfile.h>
#include <vtkPlaneSource.h>
#include <vtkCleanPolyData.h>
#include <vtkFillHolesFilter.h>
#include <vtkLineSource.h>
#include <vtkPlaneSource.h>
#include <vtkSmartPointer.h>
#include <vtkSTLReader.h>
#include <vtkActor.h>

#include <vtkTransformPolyDataFilter.h>
#include <vtkTriangleFilter.h>
#include <vtkPlane.h>
#include <vtkClipPolyData.h>
#include <vtkPolyDataNormals.h>
#include <vtkMatrix4x4.h>
//#include "configmanager.h"
#include <vtkAssembly.h>
#include <vector>
#include <vtkErrorCode.h>
#include <vtkCutter.h>
#include <vtkImplicitBoolean.h>
#include <vtkClipPolyData.h>
#include <vtkFeatureEdges.h>
#include <vtkPlane.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkPlaneSource.h>
#include <vtkMath.h>
#include <vtkCallbackCommand.h>
#include <vtkNamedColors.h>
//Femur_Planes_Santhoshi
#include <vtkPoints.h>
#include <vtkCellArray.h>
#include <vtkPolyData.h>
#include <vtkLinearExtrusionFilter.h>
#include <vtkPolyDataMapper.h>
#include <vtkProperty.h>
#include <vtkCubeSource.h>
#include <vtkLineSource.h>
#include <vtkCleanPolyData.h>
#include <vtkSTLReader.h>
#include <vtkFillHolesFilter.h>
#include <vtkTransform.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkMath.h>
#include <vtkSphereSource.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkBooleanOperationPolyDataFilter.h>
#include <vtkAppendPolyData.h>
#include <vtkPropCollection.h>
#include <vtkProp3DCollection.h>
#include <vtkLinearExtrusionFilter.h>


#define DEG2RAD (3.14159265358979323846 / 180.0)
// rupika added
#include "ImplantPlanesLoader.h"
#include "ImplantTransformers.h"
#include "KinematicsGapBal.h"
#include "AppCommon/fiducialstruct.h"
#include <Eigen/Dense>


#include <qprocess.h>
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
#include <vtkPoints.h>
#include <vtkCellArray.h>
#include <vtkPolyData.h>
#include <vtkLinearExtrusionFilter.h>
#include <vtkPolyDataMapper.h>
#include <vtkProperty.h>
#include <vtkCubeSource.h>
#include <vtkLineSource.h>
#include <vtkCleanPolyData.h>
#include <vtkFillHolesFilter.h>
#include <vtkTransform.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkMath.h>
#include <vtkSphereSource.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkBooleanOperationPolyDataFilter.h>
#include <vtkAppendPolyData.h>
#include <vtkPropCollection.h>
#include <vtkProp3DCollection.h>
#include <qdebug.h>
#include "Imageless/CommonDataStorage.h"
#include <vector>
#include <array>
#include <iostream>
#include <sstream>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <array>
#include <string>
#include <regex>

#include <vector>
#include <array>
#include <QXmlStreamReader>
#include <QFile>
#include <QDebug>

// **Add Windows API Headers**
#ifdef Q_OS_WIN
#include <windows.h>
#endif
// Qt headers
#include <QWidget>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVector3D>
#include <QStackedWidget>
#include <QDebug>
#include <QtMath>

// VTK Core
#include <vtkSmartPointer.h>
#include <vtkPolyData.h>
#include <vtkImageData.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkMatrix4x4.h>
#include <vtkMath.h>

// VTK Rendering
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkCellData.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkCamera.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <QVTKOpenGLNativeWidget.h>
#include <vtkActor.h>
#include <vtkPolyDataMapper.h>

// VTK Sources & Geometry
#include <vtkSphereSource.h>
#include <vtkLineSource.h>
#include <vtkPlaneSource.h>
#include <AppCommon/fiducialstruct.h>
// VTK Filters & Processing
#include <vtkCleanPolyData.h>
#include <vtkTriangleFilter.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkMarchingCubes.h>
#include <vtkClipPolyData.h>
#include <vtkClipClosedSurface.h>
#include <vtkFillHolesFilter.h>
#include <vtkLinearExtrusionFilter.h>
#include <vtkStripper.h>
#include <vtkAppendPolyData.h>
#include <vtkFeatureEdges.h>
#include <vtkPolyDataToImageStencil.h>
#include <vtkImageStencil.h>
#include <vtkImplicitPolyDataDistance.h>
#include <vtkImplicitBoolean.h>
#include <vtkDoubleArray.h>
#include <vtkVector.h>

// VTK Planes
#include <vtkPlane.h>
#include <vtkPlanes.h>
#include <vtkPlaneCollection.h>
#include <vtkImplicitModeller.h>
#include <vtkContourFilter.h>

// VTK Misc
#include <vtkAssembly.h>
#include <vtkProp3DCollection.h>
#include <vtkProperty.h>
#include <vtkContourTriangulator.h>

#include <utility>
#define DEG2RAD (3.14159265358979323846 / 180.0)
#include <vtkVertexGlyphFilter.h>
#include <vtkImplicitSelectionLoop.h>
#include <vtkBox.h>
#include "spdlog.h"
#include "vtkInteractorStyleTrackballCamera.h"



class GapBalProcessing : public QObject
{
    Q_OBJECT
public:
    explicit GapBalProcessing(QObject *parent = nullptr); //added by athiyaman - 10/07/25
    bool m_bAlreadyCut = false;
    bool plane_show = false;
    bool axis_show = false;
    bool point_show = false;

    bool m_bImplantVisible = true;



    double signedEpicondylarAngle;
    double signedPlateauAngle;
    QString epicondylarInterpretation;
    QString plateauInterpretation;

    bool NewRegesteration;
    int mode = 0;

    void StartingInitialdepth_check();
    ImplantPlanesLoader *m_objImplantplanesloader = nullptr;
    ImplantTransformers *m_objImplantplanesTransformer = nullptr;
    KinematicsGapBal *m_objKinematics = nullptr;


    std::vector<vtkSmartPointer<vtkActor>>m_ImplantActors;
    std::vector<vtkSmartPointer<vtkAssembly>>m_ImplantPlaneActors;


    enum ImplantType {
        IMPLANT_TYPE_1,
        IMPLANT_TYPE_2,
        IMPLANT_TYPE_3,
        IMPLANT_TYPE_4,
        IMPLANT_TYPE_5
    };

    struct LineSpec {
        double x1, y1, z1;
        double x2, y2, z2;
    };

    QVector<Point3D> femurPoints3D;
    QVector<Point3D> tibiaPoints3D;

    vtkSmartPointer<vtkSTLReader> m_tkaReaderFemur = vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSTLReader> m_tkaReaderTibia =vtkSmartPointer<vtkSTLReader>::New();

    vtkSmartPointer<vtkPolyDataMapper> m_femBoneMapper1 =vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_femBoneMapper2 =vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_femBoneMapper3 =vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_tibBoneMapper1 =vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_tibBoneMapper2 =vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_tibBoneMapper3 =vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkActor> m_femActor1 =vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_femActor2 =vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_femActor3 =vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_tibActor1 =vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_tibActor2 =vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_tibActor3 =vtkSmartPointer<vtkActor>::New();

    // VTK renderers and widgets
    vtkSmartPointer<vtkRenderer> renderer1 = vtkSmartPointer<vtkRenderer>::New();
    vtkSmartPointer<vtkRenderer> renderer2 = vtkSmartPointer<vtkRenderer>::New();
    vtkSmartPointer<vtkRenderer> renderer3 = vtkSmartPointer<vtkRenderer>::New();

    double varus_deg = 0;
    double varus_deg_tibia = 0;
    bool m_bool_changed;
    double medial_laxity = 0;
    double lateral_laxity = 0;
    double medial_laxity_flex = 0;
    double lateral_laxity_flex = 0;

    QString femur_varusvalgus_Type;
    QString tibia_varusvalgus_Type;

    double femurValgusVarus = 0;
    double femurInternalRotation = 0.0;
    double flexionExtension = 0.0;

    double lateralDistalResectionDepth = 0.0;
    double medialDistalResectionDepth = 0.0;
    double lateralPosteriorResectionDepth = 0.0;
    double medialPosteriorResectionDepth = 0.0;

    double tibiaValgusVarus = 0.0;
    double tibiaInternalRotation = 0.0;
    double posteriorSlope = 0.0;

    double lateralProximalResectionDepth = 0.0;
    double medialProximalResectionDepth = 0.0;
	//doubt
    double lateralProximalResectionDepth_flex = 0.0;
    double medialProximalResectionDepth_flex = 0.0;

    double total_left_label = 0;
    double total_right_label = 0;
    double total_left_label1 = 0;
    double total_right_label1 = 0;

    double varusValgusResection = 0.0;
    double flexionExtensionResction = 0.0;
    double pslopeResection = 0.0;
    double internalexternalResection = 0.0;
	     double internalexternalResection_tibia = 0.0;
    double tibiavarusValgusResection=0.0;


    vtkSmartPointer<vtkMatrix4x4> m_vtktibiaEx = vtkSmartPointer<vtkMatrix4x4>::New();
    vtkSmartPointer<vtkMatrix4x4> m_vtktibiaFlex = vtkSmartPointer<vtkMatrix4x4>::New();
    vtkSmartPointer<vtkMatrix4x4> m_vtkfemurEx = vtkSmartPointer<vtkMatrix4x4>::New();
    vtkSmartPointer<vtkMatrix4x4> m_vtktibiaDummy = vtkSmartPointer<vtkMatrix4x4>::New();

    Eigen::Matrix4d m_MatrixTibiaEx=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d m_MatrixTibiaFlex=  Eigen::Matrix4d::Identity();

    Eigen::Matrix4d tibiaEx=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d tibiaFlex=  Eigen::Matrix4d::Identity();

    void ImplantcreationAndLoading();
    vtkSmartPointer<vtkTransform> combinedTransform = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransform> combinedTransformt1 = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransform> combinedTransformt2 = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransform> dummy1 = vtkSmartPointer<vtkTransform>::New();

    vtkSmartPointer<vtkTransform> femur_final = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransform> tibia_final = vtkSmartPointer<vtkTransform>::New();

    bool firsttime = true;

    vtkSmartPointer<vtkPlaneSource> CreatePlaneSourceFromPolyData(vtkSmartPointer<vtkPolyData> polyData);
    void calculateResDepthFem(vtkPolyData* pos, vtkPolyData* dis, bool isFlex);
    void calculateResDepthTib(vtkPolyData* prox, bool isFlex);

    void drawPlanningPlanes();

    FemurPlanes m_femurPlanes1;
    FemurPlanes m_femurPlanes2;
    FemurPlanes m_femurPlanes3;

    vtkMatrix4x4* m_femurPlanes1_initMatrix = vtkMatrix4x4::New();
    vtkMatrix4x4* m_femurPlanes2_initMatrix = vtkMatrix4x4::New();
    vtkMatrix4x4* m_femurPlanes3_initMatrix = vtkMatrix4x4::New();

    vtkNew<vtkPolyDataMapper> mapper1;
    vtkNew<vtkPolyDataMapper> mapper2;
    vtkNew<vtkPolyDataMapper> mapper3;

    vtkSmartPointer<vtkActor> m_femurPlaneActor1=  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_femurPlaneActor2=  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_femurPlaneActor3 =  vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkPolyData> m_tibiaPlane1 = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> m_tibiaPlane2 = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> m_tibiaPlane3 =  vtkSmartPointer<vtkPolyData>::New();

    vtkMatrix4x4* m_tibiaPlane1_initMatrix = vtkMatrix4x4::New();
    vtkMatrix4x4* m_tibiaPlane2_initMatrix = vtkMatrix4x4::New();
    vtkMatrix4x4* m_tibiaPlane3_initMatrix = vtkMatrix4x4::New();

    vtkNew<vtkPolyDataMapper> mapper1t;
    vtkNew<vtkPolyDataMapper> mapper2t;
    vtkNew<vtkPolyDataMapper> mapper3t;

    vtkNew<vtkActor> m_tibiaPlaneActor1;
    vtkNew<vtkActor> m_tibiaPlaneActor2;
    vtkNew<vtkActor> m_tibiaPlaneActor3;


    vtkSmartPointer<vtkPolyData> cutFemur (FemurPlanes planes, vtkPolyData* fullbone, vtkTransform* transform, int id);
    vtkSmartPointer<vtkPlane> CreatePlaneFromPolyData(vtkSmartPointer<vtkPolyData> planePolyData);

    vtkSmartPointer<vtkMatrix4x4> finalMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    vtkSmartPointer<vtkMatrix4x4> finalMatrix1 = vtkSmartPointer<vtkMatrix4x4>::New();
    vtkSmartPointer<vtkMatrix4x4> finalMatrix2 = vtkSmartPointer<vtkMatrix4x4>::New();

    void updateFemurCut();
    void initialise();

    void PlaneMovement(QString button_name ,  int unique_id);
    void storePlaneParameters();
    void findPlaneOriginsInit();

    void TransformLandmarks(const double landmarks_implant[16][3], vtkMatrix4x4* femurMatrix,vtkMatrix4x4* tibiaMatrix, double final_transformed[16][3]);
    vtkSmartPointer<vtkActor> CreateLineSource(double point1[3], double point2[3]);

    vtkSmartPointer<vtkActor> clipBoneWithPlanes(const std::vector<vtkSmartPointer<vtkPlaneSource>>& planes);
    //    static QString outputData;


    // --- Landmark Definitions using femurPoints3D ---
    double hipCenter  [3]    ;
    double femurKneeCenter [3];
    double medEpicondyle  [3] ;
    double latEpicondyle [3] ;

    int fInc = 0;
    int tInc = 0;
    int pInc = 0;

    void transformLandmarks_flexion(const double landmarks[][3], size_t size, vtkSmartPointer<vtkTransform> transform, double transformed[][3]);


    int m_iselectedMode = 0;
    int status_of_implant = 0;

    QVector<WorldLandmarkPoint> m_worldlandmarkPointsFemurSpace;
    QVector<WorldLandmarkPoint> m_worldlandmarkPointsTibiaSpace;

    Eigen::Matrix4d trasnformationmatrix_point_femur=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d trasnformationmatrix_point_tibia=  Eigen::Matrix4d::Identity();

    Eigen::Matrix4d dummy=  Eigen::Matrix4d::Identity();
    void sendPlanesToResection();


    void Render1CameraView();
    void Render2CameraView();
    void Render3CameraView();

    vtkSmartPointer<vtkPolyData> femheadPolydata = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkClipPolyData> femurRemainingClipper = vtkSmartPointer<vtkClipPolyData>::New();

    vtkSmartPointer<vtkPolyDataMapper> femRem1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> femremA1 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkPolyDataMapper> femRem2 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> femremA2 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkPolyDataMapper> femRem3 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> femremA3 = vtkSmartPointer<vtkActor>::New();


    //aamir new for cordinate system
    vtkSmartPointer<vtkMatrix4x4> BuildAnatomicalBasis(const QVector3D& origin,
                                                       const QVector3D& mechanicalAxis,
                                                       const QVector3D& epicondylarAxis);

    void TranslateAlongAnatomicalAxes(vtkSmartPointer<vtkTransform> transform,
                                      vtkSmartPointer<vtkMatrix4x4> anatomicalMatrix,
                                      double xStep, double yStep, double zStep);

    bool cut_status;


private:


    vtkSmartPointer<vtkActor> m_surfaceGlyphActorT1 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorT2 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorT3 = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkActor> m_surfaceGlyphActorF1 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorF2 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_surfaceGlyphActorF3 = vtkSmartPointer<vtkActor>::New();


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



signals:

    void signalCaptureboolchange();
    void messageSent(const QString &message);
    void resectionDepthsUpdated();

    void set_text_gapinterface(  double  varus_deg,double varus_deg_tibia, double medial_laxity, double lateral_laxity
                                 , double medial_laxity_flex, double lateral_laxity_flex , double femur_rot , double tibia_rot , QString femur_varusvalgus_Type , QString tibia_varusvalgus_Type, QString epicondylarInterpretation, QString plateauInterpretation );

    void set_resectiondepths(  double  varus_deg,double varus_deg_tibia, double medial_laxity, double lateral_laxity
                               , double medial_laxity_flex, double lateral_laxity_flex , double femur_rot , double tibia_rot );



    void sendPlaneParameters(const Eigen::Vector3d &distalFemurOrigin, const Eigen::Vector3d &
                             distalFemurPoint1, const Eigen::Vector3d &distalFemurPoint2, const Eigen::Vector3d &
                             proximalTibiaOrigin, const Eigen::Vector3d &proximalTibiaPoint1, const Eigen::Vector3d &
                             proximalTibiaPoint2, const Eigen::Vector3d &posteriorFemurOrigin, const Eigen::Vector3d &
                             posteriorFemurPoint1, const Eigen::Vector3d &posteriorFemurPoint2);
    void sendResectionDepths(const double &femurMedialDistalResDepth, const double &
                             femurLateralDistalResDepth, const double &tibiaMedialResDepth, const double &
                             tibiaLateralResDepth, const double &femurMedialPosteriorResDepth, const double &
                             femurLateralPosteriorResDepth, const double &varusValgusResVal, const double &
                             flexionExtensionResVal, const double &internalExternalResVal, const double &pSlopeResVal);


    void signalPlanesforBoneCut(  double ant_origin[3],double ant_point1[3],double ant_point2[3],
    double antC_origin[3],double antC_point1[3],double antC_point2[3],
    double postC_origin[3],double postC_point1[3],double postC_point2[3],
    double dist_origin[3],double dist_point1[3],double dist_point2[3],
    double post_origin[3], double post_point1[3],double post_point2[3],
    double tib_origin[3],double tib_point1[3],double tib_point2[3] );

    void signalResDepths(double medialDistalResectionDepth, double lateralDistalResectionDepth,double medialPosteriorResectionDepth,double lateralPosteriorResectionDepth,
                         double medialProximalResectionDepth,double lateralProximalResectionDepth);

	    //added by athiyaman - 18/07/25
    void signalFemResDepVal( double medialPosteriorResectionDepth, double lateralPosteriorResectionDepth,double medialDistalResectionDepth,double lateralDistalResectionDepth);
    void signalTibResDepVal(double medialProximalResectionDepth, double lateralProximalResectionDepth);
							   

public slots:
    void sendMessage(const QString &message) {
        emit messageSent(message);
    }

    void slotGapBalModeSelection(int index);//whether flexion/extension is selected
    void ReadingAnnotationsAndInitializing(QString xmlname);

    void slotFromUiCut(int index_cut);
//    void current_mode(QString index);

    void slotImagelessSTLpathFemur(QString);
    void slotImagelessSTLpathTibia(QString);

    void slotImageBasedSTLPath(QString fem, QString tib);
    //santhoshi

//    void onFemurResectionPlanesReady(vtkSmartPointer<vtkActor> medialPost,
//                                                  vtkSmartPointer<vtkActor> lateralPost,
//                                                  vtkSmartPointer<vtkActor> medialDistal,
//                                                  vtkSmartPointer<vtkActor> lateralDistal);


   void showImplant(bool);
   void showAxis(bool);
   void showCut(bool);
   void showPoint(bool);

   void  slotclipsliceno(int femslice, int tibslice, int femhip, int tibankle);
   void  slotpatientChkboxSelected(QString patselected);
   void resetAllTransforms();

   void slotPatchPolydata(QString A, vtkPolyData *P);




private:


   vtkSmartPointer<vtkPolyData> patchPolydataFemur = vtkSmartPointer<vtkPolyData>::New();
   vtkSmartPointer<vtkPolyData> patchPolydataTibia = vtkSmartPointer<vtkPolyData>::New();


    vtkSmartPointer<vtkAssembly> m_regPtActorAssembly1 = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> m_regPtActorAssembly2 = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> m_regPtActorAssembly3 = vtkSmartPointer<vtkAssembly>::New();

    vtkSmartPointer<vtkAssembly> femurAssembly_lineactorsExt = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> tibiaAssembly_lineactorsExt = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> femurAssembly_lineactorsFlex = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> tibiaAssembly_lineactorsFlex = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> femurAssembly_lineactorsExt2 = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> tibiaAssembly_lineactorsExt2 = vtkSmartPointer<vtkAssembly>::New();

    vtkSmartPointer<vtkTransformPolyDataFilter> femTransPolydata = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    vtkSmartPointer<vtkTransformPolyDataFilter> tibTransPolydata = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    vtkSmartPointer<vtkTransformPolyDataFilter> tibTransPolydata2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();

    vtkSmartPointer<vtkActor> femur_cutactor1 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> femur_cutactor2 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> femur_cutactor3 = vtkSmartPointer<vtkActor>::New();


    vtkSmartPointer<vtkActor> tibia_cutactor1 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> tibia_cutactor2 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> tibia_cutactor3 = vtkSmartPointer<vtkActor>::New();


    double dist_origin[3], dist_point1[3], dist_point2[3];
    double post_origin[3], post_point1[3], post_point2[3];
    double ant_origin[3], ant_point1[3], ant_point2[3];
    double antC_origin[3], antC_point1[3], antC_point2[3];
    double postC_origin[3], postC_point1[3], postC_point2[3];
    double tib_origin[3], tib_point1[3], tib_point2[3];


    void PlotLandmarks(double landmarks_Ex[16][3], double landmarks_Flex[16][3]);

vtkSmartPointer<vtkPolyData> cutTibia(vtkPolyData* plane, vtkPolyData *fullbone, vtkTransform *transform);
    void loadBones(QString fem, int id);

    QString femur_imageless_stl;
    QString tibia_imageless_stl;
    QString femur_imagebased_stl;
    QString tibia_imagebased_stl;

//    QString whichMode = "Image";
    QString m_qstratientselected;

    double landmarks_Ex[14][3];
    double landmarks_Flex[14][3];

    QVector<Point3D> convertFemurWorldToPoint3D(const QVector<WorldLandmarkPoint> &landmarkPoints);
    QVector<Point3D> convertTibiaWorldToPoint3D(const QVector<WorldLandmarkPoint> &landmarkPoints);

    void applyTransformationToPoints(const QVector<Point3D> &femurPoints, const Eigen::Matrix4d& FemurtransformMatrix ,
                                     const QVector<Point3D> &tibiaPoints, const Eigen::Matrix4d& TibiatransformMatrix, int mode);

    std::vector<vtkSmartPointer<vtkPlaneSource>> GeneratePlaneSourcesFromStorage();


    //    //rotations
    void CalculateExternalInternalRotation( double flexed_landmarks[16][3] );

    double signedAngle(const Eigen::Vector3d& v1, const Eigen::Vector3d& v2, const Eigen::Vector3d& refNormal);





    int femsliceno=0, tibsliceno=0, femurhipno=0, tibankleno=0;

    // Function to create actor from 3D point array
    vtkSmartPointer<vtkActor> createActorFromPoints (double landmarks[16][3]) {
        auto points = vtkSmartPointer<vtkPoints>::New();
        for (int i = 0; i < 16; ++i)
            points->InsertNextPoint(landmarks[i]);

        auto polyData = vtkSmartPointer<vtkPolyData>::New();
        polyData->SetPoints(points);

        auto glyphFilter = vtkSmartPointer<vtkVertexGlyphFilter>::New();
        glyphFilter->SetInputData(polyData);
        glyphFilter->Update();

        auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper->SetInputConnection(glyphFilter->GetOutputPort());

        auto actor = vtkSmartPointer<vtkActor>::New();
        actor->SetMapper(mapper);
        actor->GetProperty()->SetColor(1,0,0);
        actor->GetProperty()->SetPointSize(8);

        return actor;
    };



QString vtkMatrixToQString(vtkMatrix4x4* matrix)
{
    QString output;
    for (int i = 0; i < 4; ++i) {
        output += QString("%1 %2 %3 %4\n")
                      .arg(matrix->GetElement(i, 0), 0, 'f', 3)
                      .arg(matrix->GetElement(i, 1), 0, 'f', 3)
                      .arg(matrix->GetElement(i, 2), 0, 'f', 3)
                      .arg(matrix->GetElement(i, 3), 0, 'f', 3);
    }
    return output;
}

};



#endif // GAPBALPROCESSING_H
