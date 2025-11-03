#include "verificationui.h"
#include "AtracsysAPI/cameradata.h"

verificationui::verificationui(QWidget *parent) : QWidget(parent)
{
    //m_shouldEmitDicomSignal = false;
    m_openGlRenWinVerif->AddRenderer(m_verRenderer);
    m_openGlRenWinVerif->AddRenderer(m_verRendererCrossSection);

    m_verRenderer->SetViewport(0,0,1,1);
    m_verRendererCrossSection->SetViewport(0.8,0.8,1,1);
    m_verRendererCrossSection->SetBackground(0.0,0.0,0.0);

    m_pvtkWidgetVerif = new QVTKOpenGLNativeWidget;
    m_pvtkWidgetVerif->SetRenderWindow(m_openGlRenWinVerif);
    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(m_pvtkWidgetVerif);
    this->setLayout(mainLayout);

    vtkCamera* camera = m_verRendererCrossSection->GetActiveCamera();
    camera->GetPosition(initialPosition);
    camera->GetFocalPoint(initialFocalPoint);
    camera->GetViewUp(initialViewUp);

    importstltool();

    // read xml file
    QString filePath = QDir::currentPath() + "/Landmark.xml";
    annotationPointsVer = parseXMLFile(filePath);

    m_verRendererCrossSection->AddActor(m_verSphereActorSlice);
    m_verRenderer->AddActor(m_VerLndSphActor);
    m_verRenderer->AddActor(m_verSurfaceActorF);
    m_verRenderer->AddActor(m_verSurfaceActorT);
    m_verRenderer->AddActor2D(rmseTextActor);
    m_verRenderer->AddActor(m_stlActorToolV);

    startRenderingTimerV = new QTimer(this);
    connect(startRenderingTimerV, &QTimer::timeout, this, &verificationui::updateRender);
    startRenderingTimerV->setInterval(5); // 5 ms

    m_verRendererCrossSection->SetInteractive(false);
}

verificationui::~verificationui()
{
    startRenderingTimerV->stop();
}

void verificationui::updateRMSEText(double rmse)
{
    QString text = QString("RMSE: %1\n").arg(rmse);
    rmseTextActor->SetInput(text.toStdString().c_str());
    rmseTextActor->GetTextProperty()->SetFontSize(24);
    rmseTextActor->GetTextProperty()->SetFontFamilyToArial();
    rmseTextActor->GetTextProperty()->BoldOn();
    rmseTextActor->GetPositionCoordinate()->SetCoordinateSystemToNormalizedViewport();
    rmseTextActor->GetPositionCoordinate()->SetValue(0.5, 0.9);

    m_pvtkWidgetVerif->GetRenderWindow()->Render(); // Optional: update the render
}
//void verificationui::setEmitDicomSignal(bool value)
//{
//    m_shouldEmitDicomSignal = value;
//}

void verificationui::getLoadedDicomPathVer(const QString &qstrDcmFull, const QString &qstrDcmFemur, const QString qstrDcmTibia, const QString qstrselKnee)
{
    QString m_fulldata = qstrDcmFull;
    m_qstrVerFemur = qstrDcmFemur;
    m_qstrVerTibia = qstrDcmTibia;
    QString selKneeSide = qstrselKnee;

if (m_qstratientselected=="Test")
    {
    m_qstrVerFemur = QDir::currentPath() + "/MLSegmentation_v4/output/Femur";
    m_qstrVerTibia = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia";

       loadDicomData("Femur");

        }
    else /*if (m_qstratientselected=="Patient")*/
    {
      loadDicomData(m_vtkSFemData,"Femur");
    }
   // loadDicomData("Femur");


    qDebug()<<"getLoadedDicomPath in verificationui"<<m_qstrVerFemur<<m_qstrVerTibia;

    planeWidget->SetInteractor(m_openGlRenWinVerif->GetInteractor());
    planeWidget->GetTexturePlaneProperty()->SetOpacity(0);
    planeWidget->SetResliceInterpolateToLinear();
    planeWidget->SetInputConnection(m_verDcmReader->GetOutputPort());
    planeWidget->SetSliceIndex(1);
    planeWidget->SetPlaneOrientation(2);
    planeWidget->DisplayTextOn();
    planeWidget->SetDefaultRenderer(m_verRenderer/*CrossSection*/);
    //planeWidget->SetWindowLevel(m_winLvl, m_winwdt);

    planeWidgetReslice->SetInputConnection(planeWidget->GetReslice()->GetOutputPort());
    planeWidgetReslice->Update();

    planeWidgetResliceMapper->SetInputConnection(planeWidgetReslice->GetOutputPort());
    planeWidgetResliceMapper->SetOrientation(2);
    planeWidgetResliceMapper->Update();
    planeSlice2D->SetMapper(planeWidgetResliceMapper);
    planeSlice2D->GetProperty()->SetColorLevel(m_winLvl);
    planeSlice2D->GetProperty()->SetColorWindow(m_winwdt);
    planeSlice2D->SetPosition(0,0,0);
    m_verRendererCrossSection->AddViewProp(planeSlice2D);

    emit signalClose();
}

//void verificationui::slotToolOrientFemur(Eigen::Matrix4d  tf_femur)
//{
//    tf_femur = tMatPtFemur * tf_femur;
//    tf_femur = tMatSurfaceFemur * tf_femur;
//    transformMatStlFemur = tf_femur * stlEigenMatrixTool;

//    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
//    for (int i = 0; i < 4; ++i)
//    {
//        for (int j = 0; j < 4; ++j)
//        {
//            newVtkMatrix->SetElement(i, j, transformMatStlFemur(i, j));
//        }
//    }
//    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
//    transformMatstlinRef->SetMatrix(newVtkMatrix);

//    m_stlActorToolV->SetUserTransform(transformMatstlinRef);

//    vtkMatrix4x4* matrix = m_stlActorToolV->GetMatrix();

//    double position[3] = {
//        matrix->GetElement(0, 3),  // X position
//        matrix->GetElement(1, 3),  // Y position
//        matrix->GetElement(2, 3)   // Z position
//    };

//    QVector3D coord;
//    coord[0] = position[0];
//    coord[1] = position[1];
//    coord[2] = position[2];
//    showCrossSection(coord);

//    calculateRMSE(m_verAnnotationPt, coord);
//}

//void verificationui::slotToolOrientTibia(Eigen::Matrix4d  tf_tibia)
//{
//    tf_tibia = tMatPtTibia * tf_tibia;
//    tf_tibia = tMatSurfaceTibia * tf_tibia;
//    transformMatStlTibia = tf_tibia * stlEigenMatrixTool;

//    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
//    for (int i = 0; i < 4; ++i)
//    {
//        for (int j = 0; j < 4; ++j)
//        {
//            newVtkMatrix->SetElement(i, j, transformMatStlTibia(i, j));
//        }
//    }
//    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
//    transformMatstlinRef->SetMatrix(newVtkMatrix);

//    m_stlActorToolV->SetUserTransform(transformMatstlinRef);

//    vtkMatrix4x4* matrix = m_stlActorToolV->GetMatrix();

//    double position[3] = {
//        matrix->GetElement(0, 3),  // X position
//        matrix->GetElement(1, 3),  // Y position
//        matrix->GetElement(2, 3)   // Z position
//    };

//    QVector3D coord;
//    coord[0] = position[0];
//    coord[1] = position[1];
//    coord[2] = position[2];
//    showCrossSection(coord);

//    //calculateRMSE(m_verAnnotationPt, coord);
//}

void verificationui::slotToolOrientFemur(Eigen::Matrix4d  tf_femur)
{
//    tf_femur = tMatPtFemur * tf_femur;
    tf_femur = tMatSurfaceFemur * tf_femur;
    transformMatStlFemur = tf_femur * stlEigenMatrixTool;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, transformMatStlFemur(i, j));
        }
    }
    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(newVtkMatrix);

    m_stlActorToolV->SetUserTransform(transformMatstlinRef);

    vtkMatrix4x4* matrix = m_stlActorToolV->GetMatrix();

    double position[3] = {
        matrix->GetElement(0, 3),  // X position
        matrix->GetElement(1, 3),  // Y position
        matrix->GetElement(2, 3)   // Z position
    };

    QVector3D coord;
    coord[0] = position[0];
    coord[1] = position[1];
    coord[2] = position[2];
    showCrossSection(coord);

    //calculateRMSE(m_verAnnotationPt, coord);
   emit femurToolPositionComputed(coord);
}

void verificationui::slotToolOrientTibia(Eigen::Matrix4d  tf_tibia)
{
//    tf_tibia = tMatPtTibia * tf_tibia;
    tf_tibia = tMatSurfaceTibia * tf_tibia;
    transformMatStlTibia = tf_tibia * stlEigenMatrixTool;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, transformMatStlTibia(i, j));
        }
    }
    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(newVtkMatrix);

    m_stlActorToolV->SetUserTransform(transformMatstlinRef);

    vtkMatrix4x4* matrix = m_stlActorToolV->GetMatrix();

    double position[3] = {
        matrix->GetElement(0, 3),  // X position
        matrix->GetElement(1, 3),  // Y position
        matrix->GetElement(2, 3)   // Z position
    };

    QVector3D coord;
    coord[0] = position[0];
    coord[1] = position[1];
    coord[2] = position[2];
    showCrossSection(coord);

    //calculateRMSE(m_verAnnotationPt, coord);
    emit tibiaToolPositionComputed(coord);
}

void verificationui::showCrossSection(QVector3D point)
{
    m_verRendererCrossSection->GetActiveCamera()->SetPosition(initialPosition);
    m_verRendererCrossSection->GetActiveCamera()->SetFocalPoint(initialFocalPoint);
    m_verRendererCrossSection->GetActiveCamera()->SetViewUp(initialViewUp);

    double origin[3];
    double spacing[3];

    m_verDcmReader->GetOutput()->GetSpacing(spacing);
    m_verDcmReader->GetOutput()->GetOrigin(origin);

    // Convert world coordinates to voxel index
    int voxelIndex[3];
    for (int i = 0; i < 3; ++i)
    {
        voxelIndex[i] = static_cast<int>((point[i] - origin[i]) / spacing[i]);
    }

    // axial slice index
    int sliceIndex = voxelIndex[2];
    planeWidget->SetSliceIndex(sliceIndex);

    // show marked point
    vtkSmartPointer<vtkSphereSource> m_verSphereSourceSlice = vtkSmartPointer<vtkSphereSource>::New();
    m_verSphereSourceSlice->SetCenter(point[0], point[1], 0);
    m_verSphereSourceSlice->SetRadius(3);
    m_verSphereSourceSlice->SetThetaResolution(32);
    m_verSphereSourceSlice->SetPhiResolution(32);

    vtkSmartPointer<vtkPolyDataMapper> m_verSphereMapperSlice = vtkSmartPointer<vtkPolyDataMapper>::New();
    m_verSphereMapperSlice->SetInputConnection(m_verSphereSourceSlice->GetOutputPort());

    m_verSphereActorSlice->SetMapper(m_verSphereMapperSlice);
    m_verSphereActorSlice->GetProperty()->SetColor(1.0, 0.0, 0.0);

    m_verRendererCrossSection->ResetCamera();
    m_verRendererCrossSection->GetActiveCamera()->Zoom(3.5);
    double focus[3];
    m_verRendererCrossSection->GetActiveCamera()->GetFocalPoint(focus);
    m_verRendererCrossSection->GetActiveCamera()->SetFocalPoint(point[0], point[1], 0);

}


void verificationui::landmarkCollection(QString LandmarkName)
{
    qDebug()<<"landmarkCollection";
//    qDebug()<<"verificationui::VISUALISING ANNOTATED POINT FOR "<<LandmarkName;
    m_verRenderer->GetActiveCamera()->SetPosition(initialPosition);
    m_verRenderer->GetActiveCamera()->SetFocalPoint(initialFocalPoint);
    m_verRenderer->GetActiveCamera()->SetViewUp(initialViewUp);

    QString savedSTLpts;
    QVector<QVector3D> savedPts;
    m_VerLndSph->SetRadius(5);
    m_VerLndSph->SetThetaResolution(10);
    m_VerLndSph->SetPhiResolution(10);

     //read the data from the data object- Parvathy
    for (auto it = annotationlandmarkPoints.begin(); it != annotationlandmarkPoints.end(); ++it) {
        landmarkannoatateddata =it.value();
        if (landmarkannoatateddata.anatomy == LandmarkName) { // Compare anatomy with anatomyName
//            std::cout << "MATCHED :: Anatomy: " << landmarkannoatateddata.anatomy.toStdString()
//                      << ", X: " << landmarkannoatateddata.x
//                      << ", Y: " << landmarkannoatateddata.y
//                      << ", Z: " << landmarkannoatateddata.z << std::endl;
            m_verAnnotationPt[0] = landmarkannoatateddata.x;
            m_verAnnotationPt[1] = landmarkannoatateddata.y;
            m_verAnnotationPt[2] = landmarkannoatateddata.z;

        }
    }

    m_VerLndSph->SetCenter(m_verAnnotationPt);
    m_VerLndSph->Update();
    m_VerLndSphMapper->SetInputConnection(m_VerLndSph->GetOutputPort());
    m_VerLndSphActor->SetMapper(m_VerLndSphMapper);
    m_VerLndSphActor->GetProperty()->SetColor(0,1,0);

    m_verRenderer->GetActiveCamera()->SetFocalPoint(m_verAnnotationPt);
    if(m_anatomy == "Femur"){
        m_verRenderer->GetActiveCamera()->Azimuth(180);
    }
    m_verRenderer->ResetCameraClippingRange();
}

//void verificationui::readDirectionConfigFile()
//{
//    qDebug()<<"verificationui reading keys ";

//    QString configpath = QDir::currentPath()+ "/Config_TKA/config_VerDir.txt" ;

//    QFile file(configpath);

//    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
//        qWarning() << "Cannot open file:" << configpath;
//    }

//    QTextStream in(&file);
//    while (!in.atEnd()) {
//        QString line = in.readLine().trimmed();

//        if (line.isEmpty() || !line.contains('=')) continue;  // Skip empty or invalid lines

//        QStringList parts = line.split("=");
//        QString key = parts[0].trimmed();
//        QStringList values = parts[1].split(",", QString::SkipEmptyParts);

//        if (values.size() != 6) {
//            qWarning() << "Invalid data format for key:" << key;
//            continue;
//        }

//        LandmarkDataVer data;
//        // Assign direction values
//        for (int i = 0; i < 3; ++i) {
//            data.direction[i] = values[i].toDouble();
//        }
//        // Assign angle values
//        data.anglex = values[3].toDouble();
//        data.angley = values[4].toDouble();
//        data.anglez = values[5].toDouble();

//        // Store data in appropriate struct
//        if (key.startsWith('F')) {
//            m_annotatedLandmarksV.femurLandmarksV.insert(key, data);
//        } else if (key.startsWith('T')) {
//            m_annotatedLandmarksV.tibiaLandmarksV.insert(key, data);
//        }
//    }

//    file.close();
//}


//void verificationui::adjustRendererCamera( QString anatomy, double annPt[3])
//{
//    qDebug()<<" orienting camera verificationui";
//    m_verRenderer->ResetCamera();

//    double f_hipCenterPt[3];
//    double f_kneeCenterPt[3];

//    double t_kneeCenterPt[3];
//    double t_medMalleolusPt[3];
//    double t_latMalleolusPt[3];

//    QString m_landmarkKey;
//    if (anatomy.toLower() == "femur") {
//        m_landmarkKey = QString("F%1").arg(m_verLandmarkid, 2, 10, QChar('0'));
//    } else if (anatomy.toLower() == "tibia") {
//        m_landmarkKey = QString("T%1").arg(m_verLandmarkid, 2, 10, QChar('0'));
//    }

//    if (anatomy == "Femur"){

//        // draw femur mechanical axis
//        QString f_hipCenter = "Hip Centre";
//        QString f_kneeCenter = "Femoral Knee Centre";

//        // Iterate and print the anatomy field
//        for (const auto& point : annotationPointsVer)
//        {
//            if (point.anatomy == f_hipCenter) {
//                f_hipCenterPt[0] = point.x;
//                f_hipCenterPt[1] = point.y;
//                f_hipCenterPt[2] = point.z;
//            }
//            else if (point.anatomy == f_kneeCenter) {
//                f_kneeCenterPt[0] = point.x;
//                f_kneeCenterPt[1] = point.y;
//                f_kneeCenterPt[2] = point.z;
//            }
//        }

//        double p0[3] = {f_hipCenterPt[0], f_hipCenterPt[1], f_hipCenterPt[2]};
//        double p1[3] = {f_kneeCenterPt[0], f_kneeCenterPt[1], f_kneeCenterPt[2]};

//        if (m_annotatedLandmarksV.femurLandmarksV.contains(m_landmarkKey)) {
//            LandmarkDataVer data = m_annotatedLandmarksV.femurLandmarksV[m_landmarkKey];
//            qDebug()<<" data === "<<data.direction[0]<<data.direction[1]<<data.direction[2]<<data.anglex<<data.angley<<data.anglez<<m_landmarkKey;

//            // Compute direction vector of the line
//            double direction[3] = { p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2] };
//            vtkMath::Normalize(direction);

//            // Rotate the direction vector based on input angles
//            double rotatedDirection[3] = { direction[0], direction[1], direction[2] };
//            RotateVector(rotatedDirection, data.anglex, data.angley, data.anglez);
//            vtkMath::Normalize(rotatedDirection);

//            // Set camera position after rotation
//            m_verRenderer->GetActiveCamera()->SetPosition(
//                        annPt[0] + rotatedDirection[0]*1000, // was midPoint
//                    annPt[1] + rotatedDirection[1]*1000,
//                    annPt[2] + rotatedDirection[2]*1000
//                    );

////            m_verRenderer->GetActiveCamera()->SetFocalPoint(annPt);

//            RotateVector(data.direction, data.anglex, data.angley, data.anglez);
//            vtkMath::Normalize(data.direction);
////            m_verRenderer->GetActiveCamera()->SetViewUp(data.direction);

//        }
//    }
//    else {
//        // draw tibia mechanial axis
//        qDebug()<<" orienting camera  tibia ";

//        QString t_kneeCenter = "Tibial Knee Centre";
//        QString t_medMalleolus = "Tibial Medial Malleolus";
//        QString t_latMalleolus = "Tibial Lateral Malleolus";

//        // draw femur mechanical axis

//        // Iterate and print the anatomy field
//        for (const auto& point : annotationPointsVer)
//        {
//            if (point.anatomy == t_kneeCenter) {
//                t_kneeCenterPt[0] = point.x;
//                t_kneeCenterPt[1] = point.y;
//                t_kneeCenterPt[2] = point.z;
//            }
//            else if (point.anatomy == t_medMalleolus) {
//                t_medMalleolusPt[0] = point.x;
//                t_medMalleolusPt[1] = point.y;
//                t_medMalleolusPt[2] = point.z;
//            }
//            else if (point.anatomy == t_latMalleolus) {
//                t_latMalleolusPt[0] = point.x;
//                t_latMalleolusPt[1] = point.y;
//                t_latMalleolusPt[2] = point.z;
//            }
//        }

//        double t_ankleCenter[3];
//        for (int i = 0; i < 3; ++i) {
//            t_ankleCenter[i] = (t_latMalleolusPt[i] + t_medMalleolusPt[i]) / 2.0;
//        }

//        double p0[3] = {t_kneeCenterPt[0], t_kneeCenterPt[1], t_kneeCenterPt[2]};
//        double p1[3] = {t_ankleCenter[0], t_ankleCenter[1], t_ankleCenter[2]};

//        if (m_annotatedLandmarksV.tibiaLandmarksV.contains(m_landmarkKey)) {
//            LandmarkDataVer data = m_annotatedLandmarksV.tibiaLandmarksV[m_landmarkKey];
//            qDebug()<<" data === "<<data.direction[0]<<data.direction[1]<<data.direction[2]<<data.anglex<<data.angley<<data.anglez<<m_landmarkKey;

//            // Compute direction vector of the line
//            double direction[3] = { p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2] };
//            vtkMath::Normalize(direction);

//            // Rotate the direction vector based on input angles
//            double rotatedDirection[3] = { direction[0], direction[1], direction[2] };
//            RotateVector(rotatedDirection, data.anglex, data.angley, data.anglez);
//            vtkMath::Normalize(rotatedDirection);

//            // Set camera position after rotation
//            m_verRenderer->GetActiveCamera()->SetPosition(
//                        annPt[0] + rotatedDirection[0]*1000, // was midPoint
//                    annPt[1] + rotatedDirection[1]*1000,
//                    annPt[2] + rotatedDirection[2]*1000
//                    );

////            m_verRenderer->GetActiveCamera()->SetFocalPoint(annPt);

//            // Adjust the ViewUp vector (rotate Z-axis)
//            RotateVector(data.direction, data.anglex, data.angley, data.anglez);
//            vtkMath::Normalize(data.direction);
////            m_verRenderer->GetActiveCamera()->SetViewUp(data.direction);
//        }
//    }

//    m_verRenderer->Render();

//}



void verificationui::landmarkpointsslot(QHash<int, AnatomyData> landmarkData)
{
    annotationlandmarkPoints.clear();
    annotationlandmarkPoints= landmarkData;

//    qDebug()<<"inside landmarkpointsslot verification";
    for (auto it = annotationlandmarkPoints.begin(); it != annotationlandmarkPoints.end(); ++it)
    {
        landmarkannoatateddata =it.value();  // Return the AnatomyData if boneName matches
//        qDebug() << "Bone Name:" << landmarkannoatateddata.boneName
//                 << ", Anatomy ID:" << landmarkannoatateddata.anatomyId
//                 << ", Anatomy:" << landmarkannoatateddata.anatomy
//                 << ", Coordinates:" << landmarkannoatateddata.x << landmarkannoatateddata.y << landmarkannoatateddata.z;
    }
}

void verificationui::slotWinLevelWinWidth(int lvl, int wdt)
{
    m_winLvl = lvl;
    m_winwdt = wdt;
}


void verificationui::loadDicomData(QString anatomy)
{
    qDebug()<<" loading dicom data anatomy ";

    if (anatomy == "Femur")
    {
         qDebug()<<" loading dicom data Femur";
        m_verDcmReader->SetDirectoryName(m_qstrVerFemur.toStdString().c_str());
        m_verDcmReader->Update();

        //qDebug()<<" loading dicom data Femur";


        double isoValue = -1023;
        m_verSurface->SetInputConnection(m_verDcmReader->GetOutputPort());
        m_verSurface->ComputeNormalsOn();
        m_verSurface->ComputeScalarsOn();
        m_verSurface->SetValue(2, isoValue);
        //m_verSurface->SetValue(m_iContourNum, m_iContourValue);//

        smoothpd->SetInputConnection(m_verSurface->GetOutputPort()) ;
        smoothpd->SetNumberOfIterations(50) ;
        smoothpd->SetRelaxationFactor(0.1) ;
        smoothpd->FeatureEdgeSmoothingOff();
        smoothpd->BoundarySmoothingOn() ;
        smoothpd->Update();

        // Update normals on newly smoothed polydata
        normalGenerator->SetInputConnection(smoothpd->GetOutputPort());
        normalGenerator->ComputePointNormalsOn();
        normalGenerator->ComputeCellNormalsOn();
        normalGenerator->Update();

        m_verSurfaceMapper->SetInputConnection(normalGenerator->GetOutputPort());
        m_verSurfaceMapper->SetScalarVisibility(false);
        m_verSurfaceMapper->Update();

        m_verSurfaceActorF->SetMapper(m_verSurfaceMapper);
        m_verSurfaceActorF->SetVisibility(true);
        m_verSurfaceActorT->SetVisibility(false);

        emit signaldicomDataLoaded(normalGenerator->GetOutput(), anatomy);
    }
    else
    {
          qDebug()<<" loading dicom data Tibia";
        m_verDcmReader->SetDirectoryName(m_qstrVerTibia.toStdString().c_str());
        m_verDcmReader->Update();

        double isoValue = -1023;
        m_verSurface->SetInputConnection(m_verDcmReader->GetOutputPort());
        m_verSurface->ComputeNormalsOn();
        m_verSurface->ComputeScalarsOn();
        m_verSurface->SetValue(2, isoValue);
        //m_verSurface->SetValue(m_iContourNum, m_iContourValue);//

        smoothpd->SetInputConnection(m_verSurface->GetOutputPort()) ;
        smoothpd->SetNumberOfIterations(50) ;
        smoothpd->SetRelaxationFactor(0.1) ;
        smoothpd->FeatureEdgeSmoothingOff();
        smoothpd->BoundarySmoothingOn() ;
        smoothpd->Update();

        // Update normals on newly smoothed polydata
        normalGenerator->SetInputConnection(smoothpd->GetOutputPort());
        normalGenerator->ComputePointNormalsOn();
        normalGenerator->ComputeCellNormalsOn();
        normalGenerator->Update();

        m_verSurfaceMapper->SetInputConnection(normalGenerator->GetOutputPort());
        m_verSurfaceMapper->SetScalarVisibility(false);
        m_verSurfaceMapper->Update();

        m_verSurfaceActorT->SetMapper(m_verSurfaceMapper);
        m_verSurfaceActorT->SetVisibility(true);
        m_verSurfaceActorF->SetVisibility(false);

        emit signaldicomDataLoaded(normalGenerator->GetOutput(), anatomy);

    }

    //santhoshi
//    if (m_shouldEmitDicomSignal)
//        {
//            emit signaldicomDataLoaded(normalGenerator->GetOutput(), anatomy);
//            m_shouldEmitDicomSignal = false; // Optional: reset flag after emitting
//        }

}







void verificationui::loadDicomData(vtkImageData* stitchImagedata, QString anatomy)
{
    qDebug()<<" loading stitch dicom data ";

    if (anatomy == "Femur")
    {
//         qDebug()<<" loading dicom data Femur"<<m_qstratientselected;
//        m_verDcmReader->SetInputData(stitchImagedata);
//        m_verDcmReader->Update();

        //qDebug()<<" loading dicom data Femur";
         double isoValue ;



         m_verSurface->SetInputData(stitchImagedata);
         m_verSurface->ComputeNormalsOn();
         m_verSurface->ComputeScalarsOn();
        if (m_qstratientselected=="Phantom")
        {

           isoValue = -850;
           m_verSurface->SetValue(2, isoValue);
        }
        else if (m_qstratientselected=="Patient")
        {


          //  isoValue = -850;
             m_verSurface->SetValue(300, -300);
        }


        // Define a clipping plane (cutting the sphere at x = 0)
         vtkSmartPointer<vtkPlane> clippingPlane = vtkSmartPointer<vtkPlane>::New();
         clippingPlane->SetOrigin(100, 100, femsliceno);  // Plane origin at center of sphere
         clippingPlane->SetNormal(0.0, 0.0, 1.0);  // Normal along X-axis

         // 3. Apply vtkClipPolyData to clip the sphere
         vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
         clipper->SetInputConnection(m_verSurface->GetOutputPort());
         clipper->SetClipFunction(clippingPlane);
         clipper->InsideOutOn();
         clipper->Update();





        //m_verSurface->SetValue(m_iContourNum, m_iContourValue);//

        smoothpd->SetInputConnection(clipper->GetOutputPort()) ;
        smoothpd->SetNumberOfIterations(50) ;
        smoothpd->SetRelaxationFactor(0.1) ;
        smoothpd->FeatureEdgeSmoothingOff();
        smoothpd->BoundarySmoothingOn() ;
        smoothpd->Update();

        // Update normals on newly smoothed polydata
        normalGenerator->SetInputConnection(smoothpd->GetOutputPort());
        normalGenerator->ComputePointNormalsOn();
        normalGenerator->ComputeCellNormalsOn();
        normalGenerator->Update();

        m_verSurfaceMapper->SetInputConnection(normalGenerator->GetOutputPort());
        m_verSurfaceMapper->SetScalarVisibility(false);
        m_verSurfaceMapper->Update();

        m_verSurfaceActorF->SetMapper(m_verSurfaceMapper);
        m_verSurfaceActorF->SetVisibility(true);
        m_verSurfaceActorT->SetVisibility(false);

        emit signaldicomDataLoaded(normalGenerator->GetOutput(), anatomy);
    }
    else
    {
          qDebug()<<" loading dicom data Tibia"<<m_qstratientselected;












        double isoValue;
        m_verSurface->SetInputData(stitchImagedata);
        m_verSurface->ComputeNormalsOn();
        m_verSurface->ComputeScalarsOn();



        if (m_qstratientselected=="Phantom")
        {

        isoValue = -850;
         m_verSurface->SetValue(2, isoValue);
        }
        else if (m_qstratientselected=="Patient")
        {
           // isoValue = -850;
             m_verSurface->SetValue(300, -300);
        }
        m_verSurface->SetValue(2, isoValue);
        //m_verSurface->SetValue(m_iContourNum, m_iContourValue);//





        // Define a clipping plane (cutting the sphere at x = 0)
         vtkSmartPointer<vtkPlane> clippingPlane = vtkSmartPointer<vtkPlane>::New();
         clippingPlane->SetOrigin(100, 100, tibsliceno);  // Plane origin at center of sphere
         clippingPlane->SetNormal(0.0, 0.0, 1.0);  // Normal along X-axis

         // 3. Apply vtkClipPolyData to clip the sphere
         vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
         clipper->SetInputConnection(m_verSurface->GetOutputPort());
         clipper->SetClipFunction(clippingPlane);
         clipper->Update();


        smoothpd->SetInputConnection(clipper->GetOutputPort()) ;
        smoothpd->SetNumberOfIterations(50) ;
        smoothpd->SetRelaxationFactor(0.1) ;
        smoothpd->FeatureEdgeSmoothingOff();
        smoothpd->BoundarySmoothingOn() ;
        smoothpd->Update();

        // Update normals on newly smoothed polydata
        normalGenerator->SetInputConnection(smoothpd->GetOutputPort());
        normalGenerator->ComputePointNormalsOn();
        normalGenerator->ComputeCellNormalsOn();
        normalGenerator->Update();

        m_verSurfaceMapper->SetInputConnection(normalGenerator->GetOutputPort());
        m_verSurfaceMapper->SetScalarVisibility(false);
        m_verSurfaceMapper->Update();

        m_verSurfaceActorT->SetMapper(m_verSurfaceMapper);
        m_verSurfaceActorT->SetVisibility(true);
        m_verSurfaceActorF->SetVisibility(false);

        emit signaldicomDataLoaded(normalGenerator->GetOutput(), anatomy);

    }
}







void verificationui::slotShowTransformedPoints(QString anatomy, int id, QString lndmarkname)
{

    m_verLandmarkid = id;
    m_anatomy = anatomy;
    landmarkCollection(lndmarkname);

    if (m_qstratientselected=="Test")
        {

           loadDicomData(m_anatomy);

            }
        else /*if (m_qstratientselected=="Patient")*/
        {
            if (m_anatomy =="Femur")
            {
               loadDicomData(m_vtkSFemData,"Femur");
            }
            else
            {
                loadDicomData(m_vtkSTibData,"Tibia");
            }
        }



}




void verificationui::calculateRMSE(double point[3], const QVector3D& referencePoint) {

//    double diffX = point[0] - referencePoint.x();
//    double diffY = point[1] - referencePoint.y();
//    double diffZ = point[2] - referencePoint.z();

//    double squaredError = diffX * diffX + diffY * diffY + diffZ * diffZ;
//    double rmse = std::sqrt(squaredError / 3.0);

//    //    qDebug() << " rmse " <<rmse;

//    textAct = QString(" RMSE: %1\n").arg(rmse);

//    rmseTextActor->SetInput(textAct.toStdString().c_str());
//    rmseTextActor->GetTextProperty()->SetFontSize(24);
//    rmseTextActor->GetTextProperty()->SetFontFamilyToArial();
//    rmseTextActor->GetTextProperty()->BoldOn();
//    rmseTextActor->GetPositionCoordinate()->SetCoordinateSystemToNormalizedViewport();
//    rmseTextActor->GetPositionCoordinate()->SetValue(0.5, 0.9);                   // Set text position in the window (pixels)

}


void verificationui::importstltool()
{
    m_stlReaderTool = vtkSmartPointer<vtkSTLReader>::New();
    QString stlpath = QDir::currentPath()+"/Plan/Viewer/NeedleTracker.stl";

    m_stlReaderTool->SetFileName(stlpath.toStdString().c_str());
    m_stlReaderTool->Update();

    m_stlMappertool = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    m_stlMappertool->SetInputConnection(m_stlReaderTool->GetOutputPort());

    m_stlActorToolV = vtkSmartPointer<vtkActor>::New();
    m_stlActorToolV->SetMapper(m_stlMappertool);

    m_stlActorToolV->GetProperty()->SetColor(1.0, 0.0, 0.0);  // Red color for the tool
    m_stlActorToolV->GetProperty()->SetOpacity(0.8);


    vtkSmartPointer<vtkTransform> transformrot = vtkSmartPointer<vtkTransform>::New();
    // Rotate the STL by 90 degrees along the X-axis
    transformrot->RotateZ(90.0);
    m_stlActorToolV->SetUserTransform(transformrot);

    vtkMatrix4x4* transformMatrix = m_stlActorToolV->GetMatrix();

    // Convert to Eigen::Matrix4d
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            stlEigenMatrixTool(i, j) = transformMatrix->GetElement(i, j);
        }
    }


}
void verificationui::slotpatientChkboxSelected(QString modesel)
{
     m_qstratientselected= modesel;
}

void verificationui::getHUValueFromTags(int contourNo, double contourVal)
{
    m_iContourNum = contourNo;
    m_iContourValue = contourVal;
    qDebug()<<"getHUValueFromTags in reg impl"<<m_iContourNum<<m_iContourValue;
}

void verificationui::slotDcmStitchData(vtkSmartPointer<vtkImageData> stitchFemdata, vtkSmartPointer<vtkImageData> stitchTibData)
{
   m_vtkSFemData = vtkSmartPointer<vtkImageData>::New();
    m_vtkSTibData = vtkSmartPointer<vtkImageData>::New();

    m_vtkSFemData= stitchFemdata;
    m_vtkSTibData = stitchTibData;

    qDebug()<<"slotDcmStitchData";
}


void verificationui::slotclipsliceno(int femslice, int tibslice, int femurhip,int tibankle)
{

    femsliceno = femslice;
    tibsliceno = tibslice;
    femurhipno = femurhip;
    tibankleno = tibankle;
     qDebug()<<"slotclipsliceno"<<femsliceno<<tibsliceno<<femurhipno<<tibankleno;
}
