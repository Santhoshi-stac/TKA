#include "verificationimageless.h"
#include "AtracsysAPI/cameradata.h"




//class NoInteractionStyle : public vtkInteractorStyle
//{
//public:
//    static NoInteractionStyle* New();
//    vtkTypeMacro(NoInteractionStyle, vtkInteractorStyle);
//};
//vtkStandardNewMacro(NoInteractionStyle);


//// Custom style: only Pan (middle mouse) + Zoom (right mouse / scroll wheel)
//class PanZoomInteractorStyle : public vtkInteractorStyleTrackballCamera
//{
//public:
//    static PanZoomInteractorStyle* New();
//    vtkTypeMacro(PanZoomInteractorStyle, vtkInteractorStyleTrackballCamera);

//    // Disable rotation
//    virtual void OnLeftButtonDown() override
//    {
//        // Do nothing (ignore left mouse button for rotation)
//    }

//    // Keep pan (middle button works as usual)
//    virtual void OnMiddleButtonDown() override
//    {
//        vtkInteractorStyleTrackballCamera::OnMiddleButtonDown();
//    }

//    // Keep zoom (right button works as usual)
//    virtual void OnRightButtonDown() override
//    {
//        vtkInteractorStyleTrackballCamera::OnRightButtonDown();
//    }

//    // Keep scroll zoom
//    virtual void OnMouseWheelForward() override
//    {
//        vtkInteractorStyleTrackballCamera::OnMouseWheelForward();
//    }

//    virtual void OnMouseWheelBackward() override
//    {
//        vtkInteractorStyleTrackballCamera::OnMouseWheelBackward();
//    }
//};

//vtkStandardNewMacro(PanZoomInteractorStyle);


// Custom style: Pan (left mouse drag) + Zoom (right mouse / scroll wheel)
class PanZoomInteractorStyle : public vtkInteractorStyleTrackballCamera
{
public:
    static PanZoomInteractorStyle* New();
    vtkTypeMacro(PanZoomInteractorStyle, vtkInteractorStyleTrackballCamera);

    // Left button → Pan
    virtual void OnLeftButtonDown() override
    {
        this->StartPan();  // Begin panning
    }

    virtual void OnLeftButtonUp() override
    {
        this->EndPan();    // End panning
    }

    // Keep middle button (optional, could remove)
    virtual void OnMiddleButtonDown() override
    {
        // disable middle pan if you only want left pan
        // vtkInteractorStyleTrackballCamera::OnMiddleButtonDown();
    }

    // Keep zoom (right button works as usual)
    virtual void OnRightButtonDown() override
    {
        vtkInteractorStyleTrackballCamera::OnRightButtonDown();
    }

    // Keep scroll zoom
    virtual void OnMouseWheelForward() override
    {
        vtkInteractorStyleTrackballCamera::OnMouseWheelForward();
    }

    virtual void OnMouseWheelBackward() override
    {
        vtkInteractorStyleTrackballCamera::OnMouseWheelBackward();
    }
};
vtkStandardNewMacro(PanZoomInteractorStyle);



// Helper function: draws a border inside a viewport
namespace {
// Draw the borders of a renderer's viewport.
vtkSmartPointer<vtkActor2D> CustomEdgeBorder(vtkRenderer* renderer, double* color,
                                             bool top, bool bottom, bool left, bool right)
{
    SPDLOG_INFO("CustomEdgeBorder for renderwindow");
    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkCellArray> cells = vtkSmartPointer<vtkCellArray>::New();

    int id = 0; // point index

    // Store point IDs for reuse
    std::map<std::pair<double, double>, vtkIdType> pointIds;

    auto addPoint = [&](double x, double y) -> vtkIdType {
        std::pair<double,double> key = {x, y};
        if (pointIds.find(key) == pointIds.end()) {
            points->InsertNextPoint(x, y, 0.0);
            pointIds[key] = id++;
        }
        return pointIds[key];
    };

    // Top edge
    if (top) {
        vtkSmartPointer<vtkPolyLine> topLine = vtkSmartPointer<vtkPolyLine>::New();
        topLine->GetPointIds()->SetNumberOfIds(2);
        topLine->GetPointIds()->SetId(0, addPoint(0.0, 1.0));
        topLine->GetPointIds()->SetId(1, addPoint(1.0, 1.0));
        cells->InsertNextCell(topLine);
    }

    // Bottom edge
    if (bottom) {
        vtkSmartPointer<vtkPolyLine> bottomLine = vtkSmartPointer<vtkPolyLine>::New();
        bottomLine->GetPointIds()->SetNumberOfIds(2);
        bottomLine->GetPointIds()->SetId(0, addPoint(0.0, 0.0));
        bottomLine->GetPointIds()->SetId(1, addPoint(1.0, 0.0));
        cells->InsertNextCell(bottomLine);
    }

    // Left edge
    if (left) {
        vtkSmartPointer<vtkPolyLine> leftLine = vtkSmartPointer<vtkPolyLine>::New();
        leftLine->GetPointIds()->SetNumberOfIds(2);
        leftLine->GetPointIds()->SetId(0, addPoint(0.0, 0.0));
        leftLine->GetPointIds()->SetId(1, addPoint(0.0, 1.0));
        cells->InsertNextCell(leftLine);
    }

    // Right edge
    if (right) {
        vtkSmartPointer<vtkPolyLine> rightLine = vtkSmartPointer<vtkPolyLine>::New();
        rightLine->GetPointIds()->SetNumberOfIds(2);
        rightLine->GetPointIds()->SetId(0, addPoint(1.0, 0.0));
        rightLine->GetPointIds()->SetId(1, addPoint(1.0, 1.0));
        cells->InsertNextCell(rightLine);
    }

    vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();
    polyData->SetPoints(points);
    polyData->SetLines(cells);

    vtkSmartPointer<vtkPolyDataMapper2D> mapper = vtkSmartPointer<vtkPolyDataMapper2D>::New();
    mapper->SetInputData(polyData);

    vtkSmartPointer<vtkActor2D> actor = vtkSmartPointer<vtkActor2D>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(color);
    actor->GetProperty()->SetLineWidth(3.5);

    vtkSmartPointer<vtkCoordinate> coord = vtkSmartPointer<vtkCoordinate>::New();
    coord->SetCoordinateSystemToNormalizedViewport();
    mapper->SetTransformCoordinate(coord);

    renderer->AddViewProp(actor);
    return actor;
}

}




// namespace


VerificationImageless::VerificationImageless(QWidget *parent) : QWidget(parent)
{
    SPDLOG_INFO("VerificationImageless");
    grabGesture(Qt::PinchGesture);


    m_renderers.push_back(m_verRenderer);
    m_renderers.push_back(m_verRenderer2);
    m_renderers.push_back(m_verRenderer3);
    m_renderers.push_back(m_verRenderer4);


    m_verRenderer->SetUseFXAA(true);
    m_verRenderer2->SetUseFXAA(true);
    m_verRenderer3->SetUseFXAA(true);
    m_verRenderer4->SetUseFXAA(true);



    m_verRenderer->SetViewport(0.0, 0.5, 0.5, 1.0);
    m_verRenderer2->SetViewport(0.5, 0.5, 1.0, 1.0);
    m_verRenderer3->SetViewport(0.0, 0.0, 0.5, 0.5);
    m_verRenderer4->SetViewport(0.5, 0.0, 1.0, 0.5);

    m_openGlRenWinVerif->AddRenderer(m_verRenderer);
    m_openGlRenWinVerif->AddRenderer(m_verRenderer2);
    m_openGlRenWinVerif->AddRenderer(m_verRenderer3);
    m_openGlRenWinVerif->AddRenderer(m_verRenderer4);

    m_openGlRenWinVerif->SetNumberOfLayers(2);

    vtkSmartPointer<vtkNamedColors> colors = vtkSmartPointer<vtkNamedColors>::New();

    // Top-left
    double lightGray[3] = {0.2, 0.2, 0.2};

    CustomEdgeBorder(m_verRenderer,lightGray,
                     false, true, false, true);
    CustomEdgeBorder(m_verRenderer2, lightGray,
                     false, true, true, false);
    CustomEdgeBorder(m_verRenderer3, lightGray,
                     true, false, false, true);
    CustomEdgeBorder(m_verRenderer4, lightGray,
                     true, false, true, false);

    // Create renderer and text actor
    vtkSmartPointer<vtkRenderer> overlayRenderer = vtkSmartPointer<vtkRenderer>::New();
    overlayRenderer->SetBackground(0.0, 0.0, 0.0);  // Fully black, but will be transparent due to stylesheet
    overlayRenderer->SetLayer(1);  // Ensure it's on top
    overlayRenderer->InteractiveOff();   // overlay won't grab events



    // Configure your rmseTextActor with background and border
    rmseTextActor->SetInput("\n  RMSE           \n");
    rmseTextActor->GetTextProperty()->SetFontSize(24);
    rmseTextActor->GetTextProperty()->SetFontFamilyToArial();
    rmseTextActor->GetTextProperty()->BoldOn();
    rmseTextActor->GetTextProperty()->SetBackgroundColor(0,0,0);
    rmseTextActor->GetTextProperty()->SetBackgroundOpacity(1);


    // Set position in normalized viewport coordinates
    rmseTextActor->GetPositionCoordinate()->SetCoordinateSystemToNormalizedViewport();
    rmseTextActor->GetPositionCoordinate()->SetValue(0.45, 0.45);

    // Enable background and set background color to red (or red-ish transparent)

    // Enable border (outline)
    rmseTextActor->GetTextProperty()->SetFrame(true);
    rmseTextActor->GetTextProperty()->SetFrameWidth(3);           // thickness of the border
    rmseTextActor->GetTextProperty()->SetFrameColor(0.2, 0.2, 0.2); // red border

    overlayRenderer->AddActor2D(rmseTextActor);
    m_openGlRenWinVerif->AddRenderer(overlayRenderer);

    m_pvtkWidgetVerif = new QVTKOpenGLNativeWidget;
    m_pvtkWidgetVerif->SetRenderWindow(m_openGlRenWinVerif);
    m_pvtkWidgetVerif->grabGesture(Qt::PinchGesture);
    m_pvtkWidgetVerif->setAttribute(Qt::WA_AcceptTouchEvents);
    m_pvtkWidgetVerif->installEventFilter(this);

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(m_pvtkWidgetVerif);
    this->setLayout(mainLayout);



    importstltool();

    m_verRenderer->AddActor(m_stlActorToolV);
    m_verRenderer2->AddActor(m_stlActorToolV);
    m_verRenderer3->AddActor(m_stlActorToolV);
    m_verRenderer4->AddActor(m_stlActorToolV);


    startRenderingTimerV = new QTimer(this);
    connect(startRenderingTimerV, &QTimer::timeout, this, &VerificationImageless::updateRender);
    startRenderingTimerV->setInterval(5); // 5 ms


    m_verRenderer->AddActor(m_verSurfaceActorF);
    m_verRenderer->AddActor(m_verSurfaceActorT);

    m_verRenderer2->AddActor(m_verSurfaceActorF);
    m_verRenderer2->AddActor(m_verSurfaceActorT);

    m_verRenderer3->AddActor(m_verSurfaceActorF);
    m_verRenderer3->AddActor(m_verSurfaceActorT);

    m_verRenderer4->AddActor(m_verSurfaceActorF);
    m_verRenderer4->AddActor(m_verSurfaceActorT);

    QString currentDir = QDir::currentPath();

    // Create the subdirectory "newfolder" if it doesn't exist
    QDir dir(currentDir);
    if (!dir.exists("BoneModel")) {
        dir.mkdir("BoneModel");
    }

    femurpath = dir.filePath("BoneModel/FemurImageLess.stl");
    tibiapath = dir.filePath("BoneModel/TibiaImageLess.stl");

    auto noStyle = vtkSmartPointer<PanZoomInteractorStyle>::New();
    m_openGlRenWinVerif->GetInteractor()->SetInteractorStyle(noStyle);





    //    QString axesimg = QDir::currentPath() + "/thumbnails/axisbutton.png"; //"E:\SegDemo\TKA\TKA_15MAY\TKA\build\thumbnails\axisbutton.png"

    //    vtkSmartPointer<vtkPNGReader> imageReader = vtkSmartPointer<vtkPNGReader>::New();
    //    imageReader->SetFileName(axesimg.toUtf8());  // Replace with your image path
    //    imageReader->Update();

    //    vtkSmartPointer<vtkImageResize> resizeFilter = vtkSmartPointer<vtkImageResize>::New();
    //    resizeFilter->SetInputConnection(imageReader->GetOutputPort());
    //    resizeFilter->SetResizeMethodToOutputDimensions();
    //    resizeFilter->SetOutputDimensions(50, 50, 1);  // Set desired pixel dimensions
    //    resizeFilter->Update();

    //    vtkSmartPointer<vtkImageMapper> imageMapper = vtkSmartPointer<vtkImageMapper>::New();
    //    imageMapper->SetInputConnection(resizeFilter->GetOutputPort());
    //    imageMapper->SetColorWindow(255);
    //    imageMapper->SetColorLevel(127.5);

    //    vtkSmartPointer<vtkActor2D> imageActor = vtkSmartPointer<vtkActor2D>::New();
    //    imageActor->SetMapper(imageMapper);
    //    imageActor->SetPosition(1300, 0);  // Normalized viewport coordinates

    //    overlayRenderer->AddActor2D(imageActor);









}

VerificationImageless::~VerificationImageless()
{

    startRenderingTimerV->stop();

}



void VerificationImageless:: PlaceTextInRenderer(vtkTextActor* actor, vtkRenderer* renderer, const std::string& text, bool isLeft, double yOffset, double xOffset)
{

    SPDLOG_INFO("PlaceTextInRenderer VerificationImageless");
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



void VerificationImageless::slotToolOrientFemur(Eigen::Matrix4d  tf_femur)
{
    SPDLOG_INFO("slotToolOrientFemur verification");
    tf_femur = tMatPtFemur * tf_femur;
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
    //    showCrossSection(coord);

    //calculateRMSE(m_verAnnotationPt, coord);
    emit femurToolPositionComputed(coord);
}


void VerificationImageless::showHidebones(QString anatomy){

    SPDLOG_INFO("showHidebones VerificationImageless");

    if(anatomy == "Femur"){
        qDebug() << "hiding tibia bone";
        SPDLOG_INFO("hiding tibia bone");
        m_verSurfaceActorT->SetVisibility(false);
        m_surfaceGlyphActorT->SetVisibility(false);

        for (size_t i = 0; i < sphereActors_T.size(); ++i) {
            m_verRenderer->RemoveActor(sphereActors_T[i]);
            m_verRenderer2->RemoveActor(sphereActors_T[i]);
            m_verRenderer3->RemoveActor(sphereActors_T[i]);
            m_verRenderer4->RemoveActor(sphereActors_T[i]);
        }

        for (size_t i = 0; i < axisActors_T.size(); ++i) {
            m_verRenderer->RemoveActor(axisActors_T[i]);
            m_verRenderer2->RemoveActor(axisActors_T[i]);
            m_verRenderer3->RemoveActor(axisActors_T[i]);
            m_verRenderer4->RemoveActor(axisActors_T[i]);
        }

    }else{
        qDebug() << "hiding femur bone";
        SPDLOG_INFO("hiding femur bone");
        m_verSurfaceActorF->SetVisibility(false);
        m_surfaceGlyphActorF->SetVisibility(false);


        for (size_t i = 0; i < sphereActors_F.size(); ++i) {
            m_verRenderer->RemoveActor(sphereActors_F[i]);
            m_verRenderer2->RemoveActor(sphereActors_F[i]);
            m_verRenderer3->RemoveActor(sphereActors_F[i]);
            m_verRenderer4->RemoveActor(sphereActors_F[i]);
        }

        for (size_t i = 0; i < axisActors_F.size(); ++i) {
            m_verRenderer->RemoveActor(axisActors_F[i]);
            m_verRenderer2->RemoveActor(axisActors_F[i]);
            m_verRenderer3->RemoveActor(axisActors_F[i]);
            m_verRenderer4->RemoveActor(axisActors_F[i]);
        }
    }
}


void VerificationImageless::slotToolOrientTibia(Eigen::Matrix4d  tf_tibia)
{
    //SPDLOG_INFO("slotToolOrientTibia verification");
    tf_tibia = tMatPtTibia * tf_tibia;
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

    emit tibiaToolPositionComputed(coord);
}


/*

void VerificationImageless::slotSelKnee(const QString qstrSelKnee)
{
    kneeSide = qstrSelKnee;

    if(kneeSide == "L")
    {
        if(m_anatomy == "Femur"){
            PlaceTextInRenderer(MedialActor_1, m_verRenderer, "M", true, 0.08, 0.02);
            PlaceTextInRenderer(LateralActor_1, m_verRenderer, "L", false, 0.08, 0.02);

            PlaceTextInRenderer(MedialActor_2, m_verRenderer2, "P", true, 0.08, 0.02);
            PlaceTextInRenderer(LateralActor_2, m_verRenderer2, "D", false, 0.08, 0.02);

            PlaceTextInRenderer(MedialActor_3, m_verRenderer3, "M", true, 0.08, 0.02);
            PlaceTextInRenderer(LateralActor_3, m_verRenderer3, "L", false, 0.08, 0.02);

            PlaceTextInRenderer(MedialActor_4, m_verRenderer4, "D", true, 0.08, 0.02);
            PlaceTextInRenderer(LateralActor_4, m_verRenderer4, "P", false, 0.08, 0.02);
        }
        else {
            qDebug()<<" tibia anatomy ";
            PlaceTextInRenderer(MedialActor_1, m_verRenderer, "M", true,0.08,0.02);
            PlaceTextInRenderer(LateralActor_1, m_verRenderer, "L", false,0.08,0.02);

            PlaceTextInRenderer(MedialActor_2, m_verRenderer2, "P", true,0.08,0.02);
            PlaceTextInRenderer(LateralActor_2, m_verRenderer2, "A", false,0.08,0.02);

            PlaceTextInRenderer(MedialActor_3, m_verRenderer3, "M", true,0.08,0.02);
            PlaceTextInRenderer(LateralActor_3, m_verRenderer3, "L", false,0.08,0.02);

            PlaceTextInRenderer(MedialActor_4, m_verRenderer4, "A", true,0.08,0.02);
            PlaceTextInRenderer(LateralActor_4, m_verRenderer4, "P", false,0.08,0.02);
        }
    }
    else if(kneeSide == "R")
    {
        if(m_anatomy == "Femur"){
            PlaceTextInRenderer(MedialActor_1, m_verRenderer, "L", true, 0.08, 0.02);
            PlaceTextInRenderer(LateralActor_1, m_verRenderer, "M", false, 0.08, 0.02);

            PlaceTextInRenderer(MedialActor_2, m_verRenderer2, "P", true, 0.08, 0.02);
            PlaceTextInRenderer(LateralActor_2, m_verRenderer2, "D", false, 0.08, 0.02);

            PlaceTextInRenderer(MedialActor_3, m_verRenderer3, "L", true, 0.08, 0.02);
            PlaceTextInRenderer(LateralActor_3, m_verRenderer3, "M", false, 0.08, 0.02);

            PlaceTextInRenderer(MedialActor_4, m_verRenderer4, "D", true, 0.08, 0.02);
            PlaceTextInRenderer(LateralActor_4, m_verRenderer4, "P", false, 0.08, 0.02);
        }
        else {
            PlaceTextInRenderer(MedialActor_1, m_verRenderer, "L", true,0.08,0.02);
            PlaceTextInRenderer(LateralActor_1, m_verRenderer, "M", false,0.08,0.02);

            PlaceTextInRenderer(MedialActor_2, m_verRenderer2, "P", true,0.08,0.02);
            PlaceTextInRenderer(LateralActor_2, m_verRenderer2, "A", false,0.08,0.02);

            PlaceTextInRenderer(MedialActor_3, m_verRenderer3, "L", true,0.08,0.02);
            PlaceTextInRenderer(LateralActor_3, m_verRenderer3, "M", false,0.08,0.02);

            PlaceTextInRenderer(MedialActor_4, m_verRenderer4, "A", true,0.08,0.02);
            PlaceTextInRenderer(LateralActor_4, m_verRenderer4, "P", false,0.08,0.02);
        }
    }

}
*/


void VerificationImageless::slotSelKnee(const QString qstrSelKnee)
{
    SPDLOG_INFO("slotSelKnee VerificationImageless");
    kneeSide = qstrSelKnee;

    if(kneeSide == "L")
    {
        if(m_anatomy == "Femur"){
            PlaceTextInRenderer(MedialActor_1, m_verRenderer, "M", true, -0.04, 0.02);
            PlaceTextInRenderer(LateralActor_1, m_verRenderer, "L", false, -0.04, 0.02);

            PlaceTextInRenderer(MedialActor_2, m_verRenderer2, "S", true, -0.04, 0.02);
            PlaceTextInRenderer(LateralActor_2, m_verRenderer2, "I", false,-0.04, 0.02);

            PlaceTextInRenderer(MedialActor_3, m_verRenderer3, "M", true, -0.04, 0.02);
            PlaceTextInRenderer(LateralActor_3, m_verRenderer3, "L", false, -0.04, 0.02);

            PlaceTextInRenderer(MedialActor_4, m_verRenderer4, "I", true, -0.04, 0.02);
            PlaceTextInRenderer(LateralActor_4, m_verRenderer4, "S", false,-0.04, 0.02);
        }
        else {
            qDebug()<<" tibia anatomy ";
            SPDLOG_INFO("tibia anatomy");
            PlaceTextInRenderer(MedialActor_1, m_verRenderer, "M", true,-0.04,0.02);
            PlaceTextInRenderer(LateralActor_1, m_verRenderer, "L", false,-0.04,0.02);

            PlaceTextInRenderer(MedialActor_2, m_verRenderer2, "A", true,-0.04,0.02);
            PlaceTextInRenderer(LateralActor_2, m_verRenderer2, "P", false,-0.04,0.02);

            PlaceTextInRenderer(MedialActor_3, m_verRenderer3, "M", true,-0.04,0.02);
            PlaceTextInRenderer(LateralActor_3, m_verRenderer3, "L", false,-0.04,0.02);

            PlaceTextInRenderer(MedialActor_4, m_verRenderer4, "P", true,-0.04,0.02);
            PlaceTextInRenderer(LateralActor_4, m_verRenderer4, "A", false,-0.04,0.02);
        }
    }
    else if(kneeSide == "R")
    {
        if(m_anatomy == "Femur"){
            PlaceTextInRenderer(MedialActor_1, m_verRenderer, "L", true, -0.04, 0.02);
            PlaceTextInRenderer(LateralActor_1, m_verRenderer, "M", false,-0.04, 0.04);

            PlaceTextInRenderer(MedialActor_2, m_verRenderer2, "S", true, -0.04, 0.02);
            PlaceTextInRenderer(LateralActor_2, m_verRenderer2, "I", false,-0.04, 0.02);

            PlaceTextInRenderer(MedialActor_3, m_verRenderer3, "L", true, -0.04, 0.02);
            PlaceTextInRenderer(LateralActor_3, m_verRenderer3, "M", false, -0.04, 0.04);

            PlaceTextInRenderer(MedialActor_4, m_verRenderer4, "I", true, -0.04, 0.02);
            PlaceTextInRenderer(LateralActor_4, m_verRenderer4, "S", false, -0.04, 0.02);
        }
        else {
            PlaceTextInRenderer(MedialActor_1, m_verRenderer, "L", true,-0.04,0.02);
            PlaceTextInRenderer(LateralActor_1, m_verRenderer, "M", false,-0.04,0.04);

            PlaceTextInRenderer(MedialActor_2, m_verRenderer2, "A", true,-0.04,0.02);
            PlaceTextInRenderer(LateralActor_2, m_verRenderer2, "P", false,-0.04,0.02);

            PlaceTextInRenderer(MedialActor_3, m_verRenderer3, "L", true,-0.04,0.02);
            PlaceTextInRenderer(LateralActor_3, m_verRenderer3, "M", false,-0.04,0.04);

            PlaceTextInRenderer(MedialActor_4, m_verRenderer4, "P", true,-0.04,0.02);
            PlaceTextInRenderer(LateralActor_4, m_verRenderer4, "A", false,-0.04,0.02);
        }
    }

}

void VerificationImageless::showCrossSection(QVector3D point)
{
    //SPDLOG_INFO("showCrossSection verification");
    //    m_verRendererCrossSection->GetActiveCamera()->SetPosition(initialPosition);
    //    m_verRendererCrossSection->GetActiveCamera()->SetFocalPoint(initialFocalPoint);
    //    m_verRendererCrossSection->GetActiveCamera()->SetViewUp(initialViewUp);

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

    //    m_verRendererCrossSection->ResetCamera();
    //    m_verRendererCrossSection->GetActiveCamera()->Zoom(3.5);
    //    double focus[3];//
    //    m_verRendererCrossSection->GetActiveCamera()->GetFocalPoint(focus);
    //    m_verRendererCrossSection->GetActiveCamera()->SetFocalPoint(point[0], point[1], 0);

}




void VerificationImageless::landmarkpointsslot(QHash<int, AnatomyData> landmarkData)
{
    SPDLOG_INFO("landmarkpointsslot verification");
    annotationlandmarkPoints.clear();
    annotationlandmarkPoints= landmarkData;

    for (auto it = annotationlandmarkPoints.begin(); it != annotationlandmarkPoints.end(); ++it)
    {
        landmarkannoatateddata =it.value();  // Return the AnatomyData if boneName matches
    }
}

void VerificationImageless::slotWinLevelWinWidth(int lvl, int wdt)
{
    SPDLOG_INFO("slotWinLevelWinWidth verification");
    m_winLvl = lvl;
    m_winwdt = wdt;
}

void VerificationImageless::slotPath(QString a)
{
    if(a == "Femur")
        emit signalImagelessSTLpathFemur(femurpath);
    else
        emit signalImagelessSTLpathTibia(tibiapath);
}

void VerificationImageless::slotPolydata(QString a, vtkPolyData *p)
{
    SPDLOG_INFO("slotPolydata verification");
    loadSTL(a, p);

}

void VerificationImageless::slotPatchPolydata(QString A, vtkPolyData *P)
{
    SPDLOG_INFO(":slotPatchPolydata VerificationImageless");
    qDebug()<<" recieved patch "<<A;
    SPDLOG_INFO("recieved patch :{}",A.toUtf8().constData());
    if(A == "Femur"){
        patchPolydataFem->Initialize();
        patchPolydataFem->DeepCopy(P);

        vtkSmartPointer<vtkSphereSource> m_sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        m_sphereSource->SetRadius(0.7);
        m_sphereSource->SetThetaResolution(12);
        m_sphereSource->SetPhiResolution(12);
        m_sphereSource->Update();

        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper->SetInputData(patchPolydataFem);
        m_surfaceGlyphMapper->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper->ScalarVisibilityOff();

        m_surfaceGlyphActorF->SetMapper(m_surfaceGlyphMapper);
        m_surfaceGlyphActorF->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow
        m_verRenderer->AddActor(m_surfaceGlyphActorF);
        m_verRenderer2->AddActor(m_surfaceGlyphActorF);
        m_verRenderer3->AddActor(m_surfaceGlyphActorF);
        m_verRenderer4->AddActor(m_surfaceGlyphActorF);

    }
    else {
        patchPolydataTib->Initialize();
        patchPolydataTib->DeepCopy(P);

        vtkSmartPointer<vtkSphereSource> m_sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        m_sphereSource->SetRadius(0.7);
        m_sphereSource->SetThetaResolution(12);
        m_sphereSource->SetPhiResolution(12);
        m_sphereSource->Update();

        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper->SetInputData(patchPolydataTib);
        m_surfaceGlyphMapper->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper->ScalarVisibilityOff();

        m_surfaceGlyphActorT->SetMapper(m_surfaceGlyphMapper);
        m_surfaceGlyphActorT->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow
        m_verRenderer->AddActor(m_surfaceGlyphActorT);
        m_verRenderer2->AddActor(m_surfaceGlyphActorT);
        m_verRenderer3->AddActor(m_surfaceGlyphActorT);
        m_verRenderer4->AddActor(m_surfaceGlyphActorT);


    }

}

void VerificationImageless::slotImagelessSTLpathFemur(QString a)
{
    //    m_fem = a;
    //    loadSTL("Femur");
}

void VerificationImageless::slotImagelessSTLpathTibia(QString a)
{
    //    m_tib = a;
    //    loadSTL("Tibia");
}

void VerificationImageless::storing_transformedLandmarks(QVector<WorldLandmarkPoint> transformedLandmarks)
{
    SPDLOG_INFO("storing_transformedLandmarks femur verification");
//    transformedLandmarks_verification.clear();
    transformedLandmarks_verification = transformedLandmarks;
}

QVector<WorldLandmarkPoint>  VerificationImageless::getFemurLandmarks() const {
    qDebug()<<"getFemurLandmarks"<<transformedLandmarks_verification.size();
    return  transformedLandmarks_verification;
}




void VerificationImageless::storing_transformedLandmarks_tibia(QVector<WorldLandmarkPoint> transformedLandmarks_tibia)
{
    SPDLOG_INFO("storing_transformedLandmarks_tibia verification");
    transformedLandmarks_verification_tibia = transformedLandmarks_tibia;
}

QVector<WorldLandmarkPoint> VerificationImageless::getTibiaLandmarks() const {
    return  transformedLandmarks_verification_tibia;
}


void VerificationImageless::loadSTL(QString a, vtkPolyData* poly)
{
    qDebug()<<" loading stl ";
    SPDLOG_INFO("loadSTL verification");
    if(a == "Femur"){
        femurPoly->DeepCopy(poly);
        m_verSurfaceMapperF->SetInputData(poly);
        m_verSurfaceMapperF->SetScalarVisibility(false);
        m_verSurfaceMapperF->Update();
        m_verSurfaceActorF->SetMapper(m_verSurfaceMapperF);
        m_verSurfaceActorF->GetProperty()->SetOpacity(0.5);
        m_verSurfaceActorF->SetVisibility(true);
        m_verSurfaceActorT->SetVisibility(false);

        if(!m_verRenderer->HasViewProp(m_verSurfaceActorF))
            m_verRenderer->AddActor(m_verSurfaceActorF);
        if(!m_verRenderer2->HasViewProp(m_verSurfaceActorF))
            m_verRenderer2->AddActor(m_verSurfaceActorF);
        if(!m_verRenderer3->HasViewProp(m_verSurfaceActorF))
            m_verRenderer3->AddActor(m_verSurfaceActorF);
        if(!m_verRenderer4->HasViewProp(m_verSurfaceActorF))
            m_verRenderer4->AddActor(m_verSurfaceActorF);
    }
    else if (a == "Tibia"){
        tibiaPoly->DeepCopy(poly);
        m_verSurfaceMapper->SetInputData(poly);
        m_verSurfaceMapper->SetScalarVisibility(false);
        m_verSurfaceMapper->Update();
        m_verSurfaceActorT->SetMapper(m_verSurfaceMapper);
        m_verSurfaceActorT->GetProperty()->SetOpacity(0.5);
        m_verSurfaceActorF->SetVisibility(false);
        m_verSurfaceActorT->SetVisibility(true);

        if(!m_verRenderer->HasViewProp(m_verSurfaceActorT))
            m_verRenderer->AddActor(m_verSurfaceActorT);
        if(!m_verRenderer2->HasViewProp(m_verSurfaceActorT))
            m_verRenderer2->AddActor(m_verSurfaceActorT);
        if(!m_verRenderer3->HasViewProp(m_verSurfaceActorT))
            m_verRenderer3->AddActor(m_verSurfaceActorT);
        if(!m_verRenderer4->HasViewProp(m_verSurfaceActorT))
            m_verRenderer4->AddActor(m_verSurfaceActorT);
    }
    else {
        m_verRenderer->RemoveActor(m_verSurfaceActorF);
        m_verRenderer->RemoveActor(m_verSurfaceActorT);

        m_verRenderer2->RemoveActor(m_verSurfaceActorF);
        m_verRenderer2->RemoveActor(m_verSurfaceActorT);

        m_verRenderer3->RemoveActor(m_verSurfaceActorF);
        m_verRenderer3->RemoveActor(m_verSurfaceActorT);

        m_verRenderer4->RemoveActor(m_verSurfaceActorF);
        m_verRenderer4->RemoveActor(m_verSurfaceActorT);
    }
    m_verRenderer->ResetCamera();
    m_verRenderer2->ResetCamera();
    m_verRenderer3->ResetCamera();
    m_verRenderer4->ResetCamera();

}




void VerificationImageless::slotShowTransformedPoints(QString anatomy, int id, QString lndmarkname)
{

    SPDLOG_INFO("slotShowTransformedPoints verification");
    m_verLandmarkid = id;
    m_anatomy = anatomy;

    if (anatomy == "Femur" && !transformedLandmarks_verification.empty()) {
        SPDLOG_INFO("slotShowTransformedPoints Femur verification");



        for (size_t i = 0; i < sphereActors_T.size(); ++i) {
            if( sphereActors_T[i]){
                m_verRenderer->RemoveActor(sphereActors_T[i]);
                m_verRenderer2->RemoveActor(sphereActors_T[i]);
                m_verRenderer3->RemoveActor(sphereActors_T[i]);
                m_verRenderer4->RemoveActor(sphereActors_T[i]);
            }

        }

        for (size_t i = 0; i < axisActors_T.size(); ++i) {
            if(axisActors_T[i]){
                m_verRenderer->RemoveActor(axisActors_T[i]);
                m_verRenderer2->RemoveActor(axisActors_T[i]);
                m_verRenderer3->RemoveActor(axisActors_T[i]);
                m_verRenderer4->RemoveActor(axisActors_T[i]);
            }
        }

        slotSelKnee(kneeSide);

        emit signaldicomDataLoaded(patchPolydataFem, "Femur");

        m_surfaceGlyphActorT->SetVisibility(false);
        m_surfaceGlyphActorF->SetVisibility(true);

        m_verSurfaceActorF->SetVisibility(true);
        m_verSurfaceActorT->SetVisibility(false);

        vtkSmartPointer<vtkCamera> camera1 = m_verRenderer->GetActiveCamera();
        vtkSmartPointer<vtkCamera> camera2 = m_verRenderer2->GetActiveCamera();
        vtkSmartPointer<vtkCamera> camera3 = m_verRenderer3->GetActiveCamera();
        vtkSmartPointer<vtkCamera> camera4 = m_verRenderer4->GetActiveCamera();



        camera1->SetPosition(-1000.0, 0.0, 0.0);
        camera1->SetFocalPoint(15.0, 0.0, 0.0);
        camera1->SetViewUp(0, 0.0, -1.0);
        camera1->SetParallelProjection(true);
        camera1->SetParallelScale(40);
        camera1->Zoom(0.9);
        camera1->Elevation(+80);
        m_verRenderer->ResetCameraClippingRange();



        double bounds[6];
        m_verSurfaceActorF->GetBounds(bounds);
        double center[3];
        center[0] = (bounds[0] + bounds[1]) * 0.5;
        center[1] = (bounds[2] + bounds[3]) * 0.5;
        center[2] = (bounds[4] + bounds[5]) * 0.5;
        double maxLength = std::max({bounds[1] - bounds[0],
                                     bounds[3] - bounds[2],
                                     bounds[5] - bounds[4]});
        camera3->SetFocalPoint(center[0], center[1], center[2]);
        camera3->SetPosition(-center[0] - 73, center[1], center[2]);
        camera3->SetViewUp(0, 0, -1);
        camera3->SetParallelProjection(false);
        m_verRenderer2->ResetCameraClippingRange();



        // ===== FRONT VIEW (camera2, -Y) =====
        double bounds_F_Y[6];
        m_verSurfaceActorF->GetBounds(bounds_F_Y);

        double center_F_Y[3];
        center_F_Y[0] = (bounds_F_Y[0] + bounds_F_Y[1]) * 0.5;
        center_F_Y[1] = (bounds_F_Y[2] + bounds_F_Y[3]) * 0.5;
        center_F_Y[2] = (bounds_F_Y[4] + bounds_F_Y[5]) * 0.5;

        double maxLength_F_Y = std::max({
            bounds_F_Y[1] - bounds_F_Y[0],
            bounds_F_Y[3] - bounds_F_Y[2],
            bounds_F_Y[5] - bounds_F_Y[4]
        });

        camera2->SetFocalPoint(center_F_Y[0]-48, center_F_Y[1], center_F_Y[2]);
        camera2->SetPosition(center_F_Y[0], center_F_Y[1] - 2.0 * maxLength_F_Y, center_F_Y[2]);
        camera2->SetViewUp(0.0, 0.0, -1.0);   // keep Z axis up

        camera2->SetParallelProjection(true);
        camera2->SetParallelScale(0.35 * maxLength_F_Y);

        m_verRenderer3->ResetCameraClippingRange();


        // ===== BACK VIEW (camera4, +Y) =====
        double bounds_F_pY[6];
        m_verSurfaceActorF->GetBounds(bounds_F_pY);

        double center_F_pY[3];
        center_F_pY[0] = (bounds_F_pY[0] + bounds_F_pY[1]) * 0.5;
        center_F_pY[1] = (bounds_F_pY[2] + bounds_F_pY[3]) * 0.5;
        center_F_pY[2] = (bounds_F_pY[4] + bounds_F_pY[5]) * 0.5;

        double maxLength_F_pY = std::max({
            bounds_F_pY[1] - bounds_F_pY[0],
            bounds_F_pY[3] - bounds_F_pY[2],
            bounds_F_pY[5] - bounds_F_pY[4]
        });

        camera4->SetFocalPoint(center_F_pY[0]-48, center_F_pY[1], center_F_pY[2]);
        camera4->SetPosition(center_F_pY[0], center_F_pY[1] + 2.0 * maxLength_F_pY, center_F_pY[2]);
        camera4->SetViewUp(0.0, 0.0, -1.0);   // keep Z axis up

        camera4->SetParallelProjection(true);
        camera4->SetParallelScale(0.35 * maxLength_F_pY);

        m_verRenderer4->ResetCameraClippingRange();




//        double bounds_F_Y[6];
//        m_verSurfaceActorF->GetBounds(bounds_F_Y);

//        double center_F_Y[3];
//        center_F_Y[0] = (bounds_F_Y[0] + bounds_F_Y[1]) * 0.5;
//        center_F_Y[1] = (bounds_F_Y[2] + bounds_F_Y[3]) * 0.5;
//        center_F_Y[2] = (bounds_F_Y[4] + bounds_F_Y[5]) * 0.5;

//        double maxLength_F_Y = std::max({
//            bounds_F_Y[1] - bounds_F_Y[0],
//            bounds_F_Y[3] - bounds_F_Y[2],
//            bounds_F_Y[5] - bounds_F_Y[4]
//        });

//        camera2->SetFocalPoint(center_F_Y[0]-50, center_F_Y[1], center_F_Y[2]);
//        camera2->SetPosition(center_F_Y[0], center_F_Y[1] - 2.0 * maxLength_F_Y, center_F_Y[2]);
//        camera2->SetViewUp(0.0, 0.0, -1.0);   // keep Z axis up

//        camera2->SetParallelProjection(true);

//        camera2->SetParallelScale(0.35 * maxLength_F_Y);


//        m_verRenderer3->ResetCameraClippingRange();





//        double bounds_F_pY[6];
//        m_verSurfaceActorF->GetBounds(bounds_F_pY);

//        double center_F_pY[3];
//        center_F_pY[0] = (bounds_F_pY[0] + bounds_F_pY[1]) * 0.5;
//        center_F_pY[1] = (bounds_F_pY[2] + bounds_F_pY[3]) * 0.5;
//        center_F_pY[2] = (bounds_F_pY[4] + bounds_F_pY[5]) * 0.5;

//        double maxLength_F_pY = std::max({
//            bounds_F_pY[1] - bounds_F_pY[0],
//            bounds_F_pY[3] - bounds_F_pY[2],
//            bounds_F_pY[5] - bounds_F_pY[4]
//        });

//        camera4->SetFocalPoint(center_F_pY[0] - 50, center_F_pY[1], center_F_pY[2]);  // shifted a bit to the right (same as your -Y version)
//        camera4->SetPosition(center_F_pY[0], center_F_pY[1] + 2.0 * maxLength_F_pY, center_F_pY[2]);
//        camera4->SetViewUp(0.0, 0.0, -1.0);   // keep Z axis up

//        camera4->SetParallelProjection(true);

//        camera4->SetParallelScale(0.35 * maxLength_F_pY);

//        m_verRenderer4->ResetCameraClippingRange();













        for (auto& actor : sphereActors_F) {
            if(actor){
                m_verRenderer->RemoveActor(actor);
                m_verRenderer2->RemoveActor(actor);
                m_verRenderer3->RemoveActor(actor);
                m_verRenderer4->RemoveActor(actor);
            }
        }


        sphereActors_F.clear();

        for (size_t i = 0; i < transformedLandmarks_verification.size(); ++i) {
            auto sphereSource = vtkSmartPointer<vtkSphereSource>::New();
            sphereSource->SetCenter(transformedLandmarks_verification[i].coordinates);
            sphereSource->SetRadius(2.0);
            sphereSource->SetThetaResolution(30);
            sphereSource->SetPhiResolution(30);
            sphereSource->Update();

            auto sphereMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
            sphereMapper->SetInputConnection(sphereSource->GetOutputPort());

            auto actor = vtkSmartPointer<vtkActor>::New();
            actor->SetMapper(sphereMapper);
            actor->GetProperty()->SetColor(1.0, 1.0, 1.0);
            actor->GetProperty()->LightingOff();

            m_verRenderer->AddActor(actor);
            m_verRenderer2->AddActor(actor);
            m_verRenderer3->AddActor(actor);
            m_verRenderer4->AddActor(actor);

            sphereActors_F.push_back(actor);
        }


        //LINE


        for (auto& actor : axisActors_F) {
            if(actor){
                m_verRenderer->RemoveActor(actor);
                m_verRenderer2->RemoveActor(actor);
                m_verRenderer3->RemoveActor(actor);
                m_verRenderer4->RemoveActor(actor);
            }
        }
        axisActors_F.clear();

        std::vector<std::pair<int,int>> axisDefs = {
            {0, 1},   // Mechanical axis
            {2, 3},   // TEA axis (example indices)
            {4, 5},   //distal
            {6, 7}// Posterior axis (example indices)
        };

        for (const auto& def : axisDefs)
        {
            int idx1 = def.first;
            int idx2 = def.second;

            auto lineSource = vtkSmartPointer<vtkLineSource>::New();
            lineSource->SetPoint1(transformedLandmarks_verification[idx1].coordinates);
            lineSource->SetPoint2(transformedLandmarks_verification[idx2].coordinates);
            lineSource->Update();

            auto lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
            lineMapper->SetInputConnection(lineSource->GetOutputPort());

            auto actor = vtkSmartPointer<vtkActor>::New();
            actor->SetMapper(lineMapper);
            actor->GetProperty()->SetColor(1.0, 1.0, 1.0);   // White
            actor->GetProperty()->SetLineWidth(4.0);
            actor->GetProperty()->LightingOff();

            m_verRenderer->AddActor(actor);
            m_verRenderer2->AddActor(actor);
            m_verRenderer3->AddActor(actor);
            m_verRenderer4->AddActor(actor);

            axisActors_F.push_back(actor);
        }


        axesStatus_f = true;

        emit signalImagelessSTLpathFemur(femurpath);
        emit signalForPLaneload();

    }

    else if(!transformedLandmarks_verification_tibia.empty() && anatomy == "Tibia") {
        SPDLOG_INFO("slotShowTransformedPoints Tibia verification");




        slotSelKnee(kneeSide);



        for (size_t i = 0; i < sphereActors_F.size(); ++i) {
            if(sphereActors_F[i]){
                m_verRenderer->RemoveActor(sphereActors_F[i]);
                m_verRenderer2->RemoveActor(sphereActors_F[i]);
                m_verRenderer3->RemoveActor(sphereActors_F[i]);
                m_verRenderer4->RemoveActor(sphereActors_F[i]);
            }
        }

        for (size_t i = 0; i < axisActors_F.size(); ++i) {
            if(axisActors_F[i]){
                m_verRenderer->RemoveActor(axisActors_F[i]);
                m_verRenderer2->RemoveActor(axisActors_F[i]);
                m_verRenderer3->RemoveActor(axisActors_F[i]);
                m_verRenderer4->RemoveActor(axisActors_F[i]);
            }
        }





        qDebug()<<" tib visible 1 ";
        SPDLOG_INFO("tib visible 1 ");
        emit signaldicomDataLoaded(patchPolydataTib, "Tibia");

        m_verSurfaceActorF->SetVisibility(false);
        m_verSurfaceActorT->SetVisibility(true);

        m_surfaceGlyphActorT->SetVisibility(true);
        m_surfaceGlyphActorF->SetVisibility(false);




        vtkSmartPointer<vtkCamera> camera1 = m_verRenderer->GetActiveCamera();
        vtkSmartPointer<vtkCamera> camera2 = m_verRenderer2->GetActiveCamera();
        vtkSmartPointer<vtkCamera> camera3 = m_verRenderer3->GetActiveCamera();
        vtkSmartPointer<vtkCamera> camera4 = m_verRenderer4->GetActiveCamera();


        double bounds[6];
        m_verSurfaceActorT->GetBounds(bounds);

        double center[3];
        center[0] = (bounds[0] + bounds[1]) * 0.5;
        center[1] = (bounds[2] + bounds[3]) * 0.5;
        center[2] = (bounds[4] + bounds[5]) * 0.5;

        double maxLength = std::max({
            bounds[1] - bounds[0],
            bounds[3] - bounds[2],
            bounds[5] - bounds[4]
        });

        // Position camera along +X axis, offset by object size
        camera3->SetFocalPoint(center[0], center[1], center[2]);
        camera3->SetPosition(-center[0] - 70, center[1], center[2]);
        camera3->SetViewUp(0.0, 0.0, 1.0);

        camera3->SetParallelProjection(false);
        m_verRenderer3->ResetCameraClippingRange();


        camera1->SetPosition(40.0, 0.0, -1000.0);
        camera1->SetFocalPoint(40.0, 0.0, 0.0);
        camera1->SetViewUp(-1.0, 0.0, 0.0);
        camera1->SetParallelProjection(true);
        camera1->SetParallelScale(45);
        camera1->Zoom(0.9);
        m_verRenderer->ResetCameraClippingRange();


        camera2->SetPosition(30.0, -1000.0, 0.0); // Below XY plane
        camera2->SetFocalPoint(30.0, 0.0, 0.0);
        camera2->SetViewUp(-1.0, 0.0, 0.0);
        camera2->SetParallelProjection(true);
        camera2->SetParallelScale(40);
        camera2->Zoom(0.9);
        m_verRenderer2->ResetCameraClippingRange();

        camera4->SetPosition(30.0, 1000.0, 0.0); // Below XY plane
        camera4->SetFocalPoint(30.0, 0.0, 0.0);
        camera4->SetViewUp(-1.0, 0.0, 0.0);
        camera4->SetParallelProjection(true);
        camera4->SetParallelScale(40);
        camera4->Zoom(0.9);
        m_verRenderer4->ResetCameraClippingRange();











        for (auto& actor : sphereActors_T) {
            if(actor){
                m_verRenderer->RemoveActor(actor);
                m_verRenderer2->RemoveActor(actor);
                m_verRenderer3->RemoveActor(actor);
                m_verRenderer4->RemoveActor(actor);
            }
        }
        sphereActors_T.clear();

        for (size_t i = 0; i < transformedLandmarks_verification_tibia.size(); ++i) {

            if (!(i == 0 || i == 1 || i == 2 || i == 5|| i == 6)) {
                continue;
            }

            auto sphereSource = vtkSmartPointer<vtkSphereSource>::New();
            sphereSource->SetCenter(transformedLandmarks_verification_tibia[i].coordinates);
            sphereSource->SetRadius(2.0);
            sphereSource->SetThetaResolution(30);
            sphereSource->SetPhiResolution(30);
            sphereSource->Update();

            auto sphereMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
            sphereMapper->SetInputConnection(sphereSource->GetOutputPort());

            auto actor = vtkSmartPointer<vtkActor>::New();
            actor->SetMapper(sphereMapper);
            actor->GetProperty()->SetColor(1.0, 1.0, 1.0);
            actor->GetProperty()->LightingOff();


            m_verRenderer->AddActor(actor);
            m_verRenderer2->AddActor(actor);
            m_verRenderer3->AddActor(actor);
            m_verRenderer4->AddActor(actor);

            sphereActors_T.push_back(actor);
        }


        //line


        // ---- Clear old tibia axis actors ----
        for (auto& actor : axisActors_T) {
            if(actor){
                m_verRenderer->RemoveActor(actor);
                m_verRenderer2->RemoveActor(actor);
                m_verRenderer3->RemoveActor(actor);
                m_verRenderer4->RemoveActor(actor);
            }
        }
        axisActors_T.clear();

        // ---- Precompute midpoint of malleoli ----
        std::array<double,3> malleolusMid = {
            (transformedLandmarks_verification_tibia[3].coordinates[0] + transformedLandmarks_verification_tibia[4].coordinates[0]) / 2.0,
            (transformedLandmarks_verification_tibia[3].coordinates[1] + transformedLandmarks_verification_tibia[4].coordinates[1]) / 2.0,
            (transformedLandmarks_verification_tibia[3].coordinates[2] + transformedLandmarks_verification_tibia[4].coordinates[2]) / 2.0
        };

        // ---- Axis definitions ----
        std::vector<std::tuple<std::array<double,3>, std::array<double,3>, double,double,double>> axisDefs_T;

        // Mechanical axis (red): tibia center [0] → midpoint of malleoli
        axisDefs_T.push_back({
                                 { transformedLandmarks_verification_tibia[0].coordinates[0],
                                   transformedLandmarks_verification_tibia[0].coordinates[1],
                                   transformedLandmarks_verification_tibia[0].coordinates[2] },
                                 malleolusMid,
                                 1.0, 1.0, 1.0
                             });

        // Plateau axis (green): medial [3] ↔ lateral [4]
        axisDefs_T.push_back({
                                 { transformedLandmarks_verification_tibia[1].coordinates[0],
                                   transformedLandmarks_verification_tibia[1].coordinates[1],
                                   transformedLandmarks_verification_tibia[1].coordinates[2] },
                                 { transformedLandmarks_verification_tibia[2].coordinates[0],
                                   transformedLandmarks_verification_tibia[2].coordinates[1],
                                   transformedLandmarks_verification_tibia[2].coordinates[2] },
                                 1.0, 1.0, 1.0
                             });

        for (const auto& def : axisDefs_T)
        {
            std::array<double,3> p1, p2;
            double r, g, b;
            std::tie(p1, p2, r, g, b) = def;

            auto lineSource = vtkSmartPointer<vtkLineSource>::New();
            lineSource->SetPoint1(p1.data());
            lineSource->SetPoint2(p2.data());
            lineSource->Update();

            auto lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
            lineMapper->SetInputConnection(lineSource->GetOutputPort());

            auto actor = vtkSmartPointer<vtkActor>::New();
            actor->SetMapper(lineMapper);
            actor->GetProperty()->SetColor(r, g, b);
            actor->GetProperty()->SetLineWidth(4.0);
            actor->GetProperty()->LightingOff();


            m_verRenderer->AddActor(actor);
            m_verRenderer2->AddActor(actor);
            m_verRenderer3->AddActor(actor);
            m_verRenderer4->AddActor(actor);

            axisActors_T.push_back(actor);
        }


        axesStatus_t = true;


        emit signalImagelessSTLpathTibia(tibiapath);
        emit signalForPLaneload();


    }
}



void VerificationImageless::calculateRMSE(double point[3], const QVector3D& referencePoint) {

    /*    SPDLOG_INFO("calculateRMSE verification");
    double diffX = point[0] - referencePoint.x();
    double diffY = point[1] - referencePoint.y();
    double diffZ = point[2] - referencePoint.z();

    double squaredError = diffX * diffX + diffY * diffY + diffZ * diffZ;
    double rmse = std::sqrt(squaredError / 3.0);

    //    qDebug() << " rmse " <<rmse;

    textAct = QString(" RMSE: %1\n").arg(rmse);

    rmseTextActor->SetInput(textAct.toStdString().c_str());
    rmseTextActor->GetTextProperty()->SetFontSize(24);
    rmseTextActor->GetTextProperty()->SetFontFamilyToArial();
    rmseTextActor->GetTextProperty()->BoldOn();
    rmseTextActor->GetPositionCoordinate()->SetCoordinateSystemToNormalizedViewport();
    rmseTextActor->GetPositionCoordinate()->SetValue(0.01, 0.01);      */             // Set text position in the window (pixels)

}

void VerificationImageless::updateRMSEText(double rmse)
{
    SPDLOG_INFO("updateRMSEText verification");
    //qDebug() << "updateRMSEText verification" << rmse;

    QString text = QString("\n  RMSE: %1  \n")
            .arg(rmse, 7, 'f', 2, QLatin1Char(' '));
    rmseTextActor->SetInput(text.toStdString().c_str());


    if(rmse < 0.5){
        rmseTextActor->GetTextProperty()->SetColor(0,1,0);
        emit signalMarkItemDone();
    }else{
        rmseTextActor->GetTextProperty()->SetColor(1,1,1);
    }
    rmseTextActor->SetInput(text.toStdString().c_str());
    rmseTextActor->GetPositionCoordinate()->SetValue(0.45, 0.45);

//    m_pvtkWidgetVerif->GetRenderWindow()->Render(); // Optional: update the render
}



void VerificationImageless::importstltool()
{
    SPDLOG_INFO("importstltool verification");
    m_stlReaderTool = vtkSmartPointer<vtkSTLReader>::New();
    QString stlpath = QDir::currentPath()+"/Plan/Viewer/NeedleTracker.stl";

    m_stlReaderTool->SetFileName(stlpath.toStdString().c_str());
    m_stlReaderTool->Update();

    m_stlMappertool = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    m_stlMappertool->SetInputConnection(m_stlReaderTool->GetOutputPort());

    m_stlActorToolV = vtkSmartPointer<vtkActor>::New();
    m_stlActorToolV->SetMapper(m_stlMappertool);

    m_stlActorToolV->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow
    m_stlActorToolV->GetProperty()->SetOpacity(1);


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


void VerificationImageless::onAxisButtonClicked()
{
    qDebug() << "Axis button clicked in VerificationImageless! , Status:";

    if (m_anatomy == "Femur") {
        // toggle state
        axesStatus_f = !axesStatus_f;

        for (auto actor : axisActors_F) {
            if (actor && m_verRenderer->HasViewProp(actor)) {
                actor->SetVisibility(axesStatus_f ? 1 : 0);
            }
        }
    } else {
        axesStatus_t = !axesStatus_t;

        for (auto actor : axisActors_T) {
            if (actor && m_verRenderer->HasViewProp(actor)) {
                actor->SetVisibility(axesStatus_t ? 1 : 0);
            }
        }
    }

//    m_verRenderer->GetRenderWindow()->Render();
}

void VerificationImageless::onBoneopacityBtnClicked()
{
    qDebug() << "BoneOpacity clicked in VerificationImageless!, Status:";

    if (m_anatomy == "Femur") {
        transStatus_f = !transStatus_f;
        m_verSurfaceActorF->GetProperty()->SetOpacity(transStatus_f ? 0.5 : 1.0);
    } else {
        transStatus_t = !transStatus_t;
        m_verSurfaceActorT->GetProperty()->SetOpacity(transStatus_t ? 0.5 : 1.0);
    }

//    m_verRenderer->GetRenderWindow()->Render();
}

void VerificationImageless::handlePinchGesture(QPinchGesture *gesture)
{

//    qreal scaleFactor = gesture->scaleFactor();

//      vtkCamera* camera = m_verRenderer2->GetActiveCamera();
//      if (camera)
//      {
//          double zoomFactor = camera->GetParallelScale() / scaleFactor;
//          camera->SetParallelScale(zoomFactor);
//          m_verRenderer2->ResetCameraClippingRange();
//          m_pvtkWidgetVerif->GetRenderWindow()->Render();
//      }


    QPointF center = gesture->centerPoint();
    QSize widgetSize = m_pvtkWidgetVerif->size();

    double normX = center.x() / widgetSize.width();
    double normY = 1.0 - (center.y() / widgetSize.height());  // VTK coords

    vtkRenderer* targetRenderer = nullptr;

    for (vtkRenderer* renderer : m_renderers)
    {
        double* vp = renderer->GetViewport();
        if (normX >= vp[0] && normX <= vp[2] &&
            normY >= vp[1] && normY <= vp[3])
        {
            targetRenderer = renderer;
            break;
        }
    }

    if (targetRenderer)
    {
        vtkCamera* camera = targetRenderer->GetActiveCamera();
        if (camera)
        {
            double zoomFactor = camera->GetParallelScale() / gesture->scaleFactor();
            camera->SetParallelScale(zoomFactor);
            targetRenderer->ResetCameraClippingRange();
            m_pvtkWidgetVerif->GetRenderWindow()->Render();
        }
    }

}


bool VerificationImageless::eventFilter(QObject* watched, QEvent* event)
{

     if (watched == m_pvtkWidgetVerif)
         {
             if (event->type() == QEvent::Gesture)
             {
                 qDebug() << "gestureEvent via eventFilter";

                 QGestureEvent* gestureEvent = static_cast<QGestureEvent*>(event);

                 if (QGesture* pinch = gestureEvent->gesture(Qt::PinchGesture))
                 {
                     qDebug() << "Pinch gesture";
                     handlePinchGesture(static_cast<QPinchGesture*>(pinch));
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
