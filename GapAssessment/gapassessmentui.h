#ifndef GAPASSESSMENTUI_H
#define GAPASSESSMENTUI_H
#define _USE_MATH_DEFINES  // Make sure to define this before including cmath
#include <QObject>
#include <QHBoxLayout>
#include <QWidget>
#include <QLabel>
#include "AppCommon/spdlog/spdlog.h"
#include "AppCommon/vtkincludes.h"
#include <vtkStructuredGrid.h>
#include <vtkRegularPolygonSource.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkStructuredGridGeometryFilter.h>
#include <QDebug>
#include <vtkCellLocator.h>
#include <vtkCellData.h>
#include <vtkDoubleArray.h>
#include <vtkLine.h>
#include <vtkTubeFilter.h>
#include <vtkArcSource.h>
#include <cmath>
#include <vtkQuad.h>
#include <vtkUnstructuredGrid.h>
#include <QDir>
#include <vtkTransformPolyDataFilter.h>
#include <QVTKOpenGLNativeWidget.h>
#include "GapAssessment/bonetracking.h"
#include <QDomDocument>
#include <vtkFloatArray.h>
#include "spdlog.h"


class GapAssessmentUI : public QWidget
{
    Q_OBJECT
public:
    explicit GapAssessmentUI(QWidget *parent = nullptr);

    QVTKOpenGLWidget *m_qvtkBoneTrackingWidget;

    BoneTracking *m_objBoneTracking;
    QHBoxLayout *qhblWigHold;

    QTimer *startRenderingTimerGA_UI;
    void LoadBoneSTl();


    bool m_bool_changed = false;
    double m_varus_deg = 0;
    double m_varus_deg_corrected = 0;
    double m_flexion_angle = 0.0;
    double m_flexion_angle_corrected = 0.0;
    double m_medial_laxity = 0;
    double m_lateral_laxity = 0;
    double m_medial_laxity_flex = 0;
    double m_lateral_laxity_flex = 0;

    double m_medial_laxity_final = 0;
    double m_lateral_laxity_final = 0;
    double m_medial_laxity_flex_final = 0;
    double m_lateral_laxity_flex_final = 0;



    vtkSmartPointer<vtkMatrix4x4> tibiaBoneOrientationMatrix = vtkSmartPointer<vtkMatrix4x4>::New();

    Eigen::Matrix4d tibiaFlexion = Eigen::Matrix4d::Identity();
    Eigen::Matrix4d tibiaExtension = Eigen::Matrix4d::Identity();
    Eigen::Matrix4d femurFlexion = Eigen::Matrix4d::Identity();
    Eigen::Matrix4d femurExtension = Eigen::Matrix4d::Identity();

    QString m_direc_femur /*= QDir::currentPath() + "/BoneModel/FemurModel.stl"*/;
    QString m_direc_tibia /*= QDir::currentPath() + "/BoneModel/TibiaModel.stl"*/;

    //left side stllayout  and labels
    QGridLayout *m_qglLeftGrid;
    QLabel *m_qlabelM;
    QLabel *m_qlabelL;
    QLabel *m_qlabelMVal;
    QLabel *m_qlabelLVal;
    QLabel *m_qlabelMLaxity;
    QLabel *m_qlabelLLaxity;
    QLabel *m_qlabelMGreenRect;
    QLabel *m_qlabelLGreenRect;
    QLabel *m_qlVarValL;
    QLabel *m_qlVarValLVal;
    QLabel *m_qlVarValRes;
    QLabel *m_qlVarValResVal;


    //Graph Layout and labels
    QVBoxLayout *m_qvbgraphLayout;
    QHBoxLayout *m_qhbsecondLayout;
    QGridLayout *m_qglGraphGrid;
    QLabel *m_qlabelExtGraph;
    QLabel *m_qlabelFlexGraph;
    QLabel *m_qlabelExtGraphVal;
    QLabel *m_qlabelFlexGraphVal;

    QLabel *m_qlabelAngle;
    QLabel *m_qlabelAngleVal;
    QVTKOpenGLWidget *m_qvtkgraphWidget;

    //Bottomright Layout
    QLabel *m_qlabelBoneImgLeft;
    QLabel *m_qlabelBoneImgRight;
    QLabel *m_qlabelNativeDef;
    QLabel *m_qlabelCorrectedDef;
    QLabel *m_qlabelVarusLeft;
    QLabel *m_qlabelAngleLeft;
    QLabel *m_qlabelVarusLeftVal;
    QLabel *m_qlabelAngleLeftVal;
    QLabel *m_qlabelVarusRight;
    QLabel *m_qlabelAngleRight;
    QLabel *m_qlabelVarusRightVal;
    QLabel *m_qlabelAngleRightVal;
    QLabel *m_qlabelFlexionLax;
    QLabel *m_qlabelExtensionLax;
    QLabel *m_qlabelMedialLeft;
    QLabel *m_qlabelLateralLeft;
    QLabel *m_qlabelMedialLeftVal;
    QLabel *m_qlabelLateralLeftVal;
    QLabel *m_qlabelMedialRight;
    QLabel *m_qlabelLateralRight;
    QLabel *m_qlabelMedialRightVal;
    QLabel *m_qlabelLateralRightVal;

    QGridLayout *m_qglRightBottom;

    //added by athiyaman - 18/07/25
    //    double m_resection_femur_medial_distal ;
    //    double m_resection_femur_lateral_distal ;
    //    double m_resection_femur_medial_posterior ;
    //    double m_resection_femur_lateral_posterior ;
    //    double m_resection_tibia_medial ;
    //    double m_resection_tibia_lateral ;
    void writeData();
    QString patientID;


public slots:
    void slotTrackTibiaBone(Eigen::Matrix4d tib_tfMat);
    void updateRender()
    {
        m_pvtkRenderer->GetRenderWindow()->Render();
    }

    void colorROMgrid(double A);
    void slotVarusValgusAngle(double angle, std::string type);
    void slotItemSelected(int currentItem);
    void slotLaxity(double med, double lat);
    void onCaptureClickedInitialGap();
    void onCaptureClickedFinalGap();
    void slotItemSelectedFinal(int currentItem);

    void resetUI();

    void slotHideTable();
    void slotShowTable();

    void slotSelKnee(const QString qstrSelKnee);
    void oncaptureboolchange();

    //added by athiyaman - 18/07/25
    void slotPID(QString );
    //   void slotFemResDepVal(
    //     double femurMedDist,
    //     double femurLatDist,
    //     double femurMedPost,
    //     double femurLatPost);
    //   void slotTibResDepVal(
    //     double tibiaMedDist,
    //     double tibiaLatDist);

signals:

    void resetTransformsinBalancing();

    void signalCaptureFinalGap();//anagha
    void signalSaveFinalDetails(QStringList qstrlistFinalDetails);


private:
    Eigen::Matrix4d alignSTLtib = Eigen::Matrix4d::Identity();


    void DrawROMUI();
    void drawROMoutline();

    long long numberOfCells;

    int m_currentItem = 0;
    int m_currentItemFinal = 0;
    double m_flexExtCurrentVal = 0;
    double m_varValCurrentVal = 0;
    QString m_varValCurrentType;



    double scaleFactor = 0.03;  // Adjust this to make the STL smaller

    vtkSmartPointer<vtkActor> fillActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> outlineActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkStructuredGrid> romGrid = vtkSmartPointer<vtkStructuredGrid>::New();
    vtkSmartPointer<vtkPolyDataMapper> ROMmapper = vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkRenderer> m_pvtkRenderer= vtkSmartPointer<vtkRenderer>::New();
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_pvtkRenderWin= vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    vtkSmartPointer<vtkRenderWindowInteractor> iren= vtkSmartPointer<vtkRenderWindowInteractor>::New();;
    vtkSmartPointer<vtkCellLocator> cellLocator = vtkSmartPointer<vtkCellLocator>::New();
    vtkNew<vtkLookupTable> lut;
    vtkNew<vtkDoubleArray> cellValues;



    vtkSmartPointer<vtkSTLReader> m_vtkstlReaderFemur = vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkSTLReader> m_vtkstlReaderTibia =vtkSmartPointer<vtkSTLReader>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_vtkmapperfemur =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> m_vtkmappertibia =  vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> m_vtkfemurActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_vtktibiaActor = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> m_vtksmoothFilterFemur = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> m_vtksmoothFilterTibia = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();

    double maxAngle = 0.0;
    double minAngle = 180.0;

    double m_medLaxity;
    double m_latLaxity;

    std::shared_ptr<spdlog::logger> eventlogger= spdlog::get("Event_logger");//mehnaz


    void WriteMatrixToFile(const vtkSmartPointer<vtkMatrix4x4>& matrix, const std::string& matrixName)
    {
        std::ofstream outFile("matrices.txt");

        outFile << matrixName << ":\n";
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                outFile << matrix->GetElement(i, j) << " ";
            }
            outFile << "\n";
        }
        outFile << "\n";
    }



};

#endif // GAPASSESSMENTUI_H
