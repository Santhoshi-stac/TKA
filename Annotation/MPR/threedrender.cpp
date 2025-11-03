#include "threedrender.h"

ThreeDRender::ThreeDRender(QWidget *parent) : QWidget(parent)
{
 //   setAttribute(Qt::WA_AcceptTouchEvents);

    m_VTK3DWidget = new QVTKOpenGLWidget;
    m_VTK3DWidget->SetRenderWindow(m_3DRenderWindow);
    m_3DRenderWindow->SetInteractor(m_3DInteractor);
    m_3DInteractor->SetInteractorStyle(adjust);
    m_3DRenderWindow->AddRenderer(m_3DRenderer);

    //Parvathy
    //adding the corner annotation
    vtkNew<vtkCornerAnnotation> cornerAnnotation;
    cornerAnnotation->SetLinearFontScaleFactor(3);
    cornerAnnotation->SetNonlinearFontScaleFactor(1);
    cornerAnnotation->SetMaximumFontSize(20);
    cornerAnnotation->SetText(2, "3D View");
    cornerAnnotation->GetTextProperty()->SetColor(colors->GetColor3d("White").GetData());
    cornerAnnotation->GetTextProperty()->BoldOn();

    m_3DRenderer->AddViewProp(cornerAnnotation);//parvathy


    //---------- setting Orientation marker ---------//
    vtkAnnotatedCubeActor* cubeActor = setOrientationMarker();
    //vtkNew<vtkOrientationMarkerWidget> orienMarkerWdgt;
    orienMarkerWdgt->SetOrientationMarker(cubeActor);
    orienMarkerWdgt->SetInteractor(m_3DInteractor);
    orienMarkerWdgt->SetViewport(0.8, 0.0, 1.0, 0.2); // Bottom right corner
    orienMarkerWdgt->EnabledOn();
    orienMarkerWdgt->InteractiveOff();

    m_3DRenderer->ResetCamera();//

    auto callback3D = vtkSmartPointer<vtkCallbackCommand>::New();
    callback3D->SetCallback([](vtkObject* caller, unsigned long eventId, void* clientData, void* callData)
    {
        static_cast<ThreeDRender*>(clientData)->Execute3D(caller, eventId, callData);
    });
    callback3D->SetClientData(this);

    //commented by dhanysree
    //m_3DRenderWindow->GetInteractor()->AddObserver(vtkCommand::RightButtonPressEvent, callback3D);

    QVBoxLayout *Lay= new QVBoxLayout;
    Lay->setContentsMargins(0,0,0,0);
    Lay->addWidget(m_VTK3DWidget);
    this->setLayout(Lay);



}

void ThreeDRender::Execute3D(vtkObject *caller, unsigned long eventId, void *callData)
{
    qDebug()<<" right button pressed in 3D ";

    int axialpickedpt[2];
    m_3DRenderWindow->GetInteractor()->GetEventPosition(axialpickedpt);

    vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
    picker->Pick(axialpickedpt[0], axialpickedpt[1], 0, m_3DRenderWindow->GetRenderers()->GetFirstRenderer());

    double pickedPosition[3];
    picker->GetPickPosition(pickedPosition);
    std::array<double, 3> point = {pickedPosition[0], pickedPosition[1], pickedPosition[2]};

    qDebug()<< "Picked position: ("
            << pickedPosition[0] << ", "
            << pickedPosition[1] << ", "
            << pickedPosition[2] << ")" ;

    emit signalPickedPt3D(point);
}

void ThreeDRender::setOrienActPos(double* actorBounds)
{
    //    qDebug()<<"setOrienActPos : "<<actorBounds[0]<<actorBounds[1]<<actorBounds[2]
    //                                 <<actorBounds[3]<<actorBounds[4]<<actorBounds[5];
}


//void ThreeDRender::setStlPaths(/*const QString& qstrStlFull,*/ const QString &qstrStlFemur, const QString qstrStlTibia)
//{
//    qDebug()<<"setStlPaths"<<qstrStlFemur<<qstrStlTibia;

//    //m_qstrStlFull = qstrStlFull;
//    m_qstrStlFemur = qstrStlFemur;
//    m_qstrStlTibia = qstrStlTibia;

//    //emit signalLoadedStl(/*m_qstrStlFull,*/ m_qstrStlFemur, m_qstrStlTibia);
//}


void ThreeDRender::Femur3D()
{
    qDebug()<<"--------------------------- FEMUR3D";
         //QString m_qstrDcmFemur = QDir::currentPath() + "/MLSegmentation_v2/output/mask/Femur"; //ML
  // QString m_qstrDcmFemur = QDir::currentPath() + "/ManualSegmentation/femur/dicom_mask"; //ML

 //   QString m_qstrDcmFemur = " E:\\SegDemo\\TKA\\TKA_15MAY\\TKA\\build2\\TestSegData\\dicom_mask";

//    QString m_qstrDcmFemur =
//"E:\\new\\femur\\dicom_mask";


        // QString m_qstrDcmFemur =      "E:SegDemo\\TKA\\TKA_15MAY\\TKA\build2\\ManualSegmentation\\femur\\dicom_mask";
     vtkSmartPointer<vtkDICOMImageReader> femurreader = vtkSmartPointer<vtkDICOMImageReader>::New();
    femurreader->SetDirectoryName(m_qstrDcmFemur.toUtf8().constData());
    qDebug() << "Directory is set correctly Femur:" << m_qstrDcmFemur;
    femurreader->Update();


    double scalarRange[2];
    femurreader->GetOutput()->GetScalarRange(scalarRange);
    qDebug() << "Scalar range of the femur DICOM data:" << scalarRange[0] << scalarRange[1];
    femurreader->Update();

    vtkSmartPointer<vtkMarchingCubes> marchingCubesfemur = vtkSmartPointer<vtkMarchingCubes>::New();
    marchingCubesfemur->SetInputData(femurreader->GetOutput());

    qDebug()<<"valuemap"<<valueMap.value("sr"); //value not received here
//-1023,1; 0,1
    //marchingCubesfemur->SetValue(2, -1023);// no mask 0, -800
  //  marchingCubesfemur->SetValue(2, 1);// no mask 0, -800

    //  marchingCubesfemur->SetValue(0, scalarRange[0] + 0.1 * (scalarRange[1] - scalarRange[0]));
    marchingCubesfemur->SetValue(2, -1023);// no mask 0, -800
    //marchingCubesfemur->SetValue(-300, 300); //-1000,100
    //marchingCubesfemur->SetValue(0,valueMap.value("sr").toDouble()); // Set the iso value, adjust as needed 300 for bone..
    //marchingCubesfemur->SetValue(2,valueMap.value("sr").toDouble());
    marchingCubesfemur->ComputeNormalsOn();
    marchingCubesfemur->ComputeScalarsOn();

    //            // Fill the holes in the mesh to close the surface
    //            vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter = vtkSmartPointer<vtkFillHolesFilter>::New();
    //            fillHolesFilter->SetInputConnection(marchingCubesfemur->GetOutputPort());
    //            fillHolesFilter->SetHoleSize(1000.0); // Adjust based on the size of gaps
    //            fillHolesFilter->Update();

    // Create the smooth filter
    vtkSmartPointer<vtkSmoothPolyDataFilter> smootherfemur = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    smootherfemur->SetInputConnection(marchingCubesfemur->GetOutputPort()) ;
    smootherfemur->SetNumberOfIterations(50) ; //200
    smootherfemur->SetRelaxationFactor(0.1) ;
    smootherfemur->FeatureEdgeSmoothingOff();
    smootherfemur->BoundarySmoothingOn() ;
    smootherfemur->Update();

    // Update normals on newly smoothed polydata
    vtkNew<vtkPolyDataNormals> femurnormalGenerator;
    femurnormalGenerator->SetInputConnection(smootherfemur->GetOutputPort());
    femurnormalGenerator->ComputePointNormalsOn();
    femurnormalGenerator->ComputeCellNormalsOn();
    femurnormalGenerator->Update();

    vtkNew<vtkPolyDataMapper> mapperfemur;
    mapperfemur->SetInputConnection(femurnormalGenerator->GetOutputPort());
    mapperfemur->SetScalarVisibility(false);
    mapperfemur->Update();

    boneActorfemur->SetMapper(mapperfemur);
    qDebug()<<"m_actorBounds fem"<<m_actorBounds;
    boneActorfemur->SetProperty(setBoneProperty());








    QString outputFilePath = QDir::currentPath() + "/BoneModel/FemurModel.stl";


    //
////    QString   m_qstrStlFemur = QDir::currentPath() + "/BoneModel/FemurModel.stl";
////    QString  m_qstrStlTibia = QDir::currentPath() + "/BoneModel/TibiaModel.stl";
////    emit signalLoadedStl(/*m_qstrStlFull,*/ m_qstrStlFemur, m_qstrStlTibia);

//    void signalLoadedStl(const QString& m_qstrStlFemur, const QString& m_qstrStlTibia);



    vtkSmartPointer<vtkSTLWriter> stlWriterFemur = vtkSmartPointer<vtkSTLWriter>::New();
    stlWriterFemur->SetFileName(outputFilePath.toUtf8().constData());
    //stlWriterFemur->SetInputConnection(marchingCubesfemur->GetOutputPort());
    stlWriterFemur->SetInputConnection(femurnormalGenerator->GetOutputPort());
    stlWriterFemur->Write();

   // emit signalLoadedStl(const QString& m_qstrStlFemur, const QString& m_qstrStlTibia);


    qDebug()<<"---------------------------end of FEMUR3D";

}

void ThreeDRender::Tibia3D()
{
    //QString m_qstrDcmTibia = QDir::currentPath() + "/MLSegmentation_v2/output/mask/Tibia"; //ML
  //  QString m_qstrDcmTibia = QDir::currentPath() + "/ManualSegmentation/tibia/dicom_mask"; //ML
//    QString m_qstrDcmTibia  =  "D:\\Parvathy_Shared\\Anagha\\AIOutputNew\\Tibia_mask";

    vtkSmartPointer<vtkDICOMImageReader> tibiareader = vtkSmartPointer<vtkDICOMImageReader>::New();
    tibiareader->SetDirectoryName(m_qstrDcmTibia.toUtf8().constData());
    qDebug() << "Directory is set correctly Tibia:" << m_qstrDcmTibia;
    tibiareader->Update();


    vtkSmartPointer<vtkMarchingCubes> marchingCubestibia = vtkSmartPointer<vtkMarchingCubes>::New();
    marchingCubestibia->SetInputData(tibiareader->GetOutput());

    double scalarRange[2];
    tibiareader->GetOutput()->GetScalarRange(scalarRange);
    qDebug() << "Scalar range of the tibia DICOM data:" << scalarRange[0] << scalarRange[1];

    // marchingCubestibia->SetValue(0, scalarRange[0] + 0.1 * (scalarRange[1] - scalarRange[0]));
    marchingCubestibia->SetValue(2, -1023);//-no mask
    //marchingCubestibia->SetValue(-1000, 100); //masked output
    //marchingCubestibia->SetValue(0, valueMap.value("sr").toDouble());
    //marchingCubestibia->SetValue(2, valueMap.value("sr").toDouble());
    marchingCubestibia->ComputeNormalsOn();
    marchingCubestibia->ComputeScalarsOn();

    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothertibia = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    smoothertibia->SetInputConnection(marchingCubestibia->GetOutputPort()) ;
    smoothertibia->SetNumberOfIterations(50) ;
    smoothertibia->SetRelaxationFactor(0.1) ; //0.1
    smoothertibia->FeatureEdgeSmoothingOff();
    smoothertibia->BoundarySmoothingOn() ;
    smoothertibia->Update();

    // Update normals on newly smoothed polydata
    vtkNew<vtkPolyDataNormals> tibianormalGenerator;
    tibianormalGenerator->SetInputConnection(smoothertibia->GetOutputPort());
    tibianormalGenerator->ComputePointNormalsOn();
    tibianormalGenerator->ComputeCellNormalsOn();
    tibianormalGenerator->Update();

    vtkNew<vtkPolyDataMapper> mappertibia;
    mappertibia->SetInputConnection(tibianormalGenerator->GetOutputPort());
    mappertibia->SetScalarVisibility(false);
    mappertibia->Update();

    boneActortibia->SetMapper(mappertibia);
    boneActortibia->SetProperty(setBoneProperty());





    QString outputFilePath = QDir::currentPath() + "/BoneModel/TibiaModel.stl";
    vtkSmartPointer<vtkSTLWriter> stlWriterTibia = vtkSmartPointer<vtkSTLWriter>::New();
    stlWriterTibia->SetFileName(outputFilePath.toUtf8().constData());
    //stlWriterTibia->SetInputConnection(marchingCubestibia->GetOutputPort());
    stlWriterTibia->SetInputConnection(tibianormalGenerator->GetOutputPort());
    stlWriterTibia->Write();
}

void ThreeDRender::Femur3D(vtkImageData* stichedFemurData, int isovalue, int b)
{
    qDebug()<<"Femur3D with imagedata arg";

    vtkSmartPointer<vtkMarchingCubes> marchingCubesfemur = vtkSmartPointer<vtkMarchingCubes>::New();
    marchingCubesfemur->SetInputData(stichedFemurData);
   // marchingCubesfemur->SetValue(-300, 300);



   //  marchingCubesfemur->SetValue(2, -850);
     marchingCubesfemur->SetValue(b,isovalue);
    //marchingCubesfemur->SetValue(0,valueMap.value("sr").toDouble()); // Set the iso value, adjust as needed 300 for bone..
    //marchingCubesfemur->SetValue(2,valueMap.value("sr").toDouble()); // Set the iso value, adjust as needed 300 for bone..
    marchingCubesfemur->ComputeNormalsOn();
    marchingCubesfemur->ComputeScalarsOn();







//    // Define a clipping plane (cutting the sphere at x = 0)
//     vtkSmartPointer<vtkPlane> clippingPlane = vtkSmartPointer<vtkPlane>::New();
//     clippingPlane->SetOrigin(100, 100, femurslice-20);  // Plane origin at center of sphere
//     clippingPlane->SetNormal(0.0, 0.0, 1.0);  // Normal along X-axis

//     // 3. Apply vtkClipPolyData to clip the sphere
//     vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
//     clipper->SetInputConnection(marchingCubesfemur->GetOutputPort());
//     clipper->SetClipFunction(clippingPlane);
//     clipper->InsideOutOn();
//     clipper->Update();








    // Create the smooth filter
    vtkSmartPointer<vtkSmoothPolyDataFilter> smootherfemur = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    smootherfemur->SetInputConnection(marchingCubesfemur->GetOutputPort()) ;
    smootherfemur->SetNumberOfIterations(50) ; //200
    smootherfemur->SetRelaxationFactor(0.1) ;
    smootherfemur->FeatureEdgeSmoothingOff();
    smootherfemur->BoundarySmoothingOn() ;
    smootherfemur->Update();

    // Update normals on newly smoothed polydata
    vtkNew<vtkPolyDataNormals> femurnormalGenerator;
    femurnormalGenerator->SetInputConnection(smootherfemur->GetOutputPort());
    femurnormalGenerator->ComputePointNormalsOn();
    femurnormalGenerator->ComputeCellNormalsOn();
    femurnormalGenerator->Update();

    vtkNew<vtkPolyDataMapper> mapperfemur;
    mapperfemur->SetInputConnection(femurnormalGenerator->GetOutputPort());
    mapperfemur->SetScalarVisibility(false);
    mapperfemur->Update();

    boneActorfemur->SetMapper(mapperfemur);
    qDebug()<<"m_actorBounds fem"<<m_actorBounds;
    boneActorfemur->SetProperty(setBoneProperty());





}

void ThreeDRender::Tibia3D(vtkImageData* stichedTibiaData, int isovalue, int b)
{
    qDebug()<<"Tibia3D with imagedata arg";

    vtkSmartPointer<vtkMarchingCubes> marchingCubestibia = vtkSmartPointer<vtkMarchingCubes>::New();
    marchingCubestibia->SetInputData(stichedTibiaData);
   // marchingCubestibia->SetValue(-300, 300);//patient
   //  marchingCubestibia->SetValue(2, -850);
      marchingCubestibia->SetValue(b, isovalue);
    //marchingCubestibia->SetValue(2, valueMap.value("sr").toDouble());
    marchingCubestibia->ComputeNormalsOn();
    marchingCubestibia->ComputeScalarsOn();




//    // Define a clipping plane (cutting the sphere at x = 0)
//     vtkSmartPointer<vtkPlane> clippingPlane = vtkSmartPointer<vtkPlane>::New();
//     clippingPlane->SetOrigin(100, 100, tibslice);  // Plane origin at center of sphere
//     clippingPlane->SetNormal(0.0, 0.0, 1.0);  // Normal along X-axis

//     // 3. Apply vtkClipPolyData to clip the sphere
//     vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
//     clipper->SetInputConnection(marchingCubestibia->GetOutputPort());
//     clipper->SetClipFunction(clippingPlane);
//     clipper->Update();






    ///for testing*****************
//    double x1 = 114.757 , y1 = 102.241 , z1 = 411.668;
//          double x2 = 114.74 ,   y2 = 61.3255 , z2 =  686.722;


//    // Step 2: Create a vtkPoints object and insert the points
//            vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
//            points->InsertNextPoint(x1, y1, z1);
//            points->InsertNextPoint(x2, y2, z2);

//            // Step 3: Create a vtkCellArray to hold the line
//            vtkSmartPointer<vtkCellArray> lines = vtkSmartPointer<vtkCellArray>::New();
//            lines->InsertNextCell(2);  // A line is defined by 2 points
//            lines->InsertCellPoint(0);
//            lines->InsertCellPoint(1);

//            // Step 4: Create a vtkPolyData object to hold the points and the line
//            vtkSmartPointer<vtkPolyData> lineData = vtkSmartPointer<vtkPolyData>::New();
//            lineData->SetPoints(points);
//            lineData->SetLines(lines);

//            // Step 5: Create a mapper and actor for rendering
//                   vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//                   mapper->SetInputData(lineData);

//                   vtkSmartPointer<vtkActor> lineactor = vtkSmartPointer<vtkActor>::New();
//                   lineactor->SetMapper(mapper);

//   m_3DRenderer->AddActor(lineactor);

    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothertibia = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    smoothertibia->SetInputConnection(marchingCubestibia->GetOutputPort()) ;
    smoothertibia->SetNumberOfIterations(50) ;
    smoothertibia->SetRelaxationFactor(0.1) ;
    smoothertibia->FeatureEdgeSmoothingOff();
    smoothertibia->BoundarySmoothingOn() ;
    smoothertibia->Update();

    // Update normals on newly smoothed polydata
    vtkNew<vtkPolyDataNormals> tibianormalGenerator;
    tibianormalGenerator->SetInputConnection(smoothertibia->GetOutputPort());
    tibianormalGenerator->ComputePointNormalsOn();
    tibianormalGenerator->ComputeCellNormalsOn();
    tibianormalGenerator->Update();

    vtkNew<vtkPolyDataMapper> mappertibia;
    mappertibia->SetInputConnection(tibianormalGenerator->GetOutputPort());
    mappertibia->SetScalarVisibility(false);
    mappertibia->Update();

    boneActortibia->SetMapper(mappertibia);
    boneActortibia->SetProperty(setBoneProperty());




}



void ThreeDRender::FemurStlWrite(vtkImageData* stichedFemur,  int isovalue, int b)
{
    qDebug()<<"Femur3D stl with imagedata arg";



    vtkSmartPointer<vtkMarchingCubes> marchingCubesfemur = vtkSmartPointer<vtkMarchingCubes>::New();



    marchingCubesfemur->SetInputData(stichedFemur);
   //  marchingCubesfemur->SetValue(0, -600);
    marchingCubesfemur->SetValue(b, isovalue);
    //marchingCubesfemur->SetValue(0,valueMap.value("sr").toDouble()); // Set the iso value, adjust as needed 300 for bone..
    //marchingCubesfemur->SetValue(2,valueMap.value("sr").toDouble()); // Set the iso value, adjust as needed 300 for bone..
    marchingCubesfemur->ComputeNormalsOn();
    marchingCubesfemur->ComputeScalarsOn();


    vtkSmartPointer<vtkSmoothPolyDataFilter> smootherfemur = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    smootherfemur->SetInputConnection(marchingCubesfemur->GetOutputPort()) ;
    smootherfemur->SetNumberOfIterations(50) ; //200
    smootherfemur->SetRelaxationFactor(0.1) ;
    smootherfemur->FeatureEdgeSmoothingOff();
    smootherfemur->BoundarySmoothingOn() ;
    smootherfemur->Update();

    // Update normals on newly smoothed polydata
    vtkNew<vtkPolyDataNormals> femurnormalGenerator;
    femurnormalGenerator->SetInputConnection(smootherfemur->GetOutputPort());
    femurnormalGenerator->ComputePointNormalsOn();
    femurnormalGenerator->ComputeCellNormalsOn();
    femurnormalGenerator->Update();




    QString outputFilePath = QDir::currentPath() + "/BoneModel/FemurModel.stl";

    vtkSmartPointer<vtkSTLWriter> stlWriterFemur = vtkSmartPointer<vtkSTLWriter>::New();
    stlWriterFemur->SetFileName(outputFilePath.toUtf8().constData());
    stlWriterFemur->SetInputConnection(femurnormalGenerator->GetOutputPort());
    stlWriterFemur->SetFileTypeToBinary();
    stlWriterFemur->Write();
}


void ThreeDRender::TibiaStlWrite(vtkImageData* stichedTibia,  int isovalue, int b)
{
    qDebug()<<"Tibia 3d with imagedata arg";

    double range[2];
    stichedTibia->GetScalarRange(range);
    std::cout << "Scalar range: " << range[0] << " to " << range[1] << std::endl;

    vtkSmartPointer<vtkMarchingCubes> marchingCubestibia = vtkSmartPointer<vtkMarchingCubes>::New();
    marchingCubestibia->SetInputData(stichedTibia);
   // marchingCubestibia->SetValue(0, -600);
   marchingCubestibia->SetValue(b, isovalue);
    //marchingCubesfemur->SetValue(0,valueMap.value("sr").toDouble()); // Set the iso value, adjust as needed 300 for bone..
    //marchingCubesfemur->SetValue(2,valueMap.value("sr").toDouble()); // Set the iso value, adjust as needed 300 for bone..
    marchingCubestibia->ComputeNormalsOn();
    marchingCubestibia->ComputeScalarsOn();


    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothertibia = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    smoothertibia->SetInputConnection(marchingCubestibia->GetOutputPort()) ;
    smoothertibia->SetNumberOfIterations(50) ;
    smoothertibia->SetRelaxationFactor(0.1) ; //0.1
    smoothertibia->FeatureEdgeSmoothingOff();
    smoothertibia->BoundarySmoothingOn() ;
    smoothertibia->Update();

    // Update normals on newly smoothed polydata
    vtkNew<vtkPolyDataNormals> tibianormalGenerator;
    tibianormalGenerator->SetInputConnection(smoothertibia->GetOutputPort());
    tibianormalGenerator->ComputePointNormalsOn();
    tibianormalGenerator->ComputeCellNormalsOn();
    tibianormalGenerator->Update();



    QString outputFilePath = QDir::currentPath() + "/BoneModel/TibiaModel.stl";

    vtkSmartPointer<vtkSTLWriter> stlWriterTibia = vtkSmartPointer<vtkSTLWriter>::New();
    stlWriterTibia->SetFileName(outputFilePath.toUtf8().constData());
    stlWriterTibia->SetInputConnection(tibianormalGenerator->GetOutputPort());
    stlWriterTibia->SetFileTypeToBinary();
    stlWriterTibia->Write();
}


















vtkSmartPointer<vtkActor> ThreeDRender::GetFemurActor()
{
    qDebug()<<"3d boneActorfemur";
    return boneActorfemur;
}

vtkSmartPointer<vtkActor> ThreeDRender::GetTibiaActor()
{
    qDebug()<<"3d boneActortibia";
    return boneActortibia;
}

void ThreeDRender::loadConfigMap()
{
    QString filePath = QDir::currentPath()+ "/Config_TKA/config_Annotation.txt" ;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Could not open file:" << filePath;
        return;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();

        if (line.isEmpty() || line.startsWith("#")) {
            continue; // Skip empty lines or comments
        }

        QStringList parts = line.split("=");
        if (parts.size() == 2) {
            QString key = parts[0].trimmed();   // e.g., "F6"
            QString value = parts[1].trimmed(); // e.g., "0,0,1,360,0,270,.."
            configMap[key] = value;
        }
    }

    file.close();
}

CameraConfig ThreeDRender::getConfigForAnatomy(const QString &anatomy, int id)
{
    CameraConfig config;
    //qDebug() << "Received values:" << anatomy << id;

    QString prefix = (anatomy.trimmed() == "Femur") ? "F" : "T";
    QString key = prefix + QString::number(id); // e.g., "F6" or "T3"

    if (configMap.contains(key))
    {
        QString value = configMap[key]; // Example: "0,0,1,0,0,360,95.4651,162.293,33.6417"
        QStringList values = value.split(",");

        if (values.size() == 9) {
            // Extract direction
            for (int i = 0; i < 3; ++i) {
                config.direction[i] = values[i].toDouble();
            }
            // Extract viewUp angle
            for (int i = 0; i < 3; ++i) {
                config.viewUp[i] = values[i + 3].toDouble();
            }
            // Extract annot point location
            for (int i = 0; i < 3; ++i) {
                config.location[i] = values[i + 6].toDouble();
            }
        }
        else
        {
            qDebug() << "Invalid config format for" << key << "- Expected 9 values, got" << values.size();
        }
    }
    else
    {
        qDebug() << "Config not found for" << key;
    }

    return config;
}

void ThreeDRender::RemoveBoneActor()
{
    if (m_3DRenderer->HasViewProp(boneActortibia))
    {
        m_3DRenderer->RemoveActor(boneActortibia);
    }

    if (m_3DRenderer->HasViewProp(boneActorfemur))
    {
        m_3DRenderer->RemoveActor(boneActorfemur);
    }
}

vtkSmartPointer<vtkAnnotatedCubeActor> ThreeDRender::setOrientationMarker()
{
    qDebug()<<"setOrientationMarker";

    //Set the text for each face of the cube
    orienCubeActor->SetXPlusFaceText("L"); // Right
    orienCubeActor->SetXMinusFaceText("M"); // Left
    orienCubeActor->SetYPlusFaceText("A"); // Anterior
    orienCubeActor->SetYMinusFaceText("P"); // Posterior
    orienCubeActor->SetZPlusFaceText("I"); // Superior
    orienCubeActor->SetZMinusFaceText("S"); // Inferior
    orienCubeActor->GetTextEdgesProperty()->SetColor(51.0 / 255.0, 51.0 / 255.0, 51.0 / 255.0) ;
    orienCubeActor->GetTextEdgesProperty()->SetLineWidth(1);
    //orienCubeActor->GetCubeProperty()->SetColor(51.0 / 255.0, 51.0 / 255.0, 51.0 / 255.0);
    //orienCubeActor->GetCubeProperty()->SetColor(0.9, 0.9, 0.9);
    orienCubeActor->GetCubeProperty()->SetColor(0.0, 0.698, 0.663); //background: #00B2A9; (figma) blue
    return orienCubeActor;
}

vtkSmartPointer<vtkProperty> ThreeDRender::setBoneProperty()
{
    m_pvtkBoneProperty->SetColor(colors->GetColor4d("snow").GetData()); //0.9, 0.9, 0.9 Light Gray //0.93, 0.84, 0.72 realistic bone color
    m_pvtkBoneProperty->SetSpecular(0.0061);//0.7// Higher specular for shininess (0 to 1 range) // 0 for no shine
    //m_pvtkBoneProperty->SetSpecularPower(1000);// Higher value for a smaller, sharper highlight
    //m_pvtkBoneProperty->SetSpecularColor(.8,.8,.7);

    m_pvtkBoneProperty->SetDiffuse(0.9);
    //m_pvtkBoneProperty->SetAmbient(0.3);

    return m_pvtkBoneProperty;
}

void ThreeDRender::configValues(const QStringList &values)
{
    qDebug() << "Received configuration values in threedrender:" << values;

    QStringList keys = { "windowWidth", "windowLevel","sr", "point1OP", "point2OP" , "point3OP"," point4OP","point5OP", "point6OP", "point7OP" , "point8OP",
                         "point1CT "," point2CT" ,"point3CT"," point4CT", "point5CT","point6CT","point7CT" };
    for (int i = 0; i < values.size() && i < keys.size(); ++i) {
        valueMap.insert(keys[i], values[i]);
    }

    qDebug()<<"received value in threedrender"<<valueMap.value("sr")<<valueMap.value("windowLevel");
}

void ThreeDRender::slotManual(bool)
{
     qDebug()<<"slotManual";
     m_qstrDcmFemur = QDir::currentPath() + "/ManualSegmentation/Femur_Mask"; //Manual
     m_qstrDcmTibia = QDir::currentPath() + "/ManualSegmentation/Tibia_Mask"; //Manual
}

void ThreeDRender::slotAI(bool)
{
     qDebug()<<"slotAI";
     m_qstrDcmFemur = QDir::currentPath() + "/MLSegmentation_v4/output/Femur_Mask"; //Manual
     m_qstrDcmTibia = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Mask"; //Manual
}
void ThreeDRender::slotclipsliceno(int femslice, int tibiaslice, int femurhip,int tibankle)
{

    //Slice number at which tibia and femur should be clipped in stitched data
    femurslice=femslice;
    tibslice= tibiaslice;

qDebug()<<"slotclipsliceno annotatipn"<<femurslice<<tibslice;
}



//bool ThreeDRender::event(QEvent *event) {

//    if (event->type() == QEvent::TouchBegin || event->type() == QEvent::TouchUpdate || event->type() == QEvent::TouchEnd) {

//         qDebug()<<" touch event";

//        QTouchEvent *touchEvent = static_cast<QTouchEvent*>(event);
//       handleTouchEvent(touchEvent);
//        return true;
//    }
//    return QVTKOpenGLNativeWidget::event(event);
//}

////touch event dhanyasree
//void ThreeDRender::handleTouchEvent(QTouchEvent *event) {


//       QList<QTouchEvent::TouchPoint> touchPoints = event->touchPoints();

//    if (touchPoints.isEmpty()) return;
//    vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
//       int* clickPos = this->GetRenderWindow()->GetInteractor()->GetEventPosition();



////                if (touchPoints.size() == 2  && !isPanActive ) {

////                        isZoomActive= true;
////                       handleZoom(touchPoints);
////                   } else if (touchPoints.size() == 3  && !isZoomActive) {

////                         isPanActive = true;

////                       handlePan(touchPoints);
////                   }




//       if (touchPoints.count() == 2) {
//           QTouchEvent::TouchPoint touchPoint1 = touchPoints.at(0);
//           QTouchEvent::TouchPoint touchPoint2 = touchPoints.at(1);


//           switch (event->type()) {
//               case QEvent::TouchBegin:
//                   // Store the initial touch points for pan
//                   initialTouchPos1 = touchPoint1.pos();
//                   initialTouchPos2 = touchPoint2.pos();
//                   initialDistance = distance(touchPoint1.pos(), touchPoint2.pos());
//                   break;

//               case QEvent::TouchUpdate:
//                   // If the distance between two points changes, it's pinch-to-zoom
//                  // float currentDistance = distance(touchPoint1.pos(), touchPoint2.pos());
//               float initialDistance = (touchPoint1.lastPos() - touchPoint2.lastPos()).manhattanLength();
//               float currentDistance = (touchPoint1.pos() - touchPoint2.pos()).manhattanLength();



//                   float scaleFactor = currentDistance / initialDistance;



////                   // Handle pinch-to-zoom
//                   if (scaleFactor != 1.0f) {
//                       qDebug()<<"zoom";
//                       handleZoom(touchPoints);
//                      // zoom(scaleFactor);
//                       initialDistance = currentDistance;
//                   }

//                   // Handle drag-to-pan (if the position of the touch points changes)
//                   if (touchPoint1.pos() != initialTouchPos1 || touchPoint2.pos() != initialTouchPos2) {
//                          qDebug()<<"pan";
//                          handlePan(touchPoints);
////                       pan(touchPoint1.pos(), touchPoint2.pos());
////                       initialTouchPos1 = touchPoint1.pos();
////                       initialTouchPos2 = touchPoint2.pos();

//                   }
//                   break;


//           }
//       }


//    event->accept();

//}

//void ThreeDRender::handlePan(const QList<QTouchEvent::TouchPoint>& touchPoints) {


////    if (touchPoints.size() == 2) {

//qDebug()<<"inside handlepan";
//            const QTouchEvent::TouchPoint& touch1 = touchPoints[0];
//            const QTouchEvent::TouchPoint& touch2 = touchPoints[1];
//            //const QTouchEvent::TouchPoint& touch3 = touchPoints[2];

//            // Calculate the center of the touch points (for movement calculation)
//            QPointF center = (touch1.pos() + touch2.pos() /*+ touch3.pos()*/) / 2;
//            QPointF lastCenter = (touch1.lastPos() + touch2.lastPos() /*+ touch3.lastPos()*/) / 2;

//            // Calculate the change in position (delta)
//            QPointF delta = center - lastCenter;

//            float panSpeedFactor = 0.7f; // Adjust this factor to control the speed
//            delta *= panSpeedFactor; // Scale down the movement


//            delta.setY(-delta.y());

//          //  vtkCamera* camera = m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera();
//             vtkCamera* camera0 = m_3DRenderer->GetActiveCamera();
//            //  vtkCamera* camera1 = renderer1->GetActiveCamera();

//            // Instead of rotating, translate the camera or image slice
//            camera0->SetFocalPoint(camera0->GetFocalPoint()[0] - delta.x(), camera0->GetFocalPoint()[1] - delta.y(), camera0->GetFocalPoint()[2]);
//            camera0->SetPosition(camera0->GetPosition()[0] - delta.x(), camera0->GetPosition()[1] - delta.y(), camera0->GetPosition()[2]);
//           // camera1->SetFocalPoint(camera1->GetFocalPoint()[0] - delta.x(), camera1->GetFocalPoint()[1] - delta.y(), camera1->GetFocalPoint()[2]);
//        //    camera1->SetPosition(camera1->GetPosition()[0] - delta.x(), camera1->GetPosition()[1] - delta.y(), camera1->GetPosition()[2]);
//          //  dicomViewer->SetRenderer(m_ResliceImageViewerAxial->GetRenderer());




//            this->GetRenderWindow()->Render();
//          //  renderer1->Render();
////            m_ResliceImageViewerAxial->GetRenderWindow()->Render();



//isPanActive = false;

//   // }
//}





//void ThreeDRender::handleZoom(const QList<QTouchEvent::TouchPoint>& touchPoints) {
//    qDebug()<<"inside handlepan";


//   // if (touchPoints.size() == 2) {



//          const QTouchEvent::TouchPoint &touch1 = touchPoints.first();
//          const QTouchEvent::TouchPoint &touch2 = touchPoints.last();

//          // Calculate the initial and current distance between the two touch points
//          float initialDistance = (touch1.lastPos() - touch2.lastPos()).manhattanLength();
//          float currentDistance = (touch1.pos() - touch2.pos()).manhattanLength();

//          // Calculate the zoom factor
//          float zoomFactor = currentDistance / initialDistance;

//          // Apply zoom by adjusting the camera's focal point and position
//         // vtkRenderer* renderer = this->GetRenderWindow()->GetRenderers()->GetFirstRenderer();

//          //m_ResliceImageViewerAxial->GetImageActor()->SetScale(zoomFactor);
//         // double* currentScale =   m_3DRenderer->geta  ->GetImageActor()->GetScale();

//            // Set the new scale based on the zoom factor
//           //  m_ResliceImageViewerAxial->GetImageActor()->SetScale(currentScale[0] * zoomFactor, currentScale[1] * zoomFactor, currentScale[2]);

//         //vtkCamera* camera = m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera();
//           vtkCamera* camera0 = m_3DRenderer->GetActiveCamera();
//           //vtkCamera* camera1 = renderer1->GetActiveCamera();



//          // Zoom by adjusting the camera's position
//         // camera->Zoom(zoomFactor);
//           camera0->Zoom(zoomFactor);
//         //  camera1->Zoom(zoomFactor);
//            // Get the cursor from the widget


//         //  m_ResliceImageViewerAxial->GetRenderWindow()->Render();

//           this->GetRenderWindow()->Render();
//         //  renderer1->Render();


////      }
//    isZoomActive= false;
//}


