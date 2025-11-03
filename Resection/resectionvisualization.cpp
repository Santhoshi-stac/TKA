#include "resectionvisualization.h"

ResectionVisualization::ResectionVisualization(QWidget *parent) : QWidget(parent)
{
    qDebug()<< "Inside ResectionVisualization constructor";
    SPDLOG_INFO("Inside ResectionVisualization class");

    grabGesture(Qt::PinchGesture);
    grabGesture(Qt::PanGesture);

    renderWindow[0] = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    renderer[0] = vtkSmartPointer<vtkRenderer>::New();
    renderer[0]->SetUseFXAA(true);

    m_objDynamicResWorker = new DynamicResWorker ();

    vtkSmartPointer<vtkPolyData> polydata = LoadSTL(stlpath.toStdString().c_str());

    vtkSmartPointer<vtkPolyDataMapper> stlMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    stlMapper->SetInputData(polydata);

    stlActor->SetMapper(stlMapper);
    stlActor->GetProperty()->SetColor(0.0, 1.0, 1.0);

    // Plane actor
    //    vtkSmartPointer<vtkPlaneSource> plane = vtkSmartPointer<vtkPlaneSource>::New();
    //    plane->SetOrigin(0, -44, -44);
    //    plane->SetPoint1(0, 44, -44);
    //    plane->SetPoint2(0, -44, 44);
    //    plane->Update();

    //    vtkSmartPointer<vtkPolyDataMapper> planeMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    planeMapper->SetInputConnection(plane->GetOutputPort());

    //    devot_actor->SetMapper(planeMapper);
    //    devot_actor->GetProperty()->SetColor(0, 1, 0);
    //    devot_actor->GetProperty()->SetOpacity(0.9);


    //hola


    //    vtkSmartPointer<vtkDiskSource> diskSource = vtkSmartPointer<vtkDiskSource>::New();
    //    diskSource->SetInnerRadius(0.0);
    //    //diskSource->SetOuterRadius(44.0);
    //    diskSource->SetOuterRadius(84.0);
    //    diskSource->SetCircumferentialResolution(100);

    //    vtkSmartPointer<vtkTransform> baseRotation = vtkSmartPointer<vtkTransform>::New();
    //    baseRotation->RotateY(90);   // rotate 90° around Y to move XY plane into YZ

    //    vtkSmartPointer<vtkTransformPolyDataFilter> diskRotFilter =
    //            vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    //    diskRotFilter->SetInputConnection(diskSource->GetOutputPort());
    //    diskRotFilter->SetTransform(baseRotation);
    //    diskRotFilter->Update();

    //    vtkSmartPointer<vtkPolyDataMapper> diskMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    diskMapper->SetInputConnection(diskRotFilter->GetOutputPort());
    //    devot_actor->SetMapper(diskMapper);
    //    devot_actor->GetProperty()->SetColor(0.95, 0.55, 0.2);
    //    //    devot_actor->GetProperty()->SetOpacity(0.9);

    vtkSmartPointer<vtkDiskSource> diskSource =
            vtkSmartPointer<vtkDiskSource>::New();
    diskSource->SetInnerRadius(0.0);
    diskSource->SetOuterRadius(44.0);
    diskSource->SetCircumferentialResolution(100);

    // Extrude to give thickness
    vtkSmartPointer<vtkLinearExtrusionFilter> extrude =
            vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    extrude->SetInputConnection(diskSource->GetOutputPort());
    extrude->SetExtrusionTypeToNormalExtrusion();
    extrude->SetVector(0, 0, 1);   // extrusion direction (Z axis of the disk)
    extrude->SetScaleFactor(1.2);  // thickness
    extrude->CappingOn();
    extrude->Update();

    // Rotate the extruded disk into YZ plane
    vtkSmartPointer<vtkTransform> baseRotation =
            vtkSmartPointer<vtkTransform>::New();
    baseRotation->RotateY(90);

    vtkSmartPointer<vtkTransformPolyDataFilter> diskRotFilter =
            vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    diskRotFilter->SetInputConnection(extrude->GetOutputPort());
    diskRotFilter->SetTransform(baseRotation);
    diskRotFilter->Update();

    // Mapper + Actor
    vtkSmartPointer<vtkPolyDataMapper> diskMapper =
            vtkSmartPointer<vtkPolyDataMapper>::New();
    diskMapper->SetInputConnection(diskRotFilter->GetOutputPort());
    devot_actor->SetMapper(diskMapper);
    devot_actor->GetProperty()->SetColor(0.95, 0.55, 0.2);
    devot_actor->GetProperty()->SetOpacity(1.0);           // fully opaque
    devot_actor->GetProperty()->BackfaceCullingOff();      // render both sides
    devot_actor->GetProperty()->FrontfaceCullingOff();


    //two


    vtkSmartPointer<vtkPolyData> polydata2 = LoadSTL(stlpath.toStdString().c_str());

    vtkSmartPointer<vtkPolyDataMapper> stlMapper2 = vtkSmartPointer<vtkPolyDataMapper>::New();
    stlMapper2->SetInputData(polydata2);

    stlActor2->SetMapper(stlMapper2);
    stlActor2->GetProperty()->SetColor(0.0, 1.0, 1.0);

    // Plane actor
    //    vtkSmartPointer<vtkPlaneSource> plane2 = vtkSmartPointer<vtkPlaneSource>::New();
    //    plane2->SetOrigin(0, -44, -44);
    //    plane2->SetPoint1(0, 44, -44);
    //    plane2->SetPoint2(0, -44, 44);
    //    plane2->Update();


    //    vtkSmartPointer<vtkPolyDataMapper> planeMapper2 = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    planeMapper2->SetInputConnection(plane2->GetOutputPort());

    //    devot_actor2->SetMapper(planeMapper2);
    //    devot_actor2->GetProperty()->SetColor(0, 1, 0);
    //    devot_actor2->GetProperty()->SetOpacity(0.9);

    vtkSmartPointer<vtkDiskSource> diskSource2 = vtkSmartPointer<vtkDiskSource>::New();
    diskSource2->SetInnerRadius(0.0);
    diskSource2->SetOuterRadius(44.0);
    diskSource2->SetCircumferentialResolution(100);

    // Extrude to give thickness
    vtkSmartPointer<vtkLinearExtrusionFilter> extrude2 =
            vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    extrude2->SetInputConnection(diskSource2->GetOutputPort());
    extrude2->SetExtrusionTypeToNormalExtrusion();
    extrude2->SetVector(0, 0, 1);   // extrusion direction (Z axis of the disk)
    extrude2->SetScaleFactor(1.2);  // thickness
    extrude2->CappingOn();
    extrude2->Update();



    vtkSmartPointer<vtkTransform> baseRotation2 = vtkSmartPointer<vtkTransform>::New();
    baseRotation2->RotateY(90);   // rotate 90° around Y to move XY plane into YZ

    vtkSmartPointer<vtkTransformPolyDataFilter> diskRotFilter2 =
            vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    diskRotFilter2->SetInputConnection(extrude2->GetOutputPort());
    diskRotFilter2->SetTransform(baseRotation2);
    diskRotFilter2->Update();

    vtkSmartPointer<vtkPolyDataMapper> diskMapper2 = vtkSmartPointer<vtkPolyDataMapper>::New();
    diskMapper2->SetInputConnection(diskRotFilter2->GetOutputPort());
    devot_actor2->SetMapper(diskMapper2);
    devot_actor2->GetProperty()->SetColor(0.95, 0.55, 0.2);
    //    devot_actor2->GetProperty()->SetOpacity(0.9);



    //tibia actors

    vtkSmartPointer<vtkPolyData> polydata3 = LoadSTL(stlpath.toStdString().c_str());


    vtkSmartPointer<vtkPolyDataMapper> stlMapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
    stlMapper3->SetInputData(polydata3);

    stlActor3->SetMapper(stlMapper3);
    stlActor3->GetProperty()->SetColor(0.0, 1.0, 1.0);

    // Plane actor
    //    vtkSmartPointer<vtkPlaneSource> plane3 = vtkSmartPointer<vtkPlaneSource>::New();
    //    plane3->SetOrigin(0, -44, -44);
    //    plane3->SetPoint1(0, 44, -44);
    //    plane3->SetPoint2(0, -44, 44);
    //    plane3->Update();


    //    vtkSmartPointer<vtkPolyDataMapper> planeMapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    planeMapper3->SetInputConnection(plane3->GetOutputPort());

    //    devot_actor3->SetMapper(planeMapper3);
    //    devot_actor3->GetProperty()->SetColor(0, 1, 0);
    //    devot_actor3->GetProperty()->SetOpacity(0.9);


    vtkSmartPointer<vtkDiskSource> diskSource3 = vtkSmartPointer<vtkDiskSource>::New();
    diskSource3->SetInnerRadius(0.0);
    // diskSource3->SetOuterRadius(44.0);
    diskSource3->SetOuterRadius(64.0);
    diskSource3->SetCircumferentialResolution(100);

    // Extrude to give thickness
    vtkSmartPointer<vtkLinearExtrusionFilter> extrude3 =
            vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    extrude3->SetInputConnection(diskSource3->GetOutputPort());
    extrude3->SetExtrusionTypeToNormalExtrusion();
    extrude3->SetVector(0, 0, 1);   // extrusion direction (Z axis of the disk)
    extrude3->SetScaleFactor(1.2);  // thickness
    extrude3->CappingOn();
    extrude3->Update();

    vtkSmartPointer<vtkTransform> baseRotation3 = vtkSmartPointer<vtkTransform>::New();
    baseRotation3->RotateY(90);   // rotate 90° around Y to move XY plane into YZ

    vtkSmartPointer<vtkTransformPolyDataFilter> diskRotFilter3 =
            vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    diskRotFilter3->SetInputConnection(extrude3->GetOutputPort());
    diskRotFilter3->SetTransform(baseRotation3);
    diskRotFilter3->Update();

    vtkSmartPointer<vtkPolyDataMapper> diskMapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
    diskMapper3->SetInputConnection(diskRotFilter3->GetOutputPort());
    devot_actor3->SetMapper(diskMapper3);
    devot_actor3->GetProperty()->SetColor(0.85, 0.35, 0.45);  // light pink
    //    devot_actor3->GetProperty()->SetOpacity(0.9);

    //two

    vtkSmartPointer<vtkPolyData> polydata4 = LoadSTL(stlpath.toStdString().c_str());



    vtkSmartPointer<vtkPolyDataMapper> stlMapper4 = vtkSmartPointer<vtkPolyDataMapper>::New();
    stlMapper4->SetInputData(polydata4);

    stlActor4->SetMapper(stlMapper4);
    stlActor4->GetProperty()->SetColor(0.0, 1.0, 1.0);

    // Plane actor
    //    vtkSmartPointer<vtkPlaneSource> plane4 = vtkSmartPointer<vtkPlaneSource>::New();
    //    plane4->SetOrigin(0, -44, -44);
    //    plane4->SetPoint1(0, 44, -44);
    //    plane4->SetPoint2(0, -44, 44);
    //    plane4->Update();


    //    vtkSmartPointer<vtkPolyDataMapper> planeMapper4 = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    planeMapper4->SetInputConnection(plane4->GetOutputPort());

    //    devot_actor4->SetMapper(planeMapper4);
    //    devot_actor4->GetProperty()->SetColor(0, 1, 0);
    //    devot_actor4->GetProperty()->SetOpacity(0.9);

    vtkSmartPointer<vtkDiskSource> diskSource4 = vtkSmartPointer<vtkDiskSource>::New();
    diskSource4->SetInnerRadius(0.0);
    //    diskSource4->SetOuterRadius(44.0);
    diskSource4->SetOuterRadius(64.0);
    diskSource4->SetCircumferentialResolution(100);

    // Extrude to give thickness
    vtkSmartPointer<vtkLinearExtrusionFilter> extrude4 =
            vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    extrude4->SetInputConnection(diskSource3->GetOutputPort());
    extrude4->SetExtrusionTypeToNormalExtrusion();
    extrude4->SetVector(0, 0, 1);   // extrusion direction (Z axis of the disk)
    extrude4->SetScaleFactor(1.2);  // thickness
    extrude4->CappingOn();
    extrude4->Update();

    vtkSmartPointer<vtkTransform> baseRotation4 = vtkSmartPointer<vtkTransform>::New();
    baseRotation4->RotateY(90);   // rotate 90° around Y to move XY plane into YZ

    vtkSmartPointer<vtkTransformPolyDataFilter> diskRotFilter4 =
            vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    diskRotFilter4->SetInputConnection(extrude4->GetOutputPort());
    diskRotFilter4->SetTransform(baseRotation4);
    diskRotFilter4->Update();

    vtkSmartPointer<vtkPolyDataMapper> diskMapper4 = vtkSmartPointer<vtkPolyDataMapper>::New();
    diskMapper4->SetInputConnection(diskRotFilter4->GetOutputPort());
    devot_actor4->SetMapper(diskMapper4);
    devot_actor4->GetProperty()->SetColor(0.85, 0.35, 0.45);  // light pink
    //    devot_actor4->GetProperty()->SetOpacity(0.9);

    vtkMatrix4x4* transformMatrix = stlActor->GetMatrix();

    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            alignSTLtool(i, j) = transformMatrix->GetElement(i, j);
        }
    }


    vtkMatrix4x4* transformMatrix3 = stlActor3->GetMatrix();

    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            alignSTLtool2(i, j) = transformMatrix3->GetElement(i, j);
        }
    }

    renderWindow[0]->AddRenderer(renderer[0]);

    qvtkLeftWidget = new QVTKOpenGLWidget;
    qvtkLeftWidget->SetRenderWindow(renderWindow[0]);
    qvtkLeftWidget->setMinimumSize(250,705);
    qvtkLeftWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    qvtkLeftWidget->grabGesture(Qt::PinchGesture);
    //  m_pvtkWidget->grabGesture(Qt::PanGesture);

    qvtkLeftWidget->setAttribute(Qt::WA_AcceptTouchEvents);
    qvtkLeftWidget->installEventFilter(this);


    renderWindow[1] = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    renderer[1] = vtkSmartPointer<vtkRenderer>::New();
    renderer[1]->SetUseFXAA(true); // Best option (modern anti-aliasing)



    renderWindow[1]->AddRenderer(renderer[1]);


    // Render 0 (Femur/Tibia switching)
    interactor_tka[0] = vtkSmartPointer<vtkRenderWindowInteractor>::New();
    interactor_tka[0]->SetRenderWindow(renderer[0]->GetRenderWindow());

    customstyle[0] = vtkSmartPointer<TKACustomInteractorStyle>::New(); // Distal Femur
    customstyle[1] = vtkSmartPointer<TKACustomInteractorStyle>::New(); // Proximal Tibia
    customstyle[4] = vtkSmartPointer<TKACustomInteractorStyle>::New(); // Posterior Femur

    interactor_tka[0]->SetInteractorStyle(customstyle[0]); // default femur

    // Render 1 (Femur/Tibia switching)
    interactor_tka[1] = vtkSmartPointer<vtkRenderWindowInteractor>::New();
    interactor_tka[1]->SetRenderWindow(renderer[1]->GetRenderWindow());

    customstyle[2] = vtkSmartPointer<TKACustomInteractorStyle>::New(); // Distal Femur
    customstyle[3] = vtkSmartPointer<TKACustomInteractorStyle>::New(); // Proximal Tibia
    customstyle[5] = vtkSmartPointer<TKACustomInteractorStyle>::New(); //posterior femur

    interactor_tka[1]->SetInteractorStyle(customstyle[2]); // default distal femur


    qvtkRightWidget = new QVTKOpenGLWidget;
    qvtkRightWidget->SetRenderWindow(renderWindow[1]);
    qvtkRightWidget->setMinimumSize(250,705);
    qvtkRightWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    qvtkRightWidget->grabGesture(Qt::PinchGesture);
    //  m_pvtkWidget->grabGesture(Qt::PanGesture);

    qvtkRightWidget->setAttribute(Qt::WA_AcceptTouchEvents);
    qvtkRightWidget->installEventFilter(this);


    //mappers and actors for generating planes for both renderers
    customPlaneMapper[0] = vtkSmartPointer<vtkPolyDataMapper>::New();
    customPlaneActor[0] = vtkSmartPointer<vtkActor>::New();
    customPlaneMapper[1] = vtkSmartPointer<vtkPolyDataMapper>::New();
    customPlaneActor[1] = vtkSmartPointer<vtkActor>::New();
    customPlaneMapper[2] = vtkSmartPointer<vtkPolyDataMapper>::New();
    customPlaneActor[2] = vtkSmartPointer<vtkActor>::New();
    customPlaneMapper[3] = vtkSmartPointer<vtkPolyDataMapper>::New();
    customPlaneActor[3] = vtkSmartPointer<vtkActor>::New();
    customPlaneMapper[4] = vtkSmartPointer<vtkPolyDataMapper>::New();
    customPlaneActor[4] = vtkSmartPointer<vtkActor>::New();
    customPlaneMapper[5] = vtkSmartPointer<vtkPolyDataMapper>::New();
    customPlaneActor[5] = vtkSmartPointer<vtkActor>::New();

    renderingTimer = new QTimer(this);
    connect(renderingTimer, &QTimer::timeout, this, &ResectionVisualization::updateRender);
    renderingTimer->setInterval(3);
    connect(m_objDynamicResWorker->m_objDynamicRes, &DynamicResection::planeStatus, this, &ResectionVisualization::displayPlaneStatus);
    connect(this, &ResectionVisualization::signalCutPolydata, m_objDynamicResWorker , &DynamicResWorker::slotCutPolyDataLoaded);
    connect(this, &ResectionVisualization::femurToolPositionComputed, m_objDynamicResWorker->m_objDynamicRes , &DynamicResection::receiveFemurToolPosition);
    connect(this, &ResectionVisualization::tibiaToolPositionComputed, m_objDynamicResWorker->m_objDynamicRes , &DynamicResection::receiveTibiaToolPosition);
    connect(this, &ResectionVisualization::sendfemurcheck, m_objDynamicResWorker->m_objDynamicRes , &DynamicResection::receiveFemurToolPosition_checkpoint);
    connect(this, &ResectionVisualization::sendtibiacheck, m_objDynamicResWorker->m_objDynamicRes , &DynamicResection::receiveTibiaToolPosition_checkpoint);
    connect(this, &ResectionVisualization::signalDistalCutPlaneData, m_objDynamicResWorker->m_objDynamicRes , &DynamicResection::slotDistalCutPlaneData);

    qDebug()<< "End of ResectionVisualization constructor";
}

ResectionVisualization::~ResectionVisualization()
{
    renderingTimer->stop();
}

void ResectionVisualization::loadSTL()
{
    qDebug()<<" load stl in resection "<<m_direc_femur<<m_direc_tibia;
    SPDLOG_INFO("load stl in resection - {}, {}", m_direc_femur.toUtf8().constData(), m_direc_tibia.toUtf8().constData());

    renderer[0]->RemoveAllViewProps();
    renderer[1]->RemoveAllViewProps();

    actorFemur[0] = nullptr;
    actorFemur[1] = nullptr;
    actorTibia[0] = nullptr;
    actorTibia[1] = nullptr;
    actorFemur_clip[0] = nullptr;
    actorFemur_clip[1] = nullptr;
    actorTibia_clip[0] = nullptr;
    actorTibia_clip[1] = nullptr;

    m_tkaReaderFemur->SetFileName(m_direc_femur.toStdString().c_str());
    m_tkaReaderFemur->Update();

    qDebug()<<" tka reader num pts fem"<<m_tkaReaderFemur->GetOutput()->GetNumberOfPoints();

    workingFemurPolyData = vtkSmartPointer<vtkPolyData>::New();
    workingFemurPolyData->ShallowCopy(m_tkaReaderFemur->GetOutput());

    originalFemurPolyData = vtkSmartPointer<vtkPolyData>::New();
    originalFemurPolyData->ShallowCopy(m_tkaReaderFemur->GetOutput()); // your input femur

    m_tkaReaderTibia->SetFileName(m_direc_tibia.toStdString().c_str());
    m_tkaReaderTibia->Update();

    qDebug()<<" tka reader num pts tib"<<m_tkaReaderTibia->GetOutput()->GetNumberOfPoints();

    mapperFemur[0] = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapperFemur[0]->SetInputConnection(m_tkaReaderFemur->GetOutputPort());
    mapperFemur[0]->ScalarVisibilityOff();
    mapperFemur[0]->Update();

    actorFemur[0] = vtkSmartPointer<vtkActor>::New();
    actorFemur[0]->SetMapper(mapperFemur[0]);
    actorFemur[0]->SetProperty(vtkSmartPointer<vtkProperty>::New());
    actorFemur[0]->GetProperty()->SetColor(1.0, 1.0, 1.0);
    actorFemur[0]->GetProperty()->SetOpacity(0.5);

    renderer[0]->AddActor(actorFemur[0]);
    renderer[0]->AddActor(m_objDynamicResWorker->m_objDynamicRes->femurAxeses);

    mapperTibia[0] = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapperTibia[0]->SetInputConnection(m_tkaReaderTibia->GetOutputPort());
    mapperTibia[0]->ScalarVisibilityOff();
    mapperTibia[0]->Update();

    actorTibia[0] = vtkSmartPointer<vtkActor>::New();
    actorTibia[0]->SetMapper(mapperTibia[0]);
    actorTibia[0]->SetProperty(vtkSmartPointer<vtkProperty>::New());

    actorTibia[0]->GetProperty()->SetColor(1.0, 1.0, 1.0);
    actorTibia[0]->GetProperty()->SetOpacity(0.5);

    renderer[0]->AddActor(actorTibia[0]);
    renderer[0]->AddActor(m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses);


    // ---------------- Distal Femur Camera ----------------
    cameraDistalFemur = vtkSmartPointer<vtkCamera>::New();
    cameraDistalFemur->SetPosition(0.0, 0.0, -1000.0);
    cameraDistalFemur->SetFocalPoint(25.0, 0.0, 0.0);
    cameraDistalFemur->SetViewUp(1.0, 0.0, 0.0);

    renderer[0]->SetActiveCamera(cameraDistalFemur);
    cameraDistalFemur->SetParallelProjection(true);
    cameraDistalFemur->SetParallelScale(110);
    cameraDistalFemur->Zoom(2);
    renderer[0]->ResetCameraClippingRange();

    // Save femur state
    vtkCamera* cam_df = renderer[0]->GetActiveCamera();
    cam_df->GetPosition(customstyle[0]->InitialPosition);
    cam_df->GetFocalPoint(customstyle[0]->InitialFocalPoint);
    cam_df->GetViewUp(customstyle[0]->viewUpDir);

    double clipRange_df[2];
    cam_df->GetClippingRange(clipRange_df);
    customstyle[0]->initialnearclip = clipRange_df[0];
    customstyle[0]->initialfarclip  = clipRange_df[1];

    customstyle[0]->initialzoom  = cam_df->GetViewAngle();
    customstyle[0]->initialScale = cam_df->GetParallelScale();
    customstyle[0]->initialRoll  = cam_df->GetRoll();
    customstyle[0]->useParallelProjection = cam_df->GetParallelProjection();



    // ---------------- Proximal Tibia Camera ----------------
    cameraProximalTibia = vtkSmartPointer<vtkCamera>::New();
    cameraProximalTibia->SetPosition(0.0, 0.0, -1000.0);
    cameraProximalTibia->SetFocalPoint(25.0, 0.0, 0.0);
    cameraProximalTibia->SetViewUp(-1.0, 0.0, 0.0);

    renderer[0]->SetActiveCamera(cameraProximalTibia);
    cameraProximalTibia->SetParallelProjection(true);
    cameraProximalTibia->SetParallelScale(110);
    cameraProximalTibia->Zoom(2);
    renderer[0]->ResetCameraClippingRange();

    // Save tibia state
    vtkCamera* cam_pt = renderer[0]->GetActiveCamera();
    cam_pt->GetPosition(customstyle[1]->InitialPosition);
    cam_pt->GetFocalPoint(customstyle[1]->InitialFocalPoint);
    cam_pt->GetViewUp(customstyle[1]->viewUpDir);

    double clipRange_pt[2];
    cam_pt->GetClippingRange(clipRange_pt);
    customstyle[1]->initialnearclip = clipRange_pt[0];
    customstyle[1]->initialfarclip  = clipRange_pt[1];

    customstyle[1]->initialzoom  = cam_pt->GetViewAngle();
    customstyle[1]->initialScale = cam_pt->GetParallelScale();
    customstyle[1]->initialRoll  = cam_pt->GetRoll();
    customstyle[1]->useParallelProjection = cam_pt->GetParallelProjection();

    //---------------- Posterior Femur Camera ----------------
    cameraPosteriorFemur = vtkSmartPointer<vtkCamera>::New();
    cameraPosteriorFemur->SetPosition(-1000.0, 0.0, 0.0);
    cameraPosteriorFemur->SetFocalPoint(0.0, 0.0, 0.0);
    cameraPosteriorFemur->SetViewUp(0.0, 0.0, -1.0);

    renderer[0]->SetActiveCamera(cameraPosteriorFemur);
    cameraPosteriorFemur->SetParallelProjection(true);
    cameraPosteriorFemur->SetParallelScale(110);
    cameraPosteriorFemur->Zoom(2);
    renderer[0]->ResetCameraClippingRange();

    vtkCamera* cam_pf = renderer[0]->GetActiveCamera();
    cam_pf->GetPosition(customstyle[4]->InitialPosition);
    cam_pf->GetFocalPoint(customstyle[4]->InitialFocalPoint);
    cam_pf->GetViewUp(customstyle[4]->viewUpDir);

    double clipRange_pf[2];
    cam_pf->GetClippingRange(clipRange_pf);
    customstyle[4]->initialnearclip = clipRange_pf[0];
    customstyle[4]->initialfarclip  = clipRange_pf[1];

    customstyle[4]->initialzoom  = cam_pf->GetViewAngle();
    customstyle[4]->initialScale = cam_pf->GetParallelScale();
    customstyle[4]->initialRoll  = cam_pf->GetRoll();
    customstyle[4]->useParallelProjection = cam_pf->GetParallelProjection();

    // ---------------- Final Init ----------------
    interactor_tka[0]->Initialize();
    renderer[0]->GetRenderWindow()->Render();

    mapperFemur[1] = vtkSmartPointer<vtkPolyDataMapper>::New();
    actorFemur[1] = vtkSmartPointer<vtkActor>::New();
    mapperTibia[1] = vtkSmartPointer<vtkPolyDataMapper>::New();
    actorTibia[1] = vtkSmartPointer<vtkActor>::New();

    mapperFemur[1]->SetInputConnection(m_tkaReaderFemur->GetOutputPort());
    mapperFemur[1]->ScalarVisibilityOff();
    mapperFemur[1]->Update();

    actorFemur[1]->SetMapper(mapperFemur[1]);
    actorFemur[1]->SetProperty(vtkSmartPointer<vtkProperty>::New());
    actorFemur[1]->GetProperty()->SetColor(1.0, 1.0, 1.0);
    actorFemur[1]->GetProperty()->SetOpacity(0.5);

    renderer[1]->AddActor(actorFemur[1]);
    renderer[1]->AddActor(m_objDynamicResWorker->m_objDynamicRes->femurAxeses1);

    mapperTibia[1]->SetInputConnection(m_tkaReaderTibia->GetOutputPort());
    mapperTibia[1]->ScalarVisibilityOff();
    mapperTibia[1]->Update();

    actorTibia[1]->SetMapper(mapperTibia[1]);
    actorTibia[1]->SetProperty(vtkSmartPointer<vtkProperty>::New());

    actorTibia[1]->GetProperty()->SetColor(1.0, 1.0, 1.0);
    actorTibia[1]->GetProperty()->SetOpacity(0.5);


    renderer[1]->AddActor(actorTibia[1]);
    renderer[1]->AddActor(m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses1);




    // ---------------- Distal Femur Camera (Renderer 1) ----------------
    cameraDistalFemurR2 = vtkSmartPointer<vtkCamera>::New();
    cameraDistalFemurR2->SetPosition(0.0, 1000.0, 0.0);   // Above XY plane
    cameraDistalFemurR2->SetFocalPoint(25.0, 0.0, 0.0);    // Look at origin
    cameraDistalFemurR2->SetViewUp(1.0, 0.0, 0.0);        // Y is up

    renderer[1]->SetActiveCamera(cameraDistalFemurR2);
    cameraDistalFemurR2->SetParallelProjection(true);
    cameraDistalFemurR2->SetParallelScale(110);
    cameraDistalFemurR2->Zoom(2);
    renderer[1]->ResetCameraClippingRange();

    // Save femur R2 state
    vtkCamera* cam_df_r2 = renderer[1]->GetActiveCamera();
    cam_df_r2->GetPosition(customstyle[2]->InitialPosition);
    cam_df_r2->GetFocalPoint(customstyle[2]->InitialFocalPoint);
    cam_df_r2->GetViewUp(customstyle[2]->viewUpDir);

    double clipRange_df_r2[2];
    cam_df_r2->GetClippingRange(clipRange_df_r2);
    customstyle[2]->initialnearclip = clipRange_df_r2[0];
    customstyle[2]->initialfarclip  = clipRange_df_r2[1];

    customstyle[2]->initialzoom  = cam_df_r2->GetViewAngle();
    customstyle[2]->initialScale = cam_df_r2->GetParallelScale();
    customstyle[2]->initialRoll  = cam_df_r2->GetRoll();
    customstyle[2]->useParallelProjection = cam_df_r2->GetParallelProjection();




    cameraProximalTibiaR2 = vtkSmartPointer<vtkCamera>::New();
    cameraProximalTibiaR2->SetPosition(0.0, -1000.0, 0.0); // Below XY plane
    cameraProximalTibiaR2->SetFocalPoint(25.0, 0.0, 0.0);
    cameraProximalTibiaR2->SetViewUp(-1.0, 0.0, 0.0);

    renderer[1]->SetActiveCamera(cameraProximalTibiaR2);
    cameraProximalTibiaR2->SetParallelProjection(true);
    cameraProximalTibiaR2->SetParallelScale(110);
    cameraProximalTibiaR2->Zoom(2);
    renderer[1]->ResetCameraClippingRange();

    vtkCamera* cam_pt_r2 = renderer[1]->GetActiveCamera();
    cam_pt_r2->GetPosition(customstyle[3]->InitialPosition);
    cam_pt_r2->GetFocalPoint(customstyle[3]->InitialFocalPoint);
    cam_pt_r2->GetViewUp(customstyle[3]->viewUpDir);

    double clipRange_pt_r2[2];
    cam_pt_r2->GetClippingRange(clipRange_pt_r2);
    customstyle[3]->initialnearclip = clipRange_pt_r2[0];
    customstyle[3]->initialfarclip  = clipRange_pt_r2[1];

    customstyle[3]->initialzoom  = cam_pt_r2->GetViewAngle();
    customstyle[3]->initialScale = cam_pt_r2->GetParallelScale();
    customstyle[3]->initialRoll  = cam_pt_r2->GetRoll();
    customstyle[3]->useParallelProjection = cam_pt_r2->GetParallelProjection();

    //---------------- Posterior Femur Camera (Renderer 1) ----------------
    cameraPosteriorFemurR2 = vtkSmartPointer<vtkCamera>::New();
    cameraPosteriorFemurR2->SetPosition(0.0, -1000.0, 0.0);
    cameraPosteriorFemurR2->SetFocalPoint(20.0, 0.0, 0.0);
    cameraPosteriorFemurR2->SetViewUp(0.0, 0.0, -1.0);

    renderer[1]->SetActiveCamera(cameraPosteriorFemurR2);
    cameraPosteriorFemurR2->SetParallelProjection(true);
    cameraPosteriorFemurR2->SetParallelScale(110);
    cameraPosteriorFemurR2->Zoom(2);
    renderer[1]->ResetCameraClippingRange();

    vtkCamera* cam_pf_r2 = renderer[1]->GetActiveCamera();
    cam_pf_r2->GetPosition(customstyle[5]->InitialPosition);
    cam_pf_r2->GetFocalPoint(customstyle[5]->InitialFocalPoint);
    cam_pf_r2->GetViewUp(customstyle[5]->viewUpDir);

    double clipRange_pf_r2[2];
    cam_pf_r2->GetClippingRange(clipRange_pf_r2);
    customstyle[5]->initialnearclip = clipRange_pf_r2[0];
    customstyle[5]->initialfarclip  = clipRange_pf_r2[1];

    customstyle[5]->initialzoom  = cam_pf_r2->GetViewAngle();
    customstyle[5]->initialScale = cam_pf_r2->GetParallelScale();
    customstyle[5]->initialRoll  = cam_pf_r2->GetRoll();
    customstyle[5]->useParallelProjection = cam_pf_r2->GetParallelProjection();


    interactor_tka[1]->Initialize();
    renderer[1]->GetRenderWindow()->Render();



    renderer[0]->AddActor(customPlaneActor[0]);
    renderer[1]->AddActor(customPlaneActor[1]);
    renderer[0]->AddActor(customPlaneActor[2]);
    renderer[1]->AddActor(customPlaneActor[3]);
    renderer[0]->AddActor(customPlaneActor[4]);
    renderer[1]->AddActor(customPlaneActor[5]);

    m_objDynamicResWorker->m_objDynamicRes->femurAxeses->SetVisibility(0);
    m_objDynamicResWorker->m_objDynamicRes->femurAxeses1->SetVisibility(0);
    m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses->SetVisibility(0);
    m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses1->SetVisibility(0);

    showFemur("distal");

    //renderingTimer->start();

    if(m_qstrSelKnee == "R"){
        PlaceTextInRenderer(MedialActor_1, renderer[0], "L", true, -0.04, 0.02);
        PlaceTextInRenderer(MedialActor_2, renderer[1], "P", true, -0.04, 0.02);
        PlaceTextInRenderer(LateralActor_1, renderer[0], "M", false, -0.04, 0.06);
        PlaceTextInRenderer(LateralActor_2, renderer[1], "A", false, -0.04, 0.04);}
    else{
        PlaceTextInRenderer(MedialActor_1, renderer[0], "M", true, -0.04, 0.02);
        PlaceTextInRenderer(MedialActor_2, renderer[1], "A", true, -0.04, 0.02);
        PlaceTextInRenderer(LateralActor_1, renderer[0], "L", false, -0.04, 0.04);
        PlaceTextInRenderer(LateralActor_2, renderer[1], "P", false, -0.04, 0.02);
    }

    distalCutDoneFemurPolyData = vtkSmartPointer<vtkPolyData>::New();
    distalCutDoneFemurPolyData->ShallowCopy(workingFemurPolyData);

    workingFemurPatchPolyData = vtkSmartPointer<vtkPolyData>::New();
    workingFemurPatchPolyData->ShallowCopy(patchPolydataFemur);

    distalCutDoneFemurPatchPolyData = vtkSmartPointer<vtkPolyData>::New();
    distalCutDoneFemurPatchPolyData->ShallowCopy(workingFemurPatchPolyData);

    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper = vtkSmartPointer<vtkGlyph3DMapper>::New();
    m_surfaceGlyphMapper->SetInputData(patchPolydataFemur);
    m_surfaceGlyphMapper->SetSourceConnection(m_sphereSourcePatch->GetOutputPort());
    m_surfaceGlyphMapper->ScalarVisibilityOff();

    m_surfaceGlyphActorF->SetMapper(m_surfaceGlyphMapper);
    m_surfaceGlyphActorF->GetProperty()->SetColor(0.0, 1.0, 1.0);  // cyan
    renderer[0]->AddActor(m_surfaceGlyphActorF);

    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper1 = vtkSmartPointer<vtkGlyph3DMapper>::New();
    m_surfaceGlyphMapper1->SetInputData(patchPolydataFemur);
    m_surfaceGlyphMapper1->SetSourceConnection(m_sphereSourcePatch->GetOutputPort());
    m_surfaceGlyphMapper1->ScalarVisibilityOff();

    m_surfaceGlyphActorF1->SetMapper(m_surfaceGlyphMapper1);
    m_surfaceGlyphActorF1->GetProperty()->SetColor(0.0, 1.0, 1.0);  // cyan
    renderer[1]->AddActor(m_surfaceGlyphActorF1);

    workingTibiaPatchPolyData = vtkSmartPointer<vtkPolyData>::New();
    workingTibiaPatchPolyData->ShallowCopy(patchPolydataTibia);

    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapperT = vtkSmartPointer<vtkGlyph3DMapper>::New();
    m_surfaceGlyphMapperT->SetInputData(patchPolydataTibia);
    m_surfaceGlyphMapperT->SetSourceConnection(m_sphereSourcePatch->GetOutputPort());
    m_surfaceGlyphMapperT->ScalarVisibilityOff();

    m_surfaceGlyphActorT->SetMapper(m_surfaceGlyphMapperT);
    m_surfaceGlyphActorT->GetProperty()->SetColor(0.0, 1.0, 1.0);  // cyan
    renderer[0]->AddActor(m_surfaceGlyphActorT);

    vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapperT1 = vtkSmartPointer<vtkGlyph3DMapper>::New();
    m_surfaceGlyphMapperT1->SetInputData(patchPolydataTibia);
    m_surfaceGlyphMapperT1->SetSourceConnection(m_sphereSourcePatch->GetOutputPort());
    m_surfaceGlyphMapperT1->ScalarVisibilityOff();

    m_surfaceGlyphActorT1->SetMapper(m_surfaceGlyphMapperT1);
    m_surfaceGlyphActorT1->GetProperty()->SetColor(0.0, 1.0, 1.0);  // cyan
    renderer[1]->AddActor(m_surfaceGlyphActorT1);

    m_surfaceGlyphActorF->SetVisibility(false);
    m_surfaceGlyphActorF1->SetVisibility(false);
    m_surfaceGlyphActorT->SetVisibility(false);
    m_surfaceGlyphActorT1->SetVisibility(false);

    axes->SetTotalLength(100, 100, 100); // Set length of X, Y, Z axes
    axes->SetShaftTypeToLine();
    axes->SetAxisLabels(true);           // Show axis labels (X, Y, Z)
    axes->SetCylinderRadius(0.01);       // Slim shafts
    axes->SetVisibility(false);

    renderer[0]->AddActor(axes);

    axesRender2->SetTotalLength(100, 100, 100); // Set length of X, Y, Z axesRender2
    axesRender2->SetShaftTypeToLine();
    axesRender2->SetAxisLabels(true);           // Show axis labels (X, Y, Z)
    axesRender2->SetCylinderRadius(0.01);       // Slim shafts
    axesRender2->SetVisibility(false);

    renderer[1]->AddActor(axesRender2);

    m_sphereSourcePatch->SetRadius(0.7);
    m_sphereSourcePatch->SetThetaResolution(12);
    m_sphereSourcePatch->SetPhiResolution(12);
    m_sphereSourcePatch->Update();

}

vtkSmartPointer<vtkPolyDataAlgorithm> ResectionVisualization::createExtrudedPlane(const Eigen::Vector3d& origin, const Eigen::Vector3d& point1, const Eigen::Vector3d& point2)
{
    SPDLOG_INFO("createExtrudedPlane in resection");
    vtkSmartPointer<vtkPlaneSource> planeSource = vtkSmartPointer<vtkPlaneSource>::New();
    planeSource->SetOrigin(origin.x(), origin.y(), origin.z());
    planeSource->SetPoint1(point1.x(), point1.y(), point1.z());
    planeSource->SetPoint2(point2.x(), point2.y(), point2.z());
    planeSource->SetXResolution(1000);
    planeSource->SetYResolution(1000);
    planeSource->Update();

    vtkSmartPointer<vtkLinearExtrusionFilter> extrusionFilter = vtkSmartPointer<vtkLinearExtrusionFilter>::New();
    extrusionFilter->SetInputConnection(planeSource->GetOutputPort());
    extrusionFilter->SetExtrusionTypeToNormalExtrusion();
    extrusionFilter->SetVector(0.0, 0.0, 1.0); // Default: extrude in Z; modify as needed
    extrusionFilter->SetScaleFactor(1);
    extrusionFilter->Update();

    return extrusionFilter;
}



void ResectionVisualization::showFemur(QString pos)
{
    SPDLOG_INFO("showFemur in resection");
    anatomy = "femur";

    emit signalForDisconFemur();
    //emit signalForReconFemur();
    emit signalResInstruction(anatomy, isBalancingDone, 0, 0);
    if(m_tkaReaderTibia->GetOutput()->GetNumberOfPoints() !=0) {
        actorTibia[0]->SetVisibility(0);
        actorTibia[1]->SetVisibility(0);
        m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses->SetVisibility(0);
        m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses1->SetVisibility(0);
        if (actorTibia_clip[0]) actorTibia_clip[0]->SetVisibility(0);
        if (actorTibia_clip[1]) actorTibia_clip[1]->SetVisibility(0);
    }
    if(m_tkaReaderFemur->GetOutput()->GetNumberOfPoints() !=0) {
        if(!femurCutDone){
            actorFemur[0]->SetVisibility(1);
            actorFemur[1]->SetVisibility(1);
        } else {
            if (actorFemur_clip[0]) actorFemur_clip[0]->SetVisibility(1);
            if (actorFemur_clip[1]) actorFemur_clip[1]->SetVisibility(1);
        }
        m_objDynamicResWorker->m_objDynamicRes->femurAxeses->SetVisibility(1);
        m_objDynamicResWorker->m_objDynamicRes->femurAxeses1->SetVisibility(1);
        //if (actorFemur_clip[0]) actorFemur_clip[0]->SetVisibility(0);
        //if (actorFemur_clip[1]) actorFemur_clip[1]->SetVisibility(0);

        for (int i = 0; i < 6; ++i) {
            customPlaneActor[i]->SetVisibility(0);
        }

        if (pos == "distal")
        {
            femur_part = "distal";

            customPlaneActor[0]->SetVisibility(1);
            customPlaneActor[1]->SetVisibility(1);

            renderer[0]->SetActiveCamera(cameraDistalFemur);
            renderer[1]->SetActiveCamera(cameraDistalFemurR2);

            interactor_tka[0]->SetInteractorStyle(customstyle[0]);  // Distal Femur style
            interactor_tka[0]->Initialize();
            interactor_tka[0]->Enable();

            interactor_tka[1]->SetInteractorStyle(customstyle[2]);  // Distal Femur style
            interactor_tka[1]->Initialize();
            interactor_tka[1]->Enable();

            if(m_qstrSelKnee == "R"){
                PlaceTextInRenderer(MedialActor_1, renderer[0], "L", true, -0.04, 0.02);
                PlaceTextInRenderer(MedialActor_2, renderer[1], "A", true, -0.04, 0.02);
                PlaceTextInRenderer(LateralActor_1, renderer[0], "M", false, -0.04, 0.06);
                PlaceTextInRenderer(LateralActor_2, renderer[1], "P", false, -0.04, 0.04);}
            else{
                PlaceTextInRenderer(MedialActor_1, renderer[0], "M", true, -0.04, 0.02);
                PlaceTextInRenderer(MedialActor_2, renderer[1], "A", true, -0.04, 0.02);
                PlaceTextInRenderer(LateralActor_1, renderer[0], "L", false, -0.04, 0.04);
                PlaceTextInRenderer(LateralActor_2, renderer[1], "P", false, -0.04, 0.02);
            }

            // ---------------- Distal Femur Camera ----------------
            cameraDistalFemur = vtkSmartPointer<vtkCamera>::New();
            cameraDistalFemur->SetPosition(0.0, 0.0, -1000.0);
            cameraDistalFemur->SetFocalPoint(30.0, 0.0, 0.0);
            cameraDistalFemur->SetViewUp(1.0, 0.0, 0.0);

            renderer[0]->SetActiveCamera(cameraDistalFemur);
            cameraDistalFemur->SetParallelProjection(true);
            cameraDistalFemur->SetParallelScale(105);
            cameraDistalFemur->Zoom(1.5);
            renderer[0]->ResetCameraClippingRange();

            // Save femur state
            vtkCamera* cam_df = renderer[0]->GetActiveCamera();
            cam_df->GetPosition(customstyle[0]->InitialPosition);
            cam_df->GetFocalPoint(customstyle[0]->InitialFocalPoint);
            cam_df->GetViewUp(customstyle[0]->viewUpDir);

            double clipRange_df[2];
            cam_df->GetClippingRange(clipRange_df);
            customstyle[0]->initialnearclip = clipRange_df[0];
            customstyle[0]->initialfarclip  = clipRange_df[1];

            customstyle[0]->initialzoom  = cam_df->GetViewAngle();
            customstyle[0]->initialScale = cam_df->GetParallelScale();
            customstyle[0]->initialRoll  = cam_df->GetRoll();
            customstyle[0]->useParallelProjection = cam_df->GetParallelProjection();



            // ---------------- Distal Femur Camera (Renderer 1) ----------------
            cameraDistalFemurR2 = vtkSmartPointer<vtkCamera>::New();
            cameraDistalFemurR2->SetPosition(0.0, 1000.0, 0.0);   // Above XY plane
            cameraDistalFemurR2->SetFocalPoint(20.0, 0.0, 0.0);    // Look at origin
            cameraDistalFemurR2->SetViewUp(1.0, 0.0, 0.0);        // Y is up

            renderer[1]->SetActiveCamera(cameraDistalFemurR2);
            cameraDistalFemurR2->SetParallelProjection(true);
            cameraDistalFemurR2->SetParallelScale(120);
            cameraDistalFemurR2->Zoom(2);
            renderer[1]->ResetCameraClippingRange();

            // Save femur R2 state
            vtkCamera* cam_df_r2 = renderer[1]->GetActiveCamera();
            cam_df_r2->GetPosition(customstyle[2]->InitialPosition);
            cam_df_r2->GetFocalPoint(customstyle[2]->InitialFocalPoint);
            cam_df_r2->GetViewUp(customstyle[2]->viewUpDir);

            double clipRange_df_r2[2];
            cam_df_r2->GetClippingRange(clipRange_df_r2);
            customstyle[2]->initialnearclip = clipRange_df_r2[0];
            customstyle[2]->initialfarclip  = clipRange_df_r2[1];

            customstyle[2]->initialzoom  = cam_df_r2->GetViewAngle();
            customstyle[2]->initialScale = cam_df_r2->GetParallelScale();
            customstyle[2]->initialRoll  = cam_df_r2->GetRoll();
            customstyle[2]->useParallelProjection = cam_df_r2->GetParallelProjection();

        }
        else {
            femur_part = "posterior";

            customPlaneActor[4]->SetVisibility(1);
            customPlaneActor[5]->SetVisibility(1);

            renderer[0]->SetActiveCamera(cameraPosteriorFemur);
            renderer[1]->SetActiveCamera(cameraPosteriorFemurR2);

            interactor_tka[0]->SetInteractorStyle(customstyle[4]);  // Posterior Femur style
            interactor_tka[0]->Initialize();
            interactor_tka[0]->Enable();

            interactor_tka[1]->SetInteractorStyle(customstyle[5]);  // Posterior Femur style
            interactor_tka[1]->Initialize();
            interactor_tka[1]->Enable();

            if(m_qstrSelKnee == "R"){
                PlaceTextInRenderer(MedialActor_1, renderer[0], "M", true, -0.04, 0.02);
                PlaceTextInRenderer(MedialActor_2, renderer[1], "S", true, -0.04, 0.02);
                PlaceTextInRenderer(LateralActor_1, renderer[0], "L", false, -0.04, 0.06);
                PlaceTextInRenderer(LateralActor_2, renderer[1], "I", false, -0.04, 0.04);}
            else{
                PlaceTextInRenderer(MedialActor_1, renderer[0], "L", true, -0.04, 0.02);
                PlaceTextInRenderer(MedialActor_2, renderer[1], "I", true, -0.04, 0.02);
                PlaceTextInRenderer(LateralActor_1, renderer[0], "M", false, -0.04, 0.04);
                PlaceTextInRenderer(LateralActor_2, renderer[1], "S", false, -0.04, 0.02);
            }

            //---------------- Posterior Femur Camera ----------------
            cameraPosteriorFemur = vtkSmartPointer<vtkCamera>::New();
            cameraPosteriorFemur->SetPosition(-1000.0, 0.0, 0.0);
            cameraPosteriorFemur->SetFocalPoint(0.0, 0.0, 0.0);
            cameraPosteriorFemur->SetViewUp(0.0, 0.0, -1.0);

            renderer[0]->SetActiveCamera(cameraPosteriorFemur);
            cameraPosteriorFemur->SetParallelProjection(true);
            cameraPosteriorFemur->SetParallelScale(105);
            cameraPosteriorFemur->Zoom(2);
            renderer[0]->ResetCameraClippingRange();

            vtkCamera* cam_pf = renderer[0]->GetActiveCamera();
            cam_pf->GetPosition(customstyle[4]->InitialPosition);
            cam_pf->GetFocalPoint(customstyle[4]->InitialFocalPoint);
            cam_pf->GetViewUp(customstyle[4]->viewUpDir);

            double clipRange_pf[2];
            cam_pf->GetClippingRange(clipRange_pf);
            customstyle[4]->initialnearclip = clipRange_pf[0];
            customstyle[4]->initialfarclip  = clipRange_pf[1];

            customstyle[4]->initialzoom  = cam_pf->GetViewAngle();
            customstyle[4]->initialScale = cam_pf->GetParallelScale();
            customstyle[4]->initialRoll  = cam_pf->GetRoll();
            customstyle[4]->useParallelProjection = cam_pf->GetParallelProjection();

            //---------------- Posterior Femur Camera (Renderer 1) ----------------
            cameraPosteriorFemurR2 = vtkSmartPointer<vtkCamera>::New();
            cameraPosteriorFemurR2->SetPosition(0.0, -1000.0, 0.0);
            cameraPosteriorFemurR2->SetFocalPoint(20.0, 0.0, 0.0);
            cameraPosteriorFemurR2->SetViewUp(0.0, 0.0, -1.0);

            renderer[1]->SetActiveCamera(cameraPosteriorFemurR2);
            cameraPosteriorFemurR2->SetParallelProjection(true);
            cameraPosteriorFemurR2->SetParallelScale(105);
            cameraPosteriorFemurR2->Zoom(2.2);
            renderer[1]->ResetCameraClippingRange();

            vtkCamera* cam_pf_r2 = renderer[1]->GetActiveCamera();
            cam_pf_r2->GetPosition(customstyle[5]->InitialPosition);
            cam_pf_r2->GetFocalPoint(customstyle[5]->InitialFocalPoint);
            cam_pf_r2->GetViewUp(customstyle[5]->viewUpDir);

            double clipRange_pf_r2[2];
            cam_pf_r2->GetClippingRange(clipRange_pf_r2);
            customstyle[5]->initialnearclip = clipRange_pf_r2[0];
            customstyle[5]->initialfarclip  = clipRange_pf_r2[1];

            customstyle[5]->initialzoom  = cam_pf_r2->GetViewAngle();
            customstyle[5]->initialScale = cam_pf_r2->GetParallelScale();
            customstyle[5]->initialRoll  = cam_pf_r2->GetRoll();
            customstyle[5]->useParallelProjection = cam_pf_r2->GetParallelProjection();

        }
    }

    stlActor->VisibilityOff();
    devot_actor->VisibilityOn();
    stlActor2->VisibilityOff();
    devot_actor2->VisibilityOn();

    stlActor3->VisibilityOff();
    devot_actor3->VisibilityOff();
    stlActor4->VisibilityOff();
    devot_actor4->VisibilityOff();

    qDebug() << "end of showFemur";
}

void ResectionVisualization::showTibia()
{
    SPDLOG_INFO("showTibia in resection");
    anatomy = "tibia";

    emit signalDisconTibia();
    //emit signalForReconTibia();
    emit signalResInstruction(anatomy, isBalancingDone, 0, 0);
    if(m_tkaReaderFemur->GetOutput()->GetNumberOfPoints() !=0) {
        actorFemur[0]->SetVisibility(0);
        actorFemur[1]->SetVisibility(0);
        m_objDynamicResWorker->m_objDynamicRes->femurAxeses->SetVisibility(0);
        m_objDynamicResWorker->m_objDynamicRes->femurAxeses1->SetVisibility(0);
        if (actorFemur_clip[0]) actorFemur_clip[0]->SetVisibility(0);
        if (actorFemur_clip[1]) actorFemur_clip[1]->SetVisibility(0);

    }
    if(m_tkaReaderTibia->GetOutput()->GetNumberOfPoints() !=0) {
        if(!tibiaCutDone){
            actorTibia[0]->SetVisibility(1);
            actorTibia[1]->SetVisibility(1);
        } else {
            if (actorTibia_clip[0]) actorTibia_clip[0]->SetVisibility(1);
            if (actorTibia_clip[1]) actorTibia_clip[1]->SetVisibility(1);
        }
        m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses->SetVisibility(1);
        m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses1->SetVisibility(1);
        //if (actorTibia_clip[0]) actorTibia_clip[0]->SetVisibility(0);
        //if (actorTibia_clip[1]) actorTibia_clip[1]->SetVisibility(0);

        for (int i = 0; i < 6; ++i) {
            customPlaneActor[i]->SetVisibility(0);
        }

        customPlaneActor[2]->SetVisibility(1);
        customPlaneActor[3]->SetVisibility(1);


        renderer[0]->SetActiveCamera(cameraProximalTibia);
        renderer[1]->SetActiveCamera(cameraProximalTibiaR2);


        interactor_tka[0]->SetInteractorStyle(customstyle[1]);
        interactor_tka[0]->Initialize();
        interactor_tka[0]->Enable();

        interactor_tka[1]->SetInteractorStyle(customstyle[3]);
        interactor_tka[1]->Initialize();
        interactor_tka[1]->Enable();
    }

    if(m_qstrSelKnee == "R"){
        PlaceTextInRenderer(MedialActor_1, renderer[0], "L", true, -0.04, 0.02);
        PlaceTextInRenderer(MedialActor_2, renderer[1], "A", true, -0.04, 0.02);
        PlaceTextInRenderer(LateralActor_1, renderer[0], "M", false, -0.04, 0.06);
        PlaceTextInRenderer(LateralActor_2, renderer[1], "P", false, -0.04, 0.04);}
    else{
        PlaceTextInRenderer(MedialActor_1, renderer[0], "M", true, -0.04, 0.02);
        PlaceTextInRenderer(MedialActor_2, renderer[1], "A", true, -0.04, 0.02);
        PlaceTextInRenderer(LateralActor_1, renderer[0], "L", false, -0.04, 0.04);
        PlaceTextInRenderer(LateralActor_2, renderer[1], "P", false, -0.04, 0.02);
    }

    // ---------------- Proximal Tibia Camera ----------------
    cameraProximalTibia = vtkSmartPointer<vtkCamera>::New();
    cameraProximalTibia->SetPosition(0.0, 0.0, -1000.0);
    cameraProximalTibia->SetFocalPoint(30.0, 0.0, 0.0);
    cameraProximalTibia->SetViewUp(-1.0, 0.0, 0.0);

    renderer[0]->SetActiveCamera(cameraProximalTibia);
    cameraProximalTibia->SetParallelProjection(true);
    cameraProximalTibia->SetParallelScale(120);
    cameraProximalTibia->Zoom(1.5);
    renderer[0]->ResetCameraClippingRange();

    // Save tibia state
    vtkCamera* cam_pt = renderer[0]->GetActiveCamera();
    cam_pt->GetPosition(customstyle[1]->InitialPosition);
    cam_pt->GetFocalPoint(customstyle[1]->InitialFocalPoint);
    cam_pt->GetViewUp(customstyle[1]->viewUpDir);

    double clipRange_pt[2];
    cam_pt->GetClippingRange(clipRange_pt);
    customstyle[1]->initialnearclip = clipRange_pt[0];
    customstyle[1]->initialfarclip  = clipRange_pt[1];

    customstyle[1]->initialzoom  = cam_pt->GetViewAngle();
    customstyle[1]->initialScale = cam_pt->GetParallelScale();
    customstyle[1]->initialRoll  = cam_pt->GetRoll();
    customstyle[1]->useParallelProjection = cam_pt->GetParallelProjection();



    cameraProximalTibiaR2 = vtkSmartPointer<vtkCamera>::New();
    cameraProximalTibiaR2->SetPosition(0.0, -1000.0, 0.0); // Below XY plane
    cameraProximalTibiaR2->SetFocalPoint(20.0, 0.0, 0.0);
    cameraProximalTibiaR2->SetViewUp(-1.0, 0.0, 0.0);

    renderer[1]->SetActiveCamera(cameraProximalTibiaR2);
    cameraProximalTibiaR2->SetParallelProjection(true);
    cameraProximalTibiaR2->SetParallelScale(120);
    cameraProximalTibiaR2->Zoom(2);
    renderer[1]->ResetCameraClippingRange();

    vtkCamera* cam_pt_r2 = renderer[1]->GetActiveCamera();
    cam_pt_r2->GetPosition(customstyle[3]->InitialPosition);
    cam_pt_r2->GetFocalPoint(customstyle[3]->InitialFocalPoint);
    cam_pt_r2->GetViewUp(customstyle[3]->viewUpDir);

    double clipRange_pt_r2[2];
    cam_pt_r2->GetClippingRange(clipRange_pt_r2);
    customstyle[3]->initialnearclip = clipRange_pt_r2[0];
    customstyle[3]->initialfarclip  = clipRange_pt_r2[1];

    customstyle[3]->initialzoom  = cam_pt_r2->GetViewAngle();
    customstyle[3]->initialScale = cam_pt_r2->GetParallelScale();
    customstyle[3]->initialRoll  = cam_pt_r2->GetRoll();
    customstyle[3]->useParallelProjection = cam_pt_r2->GetParallelProjection();



    //       cameraProximalTibiaR2->SetPosition(0.0, -1000.0, 0.0); // Below XY plane
    //          cameraProximalTibiaR2->SetFocalPoint(20.0, 0.0, 0.0);
    //          cameraProximalTibiaR2->SetViewUp(-1.0, 0.0, 0.0);

    //          renderer[1]->SetActiveCamera(cameraProximalTibiaR2);
    //          cameraProximalTibiaR2->SetParallelProjection(true);
    //          cameraProximalTibiaR2->SetParallelScale(120);
    //          cameraProximalTibiaR2->Zoom(2);
    //          renderer[1]->ResetCameraClippingRange();





    stlActor->VisibilityOff();
    devot_actor->VisibilityOff();
    stlActor2->VisibilityOff();
    devot_actor2->VisibilityOff();

    stlActor3->VisibilityOff();
    devot_actor3->VisibilityOn();
    stlActor4->VisibilityOff();
    devot_actor4->VisibilityOn();
}

void ResectionVisualization::slotToolOrientFemur(Eigen::Matrix4d tf_femur, Eigen::Vector4d point)
{
    SPDLOG_INFO("slotToolOrientFemur in resection");

    emit sendfemurcheck(point);

    tf_femur = trasnformationmatrix_point_femur * tf_femur;
    t_stlImg = tf_femur * alignSTLtool;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, t_stlImg(i, j));
        }
    }

    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(newVtkMatrix);

    stlActor->SetUserTransform(transformMatstlinRef);
    stlActor2->SetUserTransform(transformMatstlinRef);

    renderer[0]->AddActor(stlActor);
    renderer[1]->AddActor(stlActor2);

    vtkMatrix4x4* matrix = stlActor->GetMatrix();

    double position[3] = {
        matrix->GetElement(0, 3),  // X position
        matrix->GetElement(1, 3),  // Y position
        matrix->GetElement(2, 3)   // Z position
    };

    QVector3D coord;
    coord[0] = position[0];
    coord[1] = position[1];
    coord[2] = position[2];
    //showCrossSection(coord);

    emit femurToolPositionComputed(coord);
}

void ResectionVisualization::slotToolOrientTibia(Eigen::Matrix4d tf_tibia, Eigen::Vector4d point)
{
    SPDLOG_INFO("slotToolOrientTibia in resection");

    emit sendtibiacheck(point);


    tf_tibia = trasnformationmatrix_point_tibia * tf_tibia;
    t_stlImg2 = tf_tibia * alignSTLtool2;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, t_stlImg2(i, j));
        }
    }

    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(newVtkMatrix);

    stlActor3->SetUserTransform(transformMatstlinRef);
    stlActor4->SetUserTransform(transformMatstlinRef);

    renderer[0]->AddActor(stlActor3);
    renderer[1]->AddActor(stlActor4);

    vtkMatrix4x4* matrix = stlActor3->GetMatrix();

    double position[3] = {
        matrix->GetElement(0, 3),  // X position
        matrix->GetElement(1, 3),  // Y position
        matrix->GetElement(2, 3)   // Z position
    };

    QVector3D coord;
    coord[0] = position[0];
    coord[1] = position[1];
    coord[2] = position[2];
    //showCrossSection(coord);

    emit tibiaToolPositionComputed(coord);
}

void ResectionVisualization::generatePlanes(const Eigen::Vector3d &distalFemurOrigin, const Eigen::Vector3d &distalFemurPoint1, const Eigen::Vector3d &distalFemurPoint2, const Eigen::Vector3d &proximalTibiaOrigin, const Eigen::Vector3d &proximalTibiaPoint1, const Eigen::Vector3d &proximalTibiaPoint2, const Eigen::Vector3d &posteriorFemurOrigin, const Eigen::Vector3d &posteriorFemurPoint1, const Eigen::Vector3d &posteriorFemurPoint2)
{
    SPDLOG_INFO("generatePlanes in resection");
    qDebug()<<"generate planes resection";

    m_objDynamicResWorker->m_objDynamicRes->generateResectionPlanes(distalFemurOrigin, distalFemurPoint1, distalFemurPoint2,
                                                                    proximalTibiaOrigin, proximalTibiaPoint1, proximalTibiaPoint2,
                                                                    posteriorFemurOrigin, posteriorFemurPoint1, posteriorFemurPoint2);  // Store values for later clipping


    //    //distal femur plane generation
    auto customPlaneFilterDistalFemur = createExtrudedPlane(distalFemurOrigin, distalFemurPoint1, distalFemurPoint2);

    customPlaneMapper[0]->SetInputConnection(customPlaneFilterDistalFemur->GetOutputPort());

    customPlaneActor[0]->SetMapper(customPlaneMapper[0]);
    customPlaneActor[0]->GetProperty()->SetColor(1.0, 0.0, 0.0);
    customPlaneActor[0]->GetProperty()->SetOpacity(0.6);

    renderer[0]->AddActor(customPlaneActor[0]);

    customPlaneMapper[1]->SetInputConnection(customPlaneFilterDistalFemur->GetOutputPort());

    customPlaneActor[1]->SetMapper(customPlaneMapper[1]);
    customPlaneActor[1]->GetProperty()->SetColor(1.0, 0.0, 0.0);
    customPlaneActor[1]->GetProperty()->SetOpacity(0.6);

    renderer[1]->AddActor(customPlaneActor[1]);

    //proximal tibia plane generation
    auto customPlaneFilterTibia = createExtrudedPlane(proximalTibiaOrigin, proximalTibiaPoint1, proximalTibiaPoint2);

    customPlaneMapper[2]->SetInputConnection(customPlaneFilterTibia->GetOutputPort());

    customPlaneActor[2]->SetMapper(customPlaneMapper[2]);
    customPlaneActor[2]->GetProperty()->SetColor(1.0, 0.0, 0.0);
    customPlaneActor[2]->GetProperty()->SetOpacity(0.6);

    renderer[0]->AddActor(customPlaneActor[2]);

    customPlaneMapper[3]->SetInputConnection(customPlaneFilterTibia->GetOutputPort());

    customPlaneActor[3]->SetMapper(customPlaneMapper[3]);
    customPlaneActor[3]->GetProperty()->SetColor(1.0, 0.0, 0.0);
    customPlaneActor[3]->GetProperty()->SetOpacity(0.6);

    renderer[1]->AddActor(customPlaneActor[3]);

    //posterior femur plane generation
    auto customPlaneFilterPosteriorFemur = createExtrudedPlane(posteriorFemurOrigin, posteriorFemurPoint1, posteriorFemurPoint2);

    customPlaneMapper[4]->SetInputConnection(customPlaneFilterPosteriorFemur->GetOutputPort());

    customPlaneActor[4]->SetMapper(customPlaneMapper[4]);
    customPlaneActor[4]->GetProperty()->SetColor(1.0, 0.0, 0.0);
    customPlaneActor[4]->GetProperty()->SetOpacity(0.6);

    renderer[0]->AddActor(customPlaneActor[4]);

    customPlaneMapper[5]->SetInputConnection(customPlaneFilterPosteriorFemur->GetOutputPort());

    customPlaneActor[5]->SetMapper(customPlaneMapper[5]);
    customPlaneActor[5]->GetProperty()->SetColor(1.0, 0.0, 0.0);
    customPlaneActor[5]->GetProperty()->SetOpacity(0.6);

    renderer[1]->AddActor(customPlaneActor[5]);

}

void ResectionVisualization::slotPatchPolydata(QString A, vtkPolyData *P)
{
    qDebug()<<" obtained patch in resection "<<P->GetNumberOfPoints();
    if(A == "Femur"){
        patchPolydataFemur->Initialize();
        patchPolydataFemur->DeepCopy(P);
    }
    else {
        patchPolydataTibia->Initialize();
        patchPolydataTibia->DeepCopy(P);
    }
}

void ResectionVisualization::displayPlaneStatus(bool status)
{
    //    qDebug() << "displayPlaneStatus";
    SPDLOG_INFO("displayPlaneStatus in resection");
    if(anatomy == "femur") {
        if(femur_part == "distal") {
            emit signalResInstruction(anatomy, 0, 0, status);
        }
        else if(femur_part == "posterior") {
            emit signalResInstruction(anatomy, 0, 0, status);
        }
    }
    else if (anatomy == "tibia") {
        emit signalResInstruction(anatomy, 0, 0, status);
    }
}


vtkSmartPointer<vtkMatrix4x4> ResectionVisualization::FixPlaneOnAxis(int item, vtkMatrix4x4 *matrix)
{
    if(item == 0){
//        matrix->SetElement(0, 3, 0.0); // X translation
        matrix->SetElement(1, 3, 0.0); // Y translation
        matrix->SetElement(2, 3, 0.0); // Z translation
    }
    else if (item == 2) {
//        matrix->SetElement(0, 3, 0.0); // X translation
        matrix->SetElement(1, 3, 0.0); // Y translation
        matrix->SetElement(2, 3, 0.0); // Z translation
    }
    else if (item == 4) {
        matrix->SetElement(0, 3, 0.0); // X translation
        matrix->SetElement(1, 3, 0.0); // Y translation
//        matrix->SetElement(2, 3, 0.0); // Z translation
    }
    return matrix;
}


void ResectionVisualization::slotDivotFemur(Eigen::Vector4d point, Eigen::Matrix4d divotMatrix)
{
    SPDLOG_INFO("slotDivotFemur in resection");

    //    stlActor->VisibilityOff();
    devot_actor->VisibilityOn();
    //    stlActor2->VisibilityOff();
    devot_actor2->VisibilityOn();

    //    stlActor3->VisibilityOff();
    devot_actor3->VisibilityOff();
    //    stlActor4->VisibilityOff();
    devot_actor4->VisibilityOff();

    divotMatrix(1, 3) += m_posGap;/// adding posterior gap to translation z component

    divotMatrix = trasnformationmatrix_point_femur * divotMatrix;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, divotMatrix(i, j));
        }
    }


    vtkSmartPointer<vtkMatrix4x4> FixedMatrix = FixPlaneOnAxis(bonetype,newVtkMatrix);


    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(FixedMatrix);

    devot_actor->SetUserTransform(transformMatstlinRef);
    devot_actor2->SetUserTransform(transformMatstlinRef);

    if(m_tkaReaderFemur->GetOutput()->GetNumberOfPoints() !=0)
    {
        if(femur_part == "distal"){
            vtkSmartPointer<vtkPlaneSource> distalPlaneT = m_objDynamicResWorker->m_objDynamicRes->generateTransformedPlane(FixedMatrix);
            m_distalFemurOrigin << distalPlaneT->GetOrigin()[0], distalPlaneT->GetOrigin()[1], distalPlaneT->GetOrigin()[2];
            m_distalFemurPoint1 << distalPlaneT->GetPoint1()[0], distalPlaneT->GetPoint1()[1], distalPlaneT->GetPoint1()[2];
            m_distalFemurPoint2 << distalPlaneT->GetPoint2()[0], distalPlaneT->GetPoint2()[1], distalPlaneT->GetPoint2()[2];
            m_objDynamicResWorker->m_objDynamicRes->CalculateDistalFemurResDepth(transformMatstlinRef, isBalancingDone);
        }
        else if (femur_part == "posterior"){
            vtkSmartPointer<vtkPlaneSource> posteriorPlaneT = m_objDynamicResWorker->m_objDynamicRes->generateTransformedPlane(FixedMatrix);
            m_posteriorFemurOrigin << posteriorPlaneT->GetOrigin()[0], posteriorPlaneT->GetOrigin()[1], posteriorPlaneT->GetOrigin()[2];
            m_posteriorFemurPoint1 << posteriorPlaneT->GetPoint1()[0], posteriorPlaneT->GetPoint1()[1], posteriorPlaneT->GetPoint1()[2];
            m_posteriorFemurPoint2 << posteriorPlaneT->GetPoint2()[0], posteriorPlaneT->GetPoint2()[1], posteriorPlaneT->GetPoint2()[2];
            m_objDynamicResWorker->m_objDynamicRes->CalculatePosteriorFemurResDepth(transformMatstlinRef, isBalancingDone);
        }
    }

    renderer[0]->AddActor(devot_actor);
    renderer[1]->AddActor(devot_actor2);
}

void ResectionVisualization::slotDivotTibia(Eigen::Vector4d point, Eigen::Matrix4d divotMatrix)
{
    SPDLOG_INFO("slotDivotTibia in resection");

    //    stlActor->VisibilityOff();
    devot_actor->VisibilityOff();
    //    stlActor2->VisibilityOff();
    devot_actor2->VisibilityOff();

    //    stlActor3->VisibilityOff();
    devot_actor3->VisibilityOn();
    //    stlActor4->VisibilityOff();
    devot_actor4->VisibilityOn();

    divotMatrix = trasnformationmatrix_point_tibia * divotMatrix;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, divotMatrix(i, j));
        }
    }

    vtkSmartPointer<vtkMatrix4x4> FixedMatrix = FixPlaneOnAxis(bonetype,newVtkMatrix);

    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(FixedMatrix);

    devot_actor3->SetUserTransform(transformMatstlinRef);
    devot_actor4->SetUserTransform(transformMatstlinRef);

    if(m_tkaReaderTibia->GetOutput()->GetNumberOfPoints() !=0) {
        vtkSmartPointer<vtkPlaneSource> tibiaPlaneT = m_objDynamicResWorker->m_objDynamicRes->generateTransformedPlane(FixedMatrix);
        m_proximalTibiaOrigin << tibiaPlaneT->GetOrigin()[0], tibiaPlaneT->GetOrigin()[1], tibiaPlaneT->GetOrigin()[2];
        m_proximalTibiaPoint1 << tibiaPlaneT->GetPoint1()[0], tibiaPlaneT->GetPoint1()[1], tibiaPlaneT->GetPoint1()[2];
        m_proximalTibiaPoint2 << tibiaPlaneT->GetPoint2()[0], tibiaPlaneT->GetPoint2()[1], tibiaPlaneT->GetPoint2()[2];
        m_objDynamicResWorker->m_objDynamicRes->CalculateTibiaResDepth(transformMatstlinRef, isBalancingDone);
    }

    renderer[0]->AddActor(devot_actor3);
    renderer[1]->AddActor(devot_actor4);

}

vtkSmartPointer<vtkPolyData> ResectionVisualization::LoadSTL(const std::string& filename) {
    SPDLOG_INFO("LoadSTL in resection");
    vtkSmartPointer<vtkSTLReader> reader = vtkSmartPointer<vtkSTLReader>::New();
    reader->SetFileName(filename.c_str());
    reader->Update();
    return reader->GetOutput();
}

void ResectionVisualization::slotpatientfirsttime(bool firsttime)
{
    SPDLOG_INFO("slotpatientfirsttime");
    m_patientfirsttime = firsttime;
}

void ResectionVisualization::slotimagelessreg(bool firsttime)
{
    SPDLOG_INFO("slotimagelessreg");
    imagelessregdone = firsttime;
}

void ResectionVisualization::slotImagelessSTLpathFemur(QString a)
{
    SPDLOG_INFO("slotImagelessSTLpathFemur");
    m_tkaReaderFemur->SetFileName("");
    m_tkaReaderFemur->Update();

    m_direc_femur = a;
}

void ResectionVisualization::slotImagelessSTLpathTibia(QString a)
{
    SPDLOG_INFO("slotImagelessSTLpathTibia");
    m_tkaReaderTibia->SetFileName("");
    m_tkaReaderTibia->Update();

    m_direc_tibia = a;
}

void ResectionVisualization::slotItem(int i)
{
    qDebug()<<" set camera "<<i;

    bonetype = i;
    m_objDynamicResWorker->m_objDynamicRes->stopRMSELoop();
    if(i == 0){
        m_posGap = 0.0;

        qDebug()<<" selected distal Femur "<<m_objDynamicResWorker->m_objDynamicRes->f_latEpicondT.data()[0]<<m_objDynamicResWorker->m_objDynamicRes->f_latEpicondT.data()[1]
               <<m_objDynamicResWorker->m_objDynamicRes->f_latEpicondT.data()[2];

        if(m_tkaReaderFemur->GetOutput()->GetNumberOfPoints() !=0) {
            if(!femurCutDone){
                m_surfaceGlyphActorF->SetVisibility(true);
                m_surfaceGlyphActorF1->SetVisibility(true);
            } else {
                m_surfaceGlyphActorF_clip->SetVisibility(true);
                m_surfaceGlyphActorF1_clip->SetVisibility(true);
            }
        }
        if(m_tkaReaderTibia->GetOutput()->GetNumberOfPoints() !=0) {
            m_surfaceGlyphActorT->SetVisibility(false);
            m_surfaceGlyphActorT1->SetVisibility(false);
            m_surfaceGlyphActorT_clip->SetVisibility(false);
            m_surfaceGlyphActorT1_clip->SetVisibility(false);
        }
    }

    else if (i == 2) {
        qDebug()<<" selected Tibia ";
        m_posGap = 0.0;

        if(m_tkaReaderFemur->GetOutput()->GetNumberOfPoints() !=0) {
            m_surfaceGlyphActorF->SetVisibility(false);
            m_surfaceGlyphActorF1->SetVisibility(false);
            m_surfaceGlyphActorF_clip->SetVisibility(false);
            m_surfaceGlyphActorF1_clip->SetVisibility(false);
        }
        if(m_tkaReaderTibia->GetOutput()->GetNumberOfPoints() !=0) {
            if(!tibiaCutDone){
                m_surfaceGlyphActorT->SetVisibility(true);
                m_surfaceGlyphActorT1->SetVisibility(true);
            } else {
                m_surfaceGlyphActorT_clip->SetVisibility(true);
                m_surfaceGlyphActorT1_clip->SetVisibility(true);
            }
        }
    }

    else if (i == 4) {
        qDebug()<<" selected posterior Femur ";

        if(m_tkaReaderFemur->GetOutput()->GetNumberOfPoints() !=0) {
            if(!femurCutDone){
                m_surfaceGlyphActorF->SetVisibility(true);
                m_surfaceGlyphActorF1->SetVisibility(true);
            } else {
                m_surfaceGlyphActorF_clip->SetVisibility(true);
                m_surfaceGlyphActorF1_clip->SetVisibility(true);
            }
        }
        if(m_tkaReaderTibia->GetOutput()->GetNumberOfPoints() !=0) {
            m_surfaceGlyphActorT->SetVisibility(false);
            m_surfaceGlyphActorT1->SetVisibility(false);
            m_surfaceGlyphActorT_clip->SetVisibility(false);
            m_surfaceGlyphActorT1_clip->SetVisibility(false);
        }

    }
}


void ResectionVisualization::slotImageBasedSTLPath(QString fem, QString tib)
{
    SPDLOG_INFO("slotImageBasedSTLPath");
    m_tkaReaderTibia->SetFileName("");
    m_tkaReaderTibia->Update();
    m_tkaReaderFemur->SetFileName("");
    m_tkaReaderFemur->Update();
    m_direc_femur = fem;
    m_direc_tibia = tib;
}



void ResectionVisualization::clipBoneModelFemur(const Eigen::Vector3d& origin,
                                                const Eigen::Vector3d& point1,
                                                const Eigen::Vector3d& point2,
                                                const std::string& planeName)
{
    actorTibia[0]->SetVisibility(0);
    actorTibia[1]->SetVisibility(0);
    actorFemur[0]->SetVisibility(0);
    actorFemur[1]->SetVisibility(0);
    m_surfaceGlyphActorF->SetVisibility(0);
    m_surfaceGlyphActorF1->SetVisibility(0);
    m_surfaceGlyphActorT->SetVisibility(0);
    m_surfaceGlyphActorT1->SetVisibility(0);

    renderer[0]->RemoveActor(actorFemur_clip[0]);
    renderer[1]->RemoveActor(actorFemur_clip[1]);
    actorFemur_clip[0] = nullptr;
    actorFemur_clip[1] = nullptr;

    renderer[0]->RemoveActor(m_surfaceGlyphActorF_clip);
    renderer[1]->RemoveActor(m_surfaceGlyphActorF1_clip);
    m_surfaceGlyphActorF_clip = nullptr;
    m_surfaceGlyphActorF1_clip = nullptr;

    // Step 2: Compute resection plane
    Eigen::Vector3d v1 = point1 - origin;
    Eigen::Vector3d v2 = point2 - origin;
    Eigen::Vector3d normal = v1.cross(v2).normalized();

    if(planeName == "distal"){
        workingFemurPolyData->ShallowCopy(originalFemurPolyData);
        workingFemurPatchPolyData->ShallowCopy(patchPolydataFemur);
        if(normal.x()>0){
            normal.x() = -normal.x();
            normal.y() = -normal.y();
            normal.z() = -normal.z();
        }
    }else if(planeName == "posterior"){
        workingFemurPolyData->ShallowCopy(distalCutDoneFemurPolyData);
        workingFemurPatchPolyData->ShallowCopy(distalCutDoneFemurPatchPolyData);
        if(normal.z()<0){
            normal.x() = -normal.x();
            normal.y() = -normal.y();
            normal.z() = -normal.z();
        }
    }

    auto clipPlane = vtkSmartPointer<vtkPlane>::New();
    clipPlane->SetOrigin(origin.x(), origin.y(), origin.z());
    clipPlane->SetNormal(normal.x(), normal.y(), normal.z());


    auto clipper = vtkSmartPointer<vtkClipPolyData>::New();
    clipper->SetInputData(workingFemurPolyData);
    clipper->SetClipFunction(clipPlane);
    clipper->InsideOutOn(); // Keep inside of plane
    clipper->Update();

    vtkSmartPointer<vtkPolyData> clippedOutput = clipper->GetOutput();

    vtkSmartPointer<vtkPoints> clippedPoints = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkCellArray> verts = vtkSmartPointer<vtkCellArray>::New();

    for (vtkIdType i = 0; i < workingFemurPatchPolyData->GetNumberOfPoints(); i++) {
        double p[3];
        workingFemurPatchPolyData->GetPoint(i, p);

        double dist = clipPlane->EvaluateFunction(p);

        // keep points with dist >= 0 (inside the plane side)
        if (dist < 0.0) {
            vtkIdType id = clippedPoints->InsertNextPoint(p);
            verts->InsertNextCell(1);
            verts->InsertCellPoint(id);
        }
    }

    vtkSmartPointer<vtkPolyData> clippedPatchOutput = vtkSmartPointer<vtkPolyData>::New();
    clippedPatchOutput->SetPoints(clippedPoints);
    clippedPatchOutput->SetVerts(verts);


    if (planeName == "posterior") {
        double bounds[6];
        clippedOutput->GetBounds(bounds);
        double cutoffZ = bounds[5] - 100.0;  // 100mm below top

        auto headPlane = vtkSmartPointer<vtkPlane>::New();
        headPlane->SetOrigin(0.0, 0.0, cutoffZ);
        headPlane->SetNormal(0.0, 0.0, 1.0);

        auto headClipper = vtkSmartPointer<vtkClipPolyData>::New();
        headClipper->SetInputData(clippedOutput);
        headClipper->SetClipFunction(headPlane);
        headClipper->InsideOutOff(); // Keep the head
        headClipper->Update();

        vtkSmartPointer<vtkPolyData> headPart = headClipper->GetOutput();

        // Append the head to the clipped femur
        auto append = vtkSmartPointer<vtkAppendPolyData>::New();
        append->AddInputData(clippedOutput); // main body
        append->AddInputData(headPart);      // just head part
        append->Update();

        clippedOutput = append->GetOutput(); // new result with head re-added
    }

    // Step 5: Fill holes if any
    auto fillHoles = vtkSmartPointer<vtkFillHolesFilter>::New();
    fillHoles->SetInputData(clippedOutput);
    fillHoles->SetHoleSize(1000.0);
    fillHoles->Update();


    // Step 6: Update working model
    if (!clippedOutput->GetNumberOfPoints() == 0) {
        workingFemurPolyData = vtkSmartPointer<vtkPolyData>::New();
        workingFemurPolyData->ShallowCopy(fillHoles->GetOutput());
    }

    vtkSmartPointer<vtkPolyData> clippedPatchFem = vtkSmartPointer<vtkPolyData>::New();
    clippedPatchFem->ShallowCopy(clippedPatchOutput);
    workingFemurPatchPolyData->ShallowCopy(clippedPatchOutput);

    if(planeName == "distal"){
        distalCutDoneFemurPolyData->ShallowCopy(workingFemurPolyData);
        distalCutDoneFemurPatchPolyData->ShallowCopy(workingFemurPatchPolyData);
    }

    // Step 7: Update visual actors
    auto mapper0 = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper0->SetInputData(workingFemurPolyData);
    actorFemur_clip[0] = vtkSmartPointer<vtkActor>::New();
    actorFemur_clip[0]->SetMapper(mapper0);
    actorFemur_clip[0]->GetProperty()->SetColor(1.0, 1.0, 1.0);
    actorFemur_clip[0]->GetProperty()->SetOpacity(0.5);

    auto mapper1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper1->SetInputData(workingFemurPolyData);
    actorFemur_clip[1] = vtkSmartPointer<vtkActor>::New();
    actorFemur_clip[1]->SetMapper(mapper1);
    actorFemur_clip[1]->GetProperty()->SetColor(1.0, 1.0, 1.0);
    actorFemur_clip[1]->GetProperty()->SetOpacity(0.5);


    auto mapperPatch0 = vtkSmartPointer<vtkGlyph3DMapper>::New();
    mapperPatch0->SetInputData(clippedPatchFem);
    mapperPatch0->SetSourceConnection(m_sphereSourcePatch->GetOutputPort());
    mapperPatch0->ScalarVisibilityOff();
    m_surfaceGlyphActorF_clip = vtkSmartPointer<vtkActor>::New();
    m_surfaceGlyphActorF_clip->SetMapper(mapperPatch0);
    m_surfaceGlyphActorF_clip->GetProperty()->SetColor(0.0, 1.0, 1.0);  // cyan

    auto mapperPatch1 = vtkSmartPointer<vtkGlyph3DMapper>::New();
    mapperPatch1->SetInputData(clippedPatchFem);
    mapperPatch1->SetSourceConnection(m_sphereSourcePatch->GetOutputPort());
    mapperPatch1->ScalarVisibilityOff();
    m_surfaceGlyphActorF1_clip = vtkSmartPointer<vtkActor>::New();
    m_surfaceGlyphActorF1_clip->SetMapper(mapperPatch1);
    m_surfaceGlyphActorF1_clip->GetProperty()->SetColor(0.0, 1.0, 1.0);  // cyan

    renderer[0]->AddActor(actorFemur_clip[0]);
    renderer[0]->AddActor(customPlaneActor[0]);
    renderer[0]->AddActor(customPlaneActor[4]);
    renderer[0]->AddActor(m_surfaceGlyphActorF_clip);

    renderer[1]->AddActor(actorFemur_clip[1]);
    renderer[1]->AddActor(customPlaneActor[1]);
    renderer[1]->AddActor(customPlaneActor[5]);
    renderer[1]->AddActor(m_surfaceGlyphActorF1_clip);

    vtkSmartPointer<vtkAppendPolyData> appendFilter =vtkSmartPointer<vtkAppendPolyData>::New();

    appendFilter->AddInputData(fillHoles->GetOutput());
    appendFilter->AddInputData(clippedPatchOutput);
    appendFilter->Update();

    vtkSmartPointer<vtkPolyData> result = appendFilter->GetOutput();

    femurCutDone = true;
    // ---------------- Renderer 0 (Anterior / Distal Femur) ----------------
    vtkCamera* cam = renderer[0]->GetActiveCamera();

    // 1. Camera view normal
    double viewNormal[3];
    cam->GetViewPlaneNormal(viewNormal);
    Eigen::Vector3d viewDir(viewNormal[0], viewNormal[1], viewNormal[2]);

    // 2. Plane normal (input plane you want flat)
    Eigen::Vector3d planeNormal = normal.normalized();

    // 3. Line of intersection between plane and view plane
    Eigen::Vector3d lineDir = planeNormal.cross(viewDir);
    if (lineDir.norm() >= 1e-6) { // only roll if needed
        lineDir.normalize();

        // 4. Current camera up
        double viewUp[3];
        cam->GetViewUp(viewUp);
        Eigen::Vector3d camUp(viewUp[0], viewUp[1], viewUp[2]);

        // 5. Camera right (horizontal axis on screen)
        Eigen::Vector3d camRight = viewDir.cross(camUp).normalized();

        // 6. Angle to roll so lineDir aligns with horizontal
        double rollAngle = atan2((camRight.cross(lineDir)).dot(viewDir),
                                 camRight.dot(lineDir));

        // 7. Apply roll
        cam->Roll(vtkMath::DegreesFromRadians(-rollAngle));
    }

    // Save camera state in customstyle[0]
    cam->GetPosition(customstyle[0]->InitialPosition);
    cam->GetFocalPoint(customstyle[0]->InitialFocalPoint);
    cam->GetViewUp(customstyle[0]->viewUpDir);
    double clipRange0[2];
    cam->GetClippingRange(clipRange0);
    customstyle[0]->initialnearclip = clipRange0[0];
    customstyle[0]->initialfarclip  = clipRange0[1];
    customstyle[0]->initialzoom  = cam->GetViewAngle();
    customstyle[0]->initialScale = cam->GetParallelScale();
    customstyle[0]->initialRoll  = cam->GetRoll();
    customstyle[0]->useParallelProjection = cam->GetParallelProjection();


    // ---------------- Renderer 1 (Sagittal) ----------------
    vtkCamera* camR1 = renderer[1]->GetActiveCamera();

    // 1. Camera view normal
    double viewNormalR1[3];
    camR1->GetViewPlaneNormal(viewNormalR1);
    Eigen::Vector3d viewDirR1(viewNormalR1[0], viewNormalR1[1], viewNormalR1[2]);

    // 2. Plane normal (the distal femur plane, for example)
    //Eigen::Vector3d planeNormalR1 = v1.cross(v2).normalized();
    Eigen::Vector3d planeNormalR1 = normal.normalized();

    // 3. Line of intersection between plane and view plane
    Eigen::Vector3d lineDirR1 = planeNormalR1.cross(viewDirR1);
    if (lineDirR1.norm() >= 1e-6) {
        lineDirR1.normalize();

        // 4. Current camera up
        double viewUpR1[3];
        camR1->GetViewUp(viewUpR1);
        Eigen::Vector3d camUpR1(viewUpR1[0], viewUpR1[1], viewUpR1[2]);

        // 5. Camera right (horizontal axis on screen)
        Eigen::Vector3d camRightR1 = viewDirR1.cross(camUpR1).normalized();

        // 6. Angle to roll so lineDir aligns with horizontal
        double rollAngleR1 = atan2((camRightR1.cross(lineDirR1)).dot(viewDirR1),
                                   camRightR1.dot(lineDirR1));

        // 7. Apply roll
        camR1->Roll(vtkMath::DegreesFromRadians(-rollAngleR1));
    }

    // Save camera state in customstyle[1]
    camR1->GetPosition(customstyle[1]->InitialPosition);
    camR1->GetFocalPoint(customstyle[1]->InitialFocalPoint);
    camR1->GetViewUp(customstyle[1]->viewUpDir);
    double clipRangeR1[2];
    camR1->GetClippingRange(clipRangeR1);
    customstyle[2]->initialnearclip = clipRangeR1[0];
    customstyle[2]->initialfarclip  = clipRangeR1[1];
    customstyle[2]->initialzoom  = camR1->GetViewAngle();
    customstyle[2]->initialScale = camR1->GetParallelScale();
    customstyle[2]->initialRoll  = camR1->GetRoll();
    customstyle[2]->useParallelProjection = camR1->GetParallelProjection();




    emit signalCutPolydata(result, "Femur");
}


void ResectionVisualization::clipBoneModelTibia(const Eigen::Vector3d& origin,
                                                const Eigen::Vector3d& point1,
                                                const Eigen::Vector3d& point2,
                                                vtkSmartPointer<vtkPolyData> inputPolyData,
                                                vtkSmartPointer<vtkActor>& actorSlot,
                                                int num)
{


    actorFemur[0]->SetVisibility(0);
    actorFemur[1]->SetVisibility(0);
    actorTibia[0]->SetVisibility(0);
    actorTibia[1]->SetVisibility(0);
    m_surfaceGlyphActorF->SetVisibility(0);
    m_surfaceGlyphActorF1->SetVisibility(0);
    m_surfaceGlyphActorT->SetVisibility(0);
    m_surfaceGlyphActorT1->SetVisibility(0);

    // Compute the plane normal

    Eigen::Vector3d v1 = point1 - origin;
    Eigen::Vector3d v2 = point2 - origin;
    Eigen::Vector3d normal = v1.cross(v2).normalized();

    if(normal.x()>0){
        normal.x() = -normal.x();
        normal.y() = -normal.y();
        normal.z() = -normal.z();
    }

    vtkSmartPointer<vtkPlane> clipPlane = vtkSmartPointer<vtkPlane>::New();
    clipPlane->SetOrigin(origin.x(), origin.y(), origin.z());
    clipPlane->SetNormal(normal.x(), normal.y(), normal.z());

    vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
    clipper->SetInputData(inputPolyData);
    clipper->SetClipFunction(clipPlane);
    clipper->InsideOutOn(); // Keep the inside portion
    clipper->Update();

    vtkSmartPointer<vtkPoints> clippedPoints = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkCellArray> verts = vtkSmartPointer<vtkCellArray>::New();

    for (vtkIdType i = 0; i < workingTibiaPatchPolyData->GetNumberOfPoints(); i++) {
        double p[3];
        workingTibiaPatchPolyData->GetPoint(i, p);

        double dist = clipPlane->EvaluateFunction(p);

        // keep points with dist >= 0 (inside the plane side)
        if (dist < 0.0) {
            vtkIdType id = clippedPoints->InsertNextPoint(p);
            verts->InsertNextCell(1);
            verts->InsertCellPoint(id);
        }
    }

    workingTibiaPolydata->SetPoints(clippedPoints);
    workingTibiaPolydata->SetVerts(verts);

    vtkSmartPointer<vtkFillHolesFilter> fillHoles2 = vtkSmartPointer<vtkFillHolesFilter>::New();
    fillHoles2->SetInputConnection(clipper->GetOutputPort());
    fillHoles2->SetHoleSize(1000.0); // Increase if large holes are not filled
    fillHoles2->Update();

    vtkSmartPointer<vtkPolyDataMapper> clippedMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    clippedMapper->SetInputConnection(fillHoles2->GetOutputPort());

    actorSlot = vtkSmartPointer<vtkActor>::New();
    actorSlot->SetMapper(clippedMapper);
    actorSlot->GetProperty()->SetColor(1.0, 1.0, 1.0); // Optional: distinguish cut part
    actorSlot->GetProperty()->SetOpacity(0.5);

    auto mapperPatch0 = vtkSmartPointer<vtkGlyph3DMapper>::New();
    mapperPatch0->SetInputData(workingTibiaPolydata);
    mapperPatch0->SetSourceConnection(m_sphereSourcePatch->GetOutputPort());
    mapperPatch0->ScalarVisibilityOff();
    m_surfaceGlyphActorT_clip = vtkSmartPointer<vtkActor>::New();
    m_surfaceGlyphActorT_clip->SetMapper(mapperPatch0);
    m_surfaceGlyphActorT_clip->GetProperty()->SetColor(0.0, 1.0, 1.0);

    auto mapperPatch1 = vtkSmartPointer<vtkGlyph3DMapper>::New();
    mapperPatch1->SetInputData(workingTibiaPolydata);
    mapperPatch1->SetSourceConnection(m_sphereSourcePatch->GetOutputPort());
    mapperPatch1->ScalarVisibilityOff();
    m_surfaceGlyphActorT1_clip = vtkSmartPointer<vtkActor>::New();
    m_surfaceGlyphActorT1_clip->SetMapper(mapperPatch1);
    m_surfaceGlyphActorT1_clip->GetProperty()->SetColor(0.0, 1.0, 1.0);

    vtkSmartPointer<vtkAppendPolyData> appendFilter = vtkSmartPointer<vtkAppendPolyData>::New();
    appendFilter->AddInputData(fillHoles2->GetOutput());
    appendFilter->AddInputData(workingTibiaPolydata);
    appendFilter->Update();

    vtkSmartPointer<vtkPolyData> result = appendFilter->GetOutput();

    tibiaCutDone = true;
    emit signalCutPolydata(result, "Tibia");




    // ---------------- Adjust Camera to Make Plane Flat ----------------
    vtkCamera* camT = renderer[0]->GetActiveCamera();

    // 1. Camera view normal
    double viewNormalT[3];
    camT->GetViewPlaneNormal(viewNormalT);
    Eigen::Vector3d viewDir(viewNormalT[0], viewNormalT[1], viewNormalT[2]);

    // 2. Plane normal
    Eigen::Vector3d planeNormalT = normal.normalized();

    // 3. Intersection line
    Eigen::Vector3d lineDir = planeNormalT.cross(viewDir);
    if (lineDir.norm() >= 1e-6) {
        lineDir.normalize();

        // 4. Current camera up
        double viewUp[3];
        camT->GetViewUp(viewUp);
        Eigen::Vector3d camUp(-viewUp[0], -viewUp[1], -viewUp[2]);

        // 5. Camera right
        Eigen::Vector3d camRight = viewDir.cross(camUp).normalized();

        // 6. Roll angle to make plane flat
        double rollAngle = atan2((camRight.cross(lineDir)).dot(viewDir),
                                 camRight.dot(lineDir));

        // 7. Apply roll
        camT->Roll(vtkMath::DegreesFromRadians(-rollAngle));
    }

    // ---------------- Save Tibia Camera State ----------------
    camT->GetPosition(customstyle[1]->InitialPosition);
    camT->GetFocalPoint(customstyle[1]->InitialFocalPoint);
    camT->GetViewUp(customstyle[1]->viewUpDir);
    double clipRangeT[2];
    camT->GetClippingRange(clipRangeT);
    customstyle[1]->initialnearclip = clipRangeT[0];
    customstyle[1]->initialfarclip  = clipRangeT[1];
    customstyle[1]->initialzoom  = camT->GetViewAngle();
    customstyle[1]->initialScale = camT->GetParallelScale();
    customstyle[1]->initialRoll  = camT->GetRoll();
    customstyle[1]->useParallelProjection = camT->GetParallelProjection();





    // ---------------- Adjust Tibia Camera for Renderer 1 ----------------
    vtkCamera* camTibiaR1 = renderer[1]->GetActiveCamera();

    // 1. Camera view normal
    double viewNormalTibiaR1[3];
    camTibiaR1->GetViewPlaneNormal(viewNormalTibiaR1);
    Eigen::Vector3d viewDirTibiaR1(viewNormalTibiaR1[0], viewNormalTibiaR1[1], viewNormalTibiaR1[2]);

    // 2. Plane normal (input plane you want flat)
    Eigen::Vector3d planeNormalTibiaR1 = normal.normalized();

    // 3. Line of intersection between plane and view plane
    Eigen::Vector3d lineDirTibiaR1 = planeNormalTibiaR1.cross(viewDirTibiaR1);
    if (lineDirTibiaR1.norm() >= 1e-6) {
        lineDirTibiaR1.normalize();

        // 4. Current camera up
        double viewUpTibiaR1[3];
        camTibiaR1->GetViewUp(viewUpTibiaR1);
        Eigen::Vector3d camUpTibiaR1(-viewUpTibiaR1[0], -viewUpTibiaR1[1], -viewUpTibiaR1[2]);

        // 5. Camera right (horizontal axis on screen)
        Eigen::Vector3d camRightTibiaR1 = viewDirTibiaR1.cross(camUpTibiaR1).normalized();

        // 6. Compute roll angle so plane looks flat
        double rollAngleTibiaR1 = atan2((camRightTibiaR1.cross(lineDirTibiaR1)).dot(viewDirTibiaR1),
                                        camRightTibiaR1.dot(lineDirTibiaR1));

        // 7. Apply roll
        camTibiaR1->Roll(vtkMath::DegreesFromRadians(-rollAngleTibiaR1));
    }

    // ---------------- Save Camera State ----------------
    camTibiaR1->GetPosition(customstyle[3]->InitialPosition);
    camTibiaR1->GetFocalPoint(customstyle[3]->InitialFocalPoint);
    camTibiaR1->GetViewUp(customstyle[3]->viewUpDir);

    double clipRangeTibiaR1[2];
    camTibiaR1->GetClippingRange(clipRangeTibiaR1);
    customstyle[3]->initialnearclip = clipRangeTibiaR1[0];
    customstyle[3]->initialfarclip  = clipRangeTibiaR1[1];

    customstyle[3]->initialzoom  = camTibiaR1->GetViewAngle();
    customstyle[3]->initialScale = camTibiaR1->GetParallelScale();
    customstyle[3]->initialRoll  = camTibiaR1->GetRoll();
    customstyle[3]->useParallelProjection = camTibiaR1->GetParallelProjection();






    //    if(num == 1){

    //    Eigen::Vector3d planeNormal = v1.cross(v2).normalized();

    //    // Current camera direction (view vector)
    //    double fp[3], pos[3];
    //    cameraProximalTibia->GetFocalPoint(fp);
    //    cameraProximalTibia->GetPosition(pos);
    //    Eigen::Vector3d viewDir(fp[0]-pos[0], fp[1]-pos[1], fp[2]-pos[2]);
    //    viewDir.normalize();

    //    // Project plane normal onto image plane (perpendicular to viewDir)
    //    Eigen::Vector3d proj = planeNormal - (planeNormal.dot(viewDir)) * viewDir;
    //    if (proj.norm() > 1e-6) {
    //        proj.normalize();

    //        // Use this projected vector as "up" so cut looks upright
    //        cameraProximalTibia->SetViewUp(proj.x(), proj.y(), proj.z());
    //    }


    //    renderer[0]->SetActiveCamera(cameraProximalTibia);
    //    cameraProximalTibia->SetParallelProjection(true);
    //    cameraProximalTibia->SetParallelScale(120);
    //    cameraProximalTibia->Zoom(1.5);
    //    renderer[0]->ResetCameraClippingRange();
    //}else {
    //        Eigen::Vector3d planeNormal = v1.cross(v2).normalized();

    //          // Current camera direction
    //          double fpR2[3], posR2[3];
    //          cameraProximalTibiaR2->GetFocalPoint(fpR2);
    //          cameraProximalTibiaR2->GetPosition(posR2);
    //          Eigen::Vector3d viewDirR2(fpR2[0] - posR2[0],
    //                                    fpR2[1] - posR2[1],
    //                                    fpR2[2] - posR2[2]);
    //          viewDirR2.normalize();

    //          // Project plane normal onto image plane
    //          Eigen::Vector3d projR2 = planeNormal - (planeNormal.dot(viewDirR2)) * viewDirR2;

    //          // If unstable, pick a safe axis not parallel to viewDir
    //          if (projR2.norm() < 1e-6) {
    //              projR2 = (fabs(viewDirR2.x()) < 0.9) ? Eigen::Vector3d::UnitX()
    //                                                   : Eigen::Vector3d::UnitZ();
    //              projR2 -= (projR2.dot(viewDirR2)) * viewDirR2;  // orthogonalize
    //          }

    //          projR2.normalize();

    //          // Ensure "up" points in the same general direction as the initial viewUp
    //          Eigen::Vector3d initUp(-1.0, 0.0, 0.0);
    //          if (projR2.dot(initUp) < 0)
    //              projR2 = -projR2;

    //          cameraProximalTibiaR2->SetViewUp(projR2.x(), projR2.y(), projR2.z());

    //          // Keep everything else
    //          renderer[1]->SetActiveCamera(cameraProximalTibiaR2);
    //          cameraProximalTibiaR2->SetParallelProjection(true);
    //          cameraProximalTibiaR2->SetParallelScale(120);
    //          cameraProximalTibiaR2->Zoom(2);
    //          renderer[1]->ResetCameraClippingRange();
    //    }

}


void ResectionVisualization::onVerifyClicked()
{
    qDebug() << "Verify Resection Button clicked";


    qDebug() << "markers status in resection";
    qDebug() << femurMarker_status_imageless_res;
    qDebug() << TibiaMarker_status_imageless_res;
    qDebug() << ToolMarker_status_imageless_res;


    if (anatomy == "femur" && femur_part == "distal" &&(femurMarker_status_imageless_res == false && ToolMarker_status_imageless_res == false)) {
        emit signalForDisconFemur();
        clipBoneModelFemur(m_distalFemurOrigin, m_distalFemurPoint1, m_distalFemurPoint2,"distal");

        distalCutPlane->SetOrigin(m_distalFemurOrigin.x(), m_distalFemurOrigin.y(), m_distalFemurOrigin.z());
        distalCutPlane->SetPoint1(m_distalFemurPoint1.x(), m_distalFemurPoint1.y(), m_distalFemurPoint1.z());
        distalCutPlane->SetPoint2(m_distalFemurPoint2.x(), m_distalFemurPoint2.y(), m_distalFemurPoint2.z());
        distalCutPlane->SetXResolution(1000);
        distalCutPlane->SetYResolution(1000);
        distalCutPlane->Update();

        double normal[3];
        const double* planeNormal = distalCutPlane->GetNormal();
        normal[0] = planeNormal[0];
        normal[1] = planeNormal[1];
        normal[2] = planeNormal[2];

        emit signalDistalCutPlaneData(normal);
        emit signalLogResection();
        emit resectionvalues();
        stlActor->VisibilityOn();
        stlActor2->VisibilityOn();
        m_objDynamicResWorker->m_objDynamicRes->startRMSELoop("Femur", 10, "Distal");

        m_objDynamicResWorker->m_objDynamicRes->femurAxeses
                ->SetVisibility(false);
        m_objDynamicResWorker->m_objDynamicRes->femurAxeses1
                ->SetVisibility(false);
    }
    else if (anatomy == "femur" && femur_part == "posterior" &&(femurMarker_status_imageless_res == false && ToolMarker_status_imageless_res == false)) {
        emit signalForDisconFemur();
        clipBoneModelFemur(m_posteriorFemurOrigin, m_posteriorFemurPoint1, m_posteriorFemurPoint2,"posterior");
        emit signalLogResection();
        emit resectionvalues();
        stlActor->VisibilityOn();
        stlActor2->VisibilityOn();
        m_objDynamicResWorker->m_objDynamicRes->startRMSELoop("Femur", 10, "Posterior");

        m_objDynamicResWorker->m_objDynamicRes->femurAxeses
                ->SetVisibility(false);
        m_objDynamicResWorker->m_objDynamicRes->femurAxeses1
                ->SetVisibility(false);

    }


    // PROXIMAL TIBIA
    else if (anatomy == "tibia" &&(TibiaMarker_status_imageless_res == false && ToolMarker_status_imageless_res == false)) {

        emit signalDisconTibia();

        renderer[0]->RemoveActor(actorTibia_clip[0]);
        renderer[1]->RemoveActor(actorTibia_clip[1]);
        actorTibia_clip[0] = nullptr;
        actorTibia_clip[1] = nullptr;

        renderer[0]->RemoveActor(m_surfaceGlyphActorT_clip);
        renderer[1]->RemoveActor(m_surfaceGlyphActorT1_clip);
        m_surfaceGlyphActorT_clip = nullptr;
        m_surfaceGlyphActorT1_clip = nullptr;

        clipBoneModelTibia(m_proximalTibiaOrigin, m_proximalTibiaPoint1, m_proximalTibiaPoint2,
                           m_tkaReaderTibia->GetOutput(), actorTibia_clip[0] , 1);

        clipBoneModelTibia(m_proximalTibiaOrigin, m_proximalTibiaPoint1, m_proximalTibiaPoint2,
                           m_tkaReaderTibia->GetOutput(), actorTibia_clip[1] , 2);

        renderer[0]->AddActor(actorTibia_clip[0]);
        renderer[0]->AddActor(customPlaneActor[2]);
        renderer[0]->AddActor(m_surfaceGlyphActorT_clip);

        renderer[1]->AddActor(actorTibia_clip[1]);
        renderer[1]->AddActor(customPlaneActor[3]);
        renderer[1]->AddActor(m_surfaceGlyphActorT1_clip);

        emit signalLogResection();
        emit resectionvalues();
        stlActor3->VisibilityOn();
        stlActor4->VisibilityOn();

        m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses
                ->SetVisibility(false);
        m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses1
                ->SetVisibility(false);


        m_objDynamicResWorker->m_objDynamicRes->startRMSELoop("Tibia", 10, "Proximal");

    }else{
        return;
    }

    // Final render updates
    renderer[0]->ResetCameraClippingRange();
    renderer[1]->ResetCameraClippingRange();
    renderWindow[0]->Render();
    renderWindow[1]->Render();

    signalResInstruction(anatomy, isBalancingDone, 1, 0);
}

void ResectionVisualization::onResetClicked()
{
    qDebug() << "Resection reset button clicked";
    if(bonetype == 0 || bonetype == 4){
        femurCutDone = false;
        if(bonetype == 0){
            workingFemurPolyData->ShallowCopy(originalFemurPolyData);
            workingFemurPatchPolyData->ShallowCopy(patchPolydataFemur);
            distalCutDoneFemurPolyData->ShallowCopy(originalFemurPolyData);
            distalCutDoneFemurPatchPolyData->ShallowCopy(patchPolydataFemur);
        }else if(bonetype == 4){
            workingFemurPolyData->ShallowCopy(distalCutDoneFemurPolyData);
            workingFemurPatchPolyData->ShallowCopy(distalCutDoneFemurPatchPolyData);
            double* originPtr = distalCutPlane->GetOrigin();
            double* point1Ptr = distalCutPlane->GetPoint1();
            double* point2Ptr = distalCutPlane->GetPoint2();
            Eigen::Map<Eigen::Vector3d> origin(originPtr);
            Eigen::Map<Eigen::Vector3d> point1(point1Ptr);
            Eigen::Map<Eigen::Vector3d> point2(point2Ptr);
            clipBoneModelFemur(origin, point1, point2, "distal");
        }
        showFemur(bonetype == 0 ? "distal" : "posterior");
        slotItem(bonetype);
    }else if(bonetype == 2){
        tibiaCutDone = false;
        showTibia();
        slotItem(bonetype);
    }
}
void ResectionVisualization::resetFemurToOriginal()
{
    workingFemurPolyData = vtkSmartPointer<vtkPolyData>::New();
    workingFemurPolyData->ShallowCopy(originalFemurPolyData);
    qDebug() << "[Resection] Femur reset to original polydata.";
}

void ResectionVisualization:: PlaceTextInRenderer(vtkTextActor* actor, vtkRenderer* renderer, const std::string& text, bool isLeft, double yOffset, double xOffset)
{
    // Get viewport of this renderer
    double* vp = renderer->GetViewport();
    double yPos = ((vp[1] + vp[3]) / 2.0) + yOffset;
    double xPos = isLeft ? (vp[0] + xOffset) : (vp[2] - xOffset);

    actor->SetInput(text.c_str());
    vtkSmartPointer<vtkTextProperty> textProp = actor->GetTextProperty();
    textProp->SetColor(0.4,0.4,0.4);
    textProp->SetFontSize(25);
    textProp->BoldOn();

    actor->GetPositionCoordinate()->SetCoordinateSystemToNormalizedDisplay();
    actor->SetPosition(xPos, yPos);

    renderer->AddActor(actor);
}

void ResectionVisualization::slotSelKnee(const QString qstrSelKnee)
{
    qDebug()<<"slotSelKnee in ResectionVisualization"<<qstrSelKnee;
    SPDLOG_INFO("slotSelKnee in ResectionVisualization - {}", m_qstrSelKnee.toUtf8().constData());

    m_qstrSelKnee = qstrSelKnee;
}

void ResectionVisualization::onaxisbuttonClicked()
{
    qDebug()<<"onaxisbutton clicked Resection";

    if (anatomy == "femur") {
        axesStatus_f = !axesStatus_f;

        if (m_objDynamicResWorker->m_objDynamicRes->femurAxeses &&
                renderer[0]->HasViewProp(m_objDynamicResWorker->m_objDynamicRes->femurAxeses))
        {
            m_objDynamicResWorker->m_objDynamicRes->femurAxeses
                    ->SetVisibility(axesStatus_f ? 1 : 0);
            m_objDynamicResWorker->m_objDynamicRes->femurAxeses1
                    ->SetVisibility(axesStatus_f ? 1 : 0);
        }

    } else {
        axesStatus_t = !axesStatus_t;

        if (m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses &&
                renderer[0]->HasViewProp(m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses))
        {
            m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses
                    ->SetVisibility(axesStatus_t ? 1 : 0);
            m_objDynamicResWorker->m_objDynamicRes->tibiaAxeses1
                    ->SetVisibility(axesStatus_t ? 1 : 0);
        }
    }
}

void ResectionVisualization::onboneopacityClicked()
{
    qDebug() << "onboneopacity button clicked Resection";
    qDebug() << "anatomy is :" << anatomy << " (len:" << anatomy.length() << ")";

    // FEMUR
    if (anatomy.compare("femur", Qt::CaseInsensitive) == 0 &&
            m_tkaReaderFemur->GetOutput()->GetNumberOfPoints() != 0)
    {
        transStatus_f = !transStatus_f;
        double op = transStatus_f ? 0.5 : 1.0;
        qDebug() << "the status of femur opacity is :" << transStatus_f;

        for (int i = 0; i < 2; ++i) {
            if (actorFemur[i]) {
                actorFemur[i]->GetProperty()->SetOpacity(op);
            }
            if (actorFemur_clip[i]) {
                actorFemur_clip[i]->GetProperty()->SetOpacity(op);
            }
        }
    }

    // TIBIA
    if (anatomy.compare("tibia", Qt::CaseInsensitive) == 0 &&
            m_tkaReaderTibia->GetOutput()->GetNumberOfPoints() != 0)
    {
        transStatus_t = !transStatus_t;
        double op = transStatus_t ? 0.5 : 1.0;
        qDebug() << "the status of tibia opacity is :" << transStatus_t;

        for (int i = 0; i < 2; ++i) {
            if (actorTibia[i]) {
                actorTibia[i]->GetProperty()->SetOpacity(op);
            }
            if (actorTibia_clip[i]) {
                actorTibia_clip[i]->GetProperty()->SetOpacity(op);
            }
        }
    }

    // Render both views
    if (renderer[0]) renderer[0]->GetRenderWindow()->Render();
    if (renderer[1]) renderer[1]->GetRenderWindow()->Render();
}

void ResectionVisualization::slotResetData()
{
    qDebug()<<" reset data res--";

    patchPolydataFemur->Initialize();
    patchPolydataTibia->Initialize();

    m_direc_femur = " ";
    m_direc_tibia = " ";

    m_tkaReaderFemur->SetFileName("");
    m_tkaReaderFemur->Update();

    m_tkaReaderTibia->SetFileName("");
    m_tkaReaderTibia->Update();

    loadSTL();
}

void ResectionVisualization::slotSHowHideAxes()
{
    axes->SetVisibility(!(axes->GetVisibility()));
    axesRender2->SetVisibility(!(axesRender2->GetVisibility()));
}

void ResectionVisualization::slotPosGap(QString gap)
{
    qDebug()<<" gap recieved "<<gap;
    m_posGap = gap.toDouble();

}

void ResectionVisualization::handlePinchGesturewin1(QPinchGesture *gesture)
{
    qreal scaleFactor = gesture->scaleFactor();

    vtkCamera* camera = renderer[0]->GetActiveCamera();
    if (camera)
    {
        double zoomFactor = camera->GetParallelScale() / scaleFactor;
        camera->SetParallelScale(zoomFactor);
        renderer[0]->ResetCameraClippingRange();
        qvtkLeftWidget->GetRenderWindow()->Render();
    }
}




bool ResectionVisualization::eventFilter(QObject* watched, QEvent* event)
{

    if (watched == qvtkLeftWidget )
    {
        if (event->type() == QEvent::Gesture)
        {


            QGestureEvent* gestureEvent = static_cast<QGestureEvent*>(event);

            if (QGesture* pinch = gestureEvent->gesture(Qt::PinchGesture))
            {

                handlePinchGesturewin1(static_cast<QPinchGesture*>(pinch));
                return true;
            }

            //                 if (QPanGesture* pan = static_cast<QPanGesture*>(gestureEvent->gesture(Qt::PanGesture)))
            //                 {
            //                     qDebug() << "Pan gesture";
            //                     handlePanGesture(static_cast<QPanGesture*>(pan));
            //                     return true;
            //                 }
        }
    }
    else  if (watched == qvtkRightWidget )
    {
        if (event->type() == QEvent::Gesture)
        {


            QGestureEvent* gestureEvent = static_cast<QGestureEvent*>(event);

            if (QGesture* pinch = gestureEvent->gesture(Qt::PinchGesture))
            {

                handlePinchGesturewin2(static_cast<QPinchGesture*>(pinch));
                return true;
            }

            //                 if (QPanGesture* pan = static_cast<QPanGesture*>(gestureEvent->gesture(Qt::PanGesture)))
            //                 {
            //                     qDebug() << "Pan gesture";
            //                     handlePanGesture(static_cast<QPanGesture*>(pan));
            //                     return true;
            //                 }
        }
    }

    return QWidget::eventFilter(watched, event);
}



void ResectionVisualization::handlePinchGesturewin2(QPinchGesture *gesture)
{
    qreal scaleFactor = gesture->scaleFactor();

    vtkCamera* camera = renderer[1]->GetActiveCamera();
    if (camera)
    {
        double zoomFactor = camera->GetParallelScale() / scaleFactor;
        camera->SetParallelScale(zoomFactor);
        renderer[1]->ResetCameraClippingRange();
        qvtkRightWidget->GetRenderWindow()->Render();
    }
}


void ResectionVisualization::check_femurmarker_visiblity_imageless(bool status){
    // SPDLOG_INFO("check_femurmarker_visiblity_imageless RegImplementation");
    femurMarker_status_imageless_res = status;
}
void ResectionVisualization::check_Tibiamarker_visiblity_imageless(bool status){
    //SPDLOG_INFO("check_tibiamarker_visiblity_imageless RegImplementation");
    TibiaMarker_status_imageless_res = status;
}
void ResectionVisualization::check_Toolmarker_visiblity_imageless(bool status){
    // SPDLOG_INFO("check_toolmarker_visiblity_imageless RegImplementation");
    ToolMarker_status_imageless_res = status;
}

