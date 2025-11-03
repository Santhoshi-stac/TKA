#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    //    setAttribute(Qt::WA_NativeWindow, false);
    Initialization();

    _putenv("MCR_CACHE_ROOT=C:\\Temp\\mcr_cache");
    std::string newPath = "PATH=C:\\Program Files\\MATLAB\\MATLAB Runtime\\R2024a\\bin\\win64;"
            + std::string(getenv("PATH"));
    _putenv(newPath.c_str());

}

MainWindow::~MainWindow()
{
    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->boneTracking = false;
}

void MainWindow::Initialization()
{
    //log
    apply_logging_configuration(QDir::currentPath()+"/LogSettings/config.xml");
    SPDLOG_INFO("Initialization");

    m_objCommonDataClass= new CommonDataClass;
    m_objTasktracker = new TaskTracker;
    m_objPatientDBM = new PatientRegInterface;
    m_objSettings = new settings;
    m_objAnnotation= new AnnotationInterface;
    m_objBoneSize= new boneSize;
    m_objPlanning = new PlanningInterface;
    m_objReg = new RegInterfaceClass;
    m_objCamIPConfig = new camIPConfig;
    m_objGapBal = new GapBalInterface;
    m_objResection = new ResectionInterface;
    m_objRMSEWorker = new RMSEWorker;
    m_objGapAssmt = new GapAssessmentInterface;
    m_objRegImgless = new RegInterfaceImgless;
    toolwindow = new toolwindowui; //mehnaz added
    m_objLogin = new LoginInterface;

    //--------------------getting camera and tool datas from database-------------------------------//
    //Bhavya
    DatabaseClass::getInstance();

    SPDLOG_INFO("Getting camera and tool datas from database");
    connect(m_objCommonDataClass->m_objDatabaseclass, &DatabaseClass::signalCameraDatafromDB,
            m_objCamIPConfig, &camIPConfig::onCameraDataReceivedfromDB);
    emit m_objCommonDataClass->m_objDatabaseclass->signalCameraDatafromDB(m_objCommonDataClass->m_objDatabaseclass->cameraData);

    connect(m_objCommonDataClass->m_objDatabaseclass, &DatabaseClass::signalToolDatafromDB,
            m_objCamIPConfig, &camIPConfig::onToolDataReceivedfromDB);
    emit m_objCommonDataClass->m_objDatabaseclass->signalToolDatafromDB(m_objCommonDataClass->m_objDatabaseclass->toolData);
    //----------------------------------------------------------



    //------------- moved  to switch mode function-------------//
    //    // --- calling ip config file --- // rupika 26-12-2024
    m_objCamIPConfig->getIpAddressFromIni();
    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->serverIP = m_objCamIPConfig->m_serverIP;
    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->serverPort = m_objCamIPConfig->m_serverPort;
    m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected.femurRef = m_objCamIPConfig->m_femurRef;
    m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected.tibiaRef = m_objCamIPConfig->m_tibiaRef;
    m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected.toolID = m_objCamIPConfig->m_toolID;
    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->femurRef = m_objCamIPConfig->m_femurRef;
    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->tibiaRef = m_objCamIPConfig->m_tibiaRef;
    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->toolID = m_objCamIPConfig->m_toolID;
    m_objReg->m_objRegImplmt->serverIP = m_objCamIPConfig->m_serverIP;
    m_objReg->m_objRegImplmt->serverPort = m_objCamIPConfig->m_serverPort;
    m_objReg->m_objRegImplmt->toolId = m_objCamIPConfig->m_toolID;
    m_objReg->m_objRegImplmt->femurRef = m_objCamIPConfig->m_femurRef;
    m_objReg->m_objRegImplmt->tibiaRef = m_objCamIPConfig->m_tibiaRef;
    m_objReg->m_objRegImplmt->m_objHipCenterUI->serverIP = m_objCamIPConfig->m_serverIP;
    m_objReg->m_objRegImplmt->m_objHipCenterUI->serverPort = m_objCamIPConfig->m_serverPort;
    m_objReg->m_objRegImplmt->m_objHipCenterUI->m_objHipCenterApi->serverIP = m_objCamIPConfig->m_serverIP;
    m_objReg->m_objRegImplmt->m_objHipCenterUI->m_objHipCenterApi->serverPort = m_objCamIPConfig->m_serverPort;
    toolwindow->m_objfiducialsWindow->m_FrefFiducials = m_objCamIPConfig->m_FRefFiducialNos;
    toolwindow->m_objfiducialsWindow->m_TrefFiducials = m_objCamIPConfig->m_TRefFiducialNos;
    toolwindow->m_objfiducialsWindow->m_toolFiducials = m_objCamIPConfig->m_toolFiducialNos;

    //added for imageless
    //------------------------------------------------------------------
    m_objRegImgless->m_objRegImplmtImgless->serverIP = m_objCamIPConfig->m_serverIP;
    m_objRegImgless->m_objRegImplmtImgless->serverPort = m_objCamIPConfig->m_serverPort;
    m_objRegImgless->m_objRegImplmtImgless->toolId = m_objCamIPConfig->m_toolID;
    m_objRegImgless->m_objRegImplmtImgless->femurRef = m_objCamIPConfig->m_femurRef;
    m_objRegImgless->m_objRegImplmtImgless->tibiaRef = m_objCamIPConfig->m_tibiaRef;
    m_objRegImgless->m_objRegImplmtImgless->femurRef = m_objCamIPConfig->m_femurRef;
    toolwindow->m_objfiducialsWindow->m_FrefFiducials = m_objCamIPConfig->m_FRefFiducialNos;
    toolwindow->m_objfiducialsWindow->m_TrefFiducials = m_objCamIPConfig->m_TRefFiducialNos;
    toolwindow->m_objfiducialsWindow->m_toolFiducials = m_objCamIPConfig->m_toolFiducialNos;
    m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless->serverIP = m_objCamIPConfig->m_serverIP;
    m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless->serverPort = m_objCamIPConfig->m_serverPort;
    //------------------------------------------------------------------

    toolwindow->m_objfiducialsWindow->m_FrefFiducials = m_objCamIPConfig->m_FRefFiducialNos;
    toolwindow->m_objfiducialsWindow->m_TrefFiducials = m_objCamIPConfig->m_TRefFiducialNos;
    toolwindow->m_objfiducialsWindow->m_toolFiducials = m_objCamIPConfig->m_toolFiducialNos;


    player = new QMediaPlayer(this);
    player->setMedia(QUrl::fromLocalFile(QDir::currentPath() + "/audio/donemp3.mp3"));  // Or use a resource file






    toolwindow->qlblF->setVisible(true);
    toolwindow->qlblP->setVisible(true);
    toolwindow->qlblT->setVisible(false);
    toolwindow->qlblT->setObjectName("m_objlblF");
    toolwindow->qsliderF->setVisible(true);
    toolwindow->qsliderT->setVisible(false);
    toolwindow->qsliderTool->setVisible(true);

    m_objReg->m_objRegUI->qvblReg->addWidget(toolwindow,35);
    m_objRegImgless->m_objRegUIImgless->qvblReg->addWidget(toolwindow,35);//added

    toolwindow->m_objfiducialsWindow->drawQuadrantGraph();

    //------------------- Middle : stack widget ------------//
    m_qswMainWidget = new QStackedWidget;
    m_qswMainWidget->insertWidget(0,m_objPatientDBM );
    m_qswMainWidget->insertWidget(1,m_objAnnotation );
    m_qswMainWidget->insertWidget(2,m_objPlanning );
    m_qswMainWidget->insertWidget(3,m_objReg );
    m_qswMainWidget->insertWidget(4,m_objGapAssmt); //initial gap
    m_qswMainWidget->insertWidget(5,m_objGapBal ); //gap balancing
    m_qswMainWidget->insertWidget(6,m_objResection);//resection
    m_qswMainWidget->insertWidget(7,m_objRegImgless);
    m_qswMainWidget->insertWidget(8,m_objLogin);
    m_qswMainWidget->insertWidget(9,m_objLogin->m_objProductCat);

    m_qswMainWidget->setCurrentIndex(8); //8

    //------------------- Header : Logo + Buttons + doctor label------------//
    //logo 1 - cdac; logo2 - htic
    QLabel*   qlblLogo1 = new QLabel;
    QPixmap imgPixmapLogo1(":/icons/C-DAC 1.png");
    qlblLogo1->setPixmap(imgPixmapLogo1);
    qlblLogo1->setAlignment(Qt::AlignCenter);

    QLabel*   qlblLogo2 = new QLabel;
    QPixmap imgPixmapLogo2(":/icons/HTIC.png");
    qlblLogo2->setPixmap(imgPixmapLogo2);
    qlblLogo2->setAlignment(Qt::AlignCenter);

    m_qpbPatient = new QPushButton("PATIENT");
    m_qpbAnnotation = new QPushButton("ANNOTATION");
    m_qpbPlanning = new QPushButton("PLANNING");
    m_qpbRegistration = new QPushButton("REGISTRATION");
    m_qpbInitialGapAssmnt = new QPushButton("INITIAL GAP");
    m_qpbGapBalancing = new QPushButton("GAP BALANCING");
    m_qpbResection = new QPushButton("RESECTION");        //added 03-04-2025
    m_qpbFinalGapAssmnt = new QPushButton("FINAL GAP");

    qlblUserName = new QLabel;
    qlblUserName->setObjectName("usernamelbl");
    qlblUserName->setText("Dr. John Doe");
    qlblUserID = new QLabel;
    qlblUserID->setText("1234567890");
    qlblUserID->setObjectName("useridlbl");
    QVBoxLayout* qvblUser = new QVBoxLayout;
    ////    qvblUser->addWidget(qlblUserName,0,Qt::AlignBottom);
    ////    qvblUser->addWidget(qlblUserID,0,Qt::AlignTop);
    //    qvblUser->addWidget(qlblUserName,0,Qt::AlignVCenter);
    //    qvblUser->addWidget(qlblUserID,0,Qt::AlignVCenter);
    qvblUser->addWidget(qlblUserName);
    qvblUser->addWidget(qlblUserID);
    QLabel* qlblSpacer = new QLabel(" ");
    qvblUser->addWidget(qlblSpacer);

    m_qlblPatName = new QLabel;
    m_qlblPatID = new QLabel;
    m_qlblPatAge = new QLabel;
    m_qlblPatGender = new QLabel;
    m_qlblPatKneeSel = new QLabel;

    m_qlblPatName->setObjectName("usernamelbl");
    m_qlblPatName->setText("Pat Name");
    m_qlblPatID->setObjectName("usernamelbl");
    m_qlblPatID->setText("ID");
    m_qlblPatAge->setObjectName("usernamelbl");
    m_qlblPatAge->setText("Age");
    m_qlblPatGender->setObjectName("usernamelbl");
    m_qlblPatGender->setText("Gender");
    m_qlblPatKneeSel->setObjectName("usernamelbl");
    m_qlblPatKneeSel->setText("Op. side");

    m_qlblPatName->setFixedWidth(60);
    m_qlblPatID->setFixedWidth(60);
    m_qlblPatGender->setFixedWidth(60);
    m_qlblPatAge->setFixedWidth(60);







    QHBoxLayout* qhbl1Pat = new QHBoxLayout;
    qhbl1Pat->addWidget(m_qlblPatName,0,Qt::AlignLeft);
    qhbl1Pat->addWidget(m_qlblPatID,0,Qt::AlignRight);

    QHBoxLayout* qhbl2Pat = new QHBoxLayout;
    qhbl2Pat->addWidget(m_qlblPatAge,0,Qt::AlignLeft);
    qhbl2Pat->addWidget(m_qlblPatGender,0,Qt::AlignLeft);

    QHBoxLayout* qhbl3Pat = new QHBoxLayout;
    qhbl3Pat->addWidget(m_qlblPatKneeSel,0,Qt::AlignLeft);

    QVBoxLayout* qvblPat = new QVBoxLayout;
    qvblPat->addLayout(qhbl1Pat);
    qvblPat->addLayout(qhbl2Pat);
    qvblPat->addLayout(qhbl3Pat);




    m_qpbPatient->setObjectName("m_objheaderButtons");
    m_qpbAnnotation->setObjectName("m_objheaderButtons");
    m_qpbPlanning->setObjectName("m_objheaderButtons");
    m_qpbRegistration->setObjectName("m_objheaderButtons");
    m_qpbInitialGapAssmnt->setObjectName("m_objheaderButtons");
    m_qpbGapBalancing->setObjectName("m_objheaderButtons");
    m_qpbResection->setObjectName("m_objheaderButtons");
    m_qpbFinalGapAssmnt->setObjectName("m_objheaderButtons");

    QHBoxLayout * qhblTopButtons = new QHBoxLayout;
    qhblTopButtons->addWidget(qlblLogo1,0);
    qhblTopButtons->addWidget(qlblLogo2,1);
    qhblTopButtons->addSpacing(90);
    //qhblTopButtons->addStretch(2);
    //qhblTopButtons->addItem(new QSpacerItem(5,48,QSizePolicy::Fixed, QSizePolicy::Minimum));

    qhblTopButtons->addWidget(m_qpbPatient, Qt::AlignCenter);
    //    qhblTopButtons->addWidget(m_qpbAnnotation, Qt::AlignCenter);
    //    qhblTopButtons->addWidget(m_qpbPlanning, Qt::AlignCenter);
    qhblTopButtons->addWidget(m_qpbRegistration, Qt::AlignCenter);
    //    qhblTopButtons->addWidget(m_qpbInitialGapAssmnt, Qt::AlignCenter);
    //    qhblTopButtons->addWidget(m_qpbGapBalancing, Qt::AlignCenter);
    qhblTopButtons->addWidget(m_qpbResection, Qt::AlignCenter);
    //    qhblTopButtons->addWidget(m_qpbFinalGapAssmnt, Qt::AlignCenter);
    qhblTopButtons->addSpacing(150);
    //    qhblTopButtons->addStretch(1);
    qhblTopButtons->addLayout(qvblPat);
    qhblTopButtons->addSpacing(150);
    qhblTopButtons->addLayout(qvblUser);

    QFrame* header_frame = new QFrame; //parvathy
    header_frame->setObjectName("m_objheaderframe");
    header_frame->setLayout(qhblTopButtons);
    QVBoxLayout* qvblheader = new QVBoxLayout;
    qvblheader->addWidget(header_frame);

    m_qwHeader = new QWidget;
    //m_qwHeader->setLayout(qhblTopButtons);
    m_qwHeader->setObjectName("qwheader");
    m_qwHeader->setLayout(qvblheader);

    //--------- Footer : Battery + Date + Time + Message + Screenshot + Settings + Info --------//
    QLabel *qlblBattery = new QLabel; //replace later with functionality
    qlblBattery->setObjectName("batteryFooter");
    QPixmap imgPixmapBattery(":/icons/Battery-75.png");
    qlblBattery->setPixmap(imgPixmapBattery);
    qlblBattery->setAlignment(Qt::AlignCenter);

    m_qlblTime = new QLabel;
    m_qlblTime->setAlignment(Qt::AlignCenter);
    m_qlblDate = new QLabel;
    m_qlblDate->setAlignment(Qt::AlignCenter);

    //update realtime by connecting timeout signal
    //of a timer set to 1sec to another slot so
    //that display is updated every sec
    QTimer* timer = new QTimer;
    connect(timer, &QTimer::timeout, this, &MainWindow::UpdateDateTime);
    timer->start(1000);
    UpdateDateTime(); //in addition to the slot, this method is called once,
    //otherwise there would be delay of 1 sec at startup.

    qlblMessage = new QLabel;

    //qlblMessage->setText("Please select your mode");
    //qlblMessage->setText("Please select left or right knee");
    qlblMessage->setText("Login");
    qlblMessage->setAlignment(Qt::AlignCenter);
    qlblMessage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    qlblMessage->setObjectName("msgfooter");
    m_qlblTime->setObjectName("m_qlblFooter");
    m_qlblDate->setObjectName("dateFooter");


    m_qpbLaserStatus = new QPushButton;
    m_qpbLaserStatus->setIcon(QIcon(":/icons/laser.png"));
    m_qpbLaserStatus->setIconSize(QSize(28,40));

    m_qpbScreenshot = new QPushButton;
    m_qpbScreenshot->setIcon(QIcon(":/icons/Screenshot.png"));
    m_qpbScreenshot->setIconSize(QSize(40,40));

    m_qpbSettings = new QPushButton;
    m_qpbSettings->setIcon(QIcon(":/icons/settings.png"));
    m_qpbSettings->setIconSize(QSize(40,40));

    m_qpbHelp = new QPushButton;
    m_qpbHelp->setIcon(QIcon(":/icons/helpfigma.png"));
    m_qpbHelp->setIconSize(QSize(40,40));

    m_qpbExit = new QPushButton;
    m_qpbExit->setIcon(QIcon(":/icons/exit.png"));
    m_qpbExit->setIconSize(QSize(40,40));

    //qlblBattery->setToolTip("Battery percentage");
    m_qpbLaserStatus->setToolTip("Laser");
    m_qpbScreenshot->setToolTip("Screenshot");
    m_qpbSettings->setToolTip("Settings");
    m_qpbHelp->setToolTip("Help");
    m_qpbExit->setToolTip("Exit");

    QHBoxLayout *qhblFooter = new QHBoxLayout;
    qhblFooter->setContentsMargins(0,0,0,0);
    qhblFooter->addWidget(qlblBattery);
    qhblFooter->addSpacing(15);
    qhblFooter->addWidget(m_qlblTime);
    qhblFooter->addSpacing(15);
    qhblFooter->addWidget(m_qlblDate);
    //qhblFooter->addSpacing(10);
    //qhblFooter->addStretch(1);
    qhblFooter->addWidget(qlblMessage);
    //  qhblFooter->addStretch(1);
    qhblFooter->addWidget(m_qpbLaserStatus);
    qhblFooter->addWidget(m_qpbScreenshot);
    qhblFooter->addWidget(m_qpbSettings);
    qhblFooter->addWidget(m_qpbHelp);
    qhblFooter->addWidget(m_qpbExit);

    QFrame* footer_frame = new QFrame;
    footer_frame->setObjectName("m_objfooterframe");
    footer_frame->setLayout(qhblFooter);

    //--------------- Main layout : Header + Middle + Footer --------------//
    QVBoxLayout *m_qvblCentralLayout = new QVBoxLayout;
    m_qvblCentralLayout->addWidget(m_qwHeader);
    m_qvblCentralLayout->addWidget(m_qswMainWidget);
    m_qvblCentralLayout->addWidget(footer_frame);

    QWidget *m_qwCentralWidget = new QWidget();
    m_qwCentralWidget->setLayout(m_qvblCentralLayout);
    m_qwCentralWidget->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    this->setCentralWidget(m_qwCentralWidget);
    //----------------------- End of layout -------------------------------//

    m_qpbPatient->setCheckable(true);
    //    m_qpbAnnotation->setCheckable(true);
    //    m_qpbPlanning->setCheckable(true);
    m_qpbRegistration->setCheckable(true);
    m_qpbInitialGapAssmnt->setCheckable(true);
    m_qpbGapBalancing->setCheckable(true);
    m_qpbResection->setCheckable(true);
    m_qpbFinalGapAssmnt->setCheckable(true);

    m_qpbPatient->setChecked(true);

    /////////////////////
    m_qpbAnnotation->setEnabled(false);
    m_qpbPlanning->setEnabled(false);
    m_qpbAnnotation->setCheckable(false);
    m_qpbPlanning->setCheckable(false);

    //added
    m_qpbRegistration->setEnabled(false);
    m_qpbInitialGapAssmnt->setEnabled(false);
    m_qpbGapBalancing->setEnabled(false);
    m_qpbResection->setEnabled(false);
    m_qpbFinalGapAssmnt->setEnabled(false);


    //anagha 25-08-2025
    m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageBasedBtn->setVisible(false);
    m_objPatientDBM->m_objPatientReg->m_qpbNext->setEnabled(false);

    switchMode("0");
    readValuesfromStruct();



    m_qwHeader->show();     //anagha 09-09-2025

    //----------------------- main window UI connects ---------------------//
    connect(m_qpbPatient, &QPushButton::clicked, [=]() { m_qswMainWidget->setCurrentIndex(0);
        m_qpbPatient->setChecked(true);
        m_qpbAnnotation->setChecked(false);
        m_qpbPlanning->setChecked(false);
        m_qpbRegistration->setChecked(false);
        m_qpbInitialGapAssmnt->setChecked(false);
        m_qpbGapBalancing->setChecked(false);
        m_qpbResection->setChecked(false);
        m_qpbFinalGapAssmnt->setChecked(false);

        m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->stopApi();
        //commented on 14-05-2025
        m_objResection->m_objResProcess->renderingTimer->stop();
        disconnect(m_objResection->m_objResProcess, &ResectionVisualization::signalResInstruction, this, &MainWindow::slotResInstruction);

        qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
        qlblMessage->setText("Please select your mode");
        qlblMessage->update();

    });

    connect(m_qpbAnnotation, &QPushButton::clicked, [=]() { m_qswMainWidget->setCurrentIndex(1);
        m_qpbPatient->setChecked(false);
        m_qpbAnnotation->setChecked(true);
        m_qpbPlanning->setChecked(false);
        m_qpbRegistration->setChecked(false);
        m_qpbInitialGapAssmnt->setChecked(false);
        m_qpbGapBalancing->setChecked(false);
        m_qpbResection->setChecked(false);
        m_qpbFinalGapAssmnt->setChecked(false);

        m_objResection->m_objResProcess->renderingTimer->stop();
        disconnect(m_objResection->m_objResProcess, &ResectionVisualization::signalResInstruction, this, &MainWindow::slotResInstruction);

        qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
        qlblMessage->setText("Please annotate the points in either 2D or 3D");
        qlblMessage->update();
        if ( m_objAnnotation->blFirstTime){
            qDebug()<<"inside annotation clcik tab 0";
            selectedAnnotationTab(0); //added Parvathy
        }
        else
        {
            selectedAnnotationTab(m_objAnnotation->m_objannotation->currentindex);
            qDebug()<<"inside annotation clcik tab 1"<<m_objAnnotation->m_objannotation->currentindex;
        }
        emit m_objAnnotation->m_objannotation->signalAnnotInstruction(false);
    });

    connect(m_qpbPlanning, &QPushButton::clicked, [=]() { m_qswMainWidget->setCurrentIndex(2);
        m_qpbPatient->setChecked(false);
        m_qpbAnnotation->setChecked(false);
        m_qpbPlanning->setChecked(true);
        m_qpbRegistration->setChecked(false);
        m_qpbInitialGapAssmnt->setChecked(false);
        m_qpbGapBalancing->setChecked(false);
        m_qpbResection->setChecked(false);
        m_qpbFinalGapAssmnt->setChecked(false);



        m_objPlanning->m_ThreeDView.m_objPlanningData->dataHash =
                m_objAnnotation->m_objmdiHolderMPR->m_objsavelandmark->m_PlanningPoints;

        m_objResection->m_objResProcess->renderingTimer->stop();
        disconnect(m_objResection->m_objResProcess, &ResectionVisualization::signalResInstruction, this, &MainWindow::slotResInstruction);

        qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
        qlblMessage->setText(" Save planning details");
        qlblMessage->update();
    });

    connect(m_qpbRegistration, &QPushButton::clicked, [=]() {
        m_qpbPatient->setChecked(false);
        m_qpbAnnotation->setChecked(false);
        m_qpbPlanning->setChecked(false);
        m_qpbRegistration->setChecked(true);
        m_qpbInitialGapAssmnt->setChecked(false);
        m_qpbGapBalancing->setChecked(false);
        m_qpbResection->setChecked(false);
        m_qpbFinalGapAssmnt->setChecked(false);

        m_objResection->m_objResProcess->renderingTimer->stop();
        disconnect(m_objResection->m_objResProcess, &ResectionVisualization::signalResInstruction, this, &MainWindow::slotResInstruction);
    });

    connect(m_qpbInitialGapAssmnt, &QPushButton::clicked, [=]() { ;
        m_qpbPatient->setChecked(false);
        m_qpbAnnotation->setChecked(false);
        m_qpbPlanning->setChecked(false);
        m_qpbRegistration->setChecked(false);
        m_qpbInitialGapAssmnt->setChecked(true);
        m_qpbGapBalancing->setChecked(false);
        m_qpbResection->setChecked(false);
        m_qpbFinalGapAssmnt->setChecked(false);

        emit signalShowTable();

        toolwindow->qlblF->setVisible(true);
        toolwindow->qlblP->setVisible(false);
        toolwindow->qlblT->setVisible(true);
        toolwindow->qlblT->setObjectName("m_objlblP");
        toolwindow->qsliderF->setVisible(true);
        toolwindow->qsliderT->setVisible(true);
        toolwindow->qsliderT->setValue(2800);
        toolwindow->qsliderTool->setVisible(false);

        qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
        qlblMessage->setText("Please place the bone at the required position to capture");
        qlblMessage->update();

        m_objResection->m_objResProcess->renderingTimer->stop();
        disconnect(m_objResection->m_objResProcess, &ResectionVisualization::signalResInstruction, this, &MainWindow::slotResInstruction);
    });

    connect(m_qpbGapBalancing, &QPushButton::clicked, [=]() { m_qswMainWidget->setCurrentIndex(5);
        m_qpbPatient->setChecked(false);
        m_qpbAnnotation->setChecked(false);
        m_qpbPlanning->setChecked(false);
        m_qpbRegistration->setChecked(false);
        m_qpbInitialGapAssmnt->setChecked(false);
        m_qpbGapBalancing->setChecked(true);
        m_qpbResection->setChecked(false);
        m_qpbFinalGapAssmnt->setChecked(false);

        m_objResection->m_objResProcess->renderingTimer->stop();
        disconnect(m_objResection->m_objResProcess, &ResectionVisualization::signalResInstruction, this, &MainWindow::slotResInstruction);
    });

    connect(m_qpbFinalGapAssmnt, &QPushButton::clicked, [=]() {

        m_objGapAssmt->m_qswGapAssRtPanel->setCurrentIndex(1);

        m_qpbPatient->setChecked(false);
        m_qpbAnnotation->setChecked(false);
        m_qpbPlanning->setChecked(false);
        m_qpbRegistration->setChecked(false);
        m_qpbInitialGapAssmnt->setChecked(false);
        m_qpbGapBalancing->setChecked(false);
        m_qpbResection->setChecked(false);
        m_qpbFinalGapAssmnt->setChecked(true);

        m_objReg->m_objRegUI->qvblReg->removeWidget(toolwindow);
        m_objRegImgless->m_objRegUIImgless->qvblReg->removeWidget(toolwindow);//added
        m_objGapAssmt->m_objInitalGapRightpanel->qvblMain->removeWidget(toolwindow);
        m_objResection->m_objRes->qvblRes->removeWidget(toolwindow);

        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objReg->m_objRegImplmt,  nullptr);
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objReg->m_objVerificationUi, nullptr);
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objRegImgless->m_objRegImplmtImgless,  nullptr);
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objRegImgless->m_objVerifImgless, nullptr);
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objResection->m_objResProcess, nullptr);

        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackTibiaBone,
                m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotTrackTibiaBone);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackTibiaBone,
                m_objGapAssmt->m_objGapAssessmentUI, &GapAssessmentUI::slotTrackTibiaBone);

        m_objGapAssmt->m_objGapAssessmentUI->m_qlabelMedialLeftVal->setText("0.00");
        m_objGapAssmt->m_objGapAssessmentUI->m_qlabelLateralLeftVal->setText("0.00");
        m_objGapAssmt->m_objGapAssessmentUI->m_qlabelMedialRightVal->setText("0.00");
        m_objGapAssmt->m_objGapAssessmentUI->m_qlabelLateralRightVal->setText("0.00");

        toolwindow->qlblF->setVisible(true);
        toolwindow->qlblP->setVisible(false);
        toolwindow->qlblT->setVisible(true);
        toolwindow->qlblT->setObjectName("m_objlblP");
        toolwindow->qsliderF->setVisible(true);
        toolwindow->qsliderT->setVisible(true);
        toolwindow->qsliderT->setValue(2800);
        toolwindow->qsliderTool->setVisible(false);
        m_objGapAssmt->m_objFinalGapRightPanel->qvblMain->addWidget(toolwindow);

        m_objResection->m_objResProcess->renderingTimer->stop();
        disconnect(m_objResection->m_objResProcess, &ResectionVisualization::signalResInstruction, this, &MainWindow::slotResInstruction);
    });

    connect(m_qpbResection, &QPushButton::clicked, [=]() { m_qswMainWidget->setCurrentIndex(6);
        m_qpbPatient->setChecked(false);
        m_qpbAnnotation->setChecked(false);
        m_qpbPlanning->setChecked(false);
        m_qpbRegistration->setChecked(false);
        m_qpbInitialGapAssmnt->setChecked(false);
        m_qpbGapBalancing->setChecked(false);
        m_qpbResection->setChecked(true);
        m_qpbFinalGapAssmnt->setChecked(false);

        m_objReg->m_objRegUI->qvblReg->removeWidget(toolwindow);
        m_objRegImgless->m_objRegUIImgless->qvblReg->removeWidget(toolwindow);
        m_objGapAssmt->m_objInitalGapRightpanel->qvblMain->removeWidget(toolwindow);

        m_objResection->m_objRes->qvblRes->addWidget(toolwindow);

        m_objGapBal->m_objGapBalProc->storePlaneParameters();

        qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
        qlblMessage->setText("Please place the tool near bone to check orientation");
        qlblMessage->update();

        m_objResection->m_objResProcess->renderingTimer->start();

        connect(m_objResection->m_objResProcess, &ResectionVisualization::signalResInstruction, this, &MainWindow::slotResInstruction);
        qDebug()<<"End of buttonclick resection";
    });

    connect(m_qpbFinalGapAssmnt, &QPushButton::clicked, this, [this]() {
        m_qswMainWidget->setCurrentIndex(4);
        m_objGapAssmt->m_qswGapAssRtPanel->setCurrentIndex(1);
        handleMessage("Ready to capture Final Gap Assessment");
        emit signalHideTable();
        emit signalLoadResectedBone();
    });

    //anagha 09-09-2025 //use for actual imagless workflow
    connect(m_objLogin->m_objProductCat->m_qpbProductTKA, &QPushButton::clicked, this, [this]() {
        m_qswMainWidget->setCurrentIndex(0);
        m_qwHeader->hide();
        qlblMessage->setText("Please select the Knee and Patient");
    });

    connect(this, &MainWindow::signalHideTable,
            m_objGapAssmt->m_objGapAssessmentUI, &GapAssessmentUI::slotHideTable);
    connect(this, &MainWindow::signalShowTable,
            m_objGapAssmt->m_objGapAssessmentUI, &GapAssessmentUI::slotShowTable);


    connect(m_qpbLaserStatus,&QPushButton::clicked, this,&MainWindow::OnLaserStatusClicked);
    connect(m_qpbScreenshot,&QPushButton::clicked, this,&MainWindow::OnScreenshotClicked);
    connect(m_qpbSettings,&QPushButton::clicked, this,&MainWindow::OnSettingsClicked);
    connect(m_qpbHelp,&QPushButton::clicked, this,&MainWindow::OnHelpClicked);
    connect(m_qpbHelp,&QPushButton::clicked, this,&MainWindow::OnHelpClicked);
    connect(m_qpbExit,&QPushButton::clicked, this,&MainWindow::OnExitClicked);
    //--------------------------------------------------------------------------------

    connect(m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::implantDatabase,
            m_objPlanning->m_planingData,&planningDatabase::dbAcess);
    connect(m_objAnnotation->m_objmdiHolderMPR->m_objlandmarkpoints,&LandmarkPoints::landmarkDataSignal,
            m_objBoneSize,&boneSize::landmarkDataSlot);

    //passing femur implant plane to gap balancing
    connect(m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::implantPlaneDatabase,
            m_objGapBal,&GapBalInterface::slotimplantPlaneDb);

    //emit implant details from database to planning database
    emit  m_objCommonDataClass->m_objDatabaseclass->implantDatabase(m_objCommonDataClass->m_objDatabaseclass->tibiaImplantData,m_objCommonDataClass->m_objDatabaseclass-> femurImplantData,m_objCommonDataClass->m_objDatabaseclass-> implantMatchingData);
    emit  m_objCommonDataClass->m_objDatabaseclass->implantPlaneDatabase(m_objCommonDataClass->m_objDatabaseclass->femurPlaneDetails);

    connect(m_objBoneSize,&boneSize::bonesize,
            m_objPlanning->m_planingData,&planningDatabase::bonesizeFind);


    //---------------------------login connects -------------------//

    connect(m_objLogin->m_objLoginUI,&LoginUI::signalLoginRequested,
            m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::slotLoginRequested);

    //on successful login show product catalogue/go to pat page(imagelss 2 cut)
    connect(m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::signalSignedIn, this, [this]() {
        //actual workflow
        //        m_qswMainWidget->setCurrentIndex(9);
        //        qlblMessage->setText("Surgery");

        //imageless 2 cut workflow(product selection page not present)
        m_qswMainWidget->setCurrentIndex(0);
        m_qpbPatient->setChecked(true);//19-09-2025
        m_qpbResection->setChecked(false);
        m_qpbRegistration->setChecked(false);
        m_qwHeader->show();
        qlblMessage->setText("Please select the Knee and Patient");
        qlblUserName->setText("User: " +   m_objCommonDataClass->m_objDatabaseclass->m_qstrUsername);
        qlblUserID->setText("ID: " + m_objCommonDataClass->m_objDatabaseclass->m_qstrUserID);
    });

    //-------------------------------------------------------------//




    //---------------------- main application connections -------------------//

    //get path from imageselection class(browse button)
    // connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface,&ImageSelectionInterface::signalLoadedSeg,
    // this,&MainWindow::getLoadedDicomPath); //actual connect
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalLoadedSeg,
            this,&MainWindow::getLoadedDicomPath); //FOR TESTING ONLY
    // connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelectionProcess,&ImageSelectionProcess::signalLoadedStl,
    //   this,&MainWindow::getLoadedStlPath);//actual connect
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalLoadedStl,
            this,&MainWindow::getLoadedStlPath);//FOR TESTING ONLY

    //checks whether Manual/AI data is to be loaded in annotation 3d view
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface,&ImageSelectionInterface::signalAI,
            m_objAnnotation->m_objmdiHolderMPR->m_objthreeDView->m_objThreeDRender,&ThreeDRender::slotAI);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface,&ImageSelectionInterface::signalManual,
            m_objAnnotation->m_objmdiHolderMPR->m_objthreeDView->m_objThreeDRender,&ThreeDRender::slotManual);

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection, &imageselection::signalLoadedMultmask,
            m_objPlanning->m_objSliceView, &SliceView::slotReadDicomPlanning);//FOR TESTING ONLY
    //  connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface, &ImageSelectionInterface::signalLoadedMultmask,
    //      m_objPlanning->m_objSliceView, &SliceView::slotReadDicomPlanning);//actual connect

    //25-06-2025
    //    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalWinLevelWinWidth,
    //            m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objManualSeg->m_objManualProc,&ManualSegProc::slotWinLevelWinWidth);

    //get computed HU value from dicom tags
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection->m_objComputeHU,
            &ComputeHUValue::signalHUValueFromTags,m_objReg->m_objRegImplmt, &RegImplementation::getHUValueFromTags);

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection->m_objComputeHU,
            &ComputeHUValue::signalHUValueFromTags,m_objReg->m_objVerificationUi, &verificationui::getHUValueFromTags);

    //annot - check if f/t tab selected and load dir
    connect(m_objAnnotation->m_objannotation->m_qtbwAnnotation,&QTabWidget::currentChanged,
            this,&MainWindow::selectedAnnotationTab);

    // for calling the connect statemnet again on tab change on 2nd time browse
    connect(m_objAnnotation, &AnnotationInterface::annotationtabselectionsignal,
            this, &MainWindow::annotationtabselectionslot);

    connect(m_objReg->m_objVerificationUi,&verificationui::signalClose,
            m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface,&ImageSelectionInterface::slotclose);

    connect(m_objReg->m_objRegImplmt, &RegImplementation::signalRegInstruction,
            this, &MainWindow::slotRegInstruction);


    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalRegInstruction,
            this, &MainWindow::slotRegInstruction);

    connect(m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::hipcenterSignalDone,
            this, &MainWindow::slotRegInstruction);

    //get selected mode from patient screen
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalImageMode,
            this,&MainWindow::switchMode);

    //Parvathy - pass the IPP to th MPR Class
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalIPPdiff,
            m_objAnnotation->m_objmdiHolderMPR ,&MPRInterface::slotIPPDiff);

    //Pass the slice number at which clipping should happen for stitched data
    connect(m_objAnnotation->m_objmdiHolderMPR ,&MPRInterface::signalclipsliceno,
            m_objReg->m_objRegImplmt ,&RegImplementation::slotclipsliceno);

    connect(m_objAnnotation->m_objmdiHolderMPR ,&MPRInterface::signalclipsliceno,
            &m_objPlanning->m_ThreeDView , &PlanningThreeDView::slotclipsliceno);

    connect(m_objAnnotation->m_objmdiHolderMPR ,&MPRInterface::signalclipsliceno,
            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking , &BoneTracking::slotclipsliceno);

    connect(m_objAnnotation->m_objmdiHolderMPR ,&MPRInterface::signalclipsliceno,
            m_objGapBal->m_objGapBalProc , &GapBalProcessing::slotclipsliceno);

    connect(m_objAnnotation->m_objmdiHolderMPR ,&MPRInterface::signalclipsliceno,
            m_objReg->m_objVerificationUi ,&verificationui::slotclipsliceno);

    //[TO DO]
    ////enable imageless buttons if all criteria met in patient page
    //    connect(m_objPatientDBM->m_objDbManager,&PatienttableUI::signalButtonEnable,
    //            this,&MainWindow::getButtonEnableStatus);

    //display pat details in top right of header bar
    connect(m_objPatientDBM->m_objDbManager, &PatienttableUI::SignalString,
            this,&MainWindow::displayPatDetails);

    //if new pat reg,update header
    connect(m_objPatientDBM->m_objPatientReg, &PatientRegistrationUI::SendPatientDetails,
            this,&MainWindow::displayPatDetails);



    //anagha
    /*QObject::*/connect(m_objCommonDataClass->m_objDatabaseclass, &DatabaseClass::exitRequested,
                         this, &MainWindow::exitApplication);

    //--------------------------------------------------------------------------------

    connect(toolwindow, &toolwindowui::signalRemoveFRefActors,m_objReg->m_objRegImplmt,&RegImplementation::check_femurmarker_visiblity);
    connect(toolwindow, &toolwindowui::signalRemoveTRefActors,m_objReg->m_objRegImplmt,&RegImplementation::check_Tibiamarker_visiblity);
    connect(toolwindow, &toolwindowui::signalRemoveToolActors,m_objReg->m_objRegImplmt,&RegImplementation::check_Toolmarker_visiblity);
    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signaldicomDataLoaded,
            this, &MainWindow::slotStartRMSE);
    connect(m_objReg->m_objVerificationUi, &verificationui::signaldicomDataLoaded,
            this, &MainWindow::slotStartRMSE);
    connect(toolwindow, &toolwindowui::signalRemoveFRefActors,m_objRegImgless->m_objRegImplmtImgless,&RegImplImageless::check_femurmarker_visiblity_imageless);
    connect(toolwindow, &toolwindowui::signalRemoveTRefActors,m_objRegImgless->m_objRegImplmtImgless,&RegImplImageless::check_Tibiamarker_visiblity_imageless);
    connect(toolwindow, &toolwindowui::signalRemoveToolActors,m_objRegImgless->m_objRegImplmtImgless,&RegImplImageless::check_Toolmarker_visiblity_imageless);

    connect(toolwindow, &toolwindowui::signalRemoveFRefActors,m_objResection->m_objResProcess,&ResectionVisualization::check_femurmarker_visiblity_imageless);
    connect(toolwindow, &toolwindowui::signalRemoveTRefActors,m_objResection->m_objResProcess,&ResectionVisualization::check_Tibiamarker_visiblity_imageless);
    connect(toolwindow, &toolwindowui::signalRemoveToolActors,m_objResection->m_objResProcess,&ResectionVisualization::check_Toolmarker_visiblity_imageless);

    connect(toolwindow, &toolwindowui::signalRemoveFRefActors,m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes,&DynamicResection::check_femurmarker_visiblity_imageless);
    connect(toolwindow, &toolwindowui::signalRemoveTRefActors,m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes,&DynamicResection::check_Tibiamarker_visiblity_imageless);
    connect(toolwindow, &toolwindowui::signalRemoveToolActors,m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes,&DynamicResection::check_Toolmarker_visiblity_imageless);

    //pass selected knee side to gapassm,resection, reg imgbased,imageless
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            m_objGapAssmt->m_objGapAssessmentUI, &GapAssessmentUI::slotSelKnee);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            m_objResection->m_objRes, &ResectionUI::slotSelKnee);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            m_objResection->m_objResProcess, &ResectionVisualization::slotSelKnee);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            m_objReg->m_objRegUI, &RegistrationUI::slotSelKnee);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            m_objReg->m_objRegImplmt, &RegImplementation::slotSelKnee);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            m_objRegImgless->m_objRegUIImgless, &RegUIImageless::slotSelKnee);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotSelKnee);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::slotSelKnee);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            m_objRegImgless->m_objVerifImgless, &VerificationImageless::slotSelKnee);

    //anagha 10-09-2025
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            this, &MainWindow::slotSelKnee);

    //anagha 25-08-2025
    connect(m_objPatientDBM->m_objDbManager,&PatienttableUI::signalEnableReg_Cdvr,
            this,&MainWindow::enableReg_Cdvr);

    //pass patient gender to reg interface(imageless)
    connect(m_objPatientDBM->m_objDbManager,&PatienttableUI::signalPatientGender,
            m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotPatientGender);

    connect(m_objPatientDBM->m_objPatientReg , &PatientRegistrationUI::signalPatientGender,
            m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotPatientGender);



    //---------------------- Database connects -------------------//
    //sneha
    connect(m_objPatientDBM->m_objPatientReg , &PatientRegistrationUI::signalgetlastPatID,
            m_objCommonDataClass->m_objDatabaseclass, &DatabaseClass::slotgetLastPatId);

    //get pat details from pat reg ui and set table model in dbmanager
    connect(m_objPatientDBM->m_objPatientReg, &PatientRegistrationUI::SendPatientDetails,
            m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::SetDBTableModel);

    connect(m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::signalOnInsertPatient,
            m_objPatientDBM->m_objDbManager,&PatienttableUI::slotOnPatientInserted);

    connect(m_objPatientDBM->m_objDbManager,&PatienttableUI::requestPatientUpdate,
            m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::updatePatientDetails);

    connect(m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::signalOnPatientUpdated,
            m_objPatientDBM->m_objDbManager,&PatienttableUI::slotOnPatientUpdated);

    connect(m_objPatientDBM->m_objDbManager,&PatienttableUI::patientSelected,
            m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::onPatientSelected);

    //actual connect
    // connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelectionProcess,&ImageSelectionProcess::signalSurgeryDetailsSave,m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::slotSurgeryDetailsSave);

    //testing only
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSurgeryDetailsSave,m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::slotSurgeryDetailsSave);

    //anagha//testing
    connect(m_objPatientDBM->m_objPatientReg->m_qpbUpdate, &QPushButton::clicked,
            m_objPatientDBM->m_objDbManager, &PatienttableUI::PatientUpdate);


    //anagha //save final surgery details to db
    connect(m_objGapAssmt->m_objGapAssessmentUI,&GapAssessmentUI::signalSaveFinalDetails,
            m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::slotSaveFinalSurgeryDetails);


    connect(m_objSettings,&settings::signalGeneralSettingsSave,m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::slotGeneralSettingsSave);
    connect(m_objSettings,&settings::signalToolSettingsSave,m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::slotToolSettingsSave);
    connect(m_objSettings,&settings::signalCameraSettingsSave,m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::slotCameraSettingsSave);
    connect(m_objSettings,&settings::signalUserSettingsSave,m_objCommonDataClass->m_objDatabaseclass,&DatabaseClass::slotUserSettingsSave);
    //    connect(m_objSettings,&settings::signalConfigData,m_objDatabaseclass,&DatabaseClass::slotConfigData);

    connect(m_objCommonDataClass,&CommonDataClass::signalGetConfigData,m_objSettings,&settings::slotGetConfigData);
    emit m_objCommonDataClass->signalGetConfigData(m_objCommonDataClass->configData);
    connect(m_objCommonDataClass,&CommonDataClass::signalGetCameraData,m_objSettings,&settings::slotGetCameraData);
    emit m_objCommonDataClass->signalGetCameraData(m_objCommonDataClass->cameraData);
    connect(m_objCommonDataClass,&CommonDataClass::signalGetToolData,m_objSettings,&settings::slotGetToolData);
    emit m_objCommonDataClass->signalGetToolData(m_objCommonDataClass->toolData);
    connect(m_objCommonDataClass,&CommonDataClass::signalGetUserData,m_objSettings,&settings::slotGetUserData);
    emit m_objCommonDataClass->signalGetUserData(m_objCommonDataClass->userData);
    //--------------------------------------------------------------------------------



    connect(m_objSettings,&settings::signalToolSettingsSave,this,&MainWindow::slotToolSettingsSave);
    connect(m_objSettings,&settings::signalCameraSettingsSave,this,&MainWindow::slotCameraSettingsSave);





    //---------------------- Annotation connects-------------------//
    //anagha
    connect(this,&MainWindow::signalDicomTest,
            m_objAnnotation, &AnnotationInterface::newDataPath);

    //anagha
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalWinLevelWinWidth,
            m_objAnnotation,&AnnotationInterface::slotWinLevelWinWidth);

    //dhanyasree
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::valuesCollected,
            m_objAnnotation->m_objmdiHolderMPR->m_objthreeDView->m_objThreeDRender,&ThreeDRender::configValues);

    //anagha
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::chkboxSelectionChanged,
            m_objAnnotation,&AnnotationInterface::slotChkboxSelected);
    //anuvindha
    connect(m_objAnnotation->m_objannotation, &AnnotationUI::signalAnnotInstruction,this,&MainWindow::slotAnnotInstruction);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::chkboxSelectionChanged,
            m_objReg->m_objRegImplmt,&RegImplementation::slotChkboxSelected);    //----------------------------------------------------------------




    //---------------------- Planning connects  -------------------//

    //connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelectionProcess,&ImageSelectionProcess::signalLoadedStl,
    //      m_objPlanning,&PlanningInterface::SlotForFemurTibiaPaths); //divya //actual connect

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalLoadedStl,
            m_objPlanning,&PlanningInterface::SlotForFemurTibiaPaths);  //testing only


    connect(m_qpbPlanning, &QPushButton::clicked,m_objPlanning,&PlanningInterface::PlanningButtonclickedSlot);//added on17-10-24 divya

    connect(m_objAnnotation->m_objmdiHolderMPR->m_objsavelandmark,&savelandmark::annotationcompletesignal,
            m_objPlanning ,&PlanningInterface::noofannotationsSlot);

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelectionProcess,&ImageSelectionProcess::signalKnee,
            m_objPlanning->m_planingData,&planningDatabase::KneeSelect);     //dhanyasree



    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalKnee,
            m_objPlanning->m_planingData,&planningDatabase::KneeSelect);     //For Testing only



    //    //parvathy 19-02-2025    //pass the stl path to planning
    //    connect(m_objviewerParent->m_objmdiHolderMPR->m_objthreeDView->m_objThreeDRender, &ThreeDRender::femurstlpathsignal,
    //           &m_objTKAMainWindow->m_ThreeDView, &TKAThreeDView::femurstlpathslot);
    //    connect(m_objviewerParent->m_objmdiHolderMPR->m_objthreeDView->m_objThreeDRender, &ThreeDRender::tibiastlpathsignal,
    //           &m_objTKAMainWindow->m_ThreeDView, &TKAThreeDView::tibiastlpathslot);

    //    //for passing the stlpath upon selection of new patient for planning
    //    connect(m_objviewerParent, &viewerParent::planningstlpathsignal, this, &MainWindow::planningstlpathslot);

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalpatientfirsttime,
            m_objPlanning,&PlanningInterface::slotpatientfirsttime);

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalpatientfirsttime,
            &m_objPlanning->m_ThreeDView,&PlanningThreeDView::slotpatientfirsttime);

    //Parvathy
    connect(m_objPlanning, &PlanningInterface::signalResectionPlaneDetails, m_objCommonDataClass, &CommonDataClass::slotresectionPlanePlan);
    connect(this, &MainWindow::switchUI, m_objGapAssmt->m_objGapAssessmentUI, &GapAssessmentUI::resetUI);

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::chkboxSelectionChanged,
            &m_objPlanning->m_ThreeDView,&PlanningThreeDView::slotpatientChkboxSelected);

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::chkboxSelectionChanged,
            m_objGapBal->m_objGapBalProc, &GapBalProcessing::slotpatientChkboxSelected);

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::chkboxSelectionChanged,
            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotpatientChkboxSelected);

    //    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::chkboxSelectionChanged,
    //            m_objPlanning->m_objSliceView  ,&SliceView::slotpatientChkboxSelected);

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::chkboxSelectionChanged,
            m_objReg->m_objVerificationUi,&verificationui::slotpatientChkboxSelected);

    connect(m_objAnnotation->m_objmdiHolderMPR, &MPRInterface::sigdcmStitchData,
            m_objReg->m_objVerificationUi,&verificationui::slotDcmStitchData);

    //--------------------------------------------------------------------------------
    //parvathy, edited by Mehnaz, for next button implementation
    connect(m_objPatientDBM->m_objPatientReg->m_qpbNext, &QPushButton::clicked, [=](){
        if(m_qstrImageMode == "1"){
            m_qpbAnnotation->click();
        }else {
            m_qpbRegistration->click();
        }
    });
    connect(m_objAnnotation->m_objannotation->m_qpbNext, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotnextevent);
    connect(m_objTasktracker, &TaskTracker::signalNextAnnotationFemurEvent, m_objAnnotation->m_objannotation, &AnnotationUI::onFemurNextslot);
    connect(m_objTasktracker, &TaskTracker::signalNextAnnotationTibiaEvent, m_objAnnotation->m_objannotation, &AnnotationUI::onTibiaNextslot);
    connect(m_objAnnotation->m_objannotation, &AnnotationUI::goToPlanning, m_qpbPlanning, &QPushButton::click);
    connect(m_objPlanning->pushButton_Next, &QPushButton::clicked, m_qpbRegistration, &QPushButton::click);

    connect(m_objReg->m_objRegUI->m_qpbNext, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotnextevent);
    connect(m_objRegImgless->m_objRegUIImgless->m_qpbNext, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotnextevent);

    connect(m_objTasktracker, &TaskTracker::signalNextRegistrationFemurEvent, [=] (int indexRow, int page, int thumbail){
        if(m_qstrImageMode == "1"){
            m_objReg->m_objRegUI->onFemurNextSlot(indexRow, page, thumbail);
        }else {
            m_objRegImgless->m_objRegUIImgless->onFemurNextSlot(indexRow, page, thumbail);
        }
    });
    connect(m_objTasktracker, &TaskTracker::signalNextRegistrationTibiaEvent, [=] (int indexRow, int page, int thumbail){
        if(m_qstrImageMode == "1"){
            m_objReg->m_objRegUI->onTibiaNextSlot(indexRow, page, thumbail);
        }else {
            m_objRegImgless->m_objRegUIImgless->onTibiaNextSlot(indexRow, page, thumbail);
        }
    });

    //for normal workflow
    //connect(m_objRegImgless->m_objRegUIImgless, &RegUIImageless::goToInitialGapAssessment,m_qpbInitialGapAssmnt, &QPushButton::click);

    //for cadaver workflow
    connect(m_objRegImgless->m_objRegUIImgless, &RegUIImageless::goToInitialGapAssessment, m_qpbResection, &QPushButton::click);

    connect(m_objReg->m_objRegUI, &RegistrationUI::goToInitialGapAssessment, m_qpbInitialGapAssmnt, &QPushButton::click);

    connect(m_objGapAssmt->m_objInitalGapRightpanel->m_qpbNext, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotnextevent);
    connect(m_objTasktracker, &TaskTracker::signalNextInitialGapEvent, m_objGapAssmt->m_objInitalGapRightpanel, &InitialGapPanelUI::slotNextEvent);
    connect(m_objGapAssmt->m_objInitalGapRightpanel, &InitialGapPanelUI::goToGapBalancing, m_qpbGapBalancing, &QPushButton::click);

    connect(m_objGapBal->m_objGapBalUI->m_qpbNext, &QPushButton::clicked, m_qpbResection, &QPushButton::click);

    connect(m_objResection->m_objRes->m_qpbNext, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotnextevent);
    connect(m_objTasktracker, &TaskTracker::signalNextResectionEvent, m_objResection->m_objRes, &ResectionUI::slotNextEvent);
    connect(m_objResection->m_objRes, &ResectionUI::goToFinalGap, m_qpbFinalGapAssmnt, &QPushButton::click);

    //for back button implementation, added by Mehnaz
    connect(m_objAnnotation->m_objannotation, &AnnotationUI::goToPatient, m_qpbPatient, &QPushButton::click);
    connect(m_objAnnotation->m_objannotation->m_qpbBack, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotpreviousevent);
    connect(m_objTasktracker, &TaskTracker::signalPreviousAnnotationFemurEvent, m_objAnnotation->m_objannotation, &AnnotationUI::onFemurBackSlot);
    connect(m_objTasktracker, &TaskTracker::signalPreviousAnnotationTibiaEvent, m_objAnnotation->m_objannotation, &AnnotationUI::onTibiaBackSlot);
    connect(m_objPlanning->pushButton_Back, &QPushButton::clicked, [this](){ emit(m_qpbAnnotation->clicked());
        emit(m_objTasktracker->signalPreviousAnnotationTibiaEvent(10));
    });

    connect(m_objReg->m_objRegUI->m_qpbBack, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotpreviousevent);
    connect(m_objRegImgless->m_objRegUIImgless->m_qpbBack, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotpreviousevent);

    connect(m_objTasktracker, &TaskTracker::signalPreviousRegistrationFemurEvent, [=] (int indexRow, int page, int thumbail){
        if(m_qstrImageMode == "1"){
            m_objReg->m_objRegUI->onFemurBackSlot(indexRow, page, thumbail);
        }else {
            m_objRegImgless->m_objRegUIImgless->onFemurBackSlot(indexRow, page, thumbail);
        }
    });

    connect(m_objTasktracker, &TaskTracker::signalPreviousRegistrationTibiaEvent, [=] (int indexRow, int page, int thumbail){
        if(m_qstrImageMode == "1"){
            m_objReg->m_objRegUI->onTibiaBackSlot(indexRow, page, thumbail);
        }else {
            m_objRegImgless->m_objRegUIImgless->onTibiaBackSlot(indexRow, page, thumbail);
        }
    });

    connect(m_objRegImgless->m_objRegUIImgless, &RegUIImageless::goToPatient, m_qpbPatient, &QPushButton::click);
    connect(m_objReg->m_objRegUI, &RegistrationUI::goToPlanning, m_qpbPlanning, &QPushButton::click);

    connect(m_objGapAssmt->m_objInitalGapRightpanel->m_qpbBack, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotpreviousevent);
    connect(m_objTasktracker, &TaskTracker::signalPreviousInitialGapEvent, m_objGapAssmt->m_objInitalGapRightpanel, &InitialGapPanelUI::slotBackEvent);
    connect(m_objGapAssmt->m_objInitalGapRightpanel, &InitialGapPanelUI::goToRegistration, [this](){ emit(m_qpbRegistration->clicked());
        emit(m_objTasktracker->signalPreviousRegistrationTibiaEvent(4,0,0));});

    connect(m_objGapBal->m_objGapBalUI->m_qpbBack, &QPushButton::clicked, [this](){ emit(m_qpbInitialGapAssmnt->clicked());
        emit(m_objTasktracker->signalPreviousInitialGapEvent(6));});

    connect(m_objResection->m_objRes->m_qpbBack, &QPushButton::clicked, m_objTasktracker, &TaskTracker::slotpreviousevent);
    connect(m_objTasktracker, &TaskTracker::signalPreviousResectionEvent, m_objResection->m_objRes, &ResectionUI::slotBackEvent);

    //for normal workflow
    //connect(m_objResection->m_objRes, &ResectionUI::goToGapBalancing, [this](){ emit(m_qpbGapBalancing->clicked());
    //emit(m_objTasktracker->signalPreviousGapBalEvent(2));});

    //for cadaver workflow
    connect(m_objResection->m_objRes, &ResectionUI::goToGapBalancing, [this](){ emit(m_qpbRegistration->clicked());
        m_objRegImgless->m_objRegUIImgless->isCapture = false;
        emit(m_objTasktracker->signalPreviousRegistrationTibiaEvent(4,0,0));
    });

    connect(m_objGapAssmt->m_objFinalGapRightPanel, &FinalGapPanelUI::goToResection, [this](){ emit(m_qpbResection->clicked());
        emit(m_objTasktracker->signalPreviousResectionEvent(4));});

    //---------------------- Registration connects -------------------//

    connect(m_qpbRegistration, &QPushButton::clicked, this,&MainWindow::onRegistrationButtonClicked); // rupika
    connect(m_qpbResection, &QPushButton::clicked, this, &MainWindow::onResectionClicked);

    //added by athiyaman - 18/07/25
    connect(m_objCommonDataClass->m_objDatabaseclass, &DatabaseClass::signalPID,m_objGapAssmt->m_objGapAssessmentUI,&GapAssessmentUI::slotPID);
    //connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::signalFemResDepVal,m_objGapAssmt->m_objGapAssessmentUI,&GapAssessmentUI::slotFemResDepVal);
    //connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::signalTibResDepVal,m_objGapAssmt->m_objGapAssessmentUI,&GapAssessmentUI::slotTibResDepVal);

    //anagha
    connect(m_objRegImgless, &RegInterfaceImgless::signalSelVer,
            this, &MainWindow::isVerSelected); //force call this func
    connect(m_objReg, &RegInterfaceClass::signalSelVer,
            this, &MainWindow::isVerSelected); //force call this func

    //  connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::signalResDepths,m_objGapAssmt->m_objGapAssessmentUI,&GapAssessmentUI::slotonResectionDepthsUpdated);
    //    connect(this,&MainWindow::signalStlPaths,m_objRegistrationUI, &RegistrationUI::slotStlPath);
    //    connect(this,&MainWindow::signalStlPaths,m_objRegistrationUI, &RegistrationUI::slotStlPath);

    //pass dicom and stl paths to registartionUI
    //   connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface,&ImageSelectionInterface::signalLoadedSeg,
    //  m_objReg->m_objRegImplmt,&RegImplementation::getLoadedDicomPath); //ACUTUAL CONNECT
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalLoadedSeg,
            m_objReg->m_objRegImplmt,&RegImplementation::getLoadedDicomPath);//FOR TESTING ONLY
    //   connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelectionProcess,&ImageSelectionProcess::signalLoadedStl,
    //     m_objReg->m_objRegImplmt,&RegImplementation::getLoadedStlPath);//ACUTUAL CONNECT
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalLoadedStl,
            m_objReg->m_objRegImplmt,&RegImplementation::getLoadedStlPath); //FOR TESTING ONLY
    // connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface,&ImageSelectionInterface::/*signalLoadedSeg*/signalLoadedMultmask,
    // m_objReg->m_objVerificationUi,&verificationui::getLoadedDicomPathVer); //ACUTUAL CONNECT
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalLoadedMultmask,
            m_objReg->m_objVerificationUi,&verificationui::getLoadedDicomPathVer);//FOR TESTING ONLY

    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalWinLevelWinWidth,
            m_objReg->m_objVerificationUi,&verificationui::slotWinLevelWinWidth);


    connect(m_objResection, &ResectionInterface::checkpointVerificationRequested, this, &MainWindow::onResectionVerifyClicked);
    connect(m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes, &DynamicResection::Sendtoolpostocheckpoint, m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::getResectionCheckpoint);
    connect(m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes, &DynamicResection::Sendtoolpostocheckpoint_tibia, m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::getResectionCheckpoint_tibia);





    //parvathy 14-01-2025
    connect(m_objAnnotation->m_objmdiHolderMPR->m_objlandmarkpoints,&LandmarkPoints::landmarkDataSignalReg,
            m_objReg->m_objRegImplmt,&RegImplementation::landmarkpointsslot);
    connect(m_objAnnotation->m_objmdiHolderMPR->m_objlandmarkpoints,&LandmarkPoints::landmarkDataSignalReg,
            m_objReg->m_objVerificationUi,&verificationui::landmarkpointsslot);

    //santhoshi
    // Connect RegImplementation's RMSE enable signal to RMSEWorker

    //    connect(m_objReg->m_objVerificationUi, &verificationui::tibiaToolPositionComputed,
    //            m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::receiveTibiaToolPosition);

    //    connect(m_objReg->m_objVerificationUi, &verificationui::femurToolPositionComputed,
    //            m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::receiveFemurToolPosition);

    //    connect(m_objReg->m_objVerificationUi, &verificationui::signaldicomDataLoaded,
    //            m_objRMSEWorker, &RMSEWorker::slotdicomDataLoaded);


    //    connect(m_objReg->m_objRegImplmt, &RegImplementation::signalEnableRMSECalculation,
    //            m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::setEnableRMSECalculation);

    //    connect(m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::rmseCalculated,
    //            m_objReg->m_objVerificationUi, &verificationui::updateRMSEText);

    //santhoshi_imageless
    //    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::tibiaToolPositionComputed,
    //            m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::receiveTibiaToolPosition);

    //    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::femurToolPositionComputed,
    //            m_objRMSEWorker->m_objrmsevcalculation,&RMSEvcalculation::receiveFemurToolPosition);

    //    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signaldicomDataLoaded,
    //            m_objRMSEWorker, &RMSEWorker::slotdicomDataLoaded);




    //    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalEnableRMSECalculation,
    //            m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::setEnableRMSECalculation);

    //    connect(m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::rmseCalculated,
    //            m_objRegImgless->m_objVerifImgless, &VerificationImageless::updateRMSEText);


    //connect(m_objviewerParent->m_objmdiHolderMPR->m_objlandmarkpoints,&LandmarkPoints::landmarkDataSignal,
    //m_objReg->m_objVerificationUi,&verificationui::landmarkpointsslot);

    connect(m_objRegImgless->m_objRegImplmtImgless,
            &RegImplImageless::rmsecalculated,
            this,
            &MainWindow::CheckpointInstruction);

    connect(m_objReg->m_objRegImplmt,
            &RegImplementation::rmsecalculated,
            this,
            &MainWindow::CheckpointInstruction);
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::valuesCollected,
            m_objReg->m_objRegImplmt,&RegImplementation::configValues);

    //mehnaz added
    connect(m_objResection->m_objRes, &ResectionUI::signalChangeFiducial,
            this, &MainWindow::changeFiducialsTool);

    connect(m_objRegImgless->m_objRegUIImgless->m_qtbwRegistration,&QTabWidget::currentChanged,
            this,&MainWindow::changeFiducialsTool);

    connect(m_objReg->m_objRegUI->m_qtbwRegistration,&QTabWidget::currentChanged,
            this,&MainWindow::changeFiducialsTool);
    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData,
            &cameraData::signalToolNotFound, toolwindow, &toolwindowui::slotToolNotFound);
    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData,
            &cameraData::signalFemurRefNotFound, toolwindow, &toolwindowui::slotFemurRefNotFound);
    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData,
            &cameraData::signalTibiaRefNotFound, toolwindow, &toolwindowui::slotTibiaRefNotFound);


    connect(toolwindow, &toolwindowui::signalRemoveFRefActors,
            toolwindow->m_objfiducialsWindow, &fiducialswindow::slotRemoveFRefActors);
    connect(toolwindow, &toolwindowui::signalRemoveTRefActors,
            toolwindow->m_objfiducialsWindow, &fiducialswindow::slotRemoveTRefActors);
    connect(toolwindow, &toolwindowui::signalRemoveToolActors,
            toolwindow->m_objfiducialsWindow, &fiducialswindow::slotRemoveToolActors);

    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalFiducials,
            toolwindow->m_objfiducialsWindow, &fiducialswindow::slotFiducials);
    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalFRefZ,
            toolwindow, &toolwindowui::slotFRefZ);
    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTRefZ,
            toolwindow, &toolwindowui::slotTRefZ);
    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalToolZ,
            toolwindow, &toolwindowui::slotToolZ);

    connect(this, &MainWindow::signalInitialiseRestAPI,
            m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController, &restAPIController::InitializedataFetchFromRestAPI);

    connect(m_qpbInitialGapAssmnt, &QPushButton::clicked, this,&MainWindow::onInitGapButtonClicked);
    connect(this, &MainWindow::switchUI, m_objGapAssmt, &GapAssessmentInterface::resetUI);

    connect(this, &MainWindow::switchUI, m_objGapBal, &GapBalInterface::resetUI);
    connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::sendPlaneParameters, m_objResection->m_objResProcess, &ResectionVisualization::generatePlanes);
    // connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::sendPlaneParameters,
    //   m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotgeneratePlanes);
    connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::signalPlanesforBoneCut,
            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotPlanesforBoneCut);
    connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::sendResectionDepths, m_objResection->m_objRes, &ResectionUI::receiveResDepths);


    connect(this, &MainWindow::gap_balancing_initialization, m_objGapBal, &GapBalInterface:: initializegapbalslot);


    connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::set_text_gapinterface,
            m_objGapBal, &GapBalInterface::set_text_afterInitialvalues);

    connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::set_resectiondepths,
            m_objGapBal, &GapBalInterface::setResectionDepthsInitially);

    connect(m_objCommonDataClass->m_objDatabaseclass,   &DatabaseClass::signalToResetGapbalancing,
            this,            &MainWindow::checkAndResetGapBalancing);


    //parvathy
    //imagebased bool passing to gapbalancing for loading stl
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalpatientfirsttime,
            m_objGapBal->m_objGapBalViz,&GapBalVisualisation::slotpatientfirsttime);

    //---- commented
    //imageless bool passing to gapbalancing for loading stl
    connect(m_objRegImgless,&RegInterfaceImgless::signalimagelessreg, m_objGapBal->m_objGapBalViz,&GapBalVisualisation::slotimagelessreg);


    //	connect(m_qpbRegistration, &QPushButton::clicked, m_objReg, &RegInterfaceClass::slotRender);

    //---------------------- resection connects -------------------//

    connect(this, &MainWindow::switchUI, m_objResection, &ResectionInterface::resetUI);
    //imagebased bool passing to gapbalancing for loading stl
    connect(m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalpatientfirsttime,
            m_objResection->m_objResProcess,&ResectionVisualization::slotpatientfirsttime);

    //imageless bool passing to gapbalancing for loading stl
    connect(m_objRegImgless,&RegInterfaceImgless::signalimagelessreg, m_objResection->m_objResProcess ,&ResectionVisualization::slotimagelessreg);

    connect(m_objResection->m_objRes, &ResectionUI::toolOrientFemur, this, [this](){
        m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->m_qstrAnatomy = "Femur";
    });
    connect(m_objResection->m_objRes, &ResectionUI::toolOrientTibia, this, [this](){
        m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->m_qstrAnatomy = "Tibia";
    });

    connect(m_objResection->m_objResProcess, &ResectionVisualization::signalResInstruction, this, &MainWindow::slotResInstruction);

    connect(m_objResection->m_objResProcess, &ResectionVisualization::signalForReconFemur, this, [this](){
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData,  &cameraData::signalDivotFemur,
                m_objResection->m_objResProcess, &ResectionVisualization::slotDivotFemur);
    });

    connect(m_objResection->m_objResProcess, &ResectionVisualization::signalForDisconFemur, this, [this](){
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData,  &cameraData::signalDivotFemur,
                   m_objResection->m_objResProcess, &ResectionVisualization::slotDivotFemur);
    });

    connect(m_objResection->m_objResProcess, &ResectionVisualization::signalForReconTibia, this, [this](){
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData,  &cameraData::signalDivotTibia,
                m_objResection->m_objResProcess, &ResectionVisualization::slotDivotTibia);
    });

    connect(m_objResection->m_objResProcess, &ResectionVisualization::signalDisconTibia, this, [this](){
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData,  &cameraData::signalDivotTibia,
                   m_objResection->m_objResProcess, &ResectionVisualization::slotDivotTibia);
    });

    connect(m_objCommonDataClass, &CommonDataClass::sigresectionPlanePlan,
            m_objGapBal->m_objGapBalProc->m_objImplantplanesloader, &ImplantPlanesLoader::slotplanningplanes);//For passing planes to gap balancing from planning


    connect(m_objCommonDataClass, &CommonDataClass::sigresectionPlanePlan,
            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotplanningplanes);//For passing planes to gap assessment from planning

    connect(m_qpbGapBalancing, &QPushButton::clicked, this,&MainWindow::onGapBalancingButtonClicked);


    connect(this, &MainWindow::signalWorkflowMode,
            m_objGapAssmt, &GapAssessmentInterface::slotWorkflowMode);

    connect(this, &MainWindow::signalStlPaths,
            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotStlPaths);
    connect(this, &MainWindow::signalStlPaths,
            m_objResection->m_objResProcess, &ResectionVisualization::slotImageBasedSTLPath);
    connect(this, &MainWindow::signalStlPaths,
            m_objGapBal->m_objGapBalProc, &GapBalProcessing::slotImageBasedSTLPath);

    //    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackTibiaBone,
    //            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotTrackTibiaBone);
    //    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackTibiaBone,
    //            m_objGapAssmt->m_objGapAssessmentUI, &GapAssessmentUI::slotTrackTibiaBone);


    //added
    connect(m_objRegImgless, &RegInterfaceImgless::signalSelectedAnatomy,
            this, &MainWindow::slotSelectedAnatomy);
    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalSendCheckpointreq,
            this, &MainWindow::slotSendCheckpointreq);
    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalPointCollectreq,
            this, &MainWindow::slotPointCollectreq);
    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalCollectLine,
            this, &MainWindow::slotCollectLine);
    connect(m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling, &BoneScaling::signalPointTransform,
            this, &MainWindow::slotPointTransform);

    //    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathFemur,
    //            m_objRegImgless->m_objVerifImgless, &VerificationImageless::slotImagelessSTLpathFemur);
    //    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathTibia,
    //            m_objRegImgless->m_objVerifImgless, &VerificationImageless::slotImagelessSTLpathTibia);

    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathFemur,
            this, &MainWindow::slotImagelessSTLpathFemur);
    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathTibia,
            this, &MainWindow::slotImagelessSTLpathTibia);

    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathFemur,
            this->m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotImagelessSTLpathFemur);
    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathTibia,
            this->m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotImagelessSTLpathTibia);

    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathFemur,
            this->m_objGapBal->m_objGapBalProc, &GapBalProcessing::slotImagelessSTLpathFemur);
    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathTibia,
            this->m_objGapBal->m_objGapBalProc, &GapBalProcessing::slotImagelessSTLpathTibia);

    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathFemur,
            m_objResection->m_objResProcess, &ResectionVisualization::slotImagelessSTLpathFemur);
    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalImagelessSTLpathTibia,
            m_objResection->m_objResProcess, &ResectionVisualization::slotImagelessSTLpathTibia);

    connect(m_objRegImgless->m_objRegImplmtImgless->m_objBoneSizeCalculation, &boneSizeCalculation::femurDimensionsCalculated, m_objGapBal, &GapBalInterface::slotFemurSize);

    connect(this, &MainWindow::signalLoadResectedBone,
            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotLoadResectedBone);

    qDebug()<<" here ";
    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalHipCollect,
            this, &MainWindow::slotHipCollect);

    // new hip
    connect(m_objReg->m_objRegImplmt->m_objHipCenterUI->m_objHipCenterApi, &hipcenterapi::signalConnectionStatus,
            this->m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::slotConnectionStatus);

    connect(m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::sendWorldCoordinates,
            m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling, &BoneScaling::writeWorldCoordinatesToStruct);

    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::transformedlandmark_transfer,
            m_objRegImgless->m_objVerifImgless, &VerificationImageless::storing_transformedLandmarks);

    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::transformedlandmark_transfer_tibia,
            m_objRegImgless->m_objVerifImgless, &VerificationImageless::storing_transformedLandmarks_tibia);

    connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signalForPLaneload,
            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotforplaneload);

    connect(m_objGapBal->m_objGapBalProc, &GapBalProcessing::signalCaptureboolchange,
            m_objGapAssmt->m_objGapAssessmentUI, &GapAssessmentUI::oncaptureboolchange);

    connect(m_objGapAssmt->m_objGapAssessmentUI, &GapAssessmentUI::resetTransformsinBalancing,
            m_objGapBal->m_objGapBalProc, &GapBalProcessing::resetAllTransforms);

    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalPatchPolydata,
            m_objRegImgless->m_objVerifImgless, &VerificationImageless::slotPatchPolydata);

    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalPatchPolydata,
            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotPatchPolydata);

    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalPatchPolydata,
            m_objGapBal->m_objGapBalProc, &GapBalProcessing::slotPatchPolydata);

    connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalPatchPolydata,
            m_objResection->m_objResProcess, &ResectionVisualization::slotPatchPolydata);

    connect(m_objResection->m_objRes, &ResectionUI::signalResAnatomy,
            this, &MainWindow::slotResAnatomy);

    connect(m_objPatientDBM->m_objDbManager, &PatienttableUI::signalNewPatient,
            this, &MainWindow::slotNewPatient);

    connect(this, &MainWindow::signalResetData,
            m_objResection->m_objResProcess, &ResectionVisualization::slotResetData);

    connect(this, &MainWindow::signalResetData,
            m_objResection, &ResectionInterface::resetUI);

    connect(this, &MainWindow::signalResetData,
            m_objRegImgless, &RegInterfaceImgless::slotResetData);

    connect( m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController,  &restAPIController::signalPopup,
             this, &MainWindow::CameraPopup);

    connect( m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController,  &restAPIController::signalPopupClose,
             this, &MainWindow::CloseCameraPopup);




}


void MainWindow::slotResAnatomy(QString a)
{
    qDebug()<<" setting res anatomy "<<a;
    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->m_qstrAnatomy = a;

}

void MainWindow::slotStartRMSE(vtkSmartPointer<vtkPolyData> polyData, QString anatomy)
{
    SPDLOG_INFO("slotStartRMSE: {}",anatomy.toUtf8().constData());
    qDebug() << "anatomy in slotStartRMSE : " <<anatomy;
    m_objRMSEWorker->m_objrmsevcalculation->startRMSELoop(anatomy, 10);  // run every 100 ms
}

void MainWindow::slotHipCollect(int stat)
{

    if( stat == 1){
        m_objReg->m_objRegImplmt->m_objHipcenter->positions.clear();
        m_objReg->m_objRegImplmt->m_objHipcenter->rotations.clear();
        SPDLOG_INFO("slotHipCollect imageless ");
        qDebug()<<" hip slot imageless ";
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalHipdata,
                m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::slotHipDataImgLess);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalMarkerPositionHip,
                m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::slotMarkerPositionHip);
        connect(m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::signalErrorHip,
                m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotErrorHip);
        connect(m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::signalHipPositionDone,
                m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotHipCenterDone);
        connect(m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::signalHipPositionDone,
                m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::slotHipCenterDone);
    }
    else if (stat == 0){

        SPDLOG_INFO("slotHipCollect disconnecting ");
        qDebug()<<" hip slot disconnecting ";
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalHipdata,
                   m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::slotHipDataImgLess);
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalMarkerPositionHip,
                   m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::slotMarkerPositionHip);
        disconnect(m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::signalHipPositionDone,
                   m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotHipCenterDone);
        disconnect(m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::signalHipPositionDone,
                   m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::slotHipCenterDone);
        disconnect(m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::signalErrorHip,
                   m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotErrorHip);
    }
}

void MainWindow::slotToolSettingsSave(QStringList toolSettings)
{
    int toolType;
    int toolID;

    if (toolSettings.size() >= 3) {
        qDebug()<<" print setting "<<toolSettings.at(0) <<toolSettings.at(1)<<toolSettings.at(2).toInt();
        toolID = toolSettings.at(0).toInt();
        toolType = toolSettings.at(2).toInt();
        isToolIPSet = true;
    }
    else {
        SPDLOG_INFO("slotToolSettingsSave::ToolSettings does not contain enough values ");
        qWarning() << "toolSettings does not contain enough values.";
        //QMessageBox::warning(nullptr, "Missing Tool Info","Tool Settings does not contain enough values. Please update the value in settings");

        QString msg = "Tool Settings does not contain enough values." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Missing Tool Info", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();


    }

    if(isToolIPSet){
        if(toolType == 1) {
            SPDLOG_INFO("setting tool: {} ", toolID);
            qDebug()<<" setting tool " <<toolID;
            m_toolID = toolID;
            m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected.toolID = m_toolID;
            m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->toolID = m_toolID;
            m_objReg->m_objRegImplmt->toolId = m_toolID;
            m_objRegImgless->m_objRegImplmtImgless->toolId = m_toolID;
        }
        else if (toolType == 2) {
            SPDLOG_INFO("tool setting femur: {} ", toolID);
            qDebug()<<" setting femur " <<toolID;
            m_femurRef = toolID;
            m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected.femurRef = m_femurRef;
            m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->femurRef = m_femurRef;
            m_objReg->m_objRegImplmt->femurRef = m_femurRef;
            m_objRegImgless->m_objRegImplmtImgless->femurRef = m_femurRef;
        }
        else if(toolType == 3) {
            SPDLOG_INFO("tool setting tibia: {} ", toolID);
            qDebug()<<" setting tibia "<<toolID;
            m_tibiaRef = toolID;
            m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected.tibiaRef = m_tibiaRef;
            m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->tibiaRef = m_tibiaRef;
            m_objReg->m_objRegImplmt->tibiaRef = m_tibiaRef;
            m_objRegImgless->m_objRegImplmtImgless->tibiaRef = m_tibiaRef;
        }
        isToolIPSet = false;
    }
}


void MainWindow::slotCameraSettingsSave(QStringList cameraSettings)
{
    qDebug()<<" cam details updated ";
    SPDLOG_INFO("slotCameraSettingsSave");

    if (cameraSettings.size() >= 2) {
        m_serverIP = cameraSettings.at(0);                  // IP address
        m_serverPort = cameraSettings.at(1).toInt();        // Port converted to int
        isCamIPSet = true;
    } else {
        // Handle error: not enough values
        qWarning() << "Camera Settings does not contain enough values.";
        //QMessageBox::warning(nullptr, "Missing Camera Info","cameraSettings does not contain enough values. Please update the value in settings");
        QString msg = "Camera Settings does not contain enough values. Please update the value in settings." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Missing Camera Info", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();


        SPDLOG_INFO("cameraSettings does not contain enough values.");
    }

    if(isCamIPSet){
        m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->serverIP = m_serverIP;
        m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->serverPort = m_serverPort;
        m_objReg->m_objRegImplmt->serverIP = m_serverIP;
        m_objReg->m_objRegImplmt->serverPort = m_serverPort;
        m_objReg->m_objRegImplmt->m_objHipCenterUI->serverIP = m_serverIP;
        m_objReg->m_objRegImplmt->m_objHipCenterUI->serverPort = m_serverPort;
        m_objReg->m_objRegImplmt->m_objHipCenterUI->m_objHipCenterApi->serverIP = m_serverIP;
        m_objReg->m_objRegImplmt->m_objHipCenterUI->m_objHipCenterApi->serverPort = m_serverPort;
        m_objRegImgless->m_objRegImplmtImgless->serverIP = m_serverIP;
        m_objRegImgless->m_objRegImplmtImgless->serverPort = m_serverPort;
        m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless->serverIP = m_serverIP;
        m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless->serverPort = m_serverPort;

        isCamIPSet = false;
    }

}

void MainWindow::readValuesfromStruct()
{
    QString configDir = QDir::currentPath() + "/Config_TKA";
    QString configPath = configDir + "/config_Registration";

    // Ensure the directory exists
    QDir dir(configDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QSettings settings(configPath, QSettings::IniFormat);

    // Read current values from INI (use existing member variables as defaults)
    settings.beginGroup("Parameters");
    m_minimumRequiredFrames = settings.value("minimumRequiredFrames", m_minimumRequiredFrames).toInt();
    m_maximumHipPoints      = settings.value("maximumHipPoints", m_maximumHipPoints).toInt();
    m_minimumHipError       = settings.value("minimumHipError", m_minimumHipError).toDouble();
    m_distanceThreshold     = settings.value("distanceThreshold", m_distanceThreshold).toDouble();
    m_neighbourhoodRadius   = settings.value("neighbourhoodRadius",m_neighbourhoodRadius).toDouble();
    m_minPts                = settings.value("minPts",m_minPts).toDouble();

    // Write current member values back to INI (update any changes)
    settings.setValue("minimumRequiredFrames", m_minimumRequiredFrames);
    settings.setValue("maximumHipPoints", m_maximumHipPoints);
    settings.setValue("minimumHipError", m_minimumHipError);
    settings.setValue("distanceThreshold", m_distanceThreshold);

    settings.setValue("neighbourhoodRadius", m_neighbourhoodRadius);
    settings.setValue("minPts", m_minPts);
    settings.endGroup();


    qDebug()<<" vals bhavya "<<m_minimumHipError<<m_minimumRequiredFrames<<m_distanceThreshold<<m_maximumHipPoints;

    m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless->distanceThreshold
            = m_distanceThreshold;
    m_objRegImgless->m_objRegImplmtImgless->distanceThreshold
            = m_distanceThreshold;
    m_objRegImgless->m_objRegImplmtImgless->minimumHipError=  m_minimumHipError  ;
    m_objRegImgless->m_objRegImplmtImgless->minimumRequiredFrames=m_minimumRequiredFrames;
    m_objRegImgless->m_objRegUIImgless->maximumHipPoints=m_maximumHipPoints;
    m_objReg->m_objRegImplmt->m_objHipcenter->minimumRequiredFrames=m_minimumRequiredFrames;

    m_objRegImgless->m_objRegImplmtImgless->neighbourhood_raidus = m_neighbourhoodRadius;
    m_objRegImgless->m_objRegImplmtImgless->minPts = m_minPts;





}

void MainWindow::getButtonEnableStatus(bool status)
{
    qDebug()<<" getButtonEnableStatus";
    m_blEnableImgless = status;

}

void MainWindow::onResectionVerifyClicked(int bonetype)
{
    SPDLOG_INFO("onResectionVerifyClicked , {} ",bonetype );;
    qDebug() << "inside mainwindow on resection verify button clicked";
    qDebug() << "bone type is : " << bonetype;
    if (bonetype == 0 || bonetype == 4) {
        m_objRegImgless->m_objRegImplmtImgless->m_anatomy = "Femur";
        m_objRegImgless->m_objRegImplmtImgless->onVerifyCheckptClicked();

        double rmseValue = m_objRegImgless->m_objRegImplmtImgless->rmse;

        QString rmseString = QString::number(rmseValue, 'f', 2);

        if ( m_objRegImgless->m_objRegImplmtImgless->checkpointdone)
        {
            QString coloredRmse;
            if (rmseValue == 0.0) {
                coloredRmse = "<span style='color:white;'>-</span>";
            } else if (rmseValue < 0.5) {
                coloredRmse = "<span style='color:green;'>" + rmseString + "</span>";
                emit  m_objResection->m_objResProcess->signalForReconFemur();
            } else {
                coloredRmse = "<span style='color:red;'>" + rmseString + "</span>";
            }

            m_objResection->m_objRes->m_rmseLabel->setTextFormat(Qt::RichText);
            m_objResection->m_objRes->m_rmseLabel->setText("Checkpoint RMSE: " + coloredRmse + " mm");


        }




    } else {
        m_objRegImgless->m_objRegImplmtImgless->m_anatomy = "Tibia";
        m_objRegImgless->m_objRegImplmtImgless->onVerifyCheckptClicked();

        double rmseValue = m_objRegImgless->m_objRegImplmtImgless->rmse;
        QString rmseString = QString::number(rmseValue, 'f', 2);

        if ( m_objRegImgless->m_objRegImplmtImgless->checkpointdone)
        {
            QString coloredRmse;
            if (rmseValue == 0.0) {
                coloredRmse = "<span style='color:white;'>-</span>";
            } else if (rmseValue < 0.5) {
                coloredRmse = "<span style='color:green;'>" + rmseString + "</span>";
                emit m_objResection->m_objResProcess->signalForReconTibia();
            } else {
                coloredRmse = "<span style='color:red;'>" + rmseString + "</span>";
            }
            m_objResection->m_objRes->m_rmseLabel->setTextFormat(Qt::RichText);
            m_objResection->m_objRes->m_rmseLabel->setText("Checkpoint RMSE: " + coloredRmse + " mm");

        }


    }

}
void MainWindow::apply_logging_configuration(const QString &filePath)
{
    QMap<QString, QString> config;

    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open file:" << filePath;
    }

    QXmlStreamReader xml(&file);

    while (!xml.atEnd() && !xml.hasError()) {
        QXmlStreamReader::TokenType token = xml.readNext();

        if (token == QXmlStreamReader::StartElement) {
            if (xml.name() == "param") {
                QString id = xml.attributes().value("id").toString();
                QString value = xml.attributes().value("value").toString();
                config.insert(id, value);
                qDebug() << "Read config: id=" << id << " value=" << value;
            }
        }
    }

    if (xml.hasError()) {
        qWarning() << "XML Error:" << xml.errorString();
    }

    file.close();

    std::string logtype = config.value("type", "daily").toStdString(); // Default to "daily"
    std::string loglevel = config.value("enabled", "info").toStdString();   // Default to "info"
    // Default values

    // Parse configuration
    if (config.contains("logtype")) {
        logtype = config["logtype"].toStdString();

    }
    if (config.contains("loglevel")) {
        loglevel = config["loglevel"].toStdString();
    }

    spdlog::level::level_enum level;
    if (loglevel == "trace") {
        level = spdlog::level::trace;
    } else if (loglevel == "debug") {
        level = spdlog::level::debug;
    } else if (loglevel == "info") {
        level = spdlog::level::info;
    } else if (loglevel == "warn") {
        level = spdlog::level::warn;
    } else if (loglevel == "error") {
        level = spdlog::level::err;
    } else if (loglevel == "critical") {
        level = spdlog::level::critical;
    } else if (loglevel == "off"){
        level = spdlog::level::off; // Default to off if not matched
    }

    std::shared_ptr<spdlog::logger> logger;
    //! SPD event logger.
    /*! A logger for tracking the events in application for back and next button  clicks */
    std::shared_ptr<spdlog::logger> event_logger;

    if (logtype == "daily") {

        auto daily_logger = std::make_shared<spdlog::sinks::daily_file_sink_mt>("logs/daily.txt", 0, 0);
        logger = std::make_shared<spdlog::logger>("TKA", daily_logger);
        logger->flush_on(spdlog::level::info);

    } else if (logtype == "rotating") {
        auto rotating_logger =std::make_shared<spdlog::sinks::rotating_file_sink_mt>("logs/rotating.log", 1024 * 1024 * 5, 3);
        logger = std::make_shared<spdlog::logger>("TKA", rotating_logger);
        logger->flush_on(spdlog::level::info);

    } else if (logtype == "single") {
        auto single_logger = std::make_shared<spdlog::sinks::basic_file_sink_mt>("logs/Log.txt");
        logger = std::make_shared<spdlog::logger>("TKA", single_logger);
        logger->flush_on(spdlog::level::info);
    }

    logger->set_level(level);

    auto event_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("Event_log/eventlog.txt", true);//path of event log and file name
    event_logger = std::make_shared<spdlog::logger>("Event_logger", event_sink);
    event_logger->set_level(spdlog::level::info);  // Always log at 'info' level for event log
    event_logger->flush_on(spdlog::level::info);
    spdlog::register_logger(logger);
    spdlog::register_logger(event_logger);
    spdlog::set_default_logger(logger);
    qDebug() << "Configured logger with type:" << QString::fromStdString(logtype) << "and level:" << QString::fromStdString(loglevel);
}

void MainWindow::UpdateDateTime()
{
    //    qDebug()<<"UpdateDateTime";

    QDateTime currentDateTime = QDateTime::currentDateTime();

    QTime time = currentDateTime.time();
    QString timeString = time.toString("h:mm AP");

    QDate date = currentDateTime.date();
    QString dateString = date.toString("d MMM yyyy");

    m_qlblTime->setText(timeString);
    m_qlblDate->setText(dateString);
}

void MainWindow::OnScreenshotClicked()
{
    qDebug()<<"Screen grab";

    //       QPixmap pixmap = this->grab(); //normal widget//wont work for opengl widget

    QScreen *screen = QGuiApplication::primaryScreen();
    QPixmap pixmap = screen->grabWindow(this->winId()); //grab whole window (incl. opengl widgets)

    QString qstrFilename = QFileDialog::getSaveFileName(this, "Save Screenshot", "", "PNG Files (*.png);;JPEG Files (*.jpg)");

    if (!qstrFilename.isEmpty()) {
        if (pixmap.save(qstrFilename)) {
            //            QMessageBox::information(this, "Screenshot Saved",
            //                                     "Screenshot successfully saved to:\n" + qstrFilename);
            QString msg = "Screenshot successfully saved to:\n" + qstrFilename;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Screenshot Saved", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        } else {
            //            QMessageBox::warning(this, "Save Failed",
            //                                 "Could not save screenshot to:\n" + qstrFilename);
            QString msg = "Could not save screenshot to:\n" + qstrFilename;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Save Failed", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        }
    }
}

void MainWindow::OnLaserStatusClicked()
{
    qDebug()<<"Laser status slot";
    lasercallingfunction();

}

void MainWindow::lasercallingfunction()
{
    qDebug() << "calling this function";

    QNetworkAccessManager mgr;
    QNetworkRequest request(QUrl(QString("http://%1:%2/Lasers?data={\"Mode\":\"2\"}")
                                 .arg(m_objCamIPConfig->m_serverIP)
                                 .arg(m_objCamIPConfig->m_serverPort)));

    QNetworkReply *reply = mgr.get(request);

    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    QString response = QString(reply->readAll()).trimmed();
    qDebug() << "Laser Response:" << response;

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(response.toUtf8(), &parseError);

    if (!doc.isNull() && doc.isObject()) {
        QJsonObject obj = doc.object();
        int statusInt = obj.value("Status").toString().toInt();
        qDebug() << "Laser Status:" << statusInt;

        if (statusInt == 3) {
            m_objReg->m_objRegImplmt->m_objLaserCaller->stopLasers(m_objCamIPConfig->m_serverIP,
                                                                   m_objCamIPConfig->m_serverPort);
        } else if (statusInt == 4) {
            m_objReg->m_objRegImplmt->m_objLaserCaller->makeCall(m_objCamIPConfig->m_serverIP,
                                                                 m_objCamIPConfig->m_serverPort);
        }
    } else {
        qWarning() << "Invalid JSON! Error:" << parseError.errorString();
    }

    reply->deleteLater();
}

void MainWindow::slotNewPatient()
{
    qDebug()<<" select button clicked .. ";

    if(m_qstrImageMode == "0"){
        newPatient= true;
        // m_qstrImageMode = 0 image less
        qDebug()<<" image less clearing prev vals";
        m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless->clearHipCenterScene();
        //        emit signalResetData();
    }
    else if(m_qstrImageMode == "1"){
        // m_qstrImageMode = 1 image based
        qDebug()<<" image based clearing prev vals";
    }



}

// Show the popup only if not acknowledged yet
void MainWindow::CameraPopup()
{
    if (!cameraErrorBox && !cameraErrorAcknowledged) {
        cameraErrorBox = new QMessageBox(this);
        cameraErrorBox->setIcon(QMessageBox::Warning);
        cameraErrorBox->setWindowTitle("Camera Error");
        cameraErrorBox->setText("Unable to retrieve camera data, Please check connection");
        cameraErrorBox->setStandardButtons(QMessageBox::Ok);
        cameraErrorBox->setAttribute(Qt::WA_DeleteOnClose);

        connect(cameraErrorBox, &QMessageBox::finished, this, [this]() {
            cameraErrorBox = nullptr;
            cameraErrorAcknowledged = true;  // user has seen and closed the popup for current disconnect
        });

        cameraErrorBox->show();
    }
}

// Close the popup and reset acknowledgment if camera reconnects
void MainWindow::CloseCameraPopup()
{
    if (cameraErrorBox) {
        cameraErrorBox->close();
        cameraErrorBox = nullptr;
    }
    cameraErrorAcknowledged = false;  // reset because camera is back
}






void MainWindow::OnSettingsClicked()
{
    SPDLOG_INFO("On Settings Clicked.");
    qDebug()<<"OnSettingsClicked";
    m_objSettings->exec();
}

void MainWindow::OnHelpClicked()
{
    SPDLOG_INFO("On Help Clicked.");
    qDebug()<<"OnHelpClicked";
}

void MainWindow::OnExitClicked()
{
    SPDLOG_INFO("On Exit Clicked.");
    qDebug()<<"OnExitClicked";
    m_qswMainWidget->setCurrentIndex(8);
    m_qwHeader->hide();
    qlblMessage->setText("Login");
    m_objLogin->m_objLoginUI->m_qpbSignIn->setChecked(false);
    //    m_objLogin->m_objLoginUI->m_qplineEditUserName->clear();
    //    m_objLogin->m_objLoginUI->m_qplineEditUserPw->clear();
    if(isFullScreen())
    {
        showNormal();
    }

}

//fullscreen when maximize button clicked
void MainWindow::changeEvent(QEvent *event) {
    if (event->type() == QEvent::WindowStateChange) {
        auto *stateEvent = static_cast<QWindowStateChangeEvent*>(event);

        if (windowState() & Qt::WindowMaximized) {
            showFullScreen();
        } else if (!(windowState() & Qt::WindowFullScreen)) {
            showNormal();
        }
    }
    QMainWindow::changeEvent(event);
}

//commented by anagha 04-04-2025
void MainWindow::onRegistrationButtonClicked()
{
    qDebug()<<"MainWindow::onRegistrationButtonClicked";

    SPDLOG_INFO("On Registration Button Clicked.");
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objGapAssmt->m_objGapAssessmentUI, nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objResection->m_objResProcess, nullptr);

    qDebug()<<"onRegistrationButtonClicked"<<m_blVerStatus<<m_qstrVerAnatomy;

    if(m_blVerStatus == true)
    {
        qDebug()<<"REG clicked start rmse for ...."<<m_qstrVerAnatomy;
        SPDLOG_INFO("onRegistrationButtonClicked(start rmse for ver): {}",m_blVerStatus,m_qstrVerAnatomy.toUtf8().constData());
        m_objRMSEWorker->m_objrmsevcalculation->startRMSELoop(m_qstrVerAnatomy, 10);  // run every 100 ms
    }
    else {
        qDebug()<<"REG clicked STOP RMSE";
        SPDLOG_INFO("onRegistrationButtonClicked(stop rmse in ver): {}",m_blVerStatus,m_qstrVerAnatomy.toUtf8().constData());
        m_objRMSEWorker->m_objrmsevcalculation->stopRMSELoop();
    }

    //---------------- Image-based-------------//

    if(m_qstrImageMode == "1")
    {
        SPDLOG_INFO("On Registration Button Clicked: Image based");
        connect( m_objReg->m_objRegImplmt->m_objCheckpointCaller, &CheckpointCaller::signalCheckPointPos,  m_objReg->m_objRegImplmt, &RegImplementation::slotCheckpointPosReceivedimg); //santhoshi
        connect(m_objReg->m_objRegImplmt->m_objCheckpointCaller, &CheckpointCaller::signalCheckPointStatus,
                m_objReg->m_objRegImplmt, &RegImplementation::slotCheckPointStatus);

        connect(&m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected, &registerDataCollected::signalRefSpaceCoordsFemur,
                this->m_objReg->m_objRegImplmt, &RegImplementation::slotRefSpaceCoords_Femur);
        connect(&m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected, &registerDataCollected::signalRefSpaceCoordsTibia,
                this->m_objReg->m_objRegImplmt, &RegImplementation::slotRefSpaceCoords_Tibia);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalToolNotFound,
                m_objReg->m_objRegImplmt, &RegImplementation::slotIsToolFound);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolF,
                m_objReg->m_objRegImplmt, &RegImplementation::slotToolOrientFemur);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolT,
                m_objReg->m_objRegImplmt, &RegImplementation::slotToolOrientTibia);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolF,
                this->m_objReg->m_objVerificationUi, &verificationui::slotToolOrientFemur);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolT,
                this->m_objReg->m_objVerificationUi, &verificationui::slotToolOrientTibia);

        connect(m_objReg->m_objVerificationUi, &verificationui::tibiaToolPositionComputed,
                m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::receiveTibiaToolPosition);
        connect(m_objReg->m_objVerificationUi, &verificationui::femurToolPositionComputed,
                m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::receiveFemurToolPosition);
        connect(m_objReg->m_objVerificationUi, &verificationui::signaldicomDataLoaded,
                m_objRMSEWorker, &RMSEWorker::slotdicomDataLoaded);
        connect(m_objReg->m_objRegImplmt, &RegImplementation::signalEnableRMSECalculation,
                m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::setEnableRMSECalculation);
        connect(m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::rmseCalculated,
                m_objReg->m_objVerificationUi, &verificationui::updateRMSEText);

        // disconnecting imageless
        disconnect(&m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected, nullptr, this->m_objRegImgless->m_objRegImplmtImgless, nullptr);
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objRegImgless->m_objRegImplmtImgless,nullptr);
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objRegImgless->m_objVerifImgless, nullptr);
        disconnect(m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::signalPlotFilteredPts,
                   m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::slotPlotFilteredPts);


        m_objReg->startRender();
        qDebug()<<"onRegistrationButtonClicked; imagebased";
        m_objResection->m_objRes->qvblRes->removeWidget(toolwindow);
        m_objGapAssmt->m_objInitalGapRightpanel->qvblMain->removeWidget(toolwindow);
        m_objRegImgless->m_objRegUIImgless->qvblReg->removeWidget(toolwindow);

        m_objReg->m_objRegUI->qvblReg->addWidget(toolwindow,35);
        changeFiducialsTool(m_objReg->m_objRegUI->m_qtbwRegistration->currentIndex());

        m_qswMainWidget->setCurrentIndex(3); //image-based

        m_objReg->m_objRegUI->eventlogger->info("Registration Femur Checkpoint");
        m_objReg->m_objRegUI->eventlogger->flush();

        emit m_objReg->m_objRegImplmt->signalRegInstruction(0,0,"", false);
        //    toolwindow->m_objfiducialsWindow->drawQuadrantGraph();
        m_objReg->m_objRegImplmt->m_objLaserCaller->makeCall(m_objCamIPConfig->m_serverIP, m_objCamIPConfig->m_serverPort);
        if (m_objReg->m_objRegUI->isFirstTime){
            SPDLOG_INFO("Selected in Registration:: Checkpoint");
            qDebug() << "Selected in Registration: " << "Checkpoint";
            m_objReg->m_objRegUI->eventlogger->info("Registration Femur Checkpoint");
            m_objReg->m_objRegUI->eventlogger->flush();
            m_objReg->m_objRegUI->isFirstTime = false;
        }

        emit signalInitialiseRestAPI();

        //parvathy 14-01-2025
        emit m_objAnnotation->m_objmdiHolderMPR->m_objlandmarkpoints->landmarkDataSignalReg(m_objAnnotation->m_objmdiHolderMPR->m_objlandmarkpoints->landmarkData);

    }

    //---------------- Imageless-------------//

    else
    {
        if (newPatient)
        {
            emit signalResetData();
            newPatient = false;
            disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, this->m_objRegImgless->m_objRegImplmtImgless, nullptr);
        }

        /// for whiteside line & ap axis
        connect(&m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected, &registerDataCollected::signalLineFemur,
                this->m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotLineFemur);
        connect(&m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected, &registerDataCollected::signalLineTibia,
                this->m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotLineTibia);



        disconnect(
                    m_objReg->m_objRegImplmt->m_objCheckpointCaller,
                    &CheckpointCaller::signalCheckPointPos,
                    m_objRegImgless->m_objRegImplmtImgless,
                    &RegImplImageless::slotCheckpointPosReceivedimgless
                    );


        SPDLOG_INFO("On Registration Button Clicked: Image less");
        connect(m_objReg->m_objRegImplmt->m_objCheckpointCaller,&CheckpointCaller::signalCheckPointPos,m_objRegImgless->m_objRegImplmtImgless,  // <- receiver object
                &RegImplImageless::slotCheckpointPosReceivedimgless);//santhoshi




        connect(m_objReg->m_objRegImplmt->m_objCheckpointCaller, &CheckpointCaller::signalCheckPointStatus,
                m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotCheckPointStatus);
        connect(&m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected, &registerDataCollected::signalRefSpaceCoordsFemur,
                this->m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotRefSpaceCoords_Femur);
        connect(&m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected, &registerDataCollected::signalRefSpaceCoordsTibia,
                this->m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotRefSpaceCoords_Tibia);

        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolF,
                m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotToolOrientFemur);

        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolT,
                m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotToolOrientTibia);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolF,
                m_objRegImgless->m_objVerifImgless, &VerificationImageless::slotToolOrientFemur);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolT,
                m_objRegImgless->m_objVerifImgless, &VerificationImageless::slotToolOrientTibia);
        connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalToolNotFound,
                m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::slotIsToolFound);
        connect(m_objReg->m_objRegImplmt->m_objHipcenter, &Hipcenter::signalPlotFilteredPts,
                m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::slotPlotFilteredPts);


        connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::tibiaToolPositionComputed,
                m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::receiveTibiaToolPosition);
        connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::femurToolPositionComputed,
                m_objRMSEWorker->m_objrmsevcalculation,&RMSEvcalculation::receiveFemurToolPosition);
        connect(m_objRegImgless->m_objVerifImgless, &VerificationImageless::signaldicomDataLoaded,
                m_objRMSEWorker, &RMSEWorker::slotdicomDataLoaded);
        connect(m_objRegImgless->m_objRegImplmtImgless, &RegImplImageless::signalEnableRMSECalculation,
                m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::setEnableRMSECalculation);
        connect(m_objRMSEWorker->m_objrmsevcalculation, &RMSEvcalculation::rmseCalculated,
                m_objRegImgless->m_objVerifImgless, &VerificationImageless::updateRMSEText);

        // disconnecting image based
        disconnect(&m_objReg->m_objRegImplmt->objjsonOtherData.objRegisterDataCollected, nullptr, this->m_objReg->m_objRegImplmt, nullptr);
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objReg->m_objRegImplmt, nullptr);
        disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, this->m_objReg->m_objVerificationUi, nullptr);

        m_objRegImgless->startRender();
        qDebug()<<"onRegistrationButtonClicked; imageless";
        m_qswMainWidget->setCurrentIndex(7); //imageless reg

        m_objResection->m_objRes->qvblRes->removeWidget(toolwindow);
        m_objGapAssmt->m_objInitalGapRightpanel->qvblMain->removeWidget(toolwindow);
        m_objReg->m_objRegUI->qvblReg->removeWidget(toolwindow);

        m_objRegImgless->m_objRegUIImgless->qvblReg->addWidget(toolwindow,35);
        changeFiducialsTool(m_objRegImgless->m_objRegUIImgless->m_qtbwRegistration->currentIndex());

        m_objRegImgless->m_objRegUIImgless->eventlogger->info("Registration Femur Checkpoint");
        m_objRegImgless->m_objRegUIImgless->eventlogger->flush();

        emit m_objRegImgless->m_objRegImplmtImgless->signalRegInstruction(0,0,"", false);
        //    toolwindow->m_objfiducialsWindow->drawQuadrantGraph();
        m_objReg->m_objRegImplmt->m_objLaserCaller->makeCall(m_objCamIPConfig->m_serverIP, m_objCamIPConfig->m_serverPort);
        if (m_objRegImgless->m_objRegUIImgless->isFirstTime){
            SPDLOG_INFO("Selected in Registration:: Checkpoint");
            qDebug() << "Selected in Registration: " << "Checkpoint" <<m_objRegImgless->m_objRegUIImgless->m_anatomy;
            m_objRegImgless->m_objRegUIImgless->eventlogger->info("Registration Femur Checkpoint");
            m_objRegImgless->m_objRegUIImgless->eventlogger->flush();
            m_objRegImgless->m_objRegUIImgless->isFirstTime = false;
        }

        emit signalInitialiseRestAPI();

        m_objRegImgless->setFocusPolicy(Qt::StrongFocus);
        m_objRegImgless->setFocus();
        m_objRegImgless->installEventFilter(m_objRegImgless->keyFilter);
        //qApp->installEventFilter(m_objRegImgless->keyFilter);
    }

    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_vtkstlReaderFemur->SetFileName("");
    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_vtkstlReaderFemur->Update();
    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_vtkstlReaderTibia->SetFileName("");
    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_vtkstlReaderTibia->Update();
}


void MainWindow::getLoadedDicomPath(const QString &qstrDcmFull, const QString &qstrDcmFemur, const QString qstrDcmTibia, const QString qsselKnee)
{

    m_qstrLoadedDcm = qstrDcmFull;
    m_qstrFemurDcm = qstrDcmFemur;
    m_qstrTibiaDcm = qstrDcmTibia;
    m_qstrSelKnee = qsselKnee;

    SPDLOG_INFO("Get Loaded DicomPath: {} {} {} {}",m_qstrLoadedDcm.toUtf8().constData(),qstrDcmTibia.toUtf8().constData(), qstrDcmFemur.toUtf8().constData(), m_qstrSelKnee.toUtf8().constData() );
    qDebug()<<"getLoadedDicomPath in mainwindow: "<<m_qstrLoadedDcm<<qstrDcmFemur<<qstrDcmTibia<<m_qstrSelKnee;
    emit signalDicomTest(m_qstrFemurDcm,m_qstrLoadedDcm,m_qstrSelKnee);//show femur as default
}

void MainWindow::getLoadedStlPath(/*const QString &qstrStlFull,*/ const QString &qstrStlFemur, const QString qstrStlTibia)
{
    qDebug()<<"getLoadedStlPath";

    if(m_qstrImageMode == "1")
    {
        //m_qstrLoadedStl = qstrStlFull; //full knee
        m_qstrFemurStl = qstrStlFemur;
        m_qstrTibiaStl = qstrStlTibia;
        SPDLOG_INFO("Get Loaded Stl path: Segmented Femur/Tibia STL: {} {} ",m_qstrFemurStl.toUtf8().constData(),m_qstrTibiaStl.toUtf8().constData());

        qDebug()<<"Segmented Femur/Tibia STL"<<m_qstrFemurStl<<m_qstrTibiaStl;

        emit signalStlPaths(m_qstrFemurStl, m_qstrTibiaStl); //show femur as default
    }
}

void MainWindow::selectedAnnotationTab(int index)
{
    qDebug() << "selectedAnnotationTab" << index;


    m_annotTabIndex = index;

    if (m_annotTabIndex == 0) {
        SPDLOG_INFO("selectedAnnotationTab:femur: {} ",index);
        qDebug() << "annot tab - femur";
        m_objAnnotation->m_objmdiHolderMPR->ClipTibiaFemur(index);
    } else if (m_annotTabIndex == 1) {
        SPDLOG_INFO("selectedAnnotationTab:tibia: {} ",index);
        qDebug() << "annot tab - tibia";
        m_objAnnotation->m_objmdiHolderMPR->ClipTibiaFemur(index);
    }
}

//this function is not used
void MainWindow::selectedRegistrationTab(int index)
{
    qDebug()<<"selectedRegistrationTab"<<index;

    m_regTabIndex = index;
}

void MainWindow::changeFiducialsTool(int index)
{
    SPDLOG_INFO("changeFiducialsTool ");
    if(m_qpbRegistration->isChecked()){
        if(index == 1){
            toolwindow->qlblF->setVisible(false);
            toolwindow->qlblP->setVisible(true);
            toolwindow->qlblT->setObjectName("m_objlblF");
            toolwindow->qlblT->setVisible(true);
            toolwindow->qsliderF->setVisible(false);
            toolwindow->qsliderT->setVisible(true);
            toolwindow->qsliderTool->setVisible(true);
        }else {
            toolwindow->qlblF->setVisible(true);
            toolwindow->qlblP->setVisible(true);
            toolwindow->qlblT->setVisible(false);
            toolwindow->qsliderF->setVisible(true);
            toolwindow->qsliderT->setVisible(false);
            toolwindow->qsliderTool->setVisible(true);
        }
    }else if(m_qpbResection->isChecked()){
        if(index == 2){
            toolwindow->qlblF->setVisible(false);
            toolwindow->qlblP->setVisible(true);
            toolwindow->qlblT->setVisible(true);
            toolwindow->qlblT->setObjectName("m_objlblF");
            toolwindow->qsliderF->setVisible(false);
            toolwindow->qsliderT->setVisible(true);
            toolwindow->qsliderTool->setVisible(true);
        }else {
            toolwindow->qlblF->setVisible(true);
            toolwindow->qlblP->setVisible(true);
            toolwindow->qlblT->setVisible(false);
            toolwindow->qsliderF->setVisible(true);
            toolwindow->qsliderT->setVisible(false);
            toolwindow->qsliderTool->setVisible(true);
        }
    }
}

void MainWindow::switchMode(const QString& qstrImageMode)
{
    m_objRMSEWorker->m_objrmsevcalculation->stopRMSELoop();
    SPDLOG_INFO("Mode: {} ", qstrImageMode.toUtf8().constData());

    qDebug()<<"switchMode in MW"<<qstrImageMode;
    m_qstrImageMode = qstrImageMode;

    emit signalWorkflowMode(m_qstrImageMode);
    emit signalRegMode(m_qstrImageMode); //to pass to reg interface
    emit signalModeGapBal(m_qstrImageMode);//to pass to gapbal interface
    emit switchUI();

    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->isPlaneLoaded = false;

    if (m_qstrImageMode == "0")
    {
        //        if(m_blEnableImgless)
        //        {
        //            qDebug()<<"Imageless m_blEnableImgless"<<m_blEnableImgless;
        //            m_blEnableImgless = false; //reset

        m_qpbAnnotation->setEnabled(false);
        m_qpbPlanning->setEnabled(false);
        m_qpbAnnotation->setCheckable(false);
        m_qpbPlanning->setCheckable(false);

        m_qpbRegistration->setEnabled(false); //anagha //T to F
        m_qpbInitialGapAssmnt->setEnabled(true);
        m_qpbGapBalancing->setEnabled(true);
        m_qpbResection->setEnabled(false); //anagha //T to F
        m_qpbFinalGapAssmnt->setEnabled(true);


        //        }
        //        else {
        //            qDebug()<<"imagelss not yet enabled";


        //            m_qpbAnnotation->setEnabled(false);
        //            m_qpbPlanning->setEnabled(false);
        //        }
        qDebug()<<"Imageless";  SPDLOG_INFO(" Imageless Mode");
        m_qpbAnnotation->setEnabled(false);
        m_qpbPlanning->setEnabled(false);

        m_qpbAnnotation->setCheckable(false);
        m_qpbPlanning->setCheckable(false);

    }

    else if(m_qstrImageMode == "1")
    {
        qDebug()<<"Imagebased";  SPDLOG_INFO(" Imagebased Mode");
        m_qpbAnnotation->setEnabled(true);
        m_qpbPlanning->setEnabled(true);

        m_qpbAnnotation->setCheckable(true);
        m_qpbPlanning->setCheckable(true);

        //page2->setImageMode(1);
    }


    m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless->clearHipCenterScene();

}

void MainWindow::onResectionClicked()
{
    SPDLOG_INFO(" onResectionClicked");
    m_objRegImgless->stopRender();
    m_objReg->stopRender();
    m_objRMSEWorker->m_objrmsevcalculation->stopRMSELoop();
    m_objGapBal->m_objGapBalProc->sendPlanesToResection();


    qDebug()<<"start of onResectionClicked";
    m_objResection->initializeResection();

    //    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->m_qstrAnatomy = "Femur";

    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objReg->m_objRegImplmt,  nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objReg->m_objVerificationUi, nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objRegImgless->m_objRegImplmtImgless,  nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objRegImgless->m_objVerifImgless, nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objGapAssmt->m_objGapAssessmentUI, nullptr);

    // Connect camera tracking signals for resection page
    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolF,
            m_objResection->m_objResProcess, &ResectionVisualization::slotToolOrientFemur);
    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackToolT,
            m_objResection->m_objResProcess, &ResectionVisualization::slotToolOrientTibia);
    //connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData,  &cameraData::signalDivotFemur,
            //m_objResection->m_objResProcess, &ResectionVisualization::slotDivotFemur);
    //connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData,  &cameraData::signalDivotTibia,
            //m_objResection->m_objResProcess, &ResectionVisualization::slotDivotTibia);





    m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->m_imageMode = m_qstrImageMode;

    if ( m_qstrImageMode == "1")
    {
        SPDLOG_INFO(" onResectionClicked image based");
        //image based
        m_objResection->m_objResProcess->trasnformationmatrix_point_femur = m_objReg->m_objRegImplmt->icpEigenMatrixF ;
        m_objResection->m_objResProcess->trasnformationmatrix_point_tibia = m_objReg->m_objRegImplmt->icpEigenMatrixT ;

        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->ptRegmatrixF = m_objReg->m_objRegImplmt->icpEigenMatrixF ;
        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->ptRegmatrixT = m_objReg->m_objRegImplmt->icpEigenMatrixT ;

        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->readRegValues(m_objReg->m_objRegImplmt->worldlandmarkPointsFemur,
                                                                                               m_objReg->m_objRegImplmt->worldlandmarkPointsTibia);

    }
    else {

        SPDLOG_INFO(" onResectionClicked image less");
        m_objResection->m_objResProcess->trasnformationmatrix_point_femur = m_objRegImgless->m_objRegImplmtImgless->eigenMatFem ;
        m_objResection->m_objResProcess->trasnformationmatrix_point_tibia = m_objRegImgless->m_objRegImplmtImgless->eigenMatTib ;

        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->whitesideStart[0] = m_objRegImgless->m_objRegImplmtImgless->whitesideStart[0];
        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->whitesideStart[1] = m_objRegImgless->m_objRegImplmtImgless->whitesideStart[1];
        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->whitesideStart[2] = m_objRegImgless->m_objRegImplmtImgless->whitesideStart[2];
        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->whitesideEnd[0] = m_objRegImgless->m_objRegImplmtImgless->whitesideEnd[0];
        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->whitesideEnd[1] = m_objRegImgless->m_objRegImplmtImgless->whitesideEnd[1];
        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->whitesideEnd[2] = m_objRegImgless->m_objRegImplmtImgless->whitesideEnd[2];

        m_objResection->m_objResProcess->m_objDynamicResWorker->m_objDynamicRes->readRegValues(m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsFemur_imgless,
                                                                                               m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsTibia_imgless);
        //        m_objResection->m_objResProcess->femurCutDone = false;

        if(m_objResection->m_objResProcess->imagelessregdone){
            m_objResection->m_objResProcess->slotItem(2);
            m_objResection->m_objResProcess->onResetClicked();
            m_objResection->m_objResProcess->slotItem(0);
            m_objResection->m_objResProcess->onResetClicked();
            QModelIndex currentIndex = m_objResection->m_objRes->m_qtableviewResection->selectionModel()->currentIndex();
            m_objResection->m_objRes->onSelectionChanged(currentIndex);
            m_objResection->m_objResProcess->slotItem(currentIndex.row());
        }

    }

    //    emit m_objResection->m_objRes->signalItem(0);
    qDebug()<<"end of onResectionClicked";

}

void MainWindow::onGapBalancingButtonClicked()
{
    SPDLOG_INFO(" onGapBalancingButtonClicked");
    qDebug()<<"m_qstrImageMode"<<m_qstrImageMode;
    m_objRMSEWorker->m_objrmsevcalculation->stopRMSELoop();

    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objReg->m_objRegImplmt,  nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objRegImgless->m_objRegImplmtImgless,  nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr,
               m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr,
               m_objGapAssmt->m_objGapAssessmentUI, nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objResection->m_objResProcess, nullptr);

    m_qswMainWidget->setCurrentIndex(5);
    handleMessage("Use the buttons to adjust the implant as desired"); //

    QString currentPatientId = m_objCommonDataClass->m_objDatabaseclass->m_selectedPatientId;


    disconnect( m_objGapBal->m_objGapBalUI->col1top_btn_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1top_btn_right, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1btm_btn_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1btm_btn_right, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1top_btn_up, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1top_btn_down, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1btm_btn_up, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1btm_btn_down, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1top_btn_up_right, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1top_btn_up_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1btm_btn_down_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col1btm_btn_down_right, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2top_btn_up_right, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2top_btn_up_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2btm_btn_down_right, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2btm_btn_down_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2top_btn_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2top_btn_right, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2btm_btn_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2btm_btn_right, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2top_btn_up, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2top_btn_down, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2btm_btn_up, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col2btm_btn_down, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col3_btn_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col3_btn_right, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col3btm_btn_left, nullptr, nullptr, nullptr);
    disconnect( m_objGapBal->m_objGapBalUI->col3btm_btn_right, nullptr, nullptr, nullptr);

    m_objResection->m_objResProcess->isBalancingDone = true;

    m_objResection->m_objResProcess->resetFemurToOriginal();

    //image based
    if ( m_qstrImageMode == "1")
    {
        SPDLOG_INFO(" onGapBalancingButtonClicked imagebased");
        m_objGapBal->mode = "1";

        //        if (currentPatientId != m_lastGapBalancingPatientId) {
        qDebug()<<"mcleared ";
        if(!m_objReg->m_objRegImplmt->worldlandmarkPointsFemur.isEmpty() && !m_objReg->m_objRegImplmt->worldlandmarkPointsTibia.isEmpty())
        {

            if (!m_objGapAssmt->m_objGapAssessmentUI->tibiaFlexion.isIdentity() && !m_objGapAssmt->m_objGapAssessmentUI->tibiaExtension.isIdentity() )
            {
                qDebug()<<"mcleared 1";
                m_objGapBal->m_objGapBalProc->trasnformationmatrix_point_femur = m_objReg->m_objRegImplmt->icpEigenMatrixF ;
                m_objGapBal->m_objGapBalProc->trasnformationmatrix_point_tibia = m_objReg->m_objRegImplmt->icpEigenMatrixT ;
                m_objGapBal->m_objGapBalProc->varus_deg =   m_objGapAssmt->m_objGapAssessmentUI->m_varus_deg;
                m_objGapBal->m_objGapBalProc->medial_laxity =   m_objGapAssmt->m_objGapAssessmentUI->m_medial_laxity;
                m_objGapBal->m_objGapBalProc->medial_laxity_flex = m_objGapAssmt->m_objGapAssessmentUI->m_medial_laxity_flex;
                m_objGapBal->m_objGapBalProc->lateral_laxity = m_objGapAssmt->m_objGapAssessmentUI->m_lateral_laxity;
                m_objGapBal->m_objGapBalProc->lateral_laxity_flex = m_objGapAssmt->m_objGapAssessmentUI->m_lateral_laxity_flex;
                m_objGapBal->m_objGapBalProc->tibiaFlex = m_objGapAssmt->m_objGapAssessmentUI->tibiaFlexion;
                m_objGapBal->m_objGapBalProc->tibiaEx = m_objGapAssmt->m_objGapAssessmentUI->tibiaExtension;

                m_objGapBal->m_objGapBalProc->m_worldlandmarkPointsFemurSpace.clear();
                m_objGapBal->m_objGapBalProc->m_worldlandmarkPointsTibiaSpace.clear();

                m_objGapBal->m_objGapBalProc->m_worldlandmarkPointsFemurSpace =  m_objReg->m_objRegImplmt->worldlandmarkPointsFemur;
                m_objGapBal->m_objGapBalProc->m_worldlandmarkPointsTibiaSpace=  m_objReg->m_objRegImplmt->worldlandmarkPointsTibia;

                emit gap_balancing_initialization(); //aamir}
            }

        }

        //            m_lastGapBalancingPatientId = currentPatientId;
        //            m_objGapBal->m_objGapBalViz->m_bpatientfirsttime = true;
        //        }
        //        else {
        //            qDebug() << "Already initialized for patient:" << currentPatientId << " - Skipping reinitialization.";
        //        }

        m_objReg->stopRender();
    }
    else if(m_qstrImageMode == "0")
    {
        SPDLOG_INFO(" onGapBalancingButtonClicked imageless");
        m_objGapBal->mode = "0";
        m_objRegImgless->stopRender();



        qDebug()<<"imagelessmode"<<m_qstrImageMode;

        //        if(!m_GapBlancingInitialzedImageless){

        //            m_GapBlancingInitialzedImageless = true;
        //            m_objGapBal->m_objGapBalProc->resetAllTransforms();

        if(!m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsFemur_imgless.isEmpty() &&
                !m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsTibia_imgless.isEmpty())
        {
            if (!m_objGapAssmt->m_objGapAssessmentUI->tibiaFlexion.isIdentity() && !m_objGapAssmt->m_objGapAssessmentUI->tibiaExtension.isIdentity() )
            {
                m_objGapBal->m_objGapBalProc->trasnformationmatrix_point_femur = m_objRegImgless->m_objRegImplmtImgless->trasnformationmatrix_point_femur ;
                m_objGapBal->m_objGapBalProc->trasnformationmatrix_point_tibia = m_objRegImgless->m_objRegImplmtImgless->trasnformationmatrix_point_tibia ;
                m_objGapBal->m_objGapBalProc->tibiaFlex = m_objGapAssmt->m_objGapAssessmentUI->tibiaFlexion;
                m_objGapBal->m_objGapBalProc->tibiaEx = m_objGapAssmt->m_objGapAssessmentUI->tibiaExtension;

                m_objGapBal->m_objGapBalProc->varus_deg = CommonStorage::instance().get_native_varus();
                m_objGapBal->m_objGapBalProc->varus_deg_tibia = CommonStorage::instance().get_native_varus_tibia();
                m_objGapBal->m_objGapBalProc->m_bool_changed = m_objGapAssmt->m_objGapAssessmentUI->m_bool_changed;
                m_objGapBal->m_objGapBalProc->medial_laxity = CommonStorage::instance().get_ext_med();
                m_objGapBal->m_objGapBalProc->medial_laxity_flex = CommonStorage::instance().get_flex_med();
                m_objGapBal->m_objGapBalProc->lateral_laxity = CommonStorage::instance().get_ext_lat();
                m_objGapBal->m_objGapBalProc->lateral_laxity_flex = CommonStorage::instance().get_flex_lat();


                //varusvalgustype
                m_objGapBal->m_objGapBalProc->femur_varusvalgus_Type = CommonStorage::instance().get_FemurvarusvalgusType();
                m_objGapBal->m_objGapBalProc->tibia_varusvalgus_Type = CommonStorage::instance().get_TibiavarusvalgusType();

                m_objGapBal->m_objGapBalProc->m_worldlandmarkPointsFemurSpace.clear();
                m_objGapBal->m_objGapBalProc->m_worldlandmarkPointsTibiaSpace.clear();

                m_objGapBal->m_objGapBalProc->m_worldlandmarkPointsFemurSpace =  m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsFemur_imgless;
                m_objGapBal->m_objGapBalProc->m_worldlandmarkPointsTibiaSpace =  m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsTibia_imgless;

                qDebug() << "Imageless Mode:" << m_qstrImageMode << " - Initializing gap balancing for patient:" << currentPatientId;
                emit gap_balancing_initialization();
            }
            //                        m_objGapBal->m_objGapBalViz->imagelessregdone= true;

            //            }
        }
    }

    QModelIndex currentIndex = m_objGapBal->m_objGapBalUI->m_qtableviewGapBal->selectionModel()->currentIndex();
    m_objGapBal->m_objGapBalUI->onTableClicked(currentIndex);

    qDebug()<<"onGapBalancingButtonClicked";
}

void MainWindow::isVerSelected(bool status, QString anatomy, int tableitem)
{
    qDebug()<<"isVerSelected"<<status<<anatomy;//<<tableitem;

    m_blVerStatus = status;
    m_qstrVerAnatomy = anatomy;

    SPDLOG_INFO("isVerSelected: {}",status,anatomy.toUtf8().constData(),tableitem);

    m_objRegImgless->m_objVerifImgless->showHidebones(m_qstrVerAnatomy);

    if(m_blVerStatus == true)
    {
        qDebug()<<"start rmse for ...."<<m_qstrVerAnatomy;
        SPDLOG_INFO("isVerSelected: {}",status,anatomy.toUtf8().constData(),tableitem);
        m_objRMSEWorker->m_objrmsevcalculation->startRMSELoop(m_qstrVerAnatomy, 10);  // run every 100 ms
    }
    else {
        qDebug()<<"STOP RMSE";
        SPDLOG_INFO("isVerSelected: {}",status,anatomy.toUtf8().constData(),tableitem);
        m_objRMSEWorker->m_objrmsevcalculation->stopRMSELoop();
    }
}

void MainWindow::enableReg_Cdvr(bool status)
{
    qDebug()<<"******** enableReg_Cdvr"<<status;
    m_qpbRegistration->setEnabled(true);
    m_qpbResection->setEnabled(true);

    m_objPatientDBM->m_objPatientReg->m_qpbNext->setEnabled(true);

    qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
    qlblMessage->setText("Patient selected. Please Click Registration");
    qlblMessage->update();
}

void MainWindow::displayPatDetails(QStringList qstrlistpat)
{
    qDebug()<<"displayPatDetails"<<qstrlistpat.at(0)<<qstrlistpat.at(1)<<
              qstrlistpat.at(2)<<qstrlistpat.at(3);

    m_qlblPatID->setText(qstrlistpat.at(0));
    m_qlblPatName->setText(qstrlistpat.at(1) + ",");
    m_qlblPatGender->setText(qstrlistpat.at(2));
    m_qlblPatAge->setText(qstrlistpat.at(3) + "Y,"); //25Y
}

void MainWindow::slotSelKnee(const QString qstrSelKnee)
{
    m_qlblPatKneeSel->setText("Op.side: " + qstrSelKnee);
}

void MainWindow::exitApplication()
{
    qDebug()<<"exitApplication";

}

void MainWindow::annotationtabselectionslot()
{
    connect(m_objAnnotation->m_objannotation->m_qtbwAnnotation,&QTabWidget::currentChanged,
            this,&MainWindow::selectedAnnotationTab);
}

void MainWindow::planningstlpathslot()
{
    qDebug()<<"planningstlpathslot";
    //    connect(m_objviewerParent->m_objmdiHolderMPR->m_objthreeDView->m_objThreeDRender, &ThreeDRender::femurstlpathsignal,
    //           &m_objTKAMainWindow->m_ThreeDView, &TKAThreeDView::femurstlpathslot);
    //    connect(m_objviewerParent->m_objmdiHolderMPR->m_objthreeDView->m_objThreeDRender, &ThreeDRender::tibiastlpathsignal,
    //           &m_objTKAMainWindow->m_ThreeDView, &TKAThreeDView::tibiastlpathslot);
}

void MainWindow::CheckpointInstruction(double rmse)
{
    m_lastRMSE = rmse;
    SPDLOG_INFO(" Checkpoint RMSE from mainwindow: {} ",m_lastRMSE );
    qDebug()<<" Checkpoint RMSE from mainwindow"<<m_lastRMSE;
    if (rmse > 1.0) {
        qlblMessage->setStyleSheet("QLabel#msgfooter { color: red; }");
        qlblMessage->setText("Checkpoint has moved");
        SPDLOG_INFO(" Checkpoint has moved" );
    }
}

void MainWindow::slotRegInstruction(int windowID, int landmarkID, QString anatomy, bool status)
{
    qDebug()<<" changing instruction slot "<<landmarkID<<status<<anatomy<<windowID;
    SPDLOG_INFO("  changing instruction slot" );

    // checkpoint window
    if (windowID == 0){
        if(status && landmarkID == 0){
            qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
            qlblMessage->setText(" CheckPoint collection Done");
            qlblMessage->update();
            player->play();
        }
        else if (status && landmarkID == 1) {
            qlblMessage->setStyleSheet("QLabel#msgfooter { color: red; }");
            qlblMessage->setText(" CheckPoint moved");
            qlblMessage->update();
        }
        else if (status && landmarkID == 2) {
            qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
            qlblMessage->setText(" CheckPoint correct");
            qlblMessage->update();
            player->play();
        }
        else if (status && landmarkID == 3) {
            qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
            qlblMessage->setText(" Verify CheckPoint position");
            qlblMessage->update();
        }
        else if (!status){
            qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
            qlblMessage->setText("Please place the tool on checkpoint and press Capture Point button");
            qlblMessage->update();
        }
    }
    // femur registration window
    else if(windowID == 1 && anatomy == "Femur"){
        if(landmarkID == F_HIPCENTER){
            if( (status && (m_objRegImgless->m_objRegUIImgless->m_progressBar->value() == 100)) || (status && (m_objRegImgless->static_clicked == 1 || m_objReg->static_clicked_image == 1))){
                qDebug() << "before hip center done";
                qDebug() << m_objRegImgless->m_objRegImplmtImgless->m_objHipCenterUI_imgless->numberofCollectedPtsHip;
                qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
                qlblMessage->setText("Hip Center collection done ");
                qlblMessage->update();
                m_objRegImgless->static_clicked = 0;
                m_objReg->static_clicked_image = 0;
                player->play();

            }
            else{
                qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
                qlblMessage->setText("Please rotate the femur bone while pressing Capture Point button ");
                qlblMessage->update();
            }
        }
        else if(landmarkID >F_HIPCENTER && landmarkID < F_WHITESIDE_LINE){
            if(status){
                qDebug()<<" true "<<landmarkID<<status;

                qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
                qlblMessage->setText("Point collection done ");
                qlblMessage->update();
                player->play();

            }
            else {

                qDebug()<<" false "<<landmarkID<<status;

                qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
                qlblMessage->setText("Please place the tool on the point shown in screen and press Capture Point button ");
                qlblMessage->update();
            }
        }
        else if(landmarkID == F_WHITESIDE_LINE){
            if(status){
                qDebug()<<" true "<<landmarkID<<status;

                qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
                qlblMessage->setText("Whiteside line collection done ");
                qlblMessage->update();
                player->play();

            }
            else {

                qDebug()<<" false "<<landmarkID<<status;

                qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
                qlblMessage->setText("Please place tool in alignment with the line shown and press Capture button ");
                qlblMessage->update();
            }
        }
        else if (m_objRegImgless->m_objRegImplmtImgless->missing_check)
        {
            qlblMessage->setStyleSheet("QLabel#msgfooter { color: Red; }");
            qlblMessage->setText("Missing Point Registration ");
            qlblMessage->update();
        }
        else{
            if(status){
                qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
                qlblMessage->setText("Surface collection done");
                qlblMessage->update();
                player->play();

            }
            else {
                qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
                qlblMessage->setText("Please sweep tool on the area shown in screen while pressing Capture button ");
                qlblMessage->update();
            }
        }
    }
    // tibia registration window
    else if(windowID == 1 && anatomy == "Tibia"){
        if( landmarkID < T_AP_AXIS){
            if(status){
                qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
                qlblMessage->setText("Point collection done ");
                qlblMessage->update();
                player->play();

            }
            else {
                qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
                qlblMessage->setText("Please place the tool on the point shown in screen and press Capture button ");
                qlblMessage->update();
            }
        }
        else if(landmarkID == T_AP_AXIS){
            if(status){
                qDebug()<<" true "<<landmarkID<<status;

                qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
                qlblMessage->setText("AP axis collection done ");
                qlblMessage->update();
                player->play();

            }
            else {

                qDebug()<<" false "<<landmarkID<<status;

                qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
                qlblMessage->setText("Please place tool in alignment with the line shown and press Capture button ");
                qlblMessage->update();
            }
        }
        else if (m_objRegImgless->m_objRegImplmtImgless->missing_check)
        {
            qlblMessage->setStyleSheet("QLabel#msgfooter { color: Red; }");
            qlblMessage->setText("Missing Point Registration ");
            qlblMessage->update();
        }
        else{
            if(status){
                qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
                qlblMessage->setText("Surface collection done");
                qlblMessage->update();
                player->play();

            }
            else {
                qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
                qlblMessage->setText("Please sweep tool on the area shown in screen while pressing Capture button ");
                qlblMessage->update();
            }
        }
    }
    // verification window
    else if(windowID ==2){
        qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
        qlblMessage->setText("Please place the tool on the point shown in screen ");
        qlblMessage->update();
    }

}

void MainWindow::slotResInstruction(QString anatomy, bool isGapBalDone, bool isVerifyClicked, bool status)
{
    //qDebug() << "slotResInstruction" << anatomy << isGapBalDone << isVerifyClicked << status;
    if(isGapBalDone) {
        QString color = status ? "green" : "red";
        QString verdict = status ? "overlaps" : "doesn't overlap";

        qlblMessage->setStyleSheet(QString("QLabel#msgfooter { color: %1; }").arg(color));
        qlblMessage->setText(QString("Tool plane %1 with %2 plane").arg(verdict, anatomy));
        qlblMessage->update();
    }else{
        if(isVerifyClicked){
            qlblMessage->setStyleSheet(QString("QLabel#msgfooter { color: white ; }"));
            qlblMessage->setText(QString("Use the tool tip to check the RMSE of resected bone"));
            qlblMessage->update();
        }else{
            qlblMessage->setStyleSheet(QString("QLabel#msgfooter { color: white ; }"));
            qlblMessage->setText(QString("Verify checkpoint and proceed to resection"));
            qlblMessage->update();
        }
    }
}

void MainWindow::onInitGapButtonClicked()
{
    SPDLOG_INFO("onInitialGapButtonClicked" );
    qDebug()<<"onInitialGapButtonClicked";

    m_qswMainWidget->setCurrentIndex(4);
    m_objGapAssmt->m_qswGapAssRtPanel->setCurrentIndex(0);
    emit m_objReg->m_objRegImplmt->signalEnableRMSECalculation(false);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objReg->m_objRegImplmt,  nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objReg->m_objVerificationUi, nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objRegImgless->m_objRegImplmtImgless,  nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objRegImgless->m_objVerifImgless, nullptr);
    disconnect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, nullptr, m_objResection->m_objResProcess, nullptr);

    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackTibiaBone,
            m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::slotTrackTibiaBone);
    connect(m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalTrackTibiaBone,
            m_objGapAssmt->m_objGapAssessmentUI, &GapAssessmentUI::slotTrackTibiaBone);

    m_objRMSEWorker->m_objrmsevcalculation->stopRMSELoop();

    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->ptRegmatrixF.Identity();
    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->ptRegmatrixT.Identity();
    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_worldlandmarkPointsFemur.clear();
    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_worldlandmarkPointsTibia.clear();
    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_camPointsFemur.clear();
    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_camPointsTibia.clear();


    if (m_objGapAssmt->m_objGapAssessmentUI->tibiaFlexion.isIdentity() && m_objGapAssmt->m_objGapAssessmentUI->tibiaExtension.isIdentity() )
    {
        SPDLOG_INFO("onInitialGap tibaflex & tibext matrix is identity" );
        qDebug()<<"inside not identity";
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->isPlaneLoaded = false;
    }

    //---------------- Image-based-------------//
    if(m_qstrImageMode == "1")
    {
        SPDLOG_INFO("onInitialGap image based" );
        //image based
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->ptRegmatrixF = m_objReg->m_objRegImplmt->icpEigenMatrixF /*m_objReg->m_objRegImplmt->trasnformationmatrix_point_femur*/;
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->ptRegmatrixT = m_objReg->m_objRegImplmt->icpEigenMatrixT /*m_objReg->m_objRegImplmt->trasnformationmatrix_point_tibia*/;

        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_worldlandmarkPointsFemur =  m_objReg->m_objRegImplmt->worldlandmarkPointsFemur;
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_worldlandmarkPointsTibia =  m_objReg->m_objRegImplmt->worldlandmarkPointsTibia;
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_camPointsFemur =  m_objReg->m_objRegImplmt->imageLandmarkPointsFemur;
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_camPointsTibia =  m_objReg->m_objRegImplmt->imageLandmarkPointsTibia;



        emit m_objCommonDataClass->sigresectionPlanePlan(m_objCommonDataClass->m_vtkfemuredges, m_objCommonDataClass->m_vtkfemtransform,m_objCommonDataClass->m_vtktibedges, m_objCommonDataClass->m_vtktibtransform, m_objCommonDataClass->impthickfem_ant, m_objCommonDataClass->impthickfem_post);

        m_objReg->stopRender();
        m_objReg->m_objRegUI->qvblReg->removeWidget(toolwindow);
    }
    else {
        SPDLOG_INFO("onInitialGap image less" );

        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->ptRegmatrixF = m_objRegImgless->m_objRegImplmtImgless->eigenMatFem;
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->ptRegmatrixT = m_objRegImgless->m_objRegImplmtImgless->eigenMatTib;
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_worldlandmarkPointsFemur =  m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsFemur_imgless;
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_worldlandmarkPointsTibia =  m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsTibia_imgless;
        //        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_camPointsFemur =  m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->imageLandmarkPointsFemur_imgless;
        //        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_camPointsTibia =  m_objRegImgless->m_objRegImplmtImgless->m_objBoneScaling->imageLandmarkPointsTibia_imgless;



        m_objRegImgless->stopRender();
        m_objRegImgless->m_objRegUIImgless->qvblReg->removeWidget(toolwindow);
    }

    m_objResection->m_objRes->qvblRes->removeWidget(toolwindow);
    m_objGapAssmt->m_objInitalGapRightpanel->qvblMain->addWidget(toolwindow,35);

    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->initialise();
    m_objGapAssmt->m_objGapAssessmentUI->LoadBoneSTl();

    //new added aamir
    m_objGapBal->m_objGapBalProc->sendPlanesToResection();

    // start rendering timers
    m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->startRenderingTimer->start();
    m_objGapAssmt->m_objGapAssessmentUI->startRenderingTimerGA_UI->start();

    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->boneTracking = true;

    QModelIndex currentIndex = m_objGapAssmt->m_objInitalGapRightpanel->m_qtableviewInitalGap->selectionModel()->currentIndex();
    emit m_objGapAssmt->m_objInitalGapRightpanel->m_qtableviewInitalGap->clicked(currentIndex);

    qDebug()<<"end of ;onInitialGapButtonClicked; ";
}

void MainWindow::slotSelectedAnatomy(QString anatomy)
{
    SPDLOG_INFO("slotSelectedAnatomy: {} " , anatomy.toUtf8().constData() );
    m_objReg->m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->m_qstrAnatomy = anatomy;
}

void MainWindow::slotSendCheckpointreq(QString serverIP, int serverPort, int toolId, int femurRef, QString type)
//void MainWindow::slotSendCheckpointreq(QString serverIP, int serverPort, int toolId, int femurRef)
{

    SPDLOG_INFO("slotSendCheckpointreq: {} {} {} {} {}" , serverIP.toUtf8().constData() ,serverPort, toolId, femurRef, type.toUtf8().constData());
    m_objReg->m_objRegImplmt->m_objCheckpointCaller->sendRequest(serverIP, serverPort, toolId, femurRef, type);
}

void MainWindow::slotPointCollectreq(QString currentUrl, QString m_anatomy)
{
    SPDLOG_INFO("slotPointCollectreq");

    // when point collection is done in imageless reg, start gap assesment
    if(isRegistrationDone)
    {
        m_objGapAssmt->m_objGapAssessmentUI->m_objBoneTracking->m_wfMode = "0";
        isRegistrationDone = false;
    }

    m_objReg->m_objRegImplmt->objjsonOtherData.isPtReq = true;
    m_objReg->m_objRegImplmt->objjsonOtherData.sendRequestOther(currentUrl, m_anatomy);
}

void MainWindow::slotCollectLine(QString url, QString anatomy)
{
    qDebug()<<" collecting line from main window ";
    m_objReg->m_objRegImplmt->objjsonOtherData.isPtReq = false;
    m_objReg->m_objRegImplmt->objjsonOtherData.sendRequestOther(url, anatomy);

}

void MainWindow::slotPointTransform(QVector<ImageLandmarkPoint> imageLandmarkPointsFemur, QVector<WorldLandmarkPoint> worldlandmarkPointsFemur, QString m_anatomy)
{
    SPDLOG_INFO("slotPointTransform transforming points imageless  ");
    qDebug()<<" transforming points imageless ";

    m_objReg->m_objRegImplmt->objregTransformation.rigiTransformImgless(imageLandmarkPointsFemur, worldlandmarkPointsFemur, m_anatomy); // testing
}

void MainWindow::slotImagelessSTLpathFemur(QString a)
{
    qDebug()<<" PATH RECIEVED MainWindow ------------------------------------------------------------";
    SPDLOG_INFO("slotImagelessSTLpathFemur : {}  ", femurImagelessSTL.toUtf8().constData());
    femurImagelessSTL = a;
    qDebug()<<" slot obtained in main "<<femurImagelessSTL<<tibiaTimagelessSTL;

}

void MainWindow::slotImagelessSTLpathTibia(QString a)
{
    qDebug()<<" PATH RECIEVED MainWindow ------------------------------------------------------------";
    SPDLOG_INFO("slotImagelessSTLpathTibia : {}  ", tibiaTimagelessSTL.toUtf8().constData());
    tibiaTimagelessSTL = a;
    qDebug()<<" slot obtained in main "<<femurImagelessSTL<<tibiaTimagelessSTL;

}



void MainWindow::handleMessage(const QString &message)
{
    qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
    qlblMessage->setText(message);
    qlblMessage->update();
}

void MainWindow::removeMessage(const QString &message)
{
    qlblMessage->clear();
}

void MainWindow::setLandmarkPoints()
{
    qDebug()<< "setLandmarkPoints";

    //get annotated data from XML and pass to Planning module
    qDebug()<<"get annotated data from XML and pass to Planning module";
    m_objPlanning->m_ThreeDView.m_objPlanningData->dataHash =
            m_objAnnotation->m_objmdiHolderMPR->m_objsavelandmark->m_PlanningPoints;
}

void MainWindow::checkAndResetGapBalancing()
{

    if(m_qstrImageMode == "1"){
        if (m_objCommonDataClass->m_objDatabaseclass->m_selectedPatientId != m_previousPatientId )
        {
            m_previousPatientId = m_objCommonDataClass->m_objDatabaseclass->m_selectedPatientId;
            qDebug() << "New patient ID selected: " << m_previousPatientId;
            m_objGapBal->m_objGapBalProc->resetAllTransforms();
            SPDLOG_INFO("checkAndResetGapBalancing : New patient ID selected: {}  ",m_previousPatientId.toUtf8().constData());
        }
        else
        {
            SPDLOG_INFO("Same patient ID. Skipping Reset. ");
            qDebug() << "Same patient ID. Skipping Reset.";
        }
    }
}

//added by anuvindha
void MainWindow::slotAnnotInstruction(bool status)
{
    if(status){
        qlblMessage->setStyleSheet("QLabel#msgfooter { color: green; }");
        qlblMessage->setText(" Annotation Done");
        qlblMessage->update();
    }
    else {
        qlblMessage->setStyleSheet("QLabel#msgfooter { color: white; }");
        qlblMessage->setText("Please annotate points in 2d or 3d view ");
        qlblMessage->update();
    }
}
