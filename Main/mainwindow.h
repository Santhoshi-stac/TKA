#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QDockWidget>
#include <QAction>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPointer>
#include <QAction>
#include <QMenuBar>
#include <QTabWidget>

#include "PDM/PatientRegistration/patientreginterface.h"
#include "Annotation/annotationinterface.h"
#include "Planning/planninginterface.h"
#include "Planning/bonesize.h"
#include "Registration/reginterfaceclass.h"
#include "Registration/reginterfaceimgless.h"
#include "AtracsysAPI/registerdatacollected.h"
#include "AtracsysAPI/cameradata.h"
#include "DataStorage/commondataclass.h"
#include "Imageless/CommonDataStorage.h"
#include "Config/settings.h"
#include "TaskTracker/tasktracker.h"
#include "AppCommon/toolwindowui.h" //added by mehnaz
#include "Resection/resectioninterface.h"
#include "GapBalancing/gapbalinterface.h" //anagha
#include "GapAssessment/GapAssessmentInterface.h"
#include "Login/logininterface.h"
#include <QMediaPlayer>
#include <qaudiooutput.h>
#include <QUrl>

//added by parvathy
//generation of logfile
#include <spdlog.h>
#include <fmt/fmt.h>
#include <sinks/basic_file_sink.h>
#include <sinks/wincolor_sink.h>
#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_INFO
#include <sinks/daily_file_sink.h>
#include <sinks/rotating_file_sink.h>
#include <QFile>
#include <QXmlStreamReader>
#include <QDebug>
#include <QSpacerItem>
#include <QFrame>
#include <AtracsysAPI/camipconfig.h>
#include "Imageless/ConfigDialog.h"
#include "Registration/RMSEWorker.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();

    //create class objects
    PatientRegInterface *m_objPatientDBM;
    AnnotationInterface *m_objAnnotation;
    PlanningInterface *m_objPlanning; //divya added
    RegInterfaceClass* m_objReg;
    ResectionInterface *m_objResection;
    GapBalInterface *m_objGapBal;
    GapAssessmentInterface* m_objGapAssmt;
    RegInterfaceImgless* m_objRegImgless;
    RMSEWorker* m_objRMSEWorker;

    camIPConfig *m_objCamIPConfig;
    boneSize *m_objBoneSize;
    CommonDataClass *m_objCommonDataClass;
    settings *m_objSettings;
    TaskTracker *m_objTasktracker;
    toolwindowui* toolwindow; //mehnaz added
    LoginInterface* m_objLogin; //anagha

    bool m_firstClick = true;
    QString femurImagelessSTL;
    QString tibiaTimagelessSTL;

				    double m_lastRMSE; //santhoshi
                    QMediaPlayer *player;

   int m_minimumRequiredFrames =0;
   int m_maximumHipPoints=0;
   double m_minimumHipError=0.0;
   double m_distanceThreshold=0.0 ;
   double m_neighbourhoodRadius =0.0;
   double m_minPts =0.0;


private slots:
    void UpdateDateTime();
    void OnScreenshotClicked();
    void OnSettingsClicked();
    void OnHelpClicked();
    void OnExitClicked();
    void onRegistrationButtonClicked(); //rupika
    void getLoadedDicomPath(const QString& qstrDcmFull, const QString& qstrDcmFemur, const QString qstrDcmTibia, const QString m_qsselknee);
    void getLoadedStlPath(/*const QString& qstrStlFull,*/ const QString& qstrStlFemur, const QString qstrStlTibia);
    void selectedAnnotationTab(int index);
    void selectedRegistrationTab(int index);
    void changeFiducialsTool(int index);
    void switchMode(const QString& qstrImageMode);
    void onResectionClicked();
    void onGapBalancingButtonClicked();

    void isVerSelected(bool status, QString anatomy, int tableitem); //anagha

    void enableReg_Cdvr(bool status);
    void displayPatDetails(QStringList qstrlistpat);//anagha 10-09-2025
    void slotSelKnee(const QString qstrSelKnee);//10-09-2025
void exitApplication();

public slots:
    void annotationtabselectionslot();
    void planningstlpathslot();
    void slotRegInstruction(int windowID, int landmarkID, QString anatomy, bool status);
    void slotResInstruction(QString anatomy, bool isGapBalDone, bool isVerifyClicked, bool status);
    void CheckpointInstruction(double rmse); //santhoshi
    void slotResAnatomy(QString a);

    void onInitGapButtonClicked();
    void slotSelectedAnatomy( QString anatomy);
    //void slotSendCheckpointreq(QString serverIP, int serverPort, int toolId, int femurRef);
        void slotSendCheckpointreq(QString serverIP, int serverPort, int toolId, int femurRef, QString type);

	void slotPointCollectreq(QString currentUrl, QString m_anatomy);
    void slotCollectLine(QString url, QString anatomy);
    void slotPointTransform(QVector<ImageLandmarkPoint> imageLandmarkPointsFemur,  QVector<WorldLandmarkPoint> worldlandmarkPointsFemur, QString m_anatomy);

    void slotImagelessSTLpathFemur(QString);
    void slotImagelessSTLpathTibia(QString);

    void slotAnnotInstruction(bool status); //anuvinda
    void slotStartRMSE(vtkSmartPointer<vtkPolyData> polyData, QString anatomy);

    void slotHipCollect(int id);
    void slotToolSettingsSave(QStringList toolSettings);
    void slotCameraSettingsSave(QStringList cameraSettings);

    void getButtonEnableStatus(bool status);//enable buttons if all criteria met in patient page
    void onResectionVerifyClicked(int bonetype);

    void OnLaserStatusClicked();
    void lasercallingfunction();
    void slotNewPatient();
    void CameraPopup();
    void CloseCameraPopup();
    void readValuesfromStruct();

signals:
    void signalDicomTest(const QString& qstrDcm,const QString& qstrDcmFull,const QString& qstrSelKnee);
    void signalStlPaths(/*const QString& qstrStl*/ const QString& qstrFemurStl, const QString& qstrTibiaStl);
    void signalInitialiseRestAPI();
    void signalFinalGapAssClicked();
    void signalInitalGapAssClicked();
    void gap_balancing_initialization();//syed
    void signalregmode(QString imagemode);
    void signalWorkflowMode(QString m_qstrImageMode);
    void signalRegMode(QString m_qstrImageMode);
    void signalModeGapBal(QString m_qstrImageMode);
    void signalHideTable();
    void signalShowTable();
    void signalLoadResectedBone();
    void switchUI();
    void signalResetData();

private:
    QLabel* qlblUserName;
    QLabel* qlblUserID;
    QLabel* m_qlblPatName;
    QLabel* m_qlblPatID;
    QLabel* m_qlblPatAge;
    QLabel* m_qlblPatGender;
    QLabel* m_qlblPatKneeSel;

 QMessageBox* cameraErrorBox = nullptr;
    bool cameraErrorAcknowledged = false;

    bool isCamIPSet = false;
    bool isToolIPSet = false;
    QString m_serverIP;
    int m_serverPort;
    int m_femurRef;
    int m_tibiaRef;
    int m_toolID;
    int m_toolFiducialNos;
    int m_FRefFiducialNos;
    int m_TRefFiducialNos;

    void Initialization();
    //generate log file
    void apply_logging_configuration(const QString& filePath); //added by parvathy
    void setLandmarkPoints();
    void checkAndResetGapBalancing();
    void changeEvent(QEvent *event); //anagha

    //htic
    void handleMessage(const QString &message);
    void removeMessage(const QString &message);
    int hip_onlyonce = 0;
    bool isRegistrationDone = true;

    QVector<WorldLandmarkPoint> worldlandmarkPointsFemur;
    QVector<WorldLandmarkPoint> worldlandmarkPointsTibia;
    QVector<ImageLandmarkPoint> imageLandmarkPointsFemur;
    QVector<ImageLandmarkPoint> imageLandmarkPointsTibia;

    bool resectClickedOnce = true;

    QString m_qstrLoadedDcm;     //dicom path
    QString m_qstrLoadedStl;      //sel path
    QString m_qstrSelKnee;  //Selected knee //parvathy

    QString m_qstrFemurDcm;
    QString m_qstrTibiaDcm;

    QString m_qstrFemurStl;
    QString m_qstrTibiaStl;

    QStackedWidget* m_qswMainWidget;
    QWidget* m_qwHeader;
    QPushButton* m_qpbPatient;
    QPushButton* m_qpbAnnotation;
    QPushButton* m_qpbPlanning;
    QPushButton* m_qpbRegistration;
    QPushButton* m_qpbInitialGapAssmnt;
    QPushButton* m_qpbGapBalancing;
    QPushButton* m_qpbResection;
    QPushButton* m_qpbFinalGapAssmnt;

    //bottom panel
    QLabel* m_qlblTime;
    QLabel* m_qlblDate;
    QLabel* qlblMessage ;
    QPushButton* m_qpbLaserStatus;
    QPushButton* m_qpbScreenshot;
    QPushButton* m_qpbSettings;
    QPushButton* m_qpbHelp;
    QPushButton* m_qpbExit;

    int m_annotTabIndex = 0;
    int m_regTabIndex = 0;
    QString m_qstrImageMode = "0"; //0 : image-based ; 1 : image-less

    QString m_previousPatientId = "";
    QString m_lastGapBalancingPatientId = "";
    bool m_GapBlancingInitialzedImageless =false;
    bool m_blEnableImgless = 0;

    bool m_blVerStatus = false;
    QString m_qstrVerAnatomy;
    bool newPatient;



};

#endif // MAINWINDOW_H
