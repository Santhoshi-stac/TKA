#include "resectioninterface.h"

ResectionInterface::ResectionInterface(QWidget *parent) : QWidget(parent)
{
    SPDLOG_INFO("Inside ResectionInterface class");

    m_objRes = new ResectionUI;
    m_objResProcess = new ResectionVisualization;

    m_objRes->m_qglLeftGrid->addWidget(m_objResProcess->qvtkLeftWidget, 1,0,4,1, Qt::AlignTop);
    m_objRes->m_qglRightGrid->addWidget(m_objResProcess->qvtkRightWidget, 1,0,4,1, Qt::AlignTop);

    QHBoxLayout* mainLayout = new QHBoxLayout;
    mainLayout->addWidget(m_objRes);

    this->setLayout(mainLayout);

    connect(m_objRes, &ResectionUI::showFemurSTL, m_objResProcess, &ResectionVisualization::showFemur);
    connect(m_objRes, &ResectionUI::showTibiaSTL, m_objResProcess, &ResectionVisualization::showTibia);

    connect(m_objResProcess->m_objDynamicResWorker->m_objDynamicRes, &DynamicResection::sendDistance, m_objRes, &ResectionUI::updateDistance);

    //connect(m_objRes->m_resectionVerifyBtn,SIGNAL(clicked()),m_objResProcess,SLOT(onVerifyClicked()));
    connect(m_objRes->m_resectionVerifyBtn, &QPushButton::clicked, this, [=](){
            m_objRes->planeCutDone = true;
            m_objResProcess->onVerifyClicked();
    });

    connect(m_objRes->m_resectionResetBtn, &QPushButton::clicked, this, [=](){
            m_objRes->planeCutDone = false;
            m_objResProcess->onResetClicked();
    });

    connect(m_objRes, &ResectionUI::signalItem, m_objResProcess, &ResectionVisualization::slotItem);

    connect(m_objResProcess, &ResectionVisualization::signalLogResection, this, &ResectionInterface::logResectionValues);
    connect(m_objResProcess, &ResectionVisualization::resectionvalues, this, &ResectionInterface::ResectionValues);


    connect(m_objResProcess->m_objDynamicResWorker->m_objDynamicRes, &DynamicResection::rmseCalculated, m_objRes, &ResectionUI::updateRMSEText);

    connect(m_objRes->m_resectionCheckpointBtn, &QPushButton::clicked, this, [=]() {
            qDebug() << "resectiion verify button is clicked";
            SPDLOG_INFO("resectiion verify button is clicked");
            emit checkpointVerificationRequested(m_objResProcess->bonetype);
     });

     connect(m_objRes->m_axisBtntoggle,&QPushButton::clicked,m_objResProcess, &ResectionVisualization::onaxisbuttonClicked);
     connect(m_objRes->m_boneopacBtnToggle,&QPushButton::clicked,m_objResProcess, &ResectionVisualization::onboneopacityClicked);

     QShortcut *shortcut = new QShortcut(QKeySequence("Ctrl+A"), this);
     connect(shortcut, &QShortcut::activated, m_objResProcess, &ResectionVisualization::slotSHowHideAxes);

     QString filePath = QDir::currentPath() + "/dynamicResectionValues.csv";
     if (QFile::exists(filePath)) {
            QFile::remove(filePath);
     }


     connect(m_objRes, &ResectionUI::signalPosGap,
             m_objResProcess, &ResectionVisualization::slotPosGap);

}

void ResectionInterface::initializeResection()
{
    SPDLOG_INFO("Inside initializeResection");

    if(m_objResProcess->m_patientfirsttime || m_objResProcess->imagelessregdone)
    {
        qDebug()<<"initializeResection"<<m_objResProcess->m_patientfirsttime<<m_objResProcess->imagelessregdone;
        m_objResProcess->loadSTL();
        QModelIndex currentIndex = m_objRes->m_qtableviewResection->selectionModel()->currentIndex();
        m_objRes->onSelectionChanged(currentIndex);
        m_objResProcess->m_patientfirsttime = false;
        m_objResProcess->imagelessregdone= false;
    }
}

void ResectionInterface::resetUI()
{
    qDebug() <<"Entered resetUI in resection";
    SPDLOG_INFO("Inside resetUI in resection interface");

    m_objRes->dynamicFemurMedialDistalDepth = 0;
    m_objRes->dynamicFemurLateralDistalDepth = 0;
    m_objRes->dynamicDistalVarusValgusVal = 0;
    m_objRes->dynamicFlexionExtensionVal = 0;
    m_objRes->dynamicTibiaMedialDepth = 0;
    m_objRes->dynamicTibiaLateralDepth = 0;
    m_objRes->dynamicTibiaVarusValgusVal = 0;
    m_objRes->dynamicpSlopeVal = 0;


    m_objRes->m_qlabelVarusVal->setText("0.0\302\260");
    m_objRes->m_qlabelMTLeftVal->setText("0 ");
    m_objRes->m_qlabelLTLeftVal->setText("0 ");
    m_objRes->m_qlabelFlexionVal->setText("0.0\302\260");

    m_objRes->m_objCustomTableView->m_captureIndexes.clear();
    QModelIndex index = m_objRes->model->index(0, 0);
    m_objRes->m_qtableviewResection->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);

    qDebug() <<"finished resetUI in resection";
      SPDLOG_INFO("finished resetUI in resection");
}

void ResectionInterface::logResectionValues()
{
    SPDLOG_INFO("logResectionValues");

    QFile file(QDir::currentPath() + "/ResectionValuesLog.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);

        out << "------DISTAL FEMUR------\n"
            << "Distal Resection Plane Origin: [ " << m_objResProcess->m_distalFemurOrigin.x() << " , " <<  m_objResProcess->m_distalFemurOrigin.y() << " , " << m_objResProcess->m_distalFemurOrigin.z() << " ]\n"
            << "Distal Resection Plane Point1: [ " << m_objResProcess->m_distalFemurPoint1.x() << " , " <<  m_objResProcess->m_distalFemurPoint1.y() << " , " << m_objResProcess->m_distalFemurPoint1.z() << " ]\n"
            << "Distal Resection Plane Point2: [ " << m_objResProcess->m_distalFemurPoint2.x() << " , " <<  m_objResProcess->m_distalFemurPoint2.y() << " , " << m_objResProcess->m_distalFemurPoint2.z() << " ]\n"
            << "Medial Distal Resection Depth: " << m_objRes->dynamicFemurMedialDistalDepth << "\n"
            << "Lateral Distal Resection Depth: " << m_objRes->dynamicFemurLateralDistalDepth << "\n"
            << "Varus angle: " << m_objRes->dynamicDistalVarusValgusVal << "\n"
            << "Flexion angle: " << m_objRes->dynamicFlexionExtensionVal << "\n"
            << "------TIBIA------\n"
            << "Tibia Resection Plane Origin: [ " << m_objResProcess->m_proximalTibiaOrigin.x() << " , " <<  m_objResProcess->m_proximalTibiaOrigin.y() << " , " << m_objResProcess->m_proximalTibiaOrigin.z() << " ]\n"
            << "Tibia Resection Plane Point1: [ " << m_objResProcess->m_proximalTibiaPoint1.x() << " , " <<  m_objResProcess->m_proximalTibiaPoint1.y() << " , " << m_objResProcess->m_proximalTibiaPoint1.z() << " ]\n"
            << "Tibia Resection Plane Point2: [ " << m_objResProcess->m_proximalTibiaPoint2.x() << " , " <<  m_objResProcess->m_proximalTibiaPoint2.y() << " , " << m_objResProcess->m_proximalTibiaPoint2.z() << " ]\n"
            << "Medial Tibia Resection Depth: " << m_objRes->dynamicTibiaMedialDepth << "\n"
            << "Lateral Tibia Resection Depth: " << m_objRes->dynamicTibiaLateralDepth << "\n"
            << "Varus angle: " << m_objRes->dynamicTibiaVarusValgusVal << "\n"
            << "pSlope angle: " << m_objRes->dynamicpSlopeVal << "\n"
            << "------POSTERIOR FEMUR------\n"
            << "Posterior Resection Plane Origin: [ " << m_objResProcess->m_posteriorFemurOrigin.x() << " , " <<  m_objResProcess->m_posteriorFemurOrigin.y() << " , " << m_objResProcess->m_posteriorFemurOrigin.z() << " ]\n"
            << "Posterior Resection Plane Point1: [ " << m_objResProcess->m_posteriorFemurPoint1.x() << " , " <<  m_objResProcess->m_posteriorFemurPoint1.y() << " , " << m_objResProcess->m_posteriorFemurPoint1.z() << " ]\n"
            << "Posterior Resection Plane Point2: [ " << m_objResProcess->m_posteriorFemurPoint2.x() << " , " <<  m_objResProcess->m_posteriorFemurPoint2.y() << " , " << m_objResProcess->m_posteriorFemurPoint2.z() << " ]\n"
            << "Medial Posterior Resection Depth: " << m_objRes->dynamicFemurMedialPosteriorDepth << "\n"
            << "Lateral Posterior Resection Depth: " << m_objRes->dynamicFemurLateralPosteriorDepth << "\n"
            << "Internal angle: " << m_objRes->dynamicInternalexternalval << "\n";



        SPDLOG_INFO(
            "------DISTAL FEMUR------\n"
            "Distal Resection Plane Origin: [ {}, {}, {} ]\n"
            "Distal Resection Plane Point1: [ {}, {}, {} ]\n"
            "Distal Resection Plane Point2: [ {}, {}, {} ]\n"
            "Medial Distal Resection Depth: {}\n"
            "Lateral Distal Resection Depth: {}\n"
            "Varus angle: {}\n"
            "Flexion angle: {}\n"
            "------TIBIA------\n"
            "Tibia Resection Plane Origin: [ {}, {}, {} ]\n"
            "Tibia Resection Plane Point1: [ {}, {}, {} ]\n"
            "Tibia Resection Plane Point2: [ {}, {}, {} ]\n"
            "Medial Tibia Resection Depth: {}\n"
            "Lateral Tibia Resection Depth: {}\n"
            "Varus angle: {}\n"
            "pSlope angle: {}",

            m_objResProcess->m_distalFemurOrigin.x(), m_objResProcess->m_distalFemurOrigin.y(), m_objResProcess->m_distalFemurOrigin.z(),
            m_objResProcess->m_distalFemurPoint1.x(), m_objResProcess->m_distalFemurPoint1.y(), m_objResProcess->m_distalFemurPoint1.z(),
            m_objResProcess->m_distalFemurPoint2.x(), m_objResProcess->m_distalFemurPoint2.y(), m_objResProcess->m_distalFemurPoint2.z(),
            m_objRes->dynamicFemurMedialDistalDepth,
            m_objRes->dynamicFemurLateralDistalDepth,
            m_objRes->dynamicDistalVarusValgusVal,
            m_objRes->dynamicFlexionExtensionVal,
            m_objResProcess->m_proximalTibiaOrigin.x(), m_objResProcess->m_proximalTibiaOrigin.y(), m_objResProcess->m_proximalTibiaOrigin.z(),
            m_objResProcess->m_proximalTibiaPoint1.x(), m_objResProcess->m_proximalTibiaPoint1.y(), m_objResProcess->m_proximalTibiaPoint1.z(),
            m_objResProcess->m_proximalTibiaPoint2.x(), m_objResProcess->m_proximalTibiaPoint2.y(), m_objResProcess->m_proximalTibiaPoint2.z(),
            m_objRes->dynamicTibiaMedialDepth,
            m_objRes->dynamicTibiaLateralDepth,
            m_objRes->dynamicTibiaVarusValgusVal,
            m_objRes->dynamicpSlopeVal
        );


        file.close();
    }
}
//void ResectionInterface::ResectionValues()
//{
//    SPDLOG_INFO("logResectionValues");
//    qDebug()<<"log Resection values";

//    double patient_ID = CommonStorage::instance().get_PID();
//    QString gender = CommonStorage::instance().get_Gender();

//    // Base folder: SurgeryDetails
//    QString baseDirPath = QDir::currentPath() + "/SurgeryDetails";
//    QDir baseDir(baseDirPath);
//    if (!baseDir.exists()) {
//        baseDir.mkpath(".");   // creates SurgeryDetails folder
//    }

//    // Subfolder: ResectionValues inside SurgeryDetails
//    QString subDirPath = baseDirPath + "/ResectionValues";
//    QDir subDir(subDirPath);
//    if (!subDir.exists()) {
//        subDir.mkpath(".");   // creates the ResectionValues folder
//    }

//    // File name inside SurgeryDetails/ResectionValues folder
//    QString fileName = QString("%1/%2.txt")
//                           .arg(subDirPath)
//                           .arg(patient_ID);


//    QFile file(fileName);
//    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
//        QTextStream out(&file);

//        out << "===== RESECTION LOG =====\n";
//        out << "Patient ID: " << patient_ID << "\n";
//        out << "Knee Side: " << (m_objRes->m_qstrSelKnee == "R" ? "Right" : "Left") << "\n\n";
//        out << "Patient Gender: " << gender << "\n";

//        out << "------DISTAL FEMUR------\n"
//            << "Distal Resection Plane Origin: [ " << m_objResProcess->m_distalFemurOrigin.x() << " , "
//            << m_objResProcess->m_distalFemurOrigin.y() << " , "
//            << m_objResProcess->m_distalFemurOrigin.z() << " ]\n"
//            << "Distal Resection Plane Point1: [ " << m_objResProcess->m_distalFemurPoint1.x() << " , "
//            << m_objResProcess->m_distalFemurPoint1.y() << " , "
//            << m_objResProcess->m_distalFemurPoint1.z() << " ]\n"
//            << "Distal Resection Plane Point2: [ " << m_objResProcess->m_distalFemurPoint2.x() << " , "
//            << m_objResProcess->m_distalFemurPoint2.y() << " , "
//            << m_objResProcess->m_distalFemurPoint2.z() << " ]\n"
//            << "Medial Distal Resection Depth: " << m_objRes->dynamicFemurMedialDistalDepth << "\n"
//            << "Lateral Distal Resection Depth: " << m_objRes->dynamicFemurLateralDistalDepth << "\n"
//            //<< "Varus angle: " << m_objRes->dynamicDistalVarusValgusVal << "\n"

//            << (m_objRes->dynamicDistalVarusValgusVal < 0 ? "Valgus angle: " : "Varus angle: ")
//                << m_objRes->dynamicDistalVarusValgusVal << "\n"
//            << "Flexion angle: " << m_objRes->dynamicFlexionExtensionVal << "\n"

//            << "------TIBIA------\n"
//            << "Tibia Resection Plane Origin: [ " << m_objResProcess->m_proximalTibiaOrigin.x() << " , "
//            << m_objResProcess->m_proximalTibiaOrigin.y() << " , "
//            << m_objResProcess->m_proximalTibiaOrigin.z() << " ]\n"
//            << "Tibia Resection Plane Point1: [ " << m_objResProcess->m_proximalTibiaPoint1.x() << " , "
//            << m_objResProcess->m_proximalTibiaPoint1.y() << " , "
//            << m_objResProcess->m_proximalTibiaPoint1.z() << " ]\n"
//            << "Tibia Resection Plane Point2: [ " << m_objResProcess->m_proximalTibiaPoint2.x() << " , "
//            << m_objResProcess->m_proximalTibiaPoint2.y() << " , "
//            << m_objResProcess->m_proximalTibiaPoint2.z() << " ]\n"
//            << "Medial Tibia Resection Depth: " << m_objRes->dynamicTibiaMedialDepth << "\n"
//            << "Lateral Tibia Resection Depth: " << m_objRes->dynamicTibiaLateralDepth << "\n"
//           // << "Varus angle: " << m_objRes->dynamicTibiaVarusValgusVal << "\n"
//              << (m_objRes->dynamicTibiaVarusValgusVal < 0 ? "Valgus angle: " : "Varus angle: ")
//                   << m_objRes->dynamicTibiaVarusValgusVal << "\n"

//            << "pSlope angle: " << m_objRes->dynamicpSlopeVal << "\n";

//        file.close();
//    }
//}
void ResectionInterface::ResectionValues()
{
    SPDLOG_INFO("ResectionValues for each patient");
    qDebug() << "Resection values for each patient";

    double patient_ID = CommonStorage::instance().get_PID();
    QString gender = CommonStorage::instance().get_Gender();

    // Base folder: SurgeryDetails
    QString baseDirPath = QDir::currentPath() + "/SurgeryDetails";
    QDir baseDir(baseDirPath);
    if (!baseDir.exists()) {
        baseDir.mkpath(".");   // creates SurgeryDetails folder
    }


    QString patientDirPath = baseDirPath + "/" + QString::number(patient_ID);
    QDir patientDir(patientDirPath);
    if (!patientDir.exists()) {
        patientDir.mkpath(".");   // creates folder for each patient
    }


    QString fileName = QString("%1/ResectionValues.txt").arg(patientDirPath);

    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);

        out << "===== RESECTION LOG =====\n";
        out << "Patient ID: " << patient_ID << "\n";
        out << "Knee Side: " << (m_objRes->m_qstrSelKnee == "R" ? "Right" : "Left") << "\n\n";
        out << "Patient Gender: " << gender << "\n";

        out << "------DISTAL FEMUR------\n"
            << "Distal Resection Plane Origin: [ " << m_objResProcess->m_distalFemurOrigin.x() << " , "
            << m_objResProcess->m_distalFemurOrigin.y() << " , "
            << m_objResProcess->m_distalFemurOrigin.z() << " ]\n"
            << "Distal Resection Plane Point1: [ " << m_objResProcess->m_distalFemurPoint1.x() << " , "
            << m_objResProcess->m_distalFemurPoint1.y() << " , "
            << m_objResProcess->m_distalFemurPoint1.z() << " ]\n"
            << "Distal Resection Plane Point2: [ " << m_objResProcess->m_distalFemurPoint2.x() << " , "
            << m_objResProcess->m_distalFemurPoint2.y() << " , "
            << m_objResProcess->m_distalFemurPoint2.z() << " ]\n"
            << "Medial Distal Resection Depth: " << m_objRes->dynamicFemurMedialDistalDepth << "\n"
            << "Lateral Distal Resection Depth: " << m_objRes->dynamicFemurLateralDistalDepth << "\n"
            << (m_objRes->dynamicDistalVarusValgusVal < 0 ? "Valgus angle: " : "Varus angle: ")
            << m_objRes->dynamicDistalVarusValgusVal << "\n"
            << "Flexion angle: " << m_objRes->dynamicFlexionExtensionVal << "\n"

            << "------TIBIA------\n"
            << "Tibia Resection Plane Origin: [ " << m_objResProcess->m_proximalTibiaOrigin.x() << " , "
            << m_objResProcess->m_proximalTibiaOrigin.y() << " , "
            << m_objResProcess->m_proximalTibiaOrigin.z() << " ]\n"
            << "Tibia Resection Plane Point1: [ " << m_objResProcess->m_proximalTibiaPoint1.x() << " , "
            << m_objResProcess->m_proximalTibiaPoint1.y() << " , "
            << m_objResProcess->m_proximalTibiaPoint1.z() << " ]\n"
            << "Tibia Resection Plane Point2: [ " << m_objResProcess->m_proximalTibiaPoint2.x() << " , "
            << m_objResProcess->m_proximalTibiaPoint2.y() << " , "
            << m_objResProcess->m_proximalTibiaPoint2.z() << " ]\n"
            << "Medial Tibia Resection Depth: " << m_objRes->dynamicTibiaMedialDepth << "\n"
            << "Lateral Tibia Resection Depth: " << m_objRes->dynamicTibiaLateralDepth << "\n"
            << (m_objRes->dynamicTibiaVarusValgusVal < 0 ? "Valgus angle: " : "Varus angle: ")
            << m_objRes->dynamicTibiaVarusValgusVal << "\n"
            << "pSlope angle: " << m_objRes->dynamicpSlopeVal << "\n"

            << "------POSTERIOR FEMUR------\n"
            << "Posterior Resection Plane Origin: [ " << m_objResProcess->m_posteriorFemurOrigin.x() << " , "
            <<  m_objResProcess->m_posteriorFemurOrigin.y() << " , "
             << m_objResProcess->m_posteriorFemurOrigin.z() << " ]\n"
            << "Posterior Resection Plane Point1: [ " << m_objResProcess->m_posteriorFemurPoint1.x() << " , "
            <<  m_objResProcess->m_posteriorFemurPoint1.y() << " , "
             << m_objResProcess->m_posteriorFemurPoint1.z() << " ]\n"
            << "Posterior Resection Plane Point2: [ " << m_objResProcess->m_posteriorFemurPoint2.x() << " , "
            <<  m_objResProcess->m_posteriorFemurPoint2.y() << " , "
             << m_objResProcess->m_posteriorFemurPoint2.z() << " ]\n"
            << "Medial Posterior Resection Depth: " << m_objRes->dynamicFemurMedialPosteriorDepth << "\n"
            << "Lateral Posterior Resection Depth: " << m_objRes->dynamicFemurLateralPosteriorDepth << "\n"
            << (m_objRes->dynamicInternalexternalval < 0 ? "Internal angle" : "External angle")
            << m_objRes->dynamicInternalexternalval << "\n";

        file.close();
    }

    QString femurTarget = patientDirPath + "/Femurimglss.stl";
    QString tibiaTarget = patientDirPath + "/Tibiaimglss.stl";

    if (!m_objResProcess->m_direc_femur.isEmpty()) {
        if (QFile::exists(femurTarget)) {
            QFile::remove(femurTarget);
        }
        QFile::copy(m_objResProcess->m_direc_femur, femurTarget);

    if (!m_objResProcess->m_direc_tibia.isEmpty()) {
        if (QFile::exists(tibiaTarget)) {
            QFile::remove(tibiaTarget);
        }
        QFile::copy(m_objResProcess->m_direc_tibia, tibiaTarget);
    }


    //landmarks
    // Registration landmarks CSV copy
    QString femurRegCSVSource = QDir::currentPath() + "/BoneGenExe/dir/Patient_parameters_Femur.csv";   // original femur reg csv path
    QString tibiaRegCSVSource = QDir::currentPath() + "/BoneGenExe/dir/Patient_parameters_Tibia.csv";  // original tibia reg csv path

    QString femurRegCSVTarget = patientDirPath + "/FemurRegistrationLandmarks.csv";
    QString tibiaRegCSVTarget = patientDirPath + "/TibiaRegistrationLandmarks.csv";

    // Copy Femur registration CSV
    if (!femurRegCSVSource.isEmpty() && QFile::exists(femurRegCSVSource)) {
        if (QFile::exists(femurRegCSVTarget)) {
            QFile::remove(femurRegCSVTarget);
        }
        if (!QFile::copy(femurRegCSVSource, femurRegCSVTarget)) {
            qDebug() << "Failed to copy femur registration CSV file!";
        }
    } else {
        qDebug() << "Femur registration CSV file does not exist at:" << femurRegCSVSource;
    }

    // Copy Tibia registration CSV
    if (!tibiaRegCSVSource.isEmpty() && QFile::exists(tibiaRegCSVSource)) {
        if (QFile::exists(tibiaRegCSVTarget)) {
            QFile::remove(tibiaRegCSVTarget);
        }
        if (!QFile::copy(tibiaRegCSVSource, tibiaRegCSVTarget)) {
            qDebug() << "Failed to copy tibia registration CSV file!";
        }
    } else {
        qDebug() << "Tibia registration CSV file does not exist at:" << tibiaRegCSVSource;
    }






}

}
