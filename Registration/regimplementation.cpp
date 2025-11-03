#include "regimplementation.h"


RegImplementation::RegImplementation(QWidget *parent) : QWidget(parent)
{

    m_qwImage = new QWidget;
    imageLabel = new QLabel(m_qwImage);
    imageLabel->setAlignment(Qt::AlignCenter);


    //QHBoxLayout* qhblBackNext = new QHBoxLayout;
    //qhblBackNext->addWidget(imageLabel);
    //m_qwImage->setLayout(qhblBackNext);
    imageTextLabel = new QLabel(" ", m_qwImage);  // NEW
    imageTextLabel->setAlignment(Qt::AlignCenter);
    imageTextLabel->setStyleSheet("color: white; font-size: 20px; font-weight: bold;");

    QVBoxLayout* vbox = new QVBoxLayout;
    vbox->addStretch();
    vbox->addWidget(imageLabel, 0, Qt::AlignCenter);
    vbox->addSpacing(20);
    vbox->addWidget(imageTextLabel, 0, Qt::AlignCenter);
    vbox->addStretch();

    m_qwImage->setLayout(vbox);
    //sw for rendering
    stack = new QStackedWidget;
    m_pvtkWidget = new QVTKOpenGLNativeWidget; //vtk widget
    m_objCheckpointCaller = new CheckpointCaller;
    m_objLaserCaller = new lasercaller;
    m_objJsonDataSurface = new jsonDataSurface () ;
    m_objHipCenterUI = new HipCenterUI();
    m_objHipcenter = new Hipcenter ();
    //    m_objRMSEWorker = new RMSEWorker(this);  // or passed from outside

    m_openGlRenWin = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();


    m_openGlRenWin->DoubleBufferOn();
    m_pvtkWidget->SetRenderWindow(m_openGlRenWin);
    m_openGlRenWin->AddRenderer(m_pvtkRenderer);
    //    m_openGlRenWin->GetInteractor()->SetInteractorStyle(nullptr);

    //stack = new QStackedWidget;
    stack->insertWidget(0, m_objHipCenterUI->m_hipvtkWidget);
    stack->insertWidget(2, m_qwImage); //qlabel
    stack->insertWidget(1, m_pvtkWidget); //for surface
    stack->setCurrentIndex(0);

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(stack);
    this->setLayout(mainLayout);

    /// rupika added
    root = vtkSmartPointer<vtkXMLDataElement>::New();
    root->SetName("PatientPoints");

    loadStlTool();

    vtkCamera* camera = m_pvtkRenderer->GetActiveCamera();
    camera->GetPosition(initialPosition);
    camera->GetFocalPoint(initialFocalPoint);
    camera->GetViewUp(initialViewUp);

    matrixICP->Identity(); // Start with an identity matrix

    // for surface // rupika
    connect(this, &RegImplementation::signalDrawBoundingBox, this, &RegImplementation::drawBB);
    combinedBBf->SetOperationTypeToUnion();
    combinedBBt->SetOperationTypeToUnion();

    readDirectionConfigFile();

    // adding actors to check
    m_pvtkRenderer->AddActor(m_stlActorTool);
    m_pvtkRenderer->AddActor(m_REGSurfaceActorFemur);
    m_pvtkRenderer->AddActor(m_REGSurfaceActorTibia);

    startRenderingTimerR = new QTimer(this);
    connect(startRenderingTimerR, &QTimer::timeout, this, &RegImplementation::updateRender);
    startRenderingTimerR->setInterval(5); // 5 ms
    readPointBasedTransformationMatrixFemur();
    readPointBasedTransformationMatrixTibia();

}

RegImplementation::~RegImplementation()
{
    startRenderingTimerR->stop();
}

void RegImplementation::displayImage(QString img_path)
{
    QPixmap pixmap(img_path);
    if (!pixmap.isNull()) {
        // Always scale to a known good size
        QSize targetSize(500, 500);  // Same as RegImplImageless
        QPixmap scaledPixmap = pixmap.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);




        imageLabel->setPixmap(scaledPixmap);
        imageLabel->setAlignment(Qt::AlignCenter);

        // ---------- Dynamic label logic ----------
        QString labelText;
        if (m_anatomy == "Femur") {
            switch (m_landmarkIndex) {
            case 2: labelText = "Femur Knee Center"; break;
            case 3: labelText = "Medial Epicondyle"; break;
            case 4: labelText = "Lateral Epicondyle"; break;
            default: labelText = m_regUiLandmarkName; break;
            }
        } else if (m_anatomy == "Tibia") {
            labelText = m_regUiLandmarkName;
        } else {
            labelText = "Unknown Landmark";
        }

        imageTextLabel->setText(labelText);
        imageLabel->update();//updtae the label

        qDebug() << "Image Loaded";
    } else {
        qDebug() << "Failed to load image!";
    }
}



void RegImplementation::slotCheckpointPosReceivedimg(const QVector<double> &chkptPos)
{
    m_receivedCheckpointPositions = chkptPos;
    qDebug() << "Imagebased Checkpoint positions stored: " << m_receivedCheckpointPositions;
}
//void RegImplementation::displayImage(QString img_path)
//{
// QPixmap pixmap(img_path);
//if (!pixmap.isNull()) {
//  imageLabel->setPixmap(pixmap);

// QSize labelSize = imageLabel->size(); // Get current size of the label
//QSize halfSize(labelSize.width() / 1.3, labelSize.height() / 1.3); // Half the size
//QPixmap scaledPixmap = pixmap.scaled(halfSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
//imageLabel->setPixmap(scaledPixmap);
//imageLabel->setAlignment(Qt::AlignCenter);
//imageLabel->show();
//qDebug() << "Image Loaded";
//} else {
//qDebug() << "Failed to load image!";
//}
//}

void RegImplementation::onVerifyCheckptClicked()
{
    qDebug() << "verify button clicked in checkpt";

    emit rmsecalculated(0.0);

    if (m_receivedCheckpointPositions.isEmpty()) {
        qDebug() << "No checkpoint data received.";
        return;
    }

    // Check anatomy and tool point flag
    Eigen::Vector4d rawToolPoint;
    bool toolPointReceived = false;

    if (m_anatomy == "Femur") {
        toolPointReceived = m_toolPointReceived_Femur;
        rawToolPoint = m_lastToolPoint_Femur;
    } else if (m_anatomy == "Tibia") {
        toolPointReceived = m_toolPointReceived_Tibia;
        rawToolPoint = m_lastToolPoint_Tibia;
    } else {
        qDebug() << "Unknown anatomy type:" << m_anatomy;
        return;
    }

    if (!toolPointReceived) {
        qDebug() << "Tool point not received for" << m_anatomy;
        return;
    }

    // Convert raw tool point to Eigen::Vector3d
    Eigen::Vector3d rawToolPoint3D(rawToolPoint.x(), rawToolPoint.y(), rawToolPoint.z());

    // Get checkpoint position
    QVector<double> chkpt = m_receivedCheckpointPositions;
    Eigen::Vector3d checkpoint(chkpt[0], chkpt[1], chkpt[2]);

    // Compute RMSE
    double dx = rawToolPoint3D.x() - checkpoint.x();
    double dy = rawToolPoint3D.y() - checkpoint.y();
    double dz = rawToolPoint3D.z() - checkpoint.z();

    double rmse = std::sqrt((dx * dx + dy * dy + dz * dz) / 3.0);

    // Print results
    qDebug() << QString("RMSE: %1").arg(rmse);
    qDebug() << "Raw Tool Point:" << rawToolPoint3D.x()
             << rawToolPoint3D.y()
             << rawToolPoint3D.z();

    qDebug() << "Checkpoint:" << checkpoint.x()
             << checkpoint.y()
             << checkpoint.z();

    emit rmsecalculated(rmse);  // Pass the computed value
}

void RegImplementation::slotSelKnee(const QString qstrSelKnee)
{
    qDebug()<<"slotSelKnee in RegImplementation"<<qstrSelKnee;

    if(qstrSelKnee == "R")
    {
        m_qstrFemImgPath = QDir::currentPath() + "/Images/ImglessReg/Femur_R/image";
        m_qstrTibImgPath = QDir::currentPath() + "/Images/ImglessReg/Tibia_R/image";
    }
    else
    {
        m_qstrFemImgPath = QDir::currentPath() + "/Images/ImglessReg/Femur/image";
        m_qstrTibImgPath = QDir::currentPath() + "/Images/ImglessReg/Tibia/image";
    }
}


void RegImplementation::thumbnailSelected(QString from, QString item, int landmarkIndex)
{
    qDebug() << "Obtained thumbnail Selection index" << from << item << landmarkIndex;

    m_landmarkIndex = landmarkIndex;

    if (m_windowID==0)
    {
        m_regUiLandmarkName = LandmarkNames[0];
    }
    else if (m_windowID==1)
    {
        onRegistrationClicked();
        if (m_anatomy == "Femur") {
            emit signalHipSelected(m_landmarkIndex);
            if (m_objHipCenterUI)
                m_objHipcenter->positions.clear();
            m_objHipcenter->rotations.clear();
            m_objHipCenterUI->clearHipCenterScene();
        }
    }

    emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, false);

    if (item == "V") {
        qDebug() << "hi from rmse disable:";
        qDebug() << "RegImpl emits signal to enable RMSE";

        emit signalEnableRMSECalculation(true);

        m_REGSurfaceActorTibia->SetVisibility(false);

        m_REGSurfaceActorFemur->SetVisibility(false);
        clippedActorf->SetVisibility(false);
        clippedActort->SetVisibility(false);
        lndmrk_sphereActor->SetVisibility(false);
        m_stlActorTool->SetVisibility(false);

        m_verUiLandmarkName = LandmarkNamesVer[m_landmarkIndex - 1];

        emit signalVerificationUi(m_anatomy, m_landmarkIndex, m_verUiLandmarkName);
        emit signalRegInstruction(2, m_landmarkIndex, m_anatomy, false);
    }
    else {
        qDebug() << "RegImpl emits signal to disable RMSE";
        emit signalEnableRMSECalculation(false);
    }
}

void RegImplementation::check_femurmarker_visiblity(bool status){
    femurMarker_status = status;
}
void RegImplementation::check_Tibiamarker_visiblity(bool status){
    TibiaMarker_status = status;
}
void RegImplementation::check_Toolmarker_visiblity(bool status){
    ToolMarker_status = status;
}

void RegImplementation::onCaptureClicked()
{


    qDebug() << "Checking FemurMarker Visibility on Capture Clicked :" << femurMarker_status;
    //    qDebug()<<"onCaptureClicked in reg implemtn";
    qDebug()<<"m_landmarkIndex :"<<m_landmarkIndex;
    QString currentUrl = QString("http://%1:%2/GetCameraData")
            .arg(serverIP)
            .arg(serverPort);

    if(m_windowID == 0){
        if (m_anatomy == "Tibia")
            m_objCheckpointCaller->sendRequest(serverIP, serverPort, toolId, tibiaRef, "TibiaCheckPoint");
        else
            m_objCheckpointCaller->sendRequest(serverIP, serverPort, toolId, femurRef, "FemurCheckPoint");
        //m_objCheckpointCaller->sendRequest(serverIP, serverPort, toolId, femurRef);
    }

    if(m_landmarkIndex>1&&m_landmarkIndex<9 && m_anatomy == "Femur")
    {
        if(femurMarker_status == false && ToolMarker_status == false ){
            //        qDebug()<<"onCaptureClicked Femur";
            objjsonOtherData.sendRequestOther(currentUrl, m_anatomy);

        }else{
            qDebug() << "F/T Marker Not visible";
            return;
        }

    }
    if(m_landmarkIndex>0&&m_landmarkIndex<7 && m_anatomy == "Tibia")
    {
        if(TibiaMarker_status == false && ToolMarker_status == false){
            //        qDebug()<<"onCaptureClicked Tibia";
            objjsonOtherData.sendRequestOther(currentUrl, m_anatomy);
        }else{
            qDebug() << "T/T Marker Not visible";
            return;
        }

    }

    objjsonOtherData.objRegisterDataCollected.isCaptureClicked = false;
}



void RegImplementation:: switchData()
{
    qDebug()<<" switching data to tibia ... ";


    if (m_qstrPatientmode == "Phantom" || m_qstrPatientmode =="Patient")
    {

        qDebug()<<"v"<<m_qstrPatientmode;
        QString   m_tibia = QDir::currentPath() + "/SeriesData/TibiaMask";



        m_tkaReaderTibia = vtkSmartPointer<vtkSTLReader>::New();
        m_tkaReaderTibia->SetFileName(m_direc_tibia.toStdString().c_str());
        m_tkaReaderTibia->Update();



        // Create the lower clipping plane (e.g., z=0)
        vtkSmartPointer<vtkPlane> lowerPlaneTibia = vtkSmartPointer<vtkPlane>::New();
        lowerPlaneTibia->SetOrigin(0, 0, tibsliceno);  // The origin of the plane (can modify as needed)
        //  lowerPlaneTibia->SetOrigin(0, 0, 450);  // The origin of the plane (can modify as needed)
        lowerPlaneTibia->SetNormal(0, 0, 1);  // Normal pointing upwards

        // Create the upper clipping plane (e.g., z=10)
        vtkSmartPointer<vtkPlane> upperPlaneTibia = vtkSmartPointer<vtkPlane>::New();
        //    upperPlaneTibia->SetOrigin(0, 0, 525);  // Modify z-value as needed
        upperPlaneTibia->SetOrigin(0, 0, tibankleno);  // Modify z-value as needed
        upperPlaneTibia->SetNormal(0, 0, 1);  // Normal pointing downwards

        // Apply the first clipping plane (lower part)
        vtkSmartPointer<vtkClipPolyData> clipperLowTib = vtkSmartPointer<vtkClipPolyData>::New();
        clipperLowTib->SetInputConnection(m_tkaReaderTibia->GetOutputPort());
        clipperLowTib->SetClipFunction(lowerPlaneTibia);
        // clipperLowTib->InsideOutOn();
        clipperLowTib->Update();

        // Apply the second clipping plane (upper part)
        vtkSmartPointer<vtkClipPolyData> clipperUpTib = vtkSmartPointer<vtkClipPolyData>::New();
        clipperUpTib->SetInputConnection(clipperLowTib->GetOutputPort());
        clipperUpTib->SetClipFunction(upperPlaneTibia);
        clipperUpTib->InsideOutOn();
        clipperUpTib->Update();





        smoothFilterTibia->SetInputConnection(clipperUpTib->GetOutputPort());




        // Update normals on newly smoothed polydata
        boneNormalGeneratorT->SetInputConnection(smoothFilterTibia->GetOutputPort());
        boneNormalGeneratorT->ComputePointNormalsOn();
        boneNormalGeneratorT->ComputeCellNormalsOn();
        boneNormalGeneratorT->Update();



        vtkSmartPointer <vtkPolyDataMapper> m_REGSurfaceMapper = vtkSmartPointer <vtkPolyDataMapper>::New();
        m_REGSurfaceMapper->SetInputConnection(boneNormalGeneratorT->GetOutputPort());
        m_REGSurfaceMapper->SetScalarVisibility(false);
        m_REGSurfaceMapper->Update();

        m_REGSurfaceActorTibia->SetMapper(m_REGSurfaceMapper);





    }
    else
    {


        qDebug()<<" switching data to tibia ... inside else";
        vtkSmartPointer<vtkDICOMImageReader> m_REGDcmReader= vtkSmartPointer<vtkDICOMImageReader>::New();

        m_REGDcmReader->SetDirectoryName(m_qstrTibiaDcm.toStdString().c_str()); // m_qstrTibiaDcm
        m_REGDcmReader->Update();

        m_tkaReaderTibia = vtkSmartPointer<vtkSTLReader>::New();
        m_tkaReaderTibia->SetFileName(m_direc_tibia.toStdString().c_str());
        m_tkaReaderTibia->Update();


        //                vtkSmartPointer<vtkMarchingCubes> m_REGSurface = vtkSmartPointer<vtkMarchingCubes>::New();
        //                m_REGSurface->SetInputConnection(m_REGDcmReader->GetOutputPort());
        //                m_REGSurface->ComputeNormalsOn();
        //                m_REGSurface->ComputeScalarsOn();
        //                m_REGSurface->SetValue(2, -1023);
        //m_REGSurface->SetValue(m_iContourNum, m_iContourValue);//


        // Create the smooth filter
        vtkSmartPointer<vtkSmoothPolyDataFilter> smootherfemur = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
        smootherfemur->SetInputConnection(m_tkaReaderTibia->GetOutputPort()) ;
        smootherfemur->SetNumberOfIterations(50) ;
        smootherfemur->SetRelaxationFactor(0.1) ;
        smootherfemur->FeatureEdgeSmoothingOff();
        smootherfemur->BoundarySmoothingOn() ;
        smootherfemur->Update();

        // Update normals on newly smoothed polydata
        boneNormalGeneratorT->SetInputConnection(smootherfemur->GetOutputPort());
        boneNormalGeneratorT->ComputePointNormalsOn();
        boneNormalGeneratorT->ComputeCellNormalsOn();
        boneNormalGeneratorT->Update();

        vtkSmartPointer <vtkOpenGLPolyDataMapper> m_REGSurfaceMapper = vtkSmartPointer <vtkOpenGLPolyDataMapper>::New();
        m_REGSurfaceMapper->SetInputConnection(boneNormalGeneratorT->GetOutputPort());
        m_REGSurfaceMapper->SetScalarVisibility(false);
        m_REGSurfaceMapper->Update();

        m_REGSurfaceActorTibia->SetMapper(m_REGSurfaceMapper);
        //    m_pvtkRenderer->GetRenderWindow()->Render();

    }


    m_pvtkRenderer->GetRenderWindow()->Render();

}





void RegImplementation::getLoadedDicomPath(const QString &qstrDcmFull, const QString &qstrDcmFemur, const QString qstrDcmTibia, const QString qstrselKnee)
{
    m_qstrLoadedDcm = qstrDcmFull;
    m_qstrFemurDcm = qstrDcmFemur;
    m_qstrTibiaDcm = qstrDcmTibia;

    qDebug()<<"getLoadedDicomPath in RegImplementation"<<m_qstrLoadedDcm<<m_qstrFemurDcm<<m_qstrTibiaDcm;



    bool_dataLoaded = true;
    switchData_f();
    switchData();
}



void RegImplementation::switchData_f()
{
    qDebug()<<" switching data to femur ... "<<m_qstrFemurDcm;


    if (m_qstrPatientmode == "Test")
    {
        qDebug()<<" inside test ... "<<m_qstrFemurDcm<<m_qstrPatientmode;
        //    vtkSmartPointer<vtkDICOMImageReader> m_REGDcmReader= vtkSmartPointer<vtkDICOMImageReader>::New();

        //    m_REGDcmReader->SetFileName(m_qstrFemurDcm.toStdString().c_str());
        //    m_REGDcmReader->Update();




        m_tkaReaderFemur = vtkSmartPointer<vtkSTLReader>::New();
        m_tkaReaderFemur->SetFileName(m_direc_femur.toStdString().c_str());
        m_tkaReaderFemur->Update();




        vtkSmartPointer<vtkSmoothPolyDataFilter> smootherFemur = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
        smootherFemur->SetInputConnection(m_tkaReaderFemur->GetOutputPort()) ;
        smootherFemur->SetNumberOfIterations(50) ;
        smootherFemur->SetRelaxationFactor(0.1) ;
        smootherFemur->FeatureEdgeSmoothingOff();
        smootherFemur->BoundarySmoothingOn() ;
        smootherFemur->Update();

        // Update normals on newly smoothed polydata
        boneNormalGeneratorF->SetInputConnection(smootherFemur->GetOutputPort());
        boneNormalGeneratorF->ComputePointNormalsOn();
        boneNormalGeneratorF->ComputeCellNormalsOn();
        boneNormalGeneratorF->Update();

        vtkSmartPointer <vtkOpenGLPolyDataMapper> m_REGSurfaceMapper = vtkSmartPointer <vtkOpenGLPolyDataMapper>::New();
        m_REGSurfaceMapper->SetInputConnection(boneNormalGeneratorF->GetOutputPort());
        m_REGSurfaceMapper->SetScalarVisibility(false);
        m_REGSurfaceMapper->Update();

        m_REGSurfaceActorFemur->SetMapper(m_REGSurfaceMapper);
    }
    else/* if (m_qstrPatientmode == "Patient")*/
    {

        qDebug()<<"m_qstrPatientmode in regimpleme"<<m_qstrPatientmode;
        QString   m_qstrFemurDcm = QDir::currentPath() + "/SeriesData/FemurMask";
        m_tkaReaderFemur = vtkSmartPointer<vtkSTLReader>::New();
        m_tkaReaderFemur->SetFileName(m_direc_femur.toStdString().c_str());
        m_tkaReaderFemur->Update();
        //        vtkSmartPointer<vtkDICOMImageReader> m_REGDcmReader= vtkSmartPointer<vtkDICOMImageReader>::New();

        //        m_REGDcmReader->SetFileName(m_qstrFemurDcm.toStdString().c_str());
        //        m_REGDcmReader->Update();





        vtkSmartPointer<vtkPlane> lowerPlaneFemur = vtkSmartPointer<vtkPlane>::New();
        //   lowerPlaneFemur->SetOrigin(0, 0, 450);  // The origin of the plane (can modify as needed)
        lowerPlaneFemur->SetOrigin(0, 0, femsliceno);  // The origin of the plane (can modify as needed)
        lowerPlaneFemur->SetNormal(0, 0, 1);  // Normal pointing upwards

        // Create the upper clipping plane (e.g., z=10)
        vtkSmartPointer<vtkPlane> upperPlaneFemur = vtkSmartPointer<vtkPlane>::New();
        // upperPlaneFemur->SetOrigin(0, 0, 300);  // Modify z-value as needed
        upperPlaneFemur->SetOrigin(0, 0, femurhipno);  // Modify z-value as needed
        upperPlaneFemur->SetNormal(0, 0, 1);  // Normal pointing downwards

        // Apply the first clipping plane (lower part)
        vtkSmartPointer<vtkClipPolyData> clipperLowFem = vtkSmartPointer<vtkClipPolyData>::New();
        clipperLowFem->SetInputConnection(m_tkaReaderFemur->GetOutputPort());
        clipperLowFem->SetClipFunction(lowerPlaneFemur);
        clipperLowFem->InsideOutOn();
        clipperLowFem->Update();

        // Apply the second clipping plane (upper part)
        vtkSmartPointer<vtkClipPolyData> clipperUpFemur = vtkSmartPointer<vtkClipPolyData>::New();
        clipperUpFemur->SetInputConnection(clipperLowFem->GetOutputPort());
        clipperUpFemur->SetClipFunction(upperPlaneFemur);
        clipperUpFemur->Update();







        smoothFilterFemur->SetInputConnection(clipperUpFemur->GetOutputPort());

        // Update normals on newly smoothed polydata
        boneNormalGeneratorF->SetInputConnection(smoothFilterFemur->GetOutputPort());
        boneNormalGeneratorF->ComputePointNormalsOn();
        boneNormalGeneratorF->ComputeCellNormalsOn();
        boneNormalGeneratorF->Update();




        vtkSmartPointer <vtkPolyDataMapper> m_REGSurfaceMapper = vtkSmartPointer <vtkOpenGLPolyDataMapper>::New();
        m_REGSurfaceMapper->SetInputConnection(boneNormalGeneratorF->GetOutputPort());
        m_REGSurfaceMapper->SetScalarVisibility(false);
        m_REGSurfaceMapper->Update();

        m_REGSurfaceActorFemur->SetMapper(m_REGSurfaceMapper);
    }
    m_pvtkRenderer->GetRenderWindow()->Render();

}

void RegImplementation::getLoadedStlPath(/*const QString &qstrStlFull,*/ const QString &qstrStlFemur, const QString qstrStlTibia)
{
    //m_qstrLoadedStl = qstrStlFull; //full knee
    m_qstrFemurStl = qstrStlFemur;
    m_qstrTibiaStl = qstrStlTibia;
    qDebug()<<"getLoadedStlPath in RegImplementation"<</*m_qstrLoadedStl<<*/m_qstrFemurStl<<m_qstrTibiaStl;

}

void RegImplementation::slotIsToolFound(bool status)
{
    isToolVisible = !status;
}

QStringList RegImplementation::readLandmarkNamesFromFile(const QString &filePath)
{
    QStringList landmarkNames;
    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            landmarkNames.append(in.readLine().trimmed());
        }
        file.close();
    } else {
        qDebug() << "Failed to open file:" << filePath;
    }
    return landmarkNames;
}

void RegImplementation::slotShowFemur(bool status, int thumbnail)
{
    if(status == true && thumbnail == 1){
        qDebug()<<" hiding bones for hip center ";

        m_REGSurfaceActorFemur->SetVisibility(!status);
        m_REGSurfaceActorTibia->SetVisibility(!status);

    }
    else{
        qDebug()<<"not hiding bones "<<status;
        m_REGSurfaceActorFemur->SetVisibility(status);
        m_REGSurfaceActorTibia->SetVisibility(!status);

    }
}

void RegImplementation::slotCheckPointStatus(bool status)
{
    qDebug()<<" checkpoint status recieved .. "<<status;
    emit signalRegInstruction(0, 0, m_anatomy, status);
}

void RegImplementation::executeSurfaceCollection()
{
    //    qDebug()<<"executing surgace ";
    QString currentUrl = QString("http://%1:%2/GetCameraData")
            .arg(serverIP)
            .arg(serverPort);

    objjsonOtherData.sendRequestOther(currentUrl, m_anatomy);
}


void RegImplementation::drawBB(std::vector<int> m_landmarkindexVec, std::vector<std::array<double, 3>> m_annotPtsSelected)
{
    //    m_pvtkRenderer->RemoveActor(clippedActor);
    if(m_anatomy == "Femur"){
        combinedBBf->RemoveAllObservers();

        std::vector<std::array<double, 3>> bbSizeArray = {
            {40, 80, 10},   // fmr srf 1
            {30, 80, 10},   // fmr srf 2
            {50, 20, 50},   // fmr srf 3
            {50, 20, 50},   // fmr srf 4
            {50, 20, 50},  // fmr srf 5
        };

        vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
        vtkSmartPointer<vtkBox> cubebb = vtkSmartPointer<vtkBox>::New();

        for (size_t i = 0; i < m_landmarkindexVec.size(); ++i)
        {
            int index = m_landmarkindexVec[i];

            const auto& point = m_annotPtsSelected[i];

            vtkSmartPointer<vtkCubeSource> cubeSource = vtkSmartPointer<vtkCubeSource>::New();

            // Get sizes from bbSizeArray based on the index
            xLength = bbSizeArray[index][0];
            yLength = bbSizeArray[index][1];
            zLength = bbSizeArray[index][2];

            cubeSource->SetCenter(point[0], point[1], point[2]);
            cubeSource->SetXLength(xLength);
            cubeSource->SetYLength(yLength);
            cubeSource->SetZLength(zLength);
            cubeSource->Update();

            double boundsbb[6];
            cubeSource->GetBounds(boundsbb);

            cubebb->SetBounds(boundsbb);
            combinedBBf->AddFunction(cubebb);
        }

        // Clip the polydata using vtkClipPolyData
        vtkSmartPointer<vtkClipPolyData> clipperAll = vtkSmartPointer<vtkClipPolyData>::New();
        clipperAll->SetInputData(boneNormalGeneratorF->GetOutput());
        clipperAll->SetClipFunction(combinedBBf);
        clipperAll->InsideOutOn();
        clipperAll->Update();

        clipper->SetInputData(boneNormalGeneratorF->GetOutput());
        clipper->SetClipFunction(cubebb);
        clipper->InsideOutOn();
        clipper->Update();

        m_refimg_PolyData = vtkSmartPointer<vtkPolyData>::New();
        m_refimg_PolyData->DeepCopy(clipper->GetOutput());  // Save output for reuse


        vtkSmartPointer<vtkPolyData> m_imgPolydata = vtkSmartPointer<vtkPolyData>::New();
        m_imgPolydata = clipperAll->GetOutput();

        //    qDebug()<<" checking vals for visualisation"<<clipper->GetOutput()->GetNumberOfPoints();

        m_imgPolydataAllFemur->DeepCopy(m_imgPolydata);
        //    qDebug()<<"checking vals for storage "<<m_imgPolydata->GetNumberOfPoints();
        //        qDebug()<<"checking vals for storage .. all"<<m_imgPolydataAllFemur->GetNumberOfPoints();

        /// visualise clipped bone surface
        clippedMapperf->SetInputData(clipper->GetOutput() /*m_imgPolydataAll*/);
        clippedActorf->SetMapper(clippedMapperf);
        clippedActorf->GetProperty()->SetColor(0.0, 0, 1);
        clippedActorf->Modified();

        m_pvtkRenderer->AddActor(clippedActorf);
    }
    else {
        combinedBBt->RemoveAllObservers();

        std::vector<std::array<double, 3>> bbSizeArray = {
            {40, 80, 20},   // tb srf 1
            {40, 80, 20},   // tb srf 2
            {50, 20, 50}   // tb srf 3
        };

        vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
        vtkSmartPointer<vtkBox> cubebb = vtkSmartPointer<vtkBox>::New();

        for (size_t i = 0; i < m_landmarkindexVec.size(); ++i)
        {
            int index = m_landmarkindexVec[i];

            const auto& point = m_annotPtsSelected[i];

            vtkSmartPointer<vtkCubeSource> cubeSource = vtkSmartPointer<vtkCubeSource>::New();

            // Get sizes from bbSizeArray based on the index
            xLength = bbSizeArray[index][0];
            yLength = bbSizeArray[index][1];
            zLength = bbSizeArray[index][2];

            cubeSource->SetCenter(point[0], point[1], point[2]);
            cubeSource->SetXLength(xLength);
            cubeSource->SetYLength(yLength);
            cubeSource->SetZLength(zLength);
            cubeSource->Update();

            double boundsbb[6];
            cubeSource->GetBounds(boundsbb);

            cubebb->SetBounds(boundsbb);
            combinedBBt->AddFunction(cubebb);
        }

        // Clip the polydata using vtkClipPolyData
        vtkSmartPointer<vtkClipPolyData> clipperAll = vtkSmartPointer<vtkClipPolyData>::New();
        clipperAll->SetInputData(boneNormalGeneratorT->GetOutput());
        clipperAll->SetClipFunction(combinedBBt);
        clipperAll->InsideOutOn();
        clipperAll->Update();

        clipper->SetInputData(boneNormalGeneratorT->GetOutput());
        clipper->SetClipFunction(cubebb);
        clipper->InsideOutOn();
        clipper->Update();

        m_refimg_PolyData = vtkSmartPointer<vtkPolyData>::New();
        m_refimg_PolyData->DeepCopy(clipper->GetOutput());  // Save output for reuse

        vtkSmartPointer<vtkPolyData> m_imgPolydata = vtkSmartPointer<vtkPolyData>::New();
        m_imgPolydata = clipperAll->GetOutput();

        //    qDebug()<<" checking vals for visualisation"<<clipper->GetOutput()->GetNumberOfPoints();

        m_imgPolydataAllTibia->DeepCopy(m_imgPolydata);
        //    qDebug()<<"checking vals for storage "<<m_imgPolydata->GetNumberOfPoints();
        //        qDebug()<<"checking vals for storage .. all"<<m_imgPolydataAllTibia->GetNumberOfPoints();

        /// visualise clipped bone surface
        clippedMappert->SetInputData(clipper->GetOutput() /*m_imgPolydataAll*/);
        clippedActort->SetMapper(clippedMappert);
        clippedActort->GetProperty()->SetColor(0.0, 0, 1);
        clippedActort->Modified();

        m_pvtkRenderer->AddActor(clippedActort);
    }

}



void RegImplementation::calculateRMSE(double testPoint[3], double toolLoc[3])
{
    /// rmse calculation
    double diffX = testPoint[0] - toolLoc[0];
    double diffY = testPoint[1] - toolLoc[1];
    double diffZ = testPoint[2] - toolLoc[2];
    double squaredError = diffX * diffX + diffY * diffY + diffZ * diffZ;
    double rmse = std::sqrt(squaredError / 3.0);

    textAct = QString(" RMSE: %1\n").arg(rmse);
    rmseTextActor->SetInput(textAct.toStdString().c_str());
    rmseTextActor->GetTextProperty()->SetFontSize(24);
    rmseTextActor->GetTextProperty()->SetFontFamilyToArial();
    rmseTextActor->GetTextProperty()->BoldOn();
    rmseTextActor->GetPositionCoordinate()->SetCoordinateSystemToNormalizedViewport();
    rmseTextActor->GetPositionCoordinate()->SetValue(0.5, 0.9);   // Set text position in the window (pixels)
    //    m_pvtkRenderer->AddActor2D(rmseTextActor);
    /// done

}


void RegImplementation::onCapturePressed()
{
    //    qDebug()<<" capture button pressed "<<m_landmarkIndex;

    if(m_windowID == 1){
        if (m_landmarkIndex == 1 && m_anatomy == "Femur"){
            qDebug()<<" hip timer start ";
            connect(m_objHipCenterUI, &HipCenterUI::sendWorldCoordinates,
                    this, &RegImplementation::writeWorldCoordinatesToStruct);
            connect(m_objHipcenter, &Hipcenter::signalHipPositionDone,
                    m_objHipCenterUI, &HipCenterUI::slotHipCenterDone);
            connect(m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalHipdata,
                    m_objHipcenter, &Hipcenter::slotHipData);
            connect(m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalMarkerPositionHip,
                    m_objHipCenterUI, &HipCenterUI::slotMarkerPositionHip);
            connect(m_objHipcenter, &Hipcenter::signalErrorHip,
                    m_objHipCenterUI, &HipCenterUI::slotErrorHip);

        }

        else if(m_landmarkIndex > 8 && m_anatomy == "Femur")
        {
            for (auto actor : m_surfPtActorsF) { // remove previous surface pt actors
                m_pvtkRenderer->RemoveActor(actor);
            }
            if (m_femPointCounterText)
                m_femPointCounterText->SetInput("Points: 0");

            icpComputed = false;
            m_isCapturing = true;  // Start capturing points
            m_ptStorageFemur.clear();
        }

        else if (m_landmarkIndex > 6 && m_anatomy == "Tibia")
        {
            for (auto actor : m_surfPtActorsT) { // remove previous surface pt actors
                m_pvtkRenderer->RemoveActor(actor);
            }
            if (m_tibPointCounterText)
                m_tibPointCounterText->SetInput("Points: 0");

            icpComputed = false;
            m_isCapturing = true;  // Start capturing points
            m_ptStorageTibia.clear();
        }
    }
}

void RegImplementation::onCaptureReleased()
{
    qDebug()<<" capture button released ";
    if(m_windowID == 1){
        if (m_landmarkIndex == 1 && m_anatomy == "Femur"){
            disconnect(m_objHipCenterUI, &HipCenterUI::sendWorldCoordinates,
                       this,  &RegImplementation::writeWorldCoordinatesToStruct);
            disconnect(m_objHipcenter, &Hipcenter::signalHipPositionDone,
                       m_objHipCenterUI, &HipCenterUI::slotHipCenterDone);
            disconnect(m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalHipdata,
                       m_objHipcenter, &Hipcenter::slotHipData);
            disconnect(m_objJsonDataSurface->m_objRestAPIController->objcameraData, &cameraData::signalMarkerPositionHip,
                       m_objHipCenterUI, &HipCenterUI::slotMarkerPositionHip);

            qDebug() << "Hip data processing completed successfully.";

            qDebug()<<" timer stoped ";
        }

        else if(m_landmarkIndex > 8 && m_anatomy == "Femur")
        {
            m_isCapturing = false; // Stop capturing points

            filtered_ptStorageFemur = noiseFiltering(m_ptStorageFemur);
            pointCloudTransformation();
        }
        else if (m_landmarkIndex > 6 && m_anatomy == "Tibia")
        {
            m_isCapturing = false; // Stop capturing points

            filtered_ptStorageTibia = noiseFiltering(m_ptStorageTibia);
            pointCloudTransformation();
        }
    }


    emit signalSurfaceThumbnail(m_isCapturing);

}
//anu
void RegImplementation::onDeleteClicked()
{
    if (m_anatomy == "Femur") {

        qDebug() << "Femur DELETE BUTTON CLICKED!!!"  ;
        qDebug() << "filtered_ptStorageFemur size received by DeleteClickFunction :" << filtered_ptStorageFemur.size() << "lastAppendCountFemur : " << lastAppendCountFemur;
        DeleteLatestAppend(filtered_ptStorageFemur, lastAppendCountFemur);
        qDebug() << "After Delete Operation : filtered_ptStorageFemur :" << filtered_ptStorageFemur.size() << "lastAppendCountFemur : " << lastAppendCountFemur;
        icpEigenMatrixF = previcpEigenMatrixF;
        WriteMatrixToFile(icpEigenMatrixF, m_anatomy.toStdString());
        //pointCloudTransformation();
        for (auto actor : m_surfPtActorsF) {
            m_pvtkRenderer->RemoveActor(actor);
        }
        m_surfPtActorsF.clear(); // <--- Clear the actor list

        //  m_surfPtActorsF.clear();

    } else {
        qDebug() << "Tibia DELETE BUTTON CLICKED!!!";
        qDebug() << "filtered_ptStorageTibia size received by DeleteClickFunction :" << filtered_ptStorageTibia.size() << "lastAppendCountTibia : " << lastAppendCountTibia;
        DeleteLatestAppend(filtered_ptStorageTibia, lastAppendCountTibia);
        icpEigenMatrixT = previcpEigenMatrixT;
        WriteMatrixToFile(icpEigenMatrixT, m_anatomy.toStdString());
        //pointCloudTransformation();
        for (auto actor : m_surfPtActorsT) { // remove previous surface pt actors
            m_pvtkRenderer->RemoveActor(actor);
        }
        m_surfPtActorsT.clear();

        //m_surfPtActorsT.clear();
    }
}
void RegImplementation::DeleteLatestAppend(std::vector<std::array<double, 3>>& pointVec, int& countToDelete)
{
    int originalSize = pointVec.size();
    int deleteCount = std::min(countToDelete, originalSize);  // safety

    for (int i = 0; i < deleteCount; ++i) {
        pointVec.pop_back();
    }
    qDebug() << "Initial size filtered before deletion" << originalSize;
    qDebug() << "Deleted last" << deleteCount << "points from filtered. New size:" << pointVec.size() << "its supposed to be zero";

    countToDelete = 0;  // reset after deletion
}

void RegImplementation::rigidAlign(const Eigen::MatrixXd& A, const Eigen::MatrixXd& B, Eigen::Matrix3d& R, Eigen::Vector3d& t)
{
    Eigen::Vector3d centroid_A = A.colwise().mean();
    Eigen::Vector3d centroid_B = B.colwise().mean();

    Eigen::MatrixXd AA = A.rowwise() - centroid_A.transpose();
    Eigen::MatrixXd BB = B.rowwise() - centroid_B.transpose();

    Eigen::Matrix3d H = AA.transpose() * BB;
    Eigen::JacobiSVD<Eigen::Matrix3d> svd(H, Eigen::ComputeFullU | Eigen::ComputeFullV);
    R = svd.matrixV() * svd.matrixU().transpose();

    if (R.determinant() < 0) {
        Eigen::Matrix3d V = svd.matrixV();
        V.col(2) *= -1;
        R = V * svd.matrixU().transpose();
    }

    t = centroid_B - R * centroid_A;
}

vtkSmartPointer<vtkPoints> vectorToVTKPoints(const std::vector<std::array<double, 3>>& pts) {
    vtkNew<vtkPoints> vtkPts;
    for (const auto& pt : pts) {
        vtkPts->InsertNextPoint(pt[0], pt[1], pt[2]);
    }
    return vtkPts;
}

std::vector<std::array<double, 3>> RegImplementation::noiseFiltering(const std::vector<std::array<double, 3>> m_ptStorage)
{
    qDebug() << "Number of stored points: input " << m_ptStorage.size();


    vtkSmartPointer<vtkCubeSource> cubeSourceNoise = vtkSmartPointer<vtkCubeSource>::New();
    cubeSourceNoise->SetCenter(m_regAnnotationPt);
    cubeSourceNoise->SetXLength(xLength);
    cubeSourceNoise->SetYLength(yLength);
    cubeSourceNoise->SetZLength(zLength);
    cubeSourceNoise->Update();

    double boundsbbNoise[6];
    cubeSourceNoise->GetBounds(boundsbbNoise);
    vtkSmartPointer<vtkBox> cubebbNoise = vtkSmartPointer<vtkBox>::New();
    cubebbNoise->SetBounds(boundsbbNoise);

    if(m_anatomy == "Femur")
    {
        qDebug() << "Number of stored points: b4 filtering (Femur)" << filtered_ptStorageFemur.size();
        lastAppendCountFemur = 0;
        for (const auto& pt : m_ptStorage) {

            std::array<double, 3> nonConstPt = pt;  // make a non-const copy
            if (cubebbNoise->EvaluateFunction(nonConstPt.data()) <= 0.0) {
                filtered_ptStorageFemur.push_back(pt);
                ++lastAppendCountFemur;
            }
        }
        qDebug() << "Number of stored points: after filtering (Femur) " << filtered_ptStorageFemur.size();
        return filtered_ptStorageFemur;
    }
    else {
        qDebug() << "Number of stored points: b4 filtering (Tibia) " << filtered_ptStorageTibia.size();
        lastAppendCountTibia = 0;
        for (const auto& pt : m_ptStorage) {
            std::array<double, 3> nonConstPt = pt;  // make a non-const copy
            if (cubebbNoise->EvaluateFunction(nonConstPt.data()) <= 0.0) {
                filtered_ptStorageTibia.push_back(pt);
                ++lastAppendCountTibia;
            }
        }
        qDebug() << "Number of stored points: after filtering (Tibia) " << filtered_ptStorageTibia.size();
        return filtered_ptStorageTibia;
    }
}










////santhoshi

//void RegImplementation::noiseFiltering(std::vector<std::array<double, 3>> m_ptStorage)
//{
//    qDebug() << "Number of stored points: input " << m_ptStorage.size();
//    qDebug() << "Number of stored points: b4 filtering " << filtered_ptStorageFemur.size();

//    if (!m_refimg_PolyData || m_refimg_PolyData->GetNumberOfPoints() == 0) {
//        qDebug() << "m_img_PolyData is null or empty. Skipping filtering.";
//        return;
//    }

//    const int refSize = m_refimg_PolyData->GetNumberOfPoints();
//      const int sceneSize = m_ptStorage.size();

//      if (sceneSize < 200) {
//          qDebug() << "Less surface points (" << sceneSize << "). Skipping RANSAC filtering.";
//          return;
//      }


//    Eigen::MatrixXd reference(refSize, 3);
//    for (vtkIdType i = 0; i < refSize; ++i) {
//        double p[3];
//        m_refimg_PolyData->GetPoint(i, p);
//        reference.row(i) << p[0], p[1], p[2];
//    }

//    Eigen::MatrixXd scene(sceneSize, 3);
//    for (int i = 0; i < sceneSize; ++i) {
//        const auto& pt = m_ptStorage[i];
//        scene.row(i) << pt[0], pt[1], pt[2];
//    }

//    const int iterations = 300;
//    const double threshold = 1.5;
//    const int sampleSize = std::min({ 10, refSize, sceneSize });

//    Eigen::Matrix3d bestR = Eigen::Matrix3d::Identity();
//    Eigen::Vector3d bestT = Eigen::Vector3d::Zero();
//    std::vector<Eigen::Vector3d> bestInliers, bestOutliers;

//    Eigen::MatrixXd referenceT = reference.transpose();
//    std::random_device rd;
//    std::mt19937 gen(rd());

//    for (int i = 0; i < iterations; ++i) {
//        std::vector<int> refIdx(refSize);
//        std::iota(refIdx.begin(), refIdx.end(), 0);
//        std::shuffle(refIdx.begin(), refIdx.end(), gen);
//        refIdx.resize(sampleSize);

//        std::vector<int> sceneIdx(sceneSize);
//        std::iota(sceneIdx.begin(), sceneIdx.end(), 0);
//        std::shuffle(sceneIdx.begin(), sceneIdx.end(), gen);
//        sceneIdx.resize(sampleSize);

//        Eigen::MatrixXd refSample(sampleSize, 3);
//        Eigen::MatrixXd sceneSample(sampleSize, 3);
//        for (int j = 0; j < sampleSize; ++j) {
//            refSample.row(j) = reference.row(refIdx[j]);
//            sceneSample.row(j) = scene.row(sceneIdx[j]);
//        }

//        Eigen::Matrix3d R;
//        Eigen::Vector3d t;
//        try {
//            rigidAlign(refSample, sceneSample, R, t);
//        } catch (...) {
//            continue;
//        }

//        Eigen::MatrixXd alignedRef = (R * referenceT).colwise() + t;
//        alignedRef.transposeInPlace();

//        vtkNew<vtkPoints> alignedRefPoints;
//        for (int i = 0; i < alignedRef.rows(); ++i)
//            alignedRefPoints->InsertNextPoint(alignedRef(i, 0), alignedRef(i, 1), alignedRef(i, 2));

//        vtkNew<vtkPolyData> alignedRefPolyData;
//        alignedRefPolyData->SetPoints(alignedRefPoints);

//        vtkNew<vtkKdTreePointLocator> kdTree;
//        kdTree->SetDataSet(alignedRefPolyData);
//        kdTree->BuildLocator();

//        std::vector<Eigen::Vector3d> inliers, outliers;
//        for (int i = 0; i < scene.rows(); ++i) {
//            double query[3] = { scene(i, 0), scene(i, 1), scene(i, 2) };
//            vtkIdType id = kdTree->FindClosestPoint(query);
//            if (id < 0 || id >= alignedRef.rows()) continue;

//            double refPt[3];
//            alignedRefPolyData->GetPoint(id, refPt);
//            Eigen::Vector3d nearestPt(refPt[0], refPt[1], refPt[2]);

//            double dist = (scene.row(i).transpose() - nearestPt).norm();
//            if (dist < threshold)
//                inliers.emplace_back(scene.row(i).transpose());
//            else
//                outliers.emplace_back(scene.row(i).transpose());
//        }

//        if (inliers.size() > bestInliers.size()) {
//            bestInliers = inliers;
//            bestOutliers = outliers;
//            bestR = R;
//            bestT = t;
//            if ((int)inliers.size() > 0.95 * sceneSize) break;
//        }
//    }

//    qDebug() << "RANSAC done. Best inlier count: " << bestInliers.size();
//    qDebug() << "Number of stored points: after filtering " << bestInliers.size();

//    m_ptStorage.clear();
//    for (const auto& pt : bestInliers)
//        m_ptStorage.push_back({ pt(0), pt(1), pt(2) });

//    // Compute average distance
//    double totalDist = 0.0;
//    for (const auto& pt : bestInliers) {
//        double query[3] = { pt(0), pt(1), pt(2) };
//        vtkIdType id = -1;
//        double minDist = 1e9;
//        for (const auto& refPt : bestOutliers) {
//            double d = (pt - refPt).norm();
//            if (d < minDist) {
//                minDist = d;
//                id = 1;
//            }
//        }
//        if (id != -1)
//            totalDist += minDist;
//    }

//    if (!bestInliers.empty())
//        qDebug() << "Average inlier distance: " << totalDist / bestInliers.size();

//    qDebug() << "=====  ALIGNMENT SUMMARY =====";
//    qDebug() << "Input scene points:" << sceneSize;
//    qDebug() << "Reference points:" << refSize;
//    qDebug() << "Sample size used:" << sampleSize;
//    qDebug() << "Best inlier count:" << bestInliers.size();
//    qDebug() << "Inlier percentage:" << 100.0 * bestInliers.size() / sceneSize << "%";
//    qDebug() << "====================================";

//    if (m_anatomy == "Femur") {
//        lastAppendCountFemur = 0;
//        filtered_ptStorageFemur.clear();
//        for (const auto& pt : m_ptStorage) {
//            filtered_ptStorageFemur.push_back(pt);
//            ++lastAppendCountFemur;
//        }
//        qDebug() << "Number of stored points: after FEMUR_filtering_PT_STORAGE " << filtered_ptStorageFemur.size();
//    } else {
//        lastAppendCountTibia = 0;
//        filtered_ptStorageTibia.clear();
//        for (const auto& pt : m_ptStorage) {
//            filtered_ptStorageTibia.push_back(pt);
//            ++lastAppendCountTibia;
//        }
//        qDebug() << "Number of stored points: after TIBIA_filtering_PT_STORAGE " << filtered_ptStorageTibia.size();
//    }

//    // === Visual overlay ===
//    static vtkSmartPointer<vtkActor> s_inlierActor = nullptr;
//    static vtkSmartPointer<vtkActor> s_outlierActor = nullptr;


//    auto makeActor = [](vtkPoints* pts, double r, double g, double b) {
//        vtkNew<vtkPolyData> pd;
//        pd->SetPoints(pts);
//        vtkNew<vtkVertexGlyphFilter> vg;
//        vg->SetInputData(pd);
//        vg->Update();
//        vtkNew<vtkPolyDataMapper> mapper;
//        mapper->SetInputData(vg->GetOutput());
//        vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
//        actor->SetMapper(mapper);
//        actor->GetProperty()->SetPointSize(6);
//        actor->GetProperty()->SetColor(r, g, b);
//        return actor;
//    };

//    if (s_inlierActor) m_pvtkRenderer->RemoveActor(s_inlierActor);
//    if (s_outlierActor) m_pvtkRenderer->RemoveActor(s_outlierActor);

//    vtkNew<vtkPoints> inlierPts, outlierPts;
//    for (const auto& pt : bestInliers)
//        inlierPts->InsertNextPoint(pt(0), pt(1), pt(2));
//    for (const auto& pt : bestOutliers)
//        outlierPts->InsertNextPoint(pt(0), pt(1), pt(2));

//    //s_inlierActor = makeActor(inlierPts, 0.0, 1.0, 0.0);   // Green
//   // s_outlierActor = makeActor(outlierPts, 0.5, 0.5, 0.5); // Gray

//    m_pvtkRenderer->AddActor(s_inlierActor);
//    m_pvtkRenderer->AddActor(s_outlierActor);
//}



void SavePointsToFile(vtkSmartPointer<vtkPolyData> polydata, const std::string& filename)
{
    // Open file in truncation mode to clear existing content
    std::ofstream file(filename, std::ios::trunc);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file " << filename << " for writing!" << std::endl;
        return;
    }

    vtkSmartPointer<vtkPoints> points = polydata->GetPoints();
    if (!points)
    {
        std::cerr << "No points found in polydata!" << std::endl;
        return;
    }

    file << "Number of Points: " << points->GetNumberOfPoints() << "\n";
    for (vtkIdType i = 0; i < points->GetNumberOfPoints(); ++i)
    {
        double p[3];
        points->GetPoint(i, p);
        file << p[0] << " " << p[1] << " " << p[2] << "\n";
    }

    file.close();
    std::cout << "Saved " << points->GetNumberOfPoints() << " points to " << filename << std::endl;
}



void RegImplementation::pointCloudTransformation()
{
    if(m_anatomy == "Femur"){

        //storing previous matrix for delete
        previcpEigenMatrixF = icpEigenMatrixF;

        /// collected points from patient space
        vtkSmartPointer<vtkPoints> m_surfPtsFiltered = vtkSmartPointer<vtkPoints>::New();
        vtkSmartPointer<vtkPolyData> m_surfPolydataFiltered = vtkSmartPointer<vtkPolyData>::New();

        for (const auto& pt : filtered_ptStorageFemur)
        {
            m_surfPtsFiltered->InsertNextPoint(pt[0], pt[1], pt[2]);
        }
        m_surfPolydataFiltered->SetPoints(m_surfPtsFiltered);

        SavePointsToFile(m_surfPolydataFiltered, "cameraPoints.txt");
        SavePointsToFile(m_refimg_PolyData, "ctPoints.txt");

        /// icp transformation
        vtkSmartPointer<vtkIterativeClosestPointTransform> icp = vtkSmartPointer<vtkIterativeClosestPointTransform>::New();
        icp->SetSource(m_surfPolydataFiltered); // source
        icp->SetTarget(m_imgPolydataAllFemur); // target
        icp->GetLandmarkTransform()->SetModeToRigidBody(); // Can be Affine or Similarity if needed
        icp->SetMaximumNumberOfIterations(500); // Adjust based on required accuracy
        icp->StartByMatchingCentroidsOn();
        icp->SetMeanDistanceMode(0);
        icp->SetCheckMeanDistance(true);
        icp->Modified();
        icp->Update();

        qDebug()<<" icp done in "<<icp->GetNumberOfIterations()<<" iterations";
        qDebug()<<" icp mean distance is "<<icp->GetMeanDistance();

        /// transform each matrix
        matrixICP = icp->GetMatrix();

        // Convert vtkMatrix4x4 to Eigen::Matrix4d
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                icpEigenMatrixF(i, j) = matrixICP->GetElement(i, j);
            }
        }

        icpEigenMatrixF = icpEigenMatrixF * trasnformationmatrix_point_femur;

        WriteMatrixToFile(icpEigenMatrixF, m_anatomy.toStdString());
        isFirstICPdoneFemur = true;

        // Print the matrix
        std::cout << "ICP Eigen Matrix:" << std::endl;
        std::cout << icpEigenMatrixF << std::endl;
    }

    else{
        
        //storing previous matrix for delete
        previcpEigenMatrixT = icpEigenMatrixT;

        /// collected points from patient space
        vtkSmartPointer<vtkPoints> m_surfPtsFiltered = vtkSmartPointer<vtkPoints>::New();
        vtkSmartPointer<vtkPolyData> m_surfPolydataFiltered = vtkSmartPointer<vtkPolyData>::New();

        for (const auto& pt : filtered_ptStorageTibia)
        {
            m_surfPtsFiltered->InsertNextPoint(pt[0], pt[1], pt[2]);
        }
        m_surfPolydataFiltered->SetPoints(m_surfPtsFiltered);

        SavePointsToFile(m_surfPolydataFiltered, "cameraPoints.txt");
        SavePointsToFile(m_imgPolydataAllTibia, "ctPoints.txt");

        /// icp transformation
        vtkSmartPointer<vtkIterativeClosestPointTransform> icp = vtkSmartPointer<vtkIterativeClosestPointTransform>::New();
        icp->SetSource(m_surfPolydataFiltered); // source
        icp->SetTarget(m_imgPolydataAllTibia); // target
        icp->GetLandmarkTransform()->SetModeToRigidBody(); // Can be Affine or Similarity if needed
        icp->SetMaximumNumberOfIterations(500); // Adjust based on required accuracy
        icp->StartByMatchingCentroidsOn();
        icp->SetMeanDistanceMode(0);
        icp->SetCheckMeanDistance(true);
        icp->Modified();
        icp->Update();

        qDebug()<<" icp done in "<<icp->GetNumberOfIterations()<<" iterations";
        qDebug()<<" icp mean distance is "<<icp->GetMeanDistance();

        /// transform each matrix
        matrixICP = icp->GetMatrix();

        // Convert vtkMatrix4x4 to Eigen::Matrix4d
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                icpEigenMatrixT(i, j) = matrixICP->GetElement(i, j);
            }
        }
        icpEigenMatrixT = icpEigenMatrixT * trasnformationmatrix_point_tibia;

        WriteMatrixToFile(icpEigenMatrixT, m_anatomy.toStdString());

        isFirstICPdoneTibia = true;
    }

}


void RegImplementation::slotRefSpaceCoords_Femur(Eigen::Vector4d pt)
{
    //    qDebug()<< " pt -----------------------------"<<pt[0]<<pt[1]<<pt[2];
    Eigen::Vector4d transformedHomogenousPoint = trasnformationmatrix_point_femur * pt;

    Eigen::Vector3d transformedPointToolLoc(
                transformedHomogenousPoint.x() / transformedHomogenousPoint.w(),
                transformedHomogenousPoint.y() / transformedHomogenousPoint.w(),
                transformedHomogenousPoint.z() / transformedHomogenousPoint.w());

    double m_refCoordPt[3];
    m_refCoordPt[0] = transformedPointToolLoc.x();
    m_refCoordPt[1] = transformedPointToolLoc.y();
    m_refCoordPt[2] = transformedPointToolLoc.z();

    double capturedPt[3] = {pt[0], pt[1], pt[2]};

    if (m_landmarkIndex < 9) {
        writeWorldCoordinatesToStruct(capturedPt, m_landmarkIndex, m_regUiLandmarkName);
        objregTransformation.rigiTransformCam2Img(imageLandmarkPointsFemur, worldlandmarkPointsFemur, m_anatomy);
        //        objregTransformation.rigiTransformImg2Cam(imageLandmarkPointsFemur, worldlandmarkPointsFemur, m_anatomy); // testing
    }
}

void RegImplementation::slotRefSpaceCoords_Tibia(Eigen::Vector4d pt)
{
    Eigen::Vector4d transformedHomogenousPoint_t = trasnformationmatrix_point_tibia * pt;

    Eigen::Vector3d transformedPointToolLoc_t(
                transformedHomogenousPoint_t.x() / transformedHomogenousPoint_t.w(),
                transformedHomogenousPoint_t.y() / transformedHomogenousPoint_t.w(),
                transformedHomogenousPoint_t.z() / transformedHomogenousPoint_t.w()
                );

    double m_refCoordPt_t[3];
    m_refCoordPt_t[0] = transformedPointToolLoc_t.x();
    m_refCoordPt_t[1] = transformedPointToolLoc_t.y();
    m_refCoordPt_t[2] = transformedPointToolLoc_t.z();


    double capturedPt[3] = {pt[0], pt[1], pt[2]};

    if (m_landmarkIndex < 7) {
        writeWorldCoordinatesToStruct(capturedPt, m_landmarkIndex, m_regUiLandmarkName);
        objregTransformation.rigiTransformCam2Img(imageLandmarkPointsTibia, worldlandmarkPointsTibia, m_anatomy);
        //        objregTransformation.rigiTransformImg2Cam(imageLandmarkPointsTibia, worldlandmarkPointsTibia, m_anatomy); // testing

    }
}



void RegImplementation::readDirectionConfigFile()
{
    qDebug()<<"RegImplementation reading keys ";

    configpath = QDir::currentPath()+ "/Config_TKA/config_regDir.txt" ;

    QFile file(configpath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file:" << configpath;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();

        if (line.isEmpty() || !line.contains('=')) continue;  // Skip empty or invalid lines

        QStringList parts = line.split("=");
        QString key = parts[0].trimmed();
        QStringList values = parts[1].split(",", QString::SkipEmptyParts);

        if (values.size() != 6) {
            qWarning() << "Invalid data format for key:" << key;
            continue;
        }

        LandmarkData data;
        // Assign direction values
        for (int i = 0; i < 3; ++i) {
            data.direction[i] = values[i].toDouble();
        }
        // Assign angle values
        data.anglex = values[3].toDouble();
        data.angley = values[4].toDouble();
        data.anglez = values[5].toDouble();

        // Store data in appropriate struct
        if (key.startsWith('F')) {
            m_annotatedLandmarks.femurLandmarks.insert(key, data);
        } else if (key.startsWith('T')) {
            m_annotatedLandmarks.tibiaLandmarks.insert(key, data);
        }
    }

    file.close();
}


void RegImplementation::landmarkCollection(QString m_regUiLandmarkName)
{
    //    qDebug()<<"VISUALISING ANNOTATED POINT FOR "<<m_regUiLandmarkName;

    QString savedSTLpts;
    QVector<QVector3D> savedPts;
    lndmrk_sphere->SetRadius(5);
    lndmrk_sphere->SetThetaResolution(10);
    lndmrk_sphere->SetPhiResolution(10);

    // read xml file
    QString filePath = QDir::currentPath() + "/Landmark.xml";
    annotationPoints = parseXMLFile(filePath);

    for (const auto& point : annotationPoints)
    {
        if (point.anatomy == m_regUiLandmarkName) { // Compare anatomy with anatomyName
            //            std::cout << "MATCHED :: Anatomy: " << point.anatomy.toStdString()
            //                      << ", X: " << point.x
            //                      << ", Y: " << point.y
            //                      << ", Z: " << point.z << std::endl;
            m_regAnnotationPt[0] = point.x;
            m_regAnnotationPt[1] = point.y;
            m_regAnnotationPt[2] = point.z;
        }
    }

    lndmrk_sphere->SetCenter(m_regAnnotationPt);
    lndmrk_sphere->Update();
    lndmrk_sphereMapper->SetInputConnection(lndmrk_sphere->GetOutputPort());
    lndmrk_sphereActor->SetMapper(lndmrk_sphereMapper);
    lndmrk_sphereActor->GetProperty()->SetColor(0,1,0);

    if(!m_pvtkRenderer->HasViewProp(lndmrk_sphereActor))
    {
        m_pvtkRenderer->AddActor(lndmrk_sphereActor);
    }

}


void RegImplementation::adjustRendererCamera( QString anatomy, double annPt[3])
{
    //    qDebug()<<" orienting camera ";
    m_pvtkRenderer->ResetCamera();

    double f_hipCenterPt[3];
    double f_kneeCenterPt[3];

    double t_kneeCenterPt[3];
    double t_medMalleolusPt[3];
    double t_latMalleolusPt[3];

    QString m_landmarkKey;
    if (anatomy.toLower() == "femur") {
        m_landmarkKey = QString("F%1").arg(m_landmarkIndex, 2, 10, QChar('0'));
    } else if (anatomy.toLower() == "tibia") {
        m_landmarkKey = QString("T%1").arg(m_landmarkIndex, 2, 10, QChar('0'));
    }

    if (anatomy == "Femur"){

        // draw femur mechanical axis
        QString f_hipCenter = "Hip Centre";
        QString f_kneeCenter = "Femoral Knee Centre";

        // Iterate and print the anatomy field
        for (const auto& point : annotationPoints)
        {
            if (point.anatomy == f_hipCenter) {
                f_hipCenterPt[0] = point.x;
                f_hipCenterPt[1] = point.y;
                f_hipCenterPt[2] = point.z;
            }
            else if (point.anatomy == f_kneeCenter) {
                f_kneeCenterPt[0] = point.x;
                f_kneeCenterPt[1] = point.y;
                f_kneeCenterPt[2] = point.z;
            }
        }

        double p0[3] = {f_hipCenterPt[0], f_hipCenterPt[1], f_hipCenterPt[2]};
        double p1[3] = {f_kneeCenterPt[0], f_kneeCenterPt[1], f_kneeCenterPt[2]};

        if (m_annotatedLandmarks.femurLandmarks.contains(m_landmarkKey)) {
            LandmarkData data = m_annotatedLandmarks.femurLandmarks[m_landmarkKey];
            //            qDebug()<<" data === "<<data.direction[0]<<data.direction[1]<<data.direction[2]<<data.anglex<<data.angley<<data.anglez<<m_landmarkKey;

            // Compute direction vector of the line
            double direction[3] = { p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2] };
            vtkMath::Normalize(direction);

            // Rotate the direction vector based on input angles
            double rotatedDirection[3] = { direction[0], direction[1], direction[2] };
            RotateVector(rotatedDirection, data.anglex, data.angley, data.anglez);
            vtkMath::Normalize(rotatedDirection);

            // Set camera position after rotation
            m_pvtkRenderer->GetActiveCamera()->SetPosition(
                        annPt[0] + rotatedDirection[0]*1000, // was midPoint
                    annPt[1] + rotatedDirection[1]*1000,
                    annPt[2] + rotatedDirection[2]*1000
                    );

            m_pvtkRenderer->GetActiveCamera()->SetFocalPoint(annPt);

            // Adjust the ViewUp vector (rotate Z-axis)
            RotateVector(data.direction, data.anglex, data.angley, data.anglez);
            vtkMath::Normalize(data.direction);
            m_pvtkRenderer->GetActiveCamera()->SetViewUp(data.direction);

        }
    }
    else {
        // draw tibia mechanial axis
        //        qDebug()<<" orienting camera  tibia ";

        QString t_kneeCenter = "Tibial Knee Centre";
        QString t_medMalleolus = "Tibial Medial Malleolus";
        QString t_latMalleolus = "Tibial Lateral Malleolus";

        // draw femur mechanical axis

        // Iterate and print the anatomy field
        for (const auto& point : annotationPoints)
        {
            if (point.anatomy == t_kneeCenter) {
                t_kneeCenterPt[0] = point.x;
                t_kneeCenterPt[1] = point.y;
                t_kneeCenterPt[2] = point.z;
            }
            else if (point.anatomy == t_medMalleolus) {
                t_medMalleolusPt[0] = point.x;
                t_medMalleolusPt[1] = point.y;
                t_medMalleolusPt[2] = point.z;
            }
            else if (point.anatomy == t_latMalleolus) {
                t_latMalleolusPt[0] = point.x;
                t_latMalleolusPt[1] = point.y;
                t_latMalleolusPt[2] = point.z;
            }
        }

        double t_ankleCenter[3];
        for (int i = 0; i < 3; ++i) {
            t_ankleCenter[i] = (t_latMalleolusPt[i] + t_medMalleolusPt[i]) / 2.0;
        }

        double p0[3] = {t_kneeCenterPt[0], t_kneeCenterPt[1], t_kneeCenterPt[2]};
        double p1[3] = {t_ankleCenter[0], t_ankleCenter[1], t_ankleCenter[2]};

        if (m_annotatedLandmarks.tibiaLandmarks.contains(m_landmarkKey)) {
            LandmarkData data = m_annotatedLandmarks.tibiaLandmarks[m_landmarkKey];
            //            qDebug()<<" data === "<<data.direction[0]<<data.direction[1]<<data.direction[2]<<data.anglex<<data.angley<<data.anglez<<m_landmarkKey;

            // Compute direction vector of the line
            double direction[3] = { p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2] };
            vtkMath::Normalize(direction);

            // Rotate the direction vector based on input angles
            double rotatedDirection[3] = { direction[0], direction[1], direction[2] };
            RotateVector(rotatedDirection, data.anglex, data.angley, data.anglez);
            vtkMath::Normalize(rotatedDirection);

            // Set camera position after rotation
            m_pvtkRenderer->GetActiveCamera()->SetPosition(
                        annPt[0] + rotatedDirection[0]*1000, // was midPoint
                    annPt[1] + rotatedDirection[1]*1000,
                    annPt[2] + rotatedDirection[2]*1000
                    );

            m_pvtkRenderer->GetActiveCamera()->SetFocalPoint(annPt);

            // Adjust the ViewUp vector (rotate Z-axis)
            RotateVector(data.direction, data.anglex, data.angley, data.anglez);
            vtkMath::Normalize(data.direction);
            m_pvtkRenderer->GetActiveCamera()->SetViewUp(data.direction);
        }
    }
    m_pvtkRenderer->ResetCameraClippingRange();

}




void RegImplementation::landmarkpointsslot(QHash<int, AnatomyData> landmarkData)
{
    annotationlandmarkPoints.clear();
    annotationlandmarkPoints= landmarkData;

    //    qDebug()<<"inside landmarkpointsslot";
    for (auto it = annotationlandmarkPoints.begin(); it != annotationlandmarkPoints.end(); ++it)
    {
        landmarkannoatateddata =it.value();  // Return the AnatomyData if boneName matches
    }
}

void RegImplementation::configValues(const QStringList &values)
{
    //    qDebug() << "Received configuration values:" << values;

    QStringList keys = { "windowWidth", "windowLevel","sr", "point1OP", "point2OP" , "point3OP"," point4OP","point5OP", "point6OP", "point7OP" , "point8OP",
                         "point1CT "," point2CT" ,"point3CT"," point4CT", "point5CT","point6CT","point7CT" };
    for (int i = 0; i < values.size() && i < keys.size(); ++i) {
        valueMap.insert(keys[i], values[i]);
    }
}

void RegImplementation::slotChkboxSelected(QString modeselected)
{
    qDebug()<<"slotChkboxSelected"<<modeselected;
    m_qstrPatientmode= modeselected;
}

void RegImplementation::slotclipsliceno(int femslice, int tibslice, int femurhip,int tibankle)
{
    femsliceno = femslice;
    tibsliceno = tibslice;
    femurhipno = femurhip;
    tibankleno = tibankle;
}

QString RegImplementation::isAllThumbailsDone(std::vector<int> vecotr)
{
    if (vecotr.empty()) {
        return {}; // Return empty if no indices are stored
    }

    // Sort the indices
    std::sort(vecotr.begin(), vecotr.end());

    // Use a set to store all expected values
    std::set<int> expectedIndices;
    for (int i = vecotr.front(); i <= vecotr.back(); ++i) {
        expectedIndices.insert(i);
    }

    // Remove the indices that are present
    for (int index : vecotr) {
        expectedIndices.erase(index);
    }

    // Convert std::set<int> to QStringList
    QStringList missingValuesList;
    for (int missing : expectedIndices) {
        missingValuesList.append(QString::number(missing));
    }

    // Join missing indices into a single string
    QString missingValues = missingValuesList.join(", ");

    return missingValues;
}

void RegImplementation::showMarkers()
{
    qDebug()<<" to show markers on right window";
}


void RegImplementation::writeImageCoordinatesToStruct(double pt[3], int m_thumbnailID, QString landmarkName) {
    qDebug() << "Storing image coordinates" << pt[0] << pt[1] << pt[2] << "for thumbnail ID:" << m_thumbnailID;

    if(m_anatomy == "Femur"){
        qDebug()<<" saving femur points CT ";
        // Check if the thumbnail ID already exists in the vector
        for (ImageLandmarkPoint &landmark : imageLandmarkPointsFemur) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pt[0];
                landmark.coordinates[1] = pt[1];
                landmark.coordinates[2] = pt[2];
                return;
            }
        }

        // If not found, create a new entry
        ImageLandmarkPoint newLandmark;
        newLandmark.thumbnailID = m_thumbnailID;
        newLandmark.landmarkName = landmarkName;
        newLandmark.coordinates[0] = pt[0];
        newLandmark.coordinates[1] = pt[1];
        newLandmark.coordinates[2] = pt[2];
        imageLandmarkPointsFemur.append(newLandmark);
    }
    else {
        qDebug()<<" saving tibia points CT";
        // Check if the thumbnail ID already exists in the vector
        for (ImageLandmarkPoint &landmark : imageLandmarkPointsTibia) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pt[0];
                landmark.coordinates[1] = pt[1];
                landmark.coordinates[2] = pt[2];
                return;
            }
        }

        // If not found, create a new entry
        ImageLandmarkPoint newLandmark;
        newLandmark.thumbnailID = m_thumbnailID;
        newLandmark.landmarkName = landmarkName;
        newLandmark.coordinates[0] = pt[0];
        newLandmark.coordinates[1] = pt[1];
        newLandmark.coordinates[2] = pt[2];
        imageLandmarkPointsTibia.append(newLandmark);
    }

    ////     ANNOTATED POINTS
    //        for (const ImageLandmarkPoint &landmark : imageLandmarkPointsFemur) {
    //            qDebug() << "ANNOTATED POINTS --- Femur :: Thumbnail ID:" << landmark.thumbnailID
    //                     << "Coordinates:" << landmark.coordinates[0] << landmark.coordinates[1] << landmark.coordinates[2]
    //                     << " landmarkname: "<<landmark.landmarkName;
    //        }
    //        for (const ImageLandmarkPoint &landmark : imageLandmarkPointsTibia) {
    //            qDebug() << "ANNOTATED POINTS --- Tibia :: Thumbnail ID:" << landmark.thumbnailID
    //                     << "Coordinates:" << landmark.coordinates[0] << landmark.coordinates[1] << landmark.coordinates[2]
    //                     << " landmarkname: "<<landmark.landmarkName;
    //        }
}

void RegImplementation::writeWorldCoordinatesToStruct(double pt[3], int m_thumbnailID, QString landmarkName)
{
    qDebug() << "Storing camera coordinates" << pt[0] << pt[1] << pt[2] << "for thumbnail ID:" << m_thumbnailID;
    emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, true);

    if(m_anatomy == "Femur")
    {

        // Check if the thumbnail ID already exists in the vector
        for (WorldLandmarkPoint &landmark : worldlandmarkPointsFemur) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pt[0];
                landmark.coordinates[1] = pt[1];
                landmark.coordinates[2] = pt[2];
                return;
            }
        }

        // If not found, create a new entry
        WorldLandmarkPoint newLandmark;
        newLandmark.thumbnailID = m_thumbnailID;
        newLandmark.landmarkName = landmarkName;
        newLandmark.coordinates[0] = pt[0];
        newLandmark.coordinates[1] = pt[1];
        newLandmark.coordinates[2] = pt[2];
        worldlandmarkPointsFemur.append(newLandmark);

        m_femurCaptured.push_back(m_landmarkIndex);
    }
    else {
        //        qDebug()<<" saving tibia points ";

        // Check if the thumbnail ID already exists in the vector
        for (WorldLandmarkPoint &landmark : worldlandmarkPointsTibia) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pt[0];
                landmark.coordinates[1] = pt[1];
                landmark.coordinates[2] = pt[2];
                return;
            }
        }

        // If not found, create a new entry
        WorldLandmarkPoint newLandmark;
        newLandmark.thumbnailID = m_thumbnailID;
        newLandmark.landmarkName = landmarkName;
        newLandmark.coordinates[0] = pt[0];
        newLandmark.coordinates[1] = pt[1];
        newLandmark.coordinates[2] = pt[2];
        worldlandmarkPointsTibia.append(newLandmark);



        m_tibiaCaptured.push_back(m_landmarkIndex);

    }

    //        for (const WorldLandmarkPoint &landmark : worldlandmarkPointsFemur) {
    //            qDebug() << "CAMREA POINTS --- Femur :: Thumbnail ID:"
    //                     << landmark.thumbnailID
    //                     << "Coordinates:"
    //                     << landmark.coordinates[0] << landmark.coordinates[1] << landmark.coordinates[2]
    //                     << " landmarkname: "<<landmark.landmarkName;
    //        }
    //        for (const WorldLandmarkPoint &landmark : worldlandmarkPointsTibia) {
    //            qDebug() << " CAMREA POINTS --- Tibia :: Thumbnail ID:" << landmark.thumbnailID
    //                     << "Coordinates:" << landmark.coordinates[0]
    //                     << landmark.coordinates[1] << landmark.coordinates[2]<< " landmarkname: "<<landmark.landmarkName;
    //        }

}





void RegImplementation::onRegistrationClicked()
{
    qDebug()<<" reg img based ";

    QString currentUrl = QString("http://%1:%2/GetCameraData")
            .arg(serverIP)
            .arg(serverPort);
    emit signalCurrentURL(currentUrl, m_anatomy, m_landmarkIndex);
    m_objJsonDataSurface->m_objRestAPIController->objcameraData->m_qstrAnatomy = m_anatomy;

    m_regUiLandmarkName = LandmarkNames[m_landmarkIndex];

    //    qDebug()<<" reg clicked sgnl ";

    emit signalRegVals(m_landmarkIndex, m_anatomy, m_regUiLandmarkName);
    clippedActorf->SetVisibility(false);
    clippedActort->SetVisibility(false);
    lndmrk_sphereActor->SetVisibility(false);

    landmarkCollection(m_regUiLandmarkName);


    if (m_anatomy == "Femur"){

        emit signalShowFemur(true,m_landmarkIndex);


        for (auto actor : m_surfPtActorsT) {
            m_pvtkRenderer->RemoveActor(actor);
        }
        m_FemurLastThumbnailIndex = m_landmarkIndex;

        objregTransformation.setQstrAnatomy(m_anatomy);

        if (m_landmarkIndex == 1)
        {
            //            qDebug()<<" hip center condition ";
            stack->setCurrentIndex(0);

            writeImageCoordinatesToStruct(m_regAnnotationPt, m_landmarkIndex, m_regUiLandmarkName);

            m_pvtkRenderer->ResetCamera();
            m_pvtkRenderer->GetActiveCamera()->SetFocalPoint(0,0,0);



        }
        else{
            stack->setCurrentIndex(2);

            if(m_landmarkIndex >1 &&m_landmarkIndex <9)
            {
                QString path = m_qstrFemImgPath  + QString::number(m_landmarkIndex) + ".png";
                //QString path = QDir::currentPath() + "/Images/ImglessReg/Femur/image" + QString::number(m_landmarkIndex) + ".png";
                qDebug()<<"image"<<path;
                displayImage(path);

                emit signalhidedelete();
                m_stlActorTool->SetVisibility(false);
                writeImageCoordinatesToStruct(m_regAnnotationPt, m_landmarkIndex, m_regUiLandmarkName);
            }

            else if(m_landmarkIndex > 8) {
                stack->setCurrentIndex(1);


                clippedActorf->GetProperty()->SetOpacity(0.4);
                m_REGSurfaceActorFemur->GetProperty()->SetOpacity(0.4);

                QString thumbnaisNotDone = isAllThumbailsDone(m_femurCaptured);
                qDebug()<<" thumbnails not done in femur "<<thumbnaisNotDone;


                
                emit signalshowdelete();


                if (!thumbnaisNotDone.isEmpty()){
                    QString messageText = "Please complete registration for thumbnails: " + thumbnaisNotDone;

                    QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Point registrtaion not complete ", messageText);
                    msgBox->setStandardButtons(QMessageBox::Ok); // No buttons for auto-close
                    msgBox->setAttribute(Qt::WA_DeleteOnClose); // Automatically delete the object on close
                    msgBox->show(); // Make it non-modal
                }
                else {
                    
                    if(m_landmarkIndex == 9){
                        readPointBasedTransformationMatrixFemur();
                        icpEigenMatrixF = trasnformationmatrix_point_femur;
                    }
                    if(m_landmarkIndex == 10){


                    }


                    m_stlActorTool->SetVisibility(true);
                    clippedActorf->SetVisibility(true);

                    std::array<double, 3> point = {m_regAnnotationPt[0], m_regAnnotationPt[1], m_regAnnotationPt[2]};
                    m_annotPtsSelectedFemur.push_back(point);

                    m_landmarkindexVecFemur.push_back(m_landmarkIndex-9);

                    // m_landmarkindex - 9 is done to load first row of array in bbsize array which has only 5 rows
                    emit signalDrawBoundingBox(m_landmarkindexVecFemur, m_annotPtsSelectedFemur);

                }
            }

            adjustRendererCamera(m_anatomy, m_regAnnotationPt);
            m_pvtkRenderer->GetActiveCamera()->Zoom(3);
        }
    }


    // tibia condition
    else if (m_anatomy == "Tibia"){

        //    stack->setCurrentIndex(1);


        emit signalShowFemur(false,m_landmarkIndex);

        for (auto actor : m_surfPtActorsF) {
            m_pvtkRenderer->RemoveActor(actor);
        }

        m_TibiaLastThumbnailIndex = m_landmarkIndex;

        objregTransformation.setQstrAnatomy(m_anatomy);

        if (m_landmarkIndex >0 && m_landmarkIndex <7)
        {
            stack->setCurrentIndex(2);
            qDebug() << "testing imageless value" << m_landmarkIndex;
            QString path = m_qstrTibImgPath  + QString::number(m_landmarkIndex) + ".png";
            //QString path = QDir::currentPath() + "/Images/ImglessReg/Tibia/image" + QString::number(m_landmarkIndex) + ".png";
            qDebug()<<"image"<<path;
            displayImage(path);


            m_stlActorTool->SetVisibility(false);
            lndmrk_sphereActor->SetVisibility(true);
            writeImageCoordinatesToStruct(m_regAnnotationPt, m_landmarkIndex, m_regUiLandmarkName);
            objregTransformation.bool_firstTimeTibia = false;

            emit signalhidedelete();
        }
        else if (m_landmarkIndex > 6)
        {
            emit signalshowdelete();
            stack->setCurrentIndex(1);
            clippedActort->GetProperty()->SetOpacity(0.4);
            m_REGSurfaceActorTibia->GetProperty()->SetOpacity(0.4);

            QString thumbnaisNotDone = isAllThumbailsDone(m_tibiaCaptured);

            if (!thumbnaisNotDone.isEmpty()){
                QString messageText = "Please complete registration for thumbnails: " + thumbnaisNotDone;

                QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Point registrtaion not complete ", messageText);
                msgBox->setStandardButtons(QMessageBox::Ok); // No buttons for auto-close
                msgBox->setAttribute(Qt::WA_DeleteOnClose); // Automatically delete the object on close
                msgBox->show(); // Make it non-modal
            }
            else{



                if(m_landmarkIndex == 7){
                    readPointBasedTransformationMatrixTibia();
                    icpEigenMatrixT = trasnformationmatrix_point_tibia;

                }
                if(m_landmarkIndex == 9){


                }
                m_stlActorTool->SetVisibility(true);
                clippedActort->SetVisibility(true);

                std::array<double, 3> point = {m_regAnnotationPt[0], m_regAnnotationPt[1], m_regAnnotationPt[2]};
                m_annotPtsSelectedTibia.push_back(point);

                m_landmarkindexVecTibia.push_back(m_landmarkIndex-7);
                qDebug()<<" checking id for boundoing box"<< (m_landmarkIndex-7);
                // m_landmarkindex - 7 is done to load first row of array in bbsize array which has only 3 rows
                emit signalDrawBoundingBox(m_landmarkindexVecTibia, m_annotPtsSelectedTibia);

                m_boolisSurfaceClickedTibia = true;
            }
        }

        adjustRendererCamera(m_anatomy, m_regAnnotationPt);
        m_pvtkRenderer->GetActiveCamera()->Zoom(3);
    }

    m_pvtkRenderer->GlobalWarningDisplayOff();
    //        m_pvtkRenderer->SetInteractive(false);

}


//santhoshi
void RegImplementation::slotToolOrientFemur(Eigen::Matrix4d tf_femur, Eigen::Vector4d point)
{
    //santhoshi
    m_lastToolPoint_Femur = point;
    m_toolPointReceived_Femur = true;
    // Transform tool orientation
    tf_femur = icpEigenMatrixF * tf_femur;
    t_stlImgF = tf_femur * alignSTLtool;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            newVtkMatrix->SetElement(i, j, t_stlImgF(i, j));

    vtkSmartPointer<vtkTransform> transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(newVtkMatrix);
    m_stlActorTool->SetUserTransform(transformMatstlinRef);

    // Surface point capture
    if (m_isCapturing) {
        if (m_ptStorageFemur.size() >= 3000) {
            qDebug() << "Femur point limit reached: 1500 points.";
            return;
        }

        Eigen::Vector4d transformedHomogenousPoint = icpEigenMatrixF * point;
        Eigen::Vector3d transformedPointToolLoc(
                    transformedHomogenousPoint.x() / transformedHomogenousPoint.w(),
                    transformedHomogenousPoint.y() / transformedHomogenousPoint.w(),
                    transformedHomogenousPoint.z() / transformedHomogenousPoint.w());

        double m_toolLoc[3] = {
            transformedPointToolLoc.x(),
            transformedPointToolLoc.y(),
            transformedPointToolLoc.z()
        };

        m_ptStorageFemur.push_back({ m_toolLoc[0], m_toolLoc[1], m_toolLoc[2] });

        // Show point as small sphere
        vtkSmartPointer<vtkSphereSource> m_surfPt = vtkSmartPointer<vtkSphereSource>::New();
        vtkSmartPointer<vtkOpenGLPolyDataMapper> m_surfPtMap = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();

        m_surfPt->SetCenter(m_toolLoc);
        m_surfPt->SetRadius(1);
        m_surfPtMap->SetInputConnection(m_surfPt->GetOutputPort());

        vtkSmartPointer<vtkActor> m_surfPtAct = vtkSmartPointer<vtkActor>::New();
        m_surfPtAct->SetMapper(m_surfPtMap);
        m_surfPtAct->GetProperty()->SetColor(1, 0.6, 0.6);  // pinkish

        m_pvtkRenderer->AddActor(m_surfPtAct);
        m_surfPtActorsF.push_back(m_surfPtAct);

        //text actor

        // Remove tibia counter text if it exists
        if (m_tibPointCounterText)
        {
            m_pvtkRenderer->RemoveActor2D(m_tibPointCounterText);
            m_tibPointCounterText = nullptr;
        }

        if (!m_femPointCounterText)
        {
            m_femPointCounterText = vtkSmartPointer<vtkTextActor>::New();
            m_femPointCounterText->SetPosition(10, 10);
            m_femPointCounterText->GetTextProperty()->SetFontSize(20);
            m_femPointCounterText->GetTextProperty()->SetColor(1.0, 1.0, 1.0); // White color
            m_pvtkRenderer->AddActor2D(m_femPointCounterText);
        }

        // Update the text with current count
        QString counterText = QString("Points: %1").arg(m_ptStorageFemur.size());
        m_femPointCounterText->SetInput(counterText.toStdString().c_str());
    }
}


void RegImplementation::slotToolOrientTibia(Eigen::Matrix4d tf_tibia, Eigen::Vector4d point)
{
    m_lastToolPoint_Tibia = point;
    m_toolPointReceived_Tibia = true;
    tf_tibia = icpEigenMatrixT * tf_tibia;
    t_stlImgT = tf_tibia * alignSTLtool;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, t_stlImgT(i, j));
        }
    }

    vtkSmartPointer<vtkTransform> transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(newVtkMatrix);
    m_stlActorTool->SetUserTransform(transformMatstlinRef);

    if (m_isCapturing)
    {
        // Point limit check
        if (m_ptStorageTibia.size() >= 3000)
        {
            qDebug() << "Tibia point limit reached: 500 points.";
            return;
        }

        Eigen::Vector4d transformedHomogenousPoint = icpEigenMatrixT * point;
        Eigen::Vector3d transformedPointToolLoc(
                    transformedHomogenousPoint.x() / transformedHomogenousPoint.w(),
                    transformedHomogenousPoint.y() / transformedHomogenousPoint.w(),
                    transformedHomogenousPoint.z() / transformedHomogenousPoint.w());

        double m_toolLoc[3];
        m_toolLoc[0] = transformedPointToolLoc.x();
        m_toolLoc[1] = transformedPointToolLoc.y();
        m_toolLoc[2] = transformedPointToolLoc.z();

        m_ptStorageTibia.push_back({m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]});

        vtkSmartPointer<vtkSphereSource> m_surfPt = vtkSmartPointer<vtkSphereSource>::New();
        vtkSmartPointer<vtkOpenGLPolyDataMapper> m_surfPtMap = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();

        m_surfPt->SetCenter(m_toolLoc);
        m_surfPt->SetRadius(1);
        m_surfPtMap->SetInputConnection(m_surfPt->GetOutputPort());

        vtkSmartPointer<vtkActor> m_surfPtAct = vtkSmartPointer<vtkActor>::New();
        m_surfPtAct->SetMapper(m_surfPtMap);
        m_surfPtAct->GetProperty()->SetColor(1, 0.6, 0.6); // color

        m_pvtkRenderer->AddActor(m_surfPtAct);
        m_surfPtActorsT.push_back(m_surfPtAct);

        // Remove femur counter text if it exists
        if (m_femPointCounterText)
        {
            m_pvtkRenderer->RemoveActor2D(m_femPointCounterText);
            m_femPointCounterText = nullptr;
        }

        if (!m_tibPointCounterText)
        {
            m_tibPointCounterText = vtkSmartPointer<vtkTextActor>::New();
            m_tibPointCounterText->SetPosition(10, 10);
            m_tibPointCounterText->GetTextProperty()->SetFontSize(20);
            m_tibPointCounterText->GetTextProperty()->SetColor(1.0, 1.0, 1.0); // White color
            m_pvtkRenderer->AddActor2D(m_tibPointCounterText);
        }

        // Update the text with current count
        QString counterText = QString("Points: %1").arg(m_ptStorageTibia.size());
        m_tibPointCounterText->SetInput(counterText.toStdString().c_str());
    }

}



void RegImplementation::loadStlTool()
{
    qDebug()<<"RegImplementation load stl tool ";
    m_stlReaderTool = vtkSmartPointer<vtkSTLReader>::New();
    QString stlpath = QDir::currentPath()+"/Plan/Viewer/NeedleTracker.stl";

    m_stlReaderTool->SetFileName(stlpath.toStdString().c_str());
    m_stlReaderTool->Update();

    vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
    double scaleFactor = 0.5;  // Scale down to 10%
    transform->Scale(scaleFactor, scaleFactor, scaleFactor);

    // Apply the transform to the STL geometry
    vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    transformFilter->SetTransform(transform);
    transformFilter->SetInputConnection(m_stlReaderTool->GetOutputPort());
    transformFilter->Update();

    // Step 2: Create a mapper for the STL model
    m_stlMappertool = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    m_stlMappertool->SetInputConnection(/*m_stlReaderTool*/transformFilter->GetOutputPort());

    // Step 3: Create an actor for the STL tool
    m_stlActorTool = vtkSmartPointer<vtkActor>::New();
    m_stlActorTool->SetMapper(m_stlMappertool);

    m_stlActorTool->GetProperty()->SetColor(1.0, 0.0, 0.0);  // color for the tool
    m_stlActorTool->GetProperty()->SetOpacity(0.8);

    vtkSmartPointer<vtkTransform> transformrot = vtkSmartPointer<vtkTransform>::New();

    // Rotate the STL by 90 degrees along the X-axis
    transformrot->RotateZ(90.0);
    m_stlActorTool->SetUserTransform(transformrot);

    vtkMatrix4x4* transformMatrix = m_stlActorTool->GetMatrix();

    // Convert to Eigen::Matrix4d
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            alignSTLtool(i, j) = transformMatrix->GetElement(i, j);
        }
    }
}

void RegImplementation::readPointBasedTransformationMatrixFemur()
{
    trasnformationmatrix_point_femur.Identity();
    //    cv::Mat matrix = cv::Mat::eye(4, 4, CV_64F);  // Create a 4x4 identity matrix to store the result
    QString filename=QDir::currentPath()+"/RegistrationFiles/Femur.txt";
    qDebug()<<"readPointBasedTransformationMatrixFemur"<<filename;
    std::ifstream infile(filename.toStdString());

    if (!infile.is_open()) {
        std::cerr << "Error opening matrix file!" << std::endl;
        return ;
    }

    // Read the matrix values from the file
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            infile >> trasnformationmatrix_point_femur(i, j);
            if (infile.peek() == ',') infile.ignore();
        }
    }

    infile.close();
}


void RegImplementation::readPointBasedTransformationMatrixTibia()
{
    trasnformationmatrix_point_tibia.Identity();
    //    cv::Mat matrix = cv::Mat::eye(4, 4, CV_64F);  // Create a 4x4 identity matrix to store the result
    QString filenamet=QDir::currentPath()+"/RegistrationFiles/Tibia.txt";
    qDebug()<<"readPointBasedTransformationMatrixFemur"<<filenamet;
    std::ifstream infile(filenamet.toStdString());

    if (!infile.is_open()) {
        std::cerr << "Error opening matrix file!" << std::endl;
        return ;
    }

    // Read the matrix values from the file
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            infile >> trasnformationmatrix_point_tibia(i, j);
            if (infile.peek() == ',') infile.ignore();
        }
    }

    infile.close();
}

QVector<QVector3D> RegImplementation::readCoordinatesFromFile(const QString &filePath)
{
    QVector<QVector3D> points; // Vector to store points

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Error opening file:" << file.errorString();
        return points ;
    }

    QTextStream in(&file);

    double x, y, z;
    int lineNumber = 0;

    while (!in.atEnd()) {
        QString line = in.readLine();
        bool ok;
        double value = line.toDouble(&ok);
        if (ok) {
            // Read x, y, z values
            switch (lineNumber % 3) {
            case 0:
                x = value;
                break;
            case 1:
                y = value;
                break;
            case 2:
                z = value;
                points.append(QVector3D(x, y, z));
                break;
            }
            lineNumber++;
        } else {
            qDebug() << "Invalid value encountered:" << line;
        }
    }
    file.close();
    return  points;
}


void RegImplementation::getHUValueFromTags(int contourNo, double contourVal)
{
    m_iContourNum = contourNo;
    m_iContourValue = contourVal;
    qDebug()<<"getHUValueFromTags in reg impl"<<m_iContourNum<<m_iContourValue;
}

void RegImplementation::externalslotforHideDelete()
{
    emit signalhidedelete();
}

