#include "regimplimageless.h"





// Custom style: Pan (left mouse drag) + Zoom (right mouse / scroll wheel)
class PanZoomInteractorStylereg : public vtkInteractorStyleTrackballCamera
{
public:
    static PanZoomInteractorStylereg* New(){
        return new  PanZoomInteractorStylereg;
    }
    //vtkTypeMacro(PanZoomInteractorStyle, vtkInteractorStyleTrackballCamera);
    // Left button → Rotate
    virtual void OnLeftButtonDown() override
    {
        this->StartRotate();
    }

    virtual void OnLeftButtonUp() override
    {
        this->EndRotate();
    }

          // Middle button → Pan
//          virtual void OnMiddleButtonDown() override
//          {
//              this->StartDolly();
//          }

//          virtual void OnMiddleButtonUp() override
//          {
//              this->EndDolly();
//          }


    // Keep zoom (right button works as usual)
    virtual void OnRightButtonDown() override
    {
        this->StartPan();
    }

    virtual void OnRightButtonUp() override
    {
        this->EndPan();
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
//vtkStandardNewMacro(PanZoomInteractorStyle);


RegImplImageless::RegImplImageless(QWidget *parent) : QWidget(parent)
{
    SPDLOG_INFO("RegImplImageless initilaization");
    qDebug() << "RegImplImageless";

    setAttribute(Qt::WA_AcceptTouchEvents);
   this-> grabGesture(Qt::PinchGesture);
   // grabGesture(Qt::PanGesture);

    m_objBoneSynthesisThread = new BoneSynthesisThread;

    //  Create render window with double buffering
    m_openGlRenWin = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    m_openGlRenWin->DoubleBufferOn();

    //  Create QWidget for image + text
    m_qwImage = new QWidget(this);
    imageLabel = new QLabel(m_qwImage);
    imageLabel->setAlignment(Qt::AlignCenter);

    imageTextLabel = new QLabel(" ", m_qwImage);
    imageTextLabel->setAlignment(Qt::AlignCenter);
    imageTextLabel->setStyleSheet("color: white; font-size: 25px; font-weight: bold;");

    errorTextLabel = new QLabel("Error: ", m_qwImage);
    errorTextLabel->setAlignment(Qt::AlignLeft);
    errorTextLabel->setStyleSheet("color: white; font-size: 25px; font-weight: bold;");
    errorTextLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    errorTextLabel->setVisible(true);

    QHBoxLayout* hboxLabel = new QHBoxLayout;
    hboxLabel->addWidget(errorTextLabel, 5);
    hboxLabel->addWidget(imageTextLabel, 95);


    QVBoxLayout* vbox = new QVBoxLayout;
    vbox->addStretch();
    vbox->addWidget(imageLabel, 0, Qt::AlignCenter);
    vbox->addSpacing(20);
    vbox->addLayout(hboxLabel);
    vbox->addStretch();
    m_qwImage->setLayout(vbox);


    m_pvtkWidget = new QVTKOpenGLNativeWidget;
    m_pvtkWidget->SetRenderWindow(m_openGlRenWin);


    m_pvtkWidget->setAttribute(Qt::WA_AcceptTouchEvents);
      m_pvtkWidget->grabGesture(Qt::PinchGesture);
    m_pvtkWidget->installEventFilter(this);

    m_openGlRenWin->SetNumberOfLayers(2);

    m_pvtkRenderer->SetLayer(0);
    m_pvtkRenderer->SetUseFXAA(true);

    m_openGlRenWin->AddRenderer(m_pvtkRenderer);

    auto noStyle = vtkSmartPointer<PanZoomInteractorStylereg>::New();
    m_openGlRenWin->GetInteractor()->SetInteractorStyle(noStyle);

    /*QWidget* */gifContainer = new QWidget(m_pvtkWidget);

    gifContainer->setAttribute(Qt::WA_TranslucentBackground);
    gifContainer->setStyleSheet("background: transparent;");

    /*QLabel**/ gifLabels = new QLabel(gifContainer);
    gifLabels->setAttribute(Qt::WA_TranslucentBackground);
    gifLabels->setAlignment(Qt::AlignCenter);
    gifLabels->setScaledContents(true);

    /*  QMovie**/ movie = new QMovie(QDir::currentPath() + "/Images/surface.gif");
    gifLabels->setMovie(movie);
    movie->start();



    int x = 1100;
    int y = 0;
    int width = 300;
    int height = 150;

    gifContainer->setGeometry(x, y, width, height);
    gifLabels->setGeometry(0, 0, width, height);

    gifContainer->hide();


    m_pvtkRenderer->ResetCamera();
    m_openGlRenWin->Render();




    m_surfaceLabel = new QLabel("Surface View", this);
    m_surfaceLabel->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    m_surfaceLabel->setStyleSheet("color: white; font-size: 22px; font-weight: bold;");
    m_surfaceLabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_surfaceLabel->hide(); // Initially hidden

    QWidget *vtkContainer = new QWidget(this);
    QVBoxLayout *vtkLayout = new QVBoxLayout(vtkContainer);
    vtkLayout->setContentsMargins(0, 0, 0, 0);
    vtkLayout->setSpacing(4);
    vtkLayout->addWidget(m_pvtkWidget, 1);         // takes all space
    vtkLayout->addWidget(m_surfaceLabel, 0, Qt::AlignHCenter); // small label at bottom



    //sw for rendering
    stack = new QStackedWidget;
    m_objHipCenterUI_imgless = new HipCenterUI_imgless();
    m_objBoneScaling = new BoneScaling ();
    m_objBoneSizeCalculation = new boneSizeCalculation();




    // stack = new QStackedWidget;
    stack->insertWidget(0, m_objHipCenterUI_imgless->m_hipvtkWidget);
    stack->insertWidget(1, vtkContainer); //qlabel
    stack->insertWidget(2, m_qwImage); //for surface
    stack->setCurrentIndex(0);

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(/*m_pvtkWidget*/stack);
    this->setLayout(mainLayout);

    /// rupika added
    root = vtkSmartPointer<vtkXMLDataElement>::New();
    root->SetName("PatientPoints");

    loadStlTool();

    vtkCamera* camera = m_pvtkRenderer->GetActiveCamera();
    camera->GetPosition(initialPosition);
    camera->GetFocalPoint(initialFocalPoint);
    camera->GetViewUp(initialViewUp);

    // for surface // rupika
    combinedBBf->SetOperationTypeToUnion();
    combinedBBt->SetOperationTypeToUnion();

    // adding actors to check
    m_pvtkRenderer->AddActor(m_stlActorTool);
    m_pvtkRenderer->AddActor(m_REGSurfaceActorFemur);
    m_pvtkRenderer->AddActor(m_REGSurfaceActorTibia);

    startRenderingTimerR = new QTimer(this);
    connect(startRenderingTimerR, &QTimer::timeout, this, &RegImplImageless::updateRender);
    startRenderingTimerR->setInterval(5); // 5 ms

    QString currentDir = QDir::currentPath();

    QDir dir(currentDir);
    if (!dir.exists("BoneModel")) {
        dir.mkdir("BoneModel");
    }

    femurpath = dir.filePath("BoneModel/FemurImageLess.stl");
    tibiapath = dir.filePath("BoneModel/TibiaImageLess.stl");


    QShortcut *shortcut = new QShortcut(QKeySequence("Ctrl+A"), this);

    connect(shortcut, &QShortcut::activated, this, &RegImplImageless::slotSHowHideAxes);
    connect(this, &RegImplImageless::signalRunMatlabExe,
            m_objBoneSynthesisThread->m_objBoneSynthesis, &BoneSynthesis::runMatlabEXE);



    loadingDialog = new QDialog;
    loadingDialog->setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    loadingDialog->setAttribute(Qt::WA_TranslucentBackground);
    loadingDialog->setModal(true); // Optional: blocks interaction with other windows

    QLabel *gifLabel = new QLabel(loadingDialog);
    gifLabel->setAlignment(Qt::AlignCenter);

    QMovie *loadingMovie = new QMovie(QDir::currentPath() + "/Images/loading.gif"); // Use your actual path
    gifLabel->setMovie(loadingMovie);
    loadingMovie->start();

    QVBoxLayout *layout = new QVBoxLayout(loadingDialog);
    layout->addWidget(gifLabel);
    layout->setContentsMargins(0, 0, 0, 0); // Remove padding
    loadingDialog->setLayout(layout);
    loadingDialog->resize(loadingMovie->frameRect().size());
    loadingDialog->move(720, 504);  // this is calculated according to ui resolution




    connect(m_objBoneSynthesisThread->m_objBoneSynthesis, &BoneSynthesis::finishedFem, loadingDialog, &QDialog::accept);
    connect(m_objBoneSynthesisThread->m_objBoneSynthesis, &BoneSynthesis::finishedTib, loadingDialog, &QDialog::accept);



    //    orienMarkerWdgt = vtkSmartPointer<vtkOrientationMarkerWidget>::New();
    //    cubeActor = setOrientationMarker();
    //    orienMarkerWdgt->SetOrientationMarker(nullptr);
    //    orienMarkerWdgt->SetOrientationMarker(cubeActor);
    //    orienMarkerWdgt->SetInteractor(m_pvtkWidget->GetInteractor());
    //    orienMarkerWdgt->SetViewport(0.8, 0.0, 1.0, 0.2); // bottom-right corner

    //    orienMarkerWdgt->EnabledOn();
    //    orienMarkerWdgt->InteractiveOff();
    //    m_openGlRenWin->AddRenderer(m_pvtkRenderer);



}

void RegImplImageless::orientationmarker(QString m_anatomy)
{
    orienMarkerWdgt = vtkSmartPointer<vtkOrientationMarkerWidget>::New();
    cubeActor = setOrientationMarker();
    orienMarkerWdgt->SetOrientationMarker(nullptr);
    orienMarkerWdgt->SetOrientationMarker(cubeActor);
    orienMarkerWdgt->SetInteractor(m_pvtkWidget->GetInteractor());
    orienMarkerWdgt->SetViewport(0.8, 0.0, 1.0, 0.2); // bottom-right corner

    orienMarkerWdgt->EnabledOn();
    orienMarkerWdgt->InteractiveOff();
    m_openGlRenWin->AddRenderer(m_pvtkRenderer);
}

QString RegImplImageless::getLandmarkLabelText() const
{
    SPDLOG_INFO("getLandmarkLabelText");
    if (m_anatomy == "Femur") {
        switch (m_landmarkIndex) {
        case 2: return "Femur Knee Center";
        case 3: return "Medial Epicondyle";
        case 4: return "Lateral Epicondyle";
        default: return m_regUiLandmarkName;
        }
    } else if (m_anatomy == "Tibia") {
        return m_regUiLandmarkName;
    }
    return QString();
}



void RegImplImageless::slotErrorHip(double error)
{
    SPDLOG_INFO("slotErrorHip ,{}  ",error);
    qDebug()<<" slot recieved error value for hip "<<error;
    m_hipError = error;
    std::stringstream ss;

    //    ss << "Error:" << m_hipError;
    ss << "Error: " << std::fixed << std::setprecision(3) << m_hipError;

    errorTextLabel->setVisible(true);
    errorTextLabel->setText(QString::fromStdString(ss.str()));

    if(m_hipError <= minimumHipError && m_objHipCenterUI_imgless->m_collectedPts > minimumRequiredFrames){
        SPDLOG_INFO("hipcenterSignalDone ,{}  ",m_hipError);

        emit m_objHipCenterUI_imgless->signalNumHipPtsCollected(1, true);
        //emit m_objHipCenterUI_imgless->hipcenterSignalDone(1,1,"Femur",true);
    }
}

//santhoshi
void RegImplImageless::slotProgressbarcompletioninstruction()
{
    //SPDLOG_INFO("slotProgressbarcompletion triggered");
    qDebug() << "Progress bar completed → emitting hipcenterSignalDone";


    emit m_objHipCenterUI_imgless->hipcenterSignalDone(1, 1, "Femur", true);
}

void RegImplImageless::displayImage(QString img_path)
{
    qDebug()<<"Display Image"<<img_path;

    SPDLOG_INFO("displayImage, {}",img_path.toUtf8().constData());
    QPixmap pixmap(img_path);
    if (!pixmap.isNull()) {


        qDebug()<<"display image "<<img_path;

        // Scale the image to a fixed reasonable size (visually looks native)
        QSize targetSize(500, 500);  // You can tweak this
        QPixmap scaledPixmap = pixmap.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);




        imageLabel->setPixmap(scaledPixmap);
        imageLabel->setAlignment(Qt::AlignCenter);

        // Set the label text
        //  QString labelText;
        //    if (m_anatomy == "Femur") {
        //        switch (m_landmarkIndex) {
        //       case 2: labelText = "Femur Knee Center"; break;
        //        case 3: labelText = "Medial Epicondyle"; break;
        //       case 4: labelText = "Lateral Epicondyle"; break;
        //        default: labelText = m_regUiLandmarkName; break;
        //         }
        //     } else if (m_anatomy == "Tibia") {
        //          labelText = m_regUiLandmarkName;
        //       }

        imageTextLabel->setText(getLandmarkLabelText());
        imageLabel->update(); //updtae the label


        qDebug() << "Image Loaded";
    } else {

        SPDLOG_ERROR("RegImplImageless displayImage Failed to load image");
        qDebug() << "Failed to load image!";
    }
}


vtkSmartPointer<vtkAnnotatedCubeActor>RegImplImageless::setOrientationMarker()
{

    SPDLOG_INFO("setOrientationMarker");
    qDebug()<<"setOrientationMarker for femur and tibia";
    qDebug()<<"Kneetype:"<<type_knee;
    auto orienCubeActor = vtkSmartPointer<vtkAnnotatedCubeActor>::New();

    if(m_anatomy=="Femur"){
        qDebug()<<"anatomy:"<<m_anatomy;
        if(type_knee=="L")
        {
            qDebug()<<"orientation marker for femur left knee";


            orienCubeActor->SetXPlusFaceText("S");
            orienCubeActor->SetXMinusFaceText("I");
            orienCubeActor->SetXFaceTextRotation(180.0);
            orienCubeActor->SetYPlusFaceText("L");
            orienCubeActor->SetYMinusFaceText("M");
            orienCubeActor->SetYFaceTextRotation(180.0);
            orienCubeActor->SetZPlusFaceText("P");
            orienCubeActor->SetZMinusFaceText("A");

        }
        else
        {
            qDebug()<<"orientation marker for femur right knee";
            orienCubeActor->SetXPlusFaceText("S");
            orienCubeActor->SetXMinusFaceText("I");
            //orienCubeActor->SetXFaceTextRotation(180.0);
            orienCubeActor->SetYPlusFaceText("M");
            orienCubeActor->SetYMinusFaceText("L");
            //orienCubeActor->SetYFaceTextRotation(180.0);
            orienCubeActor->SetZPlusFaceText("P");
            orienCubeActor->SetZMinusFaceText("A");

        }
    }
    else if (m_anatomy=="Tibia")
    {
        qDebug()<<"anatomy:"<<m_anatomy;
        //Set the text for each face of the cube
        if(type_knee=="L")
        {
            qDebug()<<"orientation marker for tibia left knee";
            orienCubeActor->SetXPlusFaceText("I");
            orienCubeActor->SetXMinusFaceText("S");
            orienCubeActor->SetXFaceTextRotation(180.0);
            orienCubeActor->SetYPlusFaceText("M");
            orienCubeActor->SetYMinusFaceText("L");
            orienCubeActor->SetYFaceTextRotation(180.0);
            orienCubeActor->SetZPlusFaceText("P");
            orienCubeActor->SetZMinusFaceText("A");

        }
        else
        {
            qDebug()<<"orientation marker for tibia right knee";
            orienCubeActor->SetXPlusFaceText("I");
            orienCubeActor->SetXMinusFaceText("S");
            //orienCubeActor->SetXFaceTextRotation(180.0);
            orienCubeActor->SetYPlusFaceText("L");
            orienCubeActor->SetYMinusFaceText("M");
            //orienCubeActor->SetYFaceTextRotation(180.0);
            orienCubeActor->SetZPlusFaceText("P");
            orienCubeActor->SetZMinusFaceText("A");

        }
    }


    orienCubeActor->GetTextEdgesProperty()->SetColor(51.0 / 255.0, 51.0 / 255.0, 51.0 / 255.0) ;
    orienCubeActor->GetTextEdgesProperty()->SetLineWidth(1);
    //orienCubeActor->GetCubeProperty()->SetColor(51.0 / 255.0, 51.0 / 255.0, 51.0 / 255.0);
    //orienCubeActor->GetCubeProperty()->SetColor(0.9, 0.9, 0.9);
    orienCubeActor->GetCubeProperty()->SetColor(0.0, 0.698, 0.663); //background: #00B2A9; (figma) blue


    return orienCubeActor;

}
//vtkSmartPointer<vtkAnnotatedCubeActor>RegImplImageless::setOrientationMarkerTib()
//{
//    qDebug()<<"setOrientationMarker for tibia";
//    qDebug()<<"Kneetype:"<<type_knee;



//    // if(m_anatomy=="Tibia"){
//        //Set the text for each face of the cube
//         if(type_knee=="L")
//        {
//         qDebug()<<"orientation marker for tibia left knee";
//        orienCubeActor->SetXPlusFaceText("I"); // Right
//        orienCubeActor->SetXMinusFaceText("S"); // Left
//        orienCubeActor->SetYPlusFaceText("L"); // Anterior
//        orienCubeActor->SetYMinusFaceText("M"); // Posterior
//        orienCubeActor->SetZPlusFaceText("P"); // Superior
//        orienCubeActor->SetZMinusFaceText("A"); // Inferior

//            }
//         else
//         {
//             qDebug()<<"orientation marker for tibia right knee";
//             orienCubeActor->SetXPlusFaceText("I"); // Right
//             orienCubeActor->SetXMinusFaceText("S"); // Left
//             orienCubeActor->SetYPlusFaceText("M"); // Anterior
//             orienCubeActor->SetYMinusFaceText("L"); // Posterior
//             orienCubeActor->SetZPlusFaceText("P"); // Superior
//             orienCubeActor->SetZMinusFaceText("A"); // Inferior

//         }
////}



//    orienCubeActor->GetTextEdgesProperty()->SetColor(51.0 / 255.0, 51.0 / 255.0, 51.0 / 255.0) ;
//    orienCubeActor->GetTextEdgesProperty()->SetLineWidth(1);
//    //orienCubeActor->GetCubeProperty()->SetColor(51.0 / 255.0, 51.0 / 255.0, 51.0 / 255.0);
//    //orienCubeActor->GetCubeProperty()->SetColor(0.9, 0.9, 0.9);
//    orienCubeActor->GetCubeProperty()->SetColor(0.0, 0.698, 0.663); //background: #00B2A9; (figma) blue


//    return orienCubeActor;

//}

//void RegImplImageless::selectBoneSTL()
//{
//    if(m_anatomy == "Femur"){

//        qDebug()<<" selecting femur ";

//        QVector<double> pt0 = {
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[0].coordinates[0],
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[0].coordinates[1],
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[0].coordinates[2]
//        };

//        QVector<double> pt1 = {
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[1].coordinates[0],
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[1].coordinates[1],
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[1].coordinates[2]
//        };

//        QVector<double> pt2 = {
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[2].coordinates[0],
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[2].coordinates[1],
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[2].coordinates[2]
//        };

//        QVector<double> pt3 = {
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[3].coordinates[0],
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[3].coordinates[1],
//            m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[3].coordinates[2]
//        };

//        calculateFemurLengths(pt0,pt1,pt2,pt3);

//        qDebug() << "Mechnical Axis Length :  " << MechnicalAxisLengthFemur;
//        qDebug() << "Trans Axis Length :  " << TransEpiCondylarAxisFemur;


//        //here knee type matters

//        FemurdummyDBstlpath = getClosestSTLPath(MechnicalAxisLengthFemur, TransEpiCondylarAxisFemur);
//        qDebug() << "Selected Dummy STL Path:" << FemurdummyDBstlpath;


//        FemurImagePoints = getImagePointsFromSTL(FemurdummyDBstlpath);
//        for (int i = 0; i < FemurImagePoints->GetNumberOfPoints(); ++i) {
//            double p[3];
//            FemurImagePoints->GetPoint(i, p);
//            qDebug() << "Point" << i << ":" << p[0] << p[1] << p[2];
//        }
//        qDebug()<<" FemurImagePoints --- "<<FemurImagePoints->GetNumberOfPoints();

//        for (int j = 0; j < m_ptIndexVecFemur.size()-1; ++j){ // no need to write whitesideline
//            double p[3];
//            FemurImagePoints->GetPoint(j, p);
//            QString name = LandmarkNames[j+1];
//            qDebug()<<" name "<<name;
//            m_objBoneScaling->writeImageCoordinatesToStruct(j+1, name, m_anatomy, p);
//        }


//        runMatlabEXE();

//        QString dummy_m_direc_femur = QDir::currentPath() + "/BoneModel/Femurdb_dummy/" + FemurdummyDBstlpath;
//        qDebug() << "dummy path is : " << dummy_m_direc_femur;
//        m_vtkstlReaderFemur->SetFileName(dummy_m_direc_femur.toStdString().c_str());
//        m_vtkstlReaderFemur->Update();

//    }
//    else {

//        qDebug()<<" selecting tibia ";

//        //tc
//        QVector<double> pt0 = {
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[0].coordinates[0],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[0].coordinates[1],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[0].coordinates[2]
//        };

//        //mm
//        QVector<double> pt1 = {
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[1].coordinates[0],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[1].coordinates[1],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[1].coordinates[2]
//        };

//        //lm
//        QVector<double> pt2 = {
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[2].coordinates[0],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[2].coordinates[1],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[2].coordinates[2]
//        };


//        //mp
//        QVector<double> pt3 = {
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[3].coordinates[0],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[3].coordinates[1],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[3].coordinates[2]
//        };

//        //lp
//        QVector<double> pt4 = {
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[4].coordinates[0],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[4].coordinates[1],
//            m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[4].coordinates[2]
//        };

//        //ac
//        QVector<double> pt5 = {
//            (pt1[0] + pt2[0]) / 2.0,
//            (pt1[1] + pt2[1]) / 2.0,
//            (pt1[2] + pt2[2]) / 2.0
//        };


//        //        auto safePoint = [](const QVector<double>& pt) -> QVector<double> {
//        //            if (pt.size() != 3 || std::isnan(pt[0]) || std::isnan(pt[1]) || std::isnan(pt[2])) {
//        //                return QVector<double>{0.0, 0.0, 0.0};
//        //            }
//        //            return pt;
//        //        };

//        //        // Apply safety check to each point
//        //        QVector<double> safe_pt0 = safePoint(pt0);
//        //        QVector<double> safe_pt3 = safePoint(pt3);
//        //        QVector<double> safe_pt4 = safePoint(pt4);
//        //        QVector<double> safe_pt5 = safePoint(pt5);

//        //        calculateTibiaLengths(safe_pt0,safe_pt5,safe_pt3,safe_pt4);
//        calculateTibiaLengths(pt0,pt5,pt3,pt4);


//        qDebug() << "Tibial Mechnical Axis Length :  " << MechnicalAxisLengthTibia;
//        qDebug() << "Plateau Length :  " << PlateauAxisTibia;

//        TibiadummyDBstlpath = getClosestSTLPathTibia(MechnicalAxisLengthTibia, PlateauAxisTibia);
//        qDebug() << "Selected Tibia Dummy STL Path:" << TibiadummyDBstlpath;

//        TibiaImagePoints = getImagePointsFromSTL_Tibia(TibiadummyDBstlpath);
//        for (int i = 0; i < TibiaImagePoints->GetNumberOfPoints(); ++i) {
//            double p[3];
//            TibiaImagePoints->GetPoint(i, p);
//            qDebug() << "Point Tibia" << i << ":" << p[0] << p[1] << p[2];
//        }

//        for (int j = 0; j < m_ptIndexVecTibia.size()-1; ++j){
//            double p[3];
//            TibiaImagePoints->GetPoint(j, p);
//            QString name = LandmarkNames[j+1];
//            qDebug()<<" name "<<name;
//            m_objBoneScaling->writeImageCoordinatesToStruct(j+1, name, m_anatomy, p);
//        }



//        QString dummy_m_direc_tibia = QDir::currentPath() + "/BoneModel/Tibiadb_dummy/" + TibiadummyDBstlpath;
//        qDebug() << "dummy path is : " << dummy_m_direc_tibia;
//        m_vtkstlReaderTibia->SetFileName(dummy_m_direc_tibia.toStdString().c_str());
//        m_vtkstlReaderTibia->Update();


//        qDebug()<<" numbr of pts here 8888888888 "<<m_vtkstlReaderTibia->GetOutput()->GetNumberOfPoints();

//    }

//    for (const ImageLandmarkPoint &landmark : m_objBoneScaling->imageLandmarkPointsFemur_imgless) {
//        qDebug() << "image POINTS --- Femur :: Thumbnail ID:"
//                 << landmark.thumbnailID
//                 << "Coordinates:"
//                 << landmark.coordinates[0] << landmark.coordinates[1] << landmark.coordinates[2]
//                 << " landmarkname: "<<landmark.landmarkName;
//    }
//    for (const ImageLandmarkPoint &landmark : m_objBoneScaling->imageLandmarkPointsTibia_imgless) {
//        qDebug() << " image POINTS --- Tibia :: Thumbnail ID:" << landmark.thumbnailID
//                 << "Coordinates:" << landmark.coordinates[0]
//                 << landmark.coordinates[1] << landmark.coordinates[2]<< " landmarkname: "<<landmark.landmarkName;
//    }


//}


void RegImplImageless::onBoneopacityBtnClickedreg()
{
    qDebug() << "BoneOpacity clicked in Registration implementationimageless!, Status:";

    if (m_anatomy == "Femur") {
        transStatus_f = !transStatus_f;
        m_REGSurfaceActorFemur->GetProperty()->SetOpacity(transStatus_f ? 0.5 : 1.0);
    } else {
        transStatus_t = !transStatus_t;
        m_REGSurfaceActorTibia->GetProperty()->SetOpacity(transStatus_t ? 0.5 : 1.0);
    }

    //m_pvtkRenderer->GetRenderWindow()->Render();
}



void RegImplImageless::missingCheck()
{
    SPDLOG_INFO("missingCheck");
    if(m_anatomy == "Femur"){
        QStringList missing;
        for (int i = 1; i <= F_WHITESIDE_LINE; ++i) {
            if (!m_objBoneScaling->m_femurImagelessCaptured.contains(i)) {
                missing << QString::number(i);
                SPDLOG_INFO("onRegistrationClicked point registration mised, {}", i);
            }
        }
        if (!missing.isEmpty()) {
            emit signalMissingElementSelection(m_anatomy, missing);
            QString msg = "Please complete registration for thumbnails: " + missing.join(", ");


            QMessageBox *msgBox = new QMessageBox(
                        QMessageBox::Warning,
                        "Warning",
                        msg,
                        QMessageBox::NoButton,
                        nullptr
                        );

            msgBox->setStandardButtons(QMessageBox::NoButton);
            msgBox->setWindowModality(Qt::NonModal);   // keep app usable
            msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

            // Auto close after 2 seconds
            QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

            msgBox->show();




            missing_check = true;


            return;
        }else{

            missing_check = false;
        }
    }
    else {
        QStringList missing;
        for (int i = 1; i <= T_AP_AXIS; ++i) {
            if (!m_objBoneScaling->m_tibiaImagelessCaptured.contains(i)) {
                missing << QString::number(i);

                SPDLOG_INFO("onRegistrationClicked Tibia thumbnail missed, {}", i);
            }
        }
        if (!missing.isEmpty()) {
            emit signalMissingElementSelection(m_anatomy, missing);
            QString msg = "Please complete registration for thumbnails: " + missing.join(", ");

            QMessageBox *msgBox = new QMessageBox(
                        QMessageBox::Warning,
                        "Warning",
                        msg,
                        QMessageBox::NoButton,
                        nullptr
                        );

            msgBox->setStandardButtons(QMessageBox::NoButton);
            msgBox->setWindowModality(Qt::NonModal);   // keep app usable
            msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

            // Auto close after 2 seconds
            QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

            msgBox->show();





            missing_check = true;

            return;
        }else{
            missing_check = false;

        }

    }



}



void RegImplImageless::slotSelKnee(const QString qstrSelKnee)
{
    SPDLOG_INFO("slotSelKnee in RegImplementation");
    qDebug()<<"slotSelKnee in RegImplementation"<<qstrSelKnee;





    if(qstrSelKnee == "R")
    {
        SPDLOG_INFO("slotSelKnee in RegImplementation R");
        m_qstrFemImgPath = QDir::currentPath() + "/Images/ImglessReg/Femur_R/image";
        m_qstrTibImgPath = QDir::currentPath() + "/Images/ImglessReg/Tibia_R/image";

        m_objHipCenterUI_imgless->hipCenterMLabel->SetInput("L");
        m_objHipCenterUI_imgless->hipCenterLLabel->SetInput("M");
        m_objHipCenterUI_imgless->hipCenterALabel->SetInput("P");
        m_objHipCenterUI_imgless->hipCenterPLabel->SetInput("A");
    }
    else
    {
        SPDLOG_INFO("slotSelKnee in RegImplementation L");
        m_qstrFemImgPath = QDir::currentPath() + "/Images/ImglessReg/Femur/image";
        m_qstrTibImgPath = QDir::currentPath() + "/Images/ImglessReg/Tibia/image";

        m_objHipCenterUI_imgless->hipCenterMLabel->SetInput("M");
        m_objHipCenterUI_imgless->hipCenterLLabel->SetInput("L");
        m_objHipCenterUI_imgless->hipCenterALabel->SetInput("P");
        m_objHipCenterUI_imgless->hipCenterPLabel->SetInput("A");
    }
}

void RegImplImageless::storing_typeOfknee(QString knee)
{
    type_knee = knee;
    qDebug() << "the knee selected final is: " << type_knee;

    //    orienMarkerWdgt = vtkSmartPointer<vtkOrientationMarkerWidget>::New();
    //    vtkAnnotatedCubeActor* cubeActor ;
    //    if (m_anatomy == "Femur") {
    //        cubeActor = setOrientationMarkerFem();
    //    }
    //    else if (m_anatomy == "Tibia") {
    //        cubeActor = setOrientationMarkerTib();
    //    }
    //    else {
    //        qDebug() << "Unknown anatomy type:" << m_anatomy;
    //        return;
    //    }

    //    orienMarkerWdgt->SetOrientationMarker(cubeActor);
    //    orienMarkerWdgt->SetInteractor(m_pvtkWidget->GetInteractor());
    //    orienMarkerWdgt->SetViewport(0.8, 0.0, 1.0, 0.2); // bottom-right corner

    //    orienMarkerWdgt->EnabledOn();
    //    orienMarkerWdgt->InteractiveOff();
    //    m_pvtkWidget->GetRenderWindow()->Render();
}

void RegImplImageless::slotLineFemur(Eigen::Matrix4d t, Eigen::Vector4d point)
{
    SPDLOG_INFO("slotLineFemur whiteside");
    qDebug()<<" femur whiteside line slot ";
    Eigen::Matrix4d tf = t;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, tf(i, j));
        }
    }

    vtkSmartPointer<vtkTransform>   tline = vtkSmartPointer<vtkTransform>::New();
    tline->SetMatrix(newVtkMatrix);

    double start[3] = {0.0, 0.0, 0.0};
    double end[3]   = {-100.0, 0.0, 0.0}; // Line of length 100 along Z

    tline->TransformPoint(end, whitesideEnd);
    tline->TransformPoint(start, whitesideStart);
    SPDLOG_INFO("slotLineFemur whiteside start, {} {} {}", whitesideStart[0], whitesideStart[1], whitesideStart[2]);
    SPDLOG_INFO("slotLineFemur whiteside end, {} {} {}", whitesideEnd[0], whitesideEnd[1], whitesideEnd[2]);

    qDebug()<<" whiteside start "<<whitesideStart[0]<<whitesideStart[1]<<whitesideStart[2];
    qDebug()<<" whiteside end "<<whitesideEnd[0]<<whitesideEnd[1]<<whitesideEnd[2];


    emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, true);

    if (!m_objBoneScaling-> m_femurImagelessCaptured.contains(m_landmarkIndex)) {
        m_objBoneScaling->m_femurImagelessCaptured.push_back(m_landmarkIndex);
    }
    //    vtkSmartPointer<vtkLineSource> lineSource = vtkSmartPointer<vtkLineSource>::New();
    //    lineSource->SetPoint1(whitesideStart);
    //    lineSource->SetPoint2(whitesideEnd);
    //    lineSource->Update();

    //    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    lineMapper->SetInputConnection(lineSource->GetOutputPort());

    //    AxislineActor->SetMapper(lineMapper);
    //    AxislineActor->GetProperty()->SetColor(0.0, 1.0, 0.0); // Green line
    //    AxislineActor->GetProperty()->SetLineWidth(2.0);

    //    m_pvtkRenderer->AddActor(AxislineActor);

    isRe_regDoneFem = true;
    gifContainer->hide();
    movie->stop();

}

void RegImplImageless::slotLineTibia(Eigen::Matrix4d t, Eigen::Vector4d point)
{
    qDebug()<<" tibia ap line slot ";
    SPDLOG_INFO("tibia ap line slot");

    Eigen::Matrix4d tf = t;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, tf(i, j));
        }
    }

    vtkSmartPointer<vtkTransform>   tline = vtkSmartPointer<vtkTransform>::New();
    tline->SetMatrix(newVtkMatrix);

    double start[3] = {0.0, 0.0, 0.0};
    double end[3]   = {-100.0, 0.0, 0.0}; // Line of length 100 along Z

    tline->TransformPoint(end, aplineEnd);
    tline->TransformPoint(start, aplineStart);


    SPDLOG_INFO("tibia ap line slot::aplinestart , {} {} {} ", aplineStart[0], aplineStart[1] ,aplineStart[2]);
    SPDLOG_INFO("tibia ap line slot::aplineEnd , {} {} {} ", aplineEnd[0], aplineEnd[1] ,aplineEnd[2]);

    qDebug()<<" apline start "<<aplineStart[0]<<aplineStart[1]<<aplineStart[2];
    qDebug()<<" apline end "<<aplineEnd[0]<<aplineEnd[1]<<aplineEnd[2];

    emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, true);

    if (!m_objBoneScaling-> m_tibiaImagelessCaptured.contains(m_landmarkIndex)) {
        m_objBoneScaling->m_tibiaImagelessCaptured.push_back(m_landmarkIndex);
    }

    //    vtkSmartPointer<vtkLineSource> lineSource = vtkSmartPointer<vtkLineSource>::New();
    //    lineSource->SetPoint1(aplineStart);
    //    lineSource->SetPoint2(aplineEnd);
    //    lineSource->Update();

    //    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    lineMapper->SetInputConnection(lineSource->GetOutputPort());

    //    AxislineActor->SetMapper(lineMapper);
    //    AxislineActor->GetProperty()->SetColor(0.0, 1.0, 0.0); // Green line
    //    AxislineActor->GetProperty()->SetLineWidth(2.0);

    //    m_pvtkRenderer->AddActor(AxislineActor);

    isRe_regDoneTib = true;
    gifContainer->hide();
    movie->stop();

}

void RegImplImageless::getResectionCheckpoint(Eigen::Vector4d femurtoolpos)
{
    SPDLOG_INFO("getResectionCheckpoint");
    m_lastToolPoint_Femur = femurtoolpos;
}


void RegImplImageless::getResectionCheckpoint_tibia(Eigen::Vector4d tibiatoolpos)
{
    SPDLOG_INFO("getResectionCheckpoint_tibia");
    m_lastToolPoint_Tibia = tibiatoolpos;
}







void RegImplImageless::ConvertCordinateSys()
{
    SPDLOG_INFO("ConvertCordinateSys");
    qDebug()<<" converting cs here --- ";

    axes->SetTotalLength(100, 100, 100); // Set length of X, Y, Z axes
    axes->SetShaftTypeToLine();
    //    axes->SetAxisLabels(true);           // Show axis labels (X, Y, Z)
    axes->SetCylinderRadius(0.01);       // Slim shafts
    axes->SetVisibility(false);
    finalTransformFemur->Identity();
    finalTransformTibia->Identity();


    m_pvtkRenderer->AddActor(axes);


    if(m_anatomy == "Femur"){
        qDebug()<<" converting fem ";
        SPDLOG_INFO("converting fem ");

        /// testing coordinate system
        double worldpts[9][3];
        QStringList worldlandmarkNames;

        for (int i = 0; i < 9 && i < m_objBoneScaling->worldlandmarkPointsFemur_imgless_init.size(); ++i) {
            qDebug()<<" converting fem 0";

            worldlandmarkNames.append(m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[i].landmarkName);

            for (int j = 0; j < 3; ++j) {
                worldpts[i][j] = m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[i].coordinates[j];
            }
        }

        origin[0] = worldpts[1][0];
        origin[1] = worldpts[1][1];
        origin[2] = worldpts[1][2];

        /// orienting axes
        double MechAxisDir[3] = {
            worldpts[0][0] - worldpts[1][0],
            worldpts[0][1] - worldpts[1][1],
            worldpts[0][2] - worldpts[1][2]
        };

        // Compute rotation axis and angle
        double xDir[3] = {1.0, 0.0, 0.0};
        vtkMath::Normalize(MechAxisDir);
        vtkMath::Normalize(xDir);

        double rotationXAxis[3];
        vtkMath::Cross(MechAxisDir, xDir, rotationXAxis);
        double angleX = vtkMath::DegreesFromRadians(acos(vtkMath::Dot(MechAxisDir, xDir)));

        // Create transform
        vtkSmartPointer<vtkTransform> transformX = vtkSmartPointer<vtkTransform>::New();
        transformX->PostMultiply();
        transformX->Translate(-worldpts[1][0], -worldpts[1][1], -worldpts[1][2]); // Move origin to hip
        transformX->RotateWXYZ(angleX, rotationXAxis);
        transformX->Translate(worldpts[1]); // Move back to original position
        transformX->Translate(-origin[0], -origin[1], -origin[2]); // set knee center as origin

        double pointsTransX[9][3];
        // Transform and print results
        for (int i = 0; i < 9; ++i)
        {
            double result[3];
            transformX->TransformPoint(worldpts[i], result);
            pointsTransX[i][0] = result[0];
            pointsTransX[i][1] = result[1];
            pointsTransX[i][2] = result[2];
        }


        double whitesidestartT[3] ;
        double whitesideendT[3]  ;
        transformX->TransformPoint(whitesideStart, whitesidestartT);
        transformX->TransformPoint(whitesideEnd, whitesideendT);


        /// projecting line to plane
        double planeNormal[3] = {1.0, 0.0, 0.0}; // x-axis direction
        double planeOrigin[3] = {0.0, 0.0, 0.0}; // centered at origin (knee)

        double projectedP1[3], projectedP2[3];
        vtkPlane::ProjectPoint(whitesidestartT, planeOrigin, planeNormal, projectedP1);
        vtkPlane::ProjectPoint(whitesideendT, planeOrigin, planeNormal, projectedP2);

        double mid[3];
        for (int i = 0; i < 3; ++i)
        {
            mid[i] = 0.5 * (projectedP1[i] + projectedP2[i]);
        }

        double translation[3];
        for (int i = 0; i < 3; ++i)
        {
            translation[i] = pointsTransX[1][i] - mid[i];
        }

        double movedP1[3], movedP2[3];
        for (int i = 0; i < 3; ++i)
        {
            movedP1[i] = projectedP1[i] + translation[i];
            movedP2[i] = projectedP2[i] + translation[i];
        }

        double whitesideline[3] = {
            movedP1[0] - movedP2[0],
            movedP1[1] - movedP2[1],
            movedP1[2] - movedP2[2]
        };

        // Compute rotation axis and angle
        double zDir[3] = {0.0, 0.0, 1.0};
        vtkMath::Normalize(whitesideline);
        vtkMath::Normalize(zDir);

        double rotationZAxis[3];
        vtkMath::Cross(whitesideline, zDir, rotationZAxis);
        double angleZ = vtkMath::DegreesFromRadians(acos(vtkMath::Dot(whitesideline, zDir)));


        // Create transform
        vtkSmartPointer<vtkTransform> transformZ = vtkSmartPointer<vtkTransform>::New();
        transformZ->RotateWXYZ(angleZ, rotationZAxis);


        double pointsTransZ[9][3];
        const double epsilon = 1e-10;
        // Transform and print results
        for (int i = 0; i < 9; ++i)
        {
            double result[3];
            transformZ->TransformPoint(pointsTransX[i], result);
            pointsTransZ[i][0] = (std::abs(result[0]) < epsilon) ? 0.0 : result[0];
            pointsTransZ[i][1] = (std::abs(result[1]) < epsilon) ? 0.0 : result[1];
            pointsTransZ[i][2] = (std::abs(result[2]) < epsilon) ? 0.0 : result[2];
        }


        // Create final composite transform
        finalTransformFemur->PostMultiply();
        finalTransformFemur->Concatenate(transformX);   // Apply transformX
        finalTransformFemur->Concatenate(transformZ);  // Apply transformZ

        vtkSmartPointer<vtkMatrix4x4> vtkMat = finalTransformFemur->GetMatrix();
        eigenMatFem = vtkToEigenMatrix(vtkMat);


        for (int i = 0; i < 9 && i < worldlandmarkNames.size() && i < m_objBoneScaling->worldlandmarkPointsFemur_imgless_init.size(); ++i) {
            if (worldlandmarkNames[i] == m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[i].landmarkName) {
                qDebug()<<" converting fem 1";

                for (int j = 0; j < 3; ++j) {
                    m_objBoneScaling->worldlandmarkPointsFemur_imgless[i].coordinates[j] = pointsTransZ[i][j];
                }
                m_objBoneScaling->worldlandmarkPointsFemur_imgless[i].thumbnailID = m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[i].thumbnailID;
                m_objBoneScaling->worldlandmarkPointsFemur_imgless[i].landmarkName = m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[i].landmarkName;

            }
        }




    }
    else {

        SPDLOG_INFO("converting tib ");
        qDebug()<<" converting tib "<< m_objBoneScaling->worldlandmarkPointsTibia_imgless_init.size();

        double points[7][3];
        //        double points[6][3];
        QStringList worldlandmarkNames;
        qDebug()<<" testing done 1"<<m_objBoneScaling->worldlandmarkPointsTibia_imgless_init.size();

        for (int i = 0; i < 7 && i <= m_objBoneScaling->worldlandmarkPointsTibia_imgless_init.size(); ++i) {
            worldlandmarkNames.append(m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[i].landmarkName);

            for (int j = 0; j < 3; ++j) {
                points[i][j] = m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[i].coordinates[j];
            }
        }


        double anklePt[3] = {(points[3][0] + points[4][0])/2,  (points[3][1] + points[4][1])/2, (points[3][2] + points[4][2])/2};
        qDebug()<<" testing done 1"<<anklePt[0]<<anklePt[1]<<anklePt[2];

        /// orienting axes
        double MechAxisDir[3] = {
            anklePt[0] - points[0][0],
            anklePt[1] - points[0][1],
            anklePt[2] - points[0][2]
        };



        // Compute rotation axis and angle
        double xDir[3] = {1.0, 0.0, 0.0};
        vtkMath::Normalize(MechAxisDir);
        vtkMath::Normalize(xDir);

        double rotationXAxis[3];
        vtkMath::Cross(MechAxisDir, xDir, rotationXAxis);
        double angleX = vtkMath::DegreesFromRadians(acos(vtkMath::Dot(MechAxisDir, xDir)));

        // Create transform
        vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
        transform->PostMultiply();
        transform->Translate(-points[0][0], -points[0][1], -points[0][2]); // Move origin to hip
        transform->RotateWXYZ(angleX, rotationXAxis);
        transform->Translate(points[0]); // Move back to original position
        transform->Translate(-points[0][0], -points[0][1], -points[0][2]); // set knee center as origin

        //        double pointsTransX[6][3];
        double pointsTransX[7][3];
        // Transform and print results
        for (int i = 0; i < 7; ++i)
        {
            double result[3];
            transform->TransformPoint(points[i], result);

            qDebug()<<" result "<<result[0]<<result[1]<<result[2];
            pointsTransX[i][0] = result[0];
            pointsTransX[i][1] = result[1];
            pointsTransX[i][2] = result[2];
        }


        double aplineStartT[3] ;
        double aplineEndT[3]  ;
        transform->TransformPoint(aplineStart, aplineStartT);
        transform->TransformPoint(aplineEnd, aplineEndT);

        /// projecting line to plane
        double planeNormal[3] = {1.0, 0.0, 0.0}; // x-axis direction
        double planeOrigin[3] = {0.0, 0.0, 0.0}; // centered at origin (knee)

        double projectedP1[3], projectedP2[3];
        vtkPlane::ProjectPoint(aplineStartT, planeOrigin, planeNormal, projectedP1);
        vtkPlane::ProjectPoint(aplineEndT, planeOrigin, planeNormal, projectedP2);

        double mid[3];
        for (int i = 0; i < 3; ++i)
        {
            mid[i] = 0.5 * (projectedP1[i] + projectedP2[i]);
        }

        double translation[3];
        for (int i = 0; i < 3; ++i)
        {
            translation[i] = pointsTransX[1][i] - mid[i];
        }

        double movedP1[3], movedP2[3];
        for (int i = 0; i < 3; ++i)
        {
            movedP1[i] = projectedP1[i] + translation[i];
            movedP2[i] = projectedP2[i] + translation[i];
        }

        double apline[3] = {
            movedP1[0] - movedP2[0],
            movedP1[1] - movedP2[1],
            movedP1[2] - movedP2[2]
        };
        qDebug()<<" testing done 4";
        // Compute rotation axis and angle
        double zDir[3] = {0.0, 0.0, 1.0};
        vtkMath::Normalize(apline);
        vtkMath::Normalize(zDir);

        double rotationZAxis[3];
        vtkMath::Cross(apline, zDir, rotationZAxis);
        double angleZ = vtkMath::DegreesFromRadians(acos(vtkMath::Dot(apline, zDir)));

        // Create transform
        vtkSmartPointer<vtkTransform> transformZ = vtkSmartPointer<vtkTransform>::New();
        transformZ->RotateWXYZ(angleZ, rotationZAxis);

        double pointsTransZ[7][3];
        const double epsilon = 1e-10;
        // Transform and print results
        for (int i = 0; i < 7; ++i)
        {
            double result[3];
            transformZ->TransformPoint(pointsTransX[i], result);
            pointsTransZ[i][0] = (std::abs(result[0]) < epsilon) ? 0.0 : result[0];
            pointsTransZ[i][1] = (std::abs(result[1]) < epsilon) ? 0.0 : result[1];
            pointsTransZ[i][2] = (std::abs(result[2]) < epsilon) ? 0.0 : result[2];
        }

        //        vtkSmartPointer<vtkTransform> transformY= vtkSmartPointer<vtkTransform>::New();
        //        transformY->Scale(1.0, -1.0, 1.0);

        //        double pointsTransY[9][3];
        //        // Transform and print results
        //        for (int i = 0; i < 9; ++i)
        //        {
        //            double result[3];
        //            transformY->TransformPoint(pointsTransZ[i], result);
        //            pointsTransY[i][0] = (std::abs(result[0]) < epsilon) ? 0.0 : result[0];
        //            pointsTransY[i][1] = (std::abs(result[1]) < epsilon) ? 0.0 : result[1];
        //            pointsTransY[i][2] = (std::abs(result[2]) < epsilon) ? 0.0 : result[2];
        //        }


        finalTransformTibia->PostMultiply();
        finalTransformTibia->Concatenate(transform);   // Apply transformX
        finalTransformTibia->Concatenate(transformZ);  // Apply transformZ
        //        finalTransformTibia->Concatenate(transformY); // finalTransform->Scale(1.0, -1.0, 1.0);     // Flip Y-axis direction

        vtkSmartPointer<vtkMatrix4x4> vtkMat = finalTransformTibia->GetMatrix();
        eigenMatTib = vtkToEigenMatrix(vtkMat);

        for (int i = 0; i < 7 && i < worldlandmarkNames.size() && i < m_objBoneScaling->worldlandmarkPointsTibia_imgless.size(); ++i) {
            if (worldlandmarkNames[i] == m_objBoneScaling->worldlandmarkPointsTibia_imgless[i].landmarkName) {
                for (int j = 0; j < 3; ++j) {
                    m_objBoneScaling->worldlandmarkPointsTibia_imgless[i].coordinates[j] = pointsTransZ[i][j];
                }
                m_objBoneScaling->worldlandmarkPointsTibia_imgless[i].thumbnailID = m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[i].thumbnailID;
                m_objBoneScaling->worldlandmarkPointsTibia_imgless[i].landmarkName = m_objBoneScaling->worldlandmarkPointsTibia_imgless_init[i].landmarkName;

            }
        }

    }





    //        orienMarkerWdgt = vtkSmartPointer<vtkOrientationMarkerWidget>::New();
    //        cubeActor = setOrientationMarker();
    //        orienMarkerWdgt->SetOrientationMarker(nullptr);
    //        orienMarkerWdgt->SetOrientationMarker(cubeActor);
    //        orienMarkerWdgt->SetInteractor(m_pvtkWidget->GetInteractor());
    //        orienMarkerWdgt->SetViewport(0.8, 0.0, 1.0, 0.2); // bottom-right corner

    //        orienMarkerWdgt->EnabledOn();
    //        orienMarkerWdgt->InteractiveOff();
    //         m_openGlRenWin->AddRenderer(m_pvtkRenderer);


}





//not used
void RegImplImageless::slotWorkflowMode(QString qstrImageMode)
{
    qDebug()<<" slotWorkflowMode in reg implementation ";
    m_qstrImageMode = qstrImageMode;

}






RegImplImageless::~RegImplImageless()
{
    startRenderingTimerR->stop();
}


void RegImplImageless::thumbnailSelected(QString from, QString item, int landmarkIndex)
{
    SPDLOG_INFO("thumbnailSelected RegImplementation, {}", landmarkIndex);
    qDebug()<<"Obtained thumbnail Selection index"<<from<<item<<landmarkIndex;

    m_landmarkIndex = landmarkIndex;

    qDebug()<<"mode selected in thumbnailSelected in regimpl "<<    m_qstrImageMode;

    if (m_windowID==0)
    {
        m_regUiLandmarkName = LandmarkNames[0];
        emit signalHipSelected_imless(0);


    }
    else if (m_windowID==1)
    {
        onRegistrationClicked();

    }

    emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, false);


    if (item=="V"){

        for (auto actor : m_surfPtActorsF)
            m_pvtkRenderer->RemoveActor(actor);
        for (auto actor : m_surfPtActorsT)
            m_pvtkRenderer->RemoveActor(actor);

        emit signalHipSelected_imless(0);

        emit signalEnableRMSECalculation(true);

        m_verUiLandmarkName = LandmarkNamesVer[m_landmarkIndex-1];

        emit signalVerificationUi(m_anatomy, m_landmarkIndex, m_verUiLandmarkName);
        emit signalRegInstruction(2, m_landmarkIndex, m_anatomy, false);

    }
    else {
        SPDLOG_INFO("RegImpl emits signal to disable RMSE");
        qDebug() << "RegImpl emits signal to disable RMSE";
        emit signalEnableRMSECalculation(false);
    }
}

void RegImplImageless::check_femurmarker_visiblity_imageless(bool status){
    // SPDLOG_INFO("check_femurmarker_visiblity_imageless RegImplementation");
    femurMarker_status_imageless = status;
}
void RegImplImageless::check_Tibiamarker_visiblity_imageless(bool status){
    //SPDLOG_INFO("check_tibiamarker_visiblity_imageless RegImplementation");
    TibiaMarker_status_imageless = status;
}
void RegImplImageless::check_Toolmarker_visiblity_imageless(bool status){
    // SPDLOG_INFO("check_toolmarker_visiblity_imageless RegImplementation");
    ToolMarker_status_imageless = status;
}

void RegImplImageless::slotCheckpointPosReceivedimgless(const QVector<double> &chkptPos)
{
    SPDLOG_INFO("slotCheckpointPosReceivedimgless RegImplementation");
    qDebug()<<" here ";
    if(m_anatomy == "Femur"){
        m_receivedCheckpointPositions = chkptPos;
        qDebug()<<" check pt val femur "<<m_receivedCheckpointPositions[0]<<m_receivedCheckpointPositions[1]<<m_receivedCheckpointPositions[2];
    }else{
        m_receivedCheckpointPositions_tibia = chkptPos;
        qDebug()<<" check pt val tibia "<<m_receivedCheckpointPositions_tibia[0]<<m_receivedCheckpointPositions_tibia[1]<<m_receivedCheckpointPositions_tibia[2];
    }

}



void RegImplImageless::onVerifyCheckptClicked()
{
    SPDLOG_INFO("onVerifyCheckptClicked RegImplementation");
    qDebug() << "Verify button clicked in checkpoint";


    if(m_anatomy == "Femur"){
        if(femurMarker_status_imageless == true || ToolMarker_status_imageless == true){

            rmse = 0.0;
            qDebug() << "markers in checkpoint not visible";
            return;
        }
    }

    if(m_anatomy == "Tibia"){
        if(TibiaMarker_status_imageless == true || ToolMarker_status_imageless == true){
            rmse = 0.00;
            qDebug() << "markers in checkpoint not visible";
            return;
        }
    }



    qDebug() << "anaotmy is : " << m_anatomy;
    qDebug() << "f-t bool is : " << m_toolPointReceived_Femur <<m_toolPointReceived_Tibia ;
    qDebug() << "f - tool pos is : " << m_lastToolPoint_Femur[0]<<m_lastToolPoint_Femur[1]<<m_lastToolPoint_Femur[2];
    qDebug() << "f - check pt is : " << m_receivedCheckpointPositions[0]<<m_receivedCheckpointPositions[1]<<m_receivedCheckpointPositions[2];
    qDebug() << "t - tool pos is : " << m_lastToolPoint_Tibia[0]<<m_lastToolPoint_Tibia[1]<<m_lastToolPoint_Tibia[2];
    qDebug() << "t - check pt is : " << m_receivedCheckpointPositions_tibia[0]<<m_receivedCheckpointPositions_tibia[1]<<m_receivedCheckpointPositions_tibia[2];

    emit rmsecalculated(0.0);



    QVector<double> checkpointPositions;
    if (m_anatomy == "Femur") {
        checkpointPositions = m_receivedCheckpointPositions;
    } else if (m_anatomy == "Tibia") {
        checkpointPositions = m_receivedCheckpointPositions_tibia;
    }

    // Check if checkpoint is zero
    if(checkpointPositions[0] == 0.0 &&
            checkpointPositions[1] == 0.0 &&
            checkpointPositions[2] == 0.0)
    {
        QString msg = QString("%1 checkpoint has not been collected yet.").arg(m_anatomy);
        QMessageBox *msgBox = new QMessageBox(
                    QMessageBox::Warning,
                    "Warning",
                    msg,
                    QMessageBox::NoButton,
                    nullptr
                    );

        msgBox->setStandardButtons(QMessageBox::NoButton);
        msgBox->setWindowModality(Qt::NonModal);   // keep app usable
        msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

        // Auto close after 2 seconds
        QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

        msgBox->show();
        checkpointdone = false;
        return;

    }
    else
    {
        checkpointdone = true;
    }

    // Select tool point and checkpoint positions based on anatomy
    Eigen::Vector4d rawToolPoint;
    bool toolPointReceived = false;
    // QVector<double> checkpointPositions;

    if (m_anatomy == "Femur") {
        toolPointReceived = m_toolPointReceived_Femur;
        rawToolPoint = m_lastToolPoint_Femur;
        checkpointPositions = m_receivedCheckpointPositions;
        qDebug() << "Raw Tool Point (Femur):"
                 << rawToolPoint.x()
                 << rawToolPoint.y()
                 << rawToolPoint.z()
                 << rawToolPoint.w();
    } else if (m_anatomy == "Tibia") {
        toolPointReceived = m_toolPointReceived_Tibia;
        rawToolPoint = m_lastToolPoint_Tibia;
        checkpointPositions = m_receivedCheckpointPositions_tibia;
        qDebug() << "Raw Tool Point (Tibia):"
                 << rawToolPoint.x()
                 << rawToolPoint.y()
                 << rawToolPoint.z()
                 << rawToolPoint.w();
    } else {
        SPDLOG_INFO("Unknown anatomy type: {}", m_anatomy.toUtf8().constData());
        qDebug() << "Unknown anatomy type:" << m_anatomy;
        return;
    }

    if (!toolPointReceived) {
        SPDLOG_INFO("Tool point not received for {}", m_anatomy.toUtf8().constData());
        qDebug() << "Tool point not received for" << m_anatomy;
        return;
    }

    if (checkpointPositions.isEmpty()) {
        SPDLOG_INFO("No checkpoint data received for {}", m_anatomy.toUtf8().constData());
        qDebug() << "No checkpoint data received for" << m_anatomy;
        return;
    }

    // Convert raw tool point to Eigen::Vector3d
    Eigen::Vector3d toolPoint3D(rawToolPoint.x(), rawToolPoint.y(), rawToolPoint.z());

    // Use first checkpoint
    QVector<double> chkpt = checkpointPositions;
    Eigen::Vector3d checkpoint(chkpt[0], chkpt[1], chkpt[2]);

    // Compute RMSE
    double dx = toolPoint3D.x() - checkpoint.x();
    double dy = toolPoint3D.y() - checkpoint.y();
    double dz = toolPoint3D.z() - checkpoint.z();
    rmse = std::sqrt((dx * dx + dy * dy + dz * dz) / 3.0);

    SPDLOG_INFO("Tool Point: {} {} {}", toolPoint3D.x(), toolPoint3D.y(), toolPoint3D.z());
    SPDLOG_INFO("Checkpoint: {} {} {}", checkpoint.x(), checkpoint.y(), checkpoint.z());
    qDebug() << QString("RMSE: %1").arg(rmse);

    emit rmsecalculated(rmse);

    // Emit instructions based on RMSE
    if (rmse < 0.5) {
        emit signalRegInstruction(0, 2, m_anatomy, true);
    } else if (rmse >= 1.0) {
        emit signalRegInstruction(0, 1, m_anatomy, true);
    }
}

void RegImplImageless::onCaptureClicked()
{
    SPDLOG_INFO("RegImplImageless capture button onCaptureClicked:, {}", m_landmarkIndex);
    qDebug() << "RegImplImageless capture button onCaptureClicked " << m_landmarkIndex;

    QString currentUrl = QString("http://%1:%2/GetCameraData")
            .arg(serverIP)
            .arg(serverPort);

    if (m_windowID == 0)
    {
        if (m_anatomy == "Tibia")
            emit signalSendCheckpointreq(serverIP, serverPort, toolId, tibiaRef, "TibiaCheckPoint");
        else
            emit signalSendCheckpointreq(serverIP, serverPort, toolId, femurRef, "FemurCheckPoint");
    }

    if (m_windowID == 1 && m_landmarkIndex > F_HIPCENTER && m_landmarkIndex <= F_ANT_CORTEX && m_anatomy == "Femur")
    {

        emit signalPointCollectreq(currentUrl, m_anatomy);


        //re registeration

        m_ptStorageFemur.clear();
        femurGeneratedPatches_md.clear();
        femurGeneratedPatches_ld.clear();
        femurGeneratedPatches_mp.clear();
        femurGeneratedPatches_lp.clear();
        femurGeneratedPatches_ac.clear();

        qDebug() << "All femur patches removed.";
        if (m_surfaceGlyphActor_MedialDistal){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialDistal);
            m_surfaceGlyphActor_MedialDistal = nullptr;
        }

        if (m_surfaceGlyphActor_LateralDistal){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralDistal);
            m_surfaceGlyphActor_LateralDistal = nullptr;
        }
        if (m_surfaceGlyphActor_MedialPos){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPos);
            m_surfaceGlyphActor_MedialPos = nullptr;
        }

        if (m_surfaceGlyphActor_LateralPos){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPos);
            m_surfaceGlyphActor_LateralPos = nullptr;
        }

        if (m_surfaceGlyphActor_AntCortex){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_AntCortex);
            m_surfaceGlyphActor_AntCortex=nullptr;
        }

        m_landmarkMeshesFem.clear();
        auto emptyPolyData = vtkSmartPointer<vtkPolyData>::New();
        appendPatchFemur->GetOutput()->ShallowCopy(emptyPolyData);
        appendPatchFemur->Update();

        emit signalPolydata(m_anatomy, femurdata);
        emit signalPatchPolydata(m_anatomy, appendPatchFemur->GetOutput());
        qDebug()<<"appendPatchFemur->GetOutput()"<<appendPatchFemur->GetOutput()->GetNumberOfPoints();

        //end


    }

    if (m_windowID == 1 && m_landmarkIndex == F_WHITESIDE_LINE  && m_anatomy == "Femur")
    {
        emit signalCollectLine(currentUrl, m_anatomy);

        //re registeration

        m_ptStorageFemur.clear();
        femurGeneratedPatches_md.clear();
        femurGeneratedPatches_ld.clear();
        femurGeneratedPatches_mp.clear();
        femurGeneratedPatches_lp.clear();
        femurGeneratedPatches_ac.clear();

        qDebug() << "All femur patches removed.";
        if (m_surfaceGlyphActor_MedialDistal){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialDistal);
            m_surfaceGlyphActor_MedialDistal = nullptr;
        }

        if (m_surfaceGlyphActor_LateralDistal){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralDistal);
            m_surfaceGlyphActor_LateralDistal = nullptr;
        }
        if (m_surfaceGlyphActor_MedialPos){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPos);
            m_surfaceGlyphActor_MedialPos = nullptr;
        }

        if (m_surfaceGlyphActor_LateralPos){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPos);
            m_surfaceGlyphActor_LateralPos = nullptr;
        }

        if (m_surfaceGlyphActor_AntCortex){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_AntCortex);
            m_surfaceGlyphActor_AntCortex=nullptr;
        }

        m_landmarkMeshesFem.clear();
        auto emptyPolyData = vtkSmartPointer<vtkPolyData>::New();
        appendPatchFemur->GetOutput()->ShallowCopy(emptyPolyData);
        appendPatchFemur->Update();

        emit signalPolydata(m_anatomy, femurdata);
        emit signalPatchPolydata(m_anatomy, appendPatchFemur->GetOutput());
        qDebug()<<"appendPatchFemur->GetOutput()"<<appendPatchFemur->GetOutput()->GetNumberOfPoints();

        //end

    }

    if (m_windowID == 1 && m_landmarkIndex <= T_PCL && m_anatomy == "Tibia")
    {
        emit signalPointCollectreq(currentUrl, m_anatomy);

        //re registeration

        m_ptStorageTibia.clear();
        tibiaGeneratedPatches_mp.clear();
        tibiaGeneratedPatches_lp.clear();
        tibiaGeneratedPatches_tr.clear();

        qDebug() << "All tibia patches removed.";
        if (m_surfaceGlyphActor_MedialPlat){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPlat);
            m_surfaceGlyphActor_MedialPlat = nullptr;
        }

        if (m_surfaceGlyphActor_LateralPlat){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPlat);
            m_surfaceGlyphActor_LateralPlat = nullptr;
        }
        if (m_surfaceGlyphActor_Tuberosity){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_Tuberosity);
            m_surfaceGlyphActor_Tuberosity = nullptr;
        }

        m_landmarkMeshesTib.clear();
        auto emptyPolyData = vtkSmartPointer<vtkPolyData>::New();
        appendPatchTibia->GetOutput()->ShallowCopy(emptyPolyData);
        appendPatchTibia->Update();

        //        boneGeneration(m_ptStorageFemur);
        emit signalPolydata(m_anatomy, tibData);
        emit signalPatchPolydata(m_anatomy, appendPatchTibia->GetOutput());

    }
    if (m_windowID == 1 && m_landmarkIndex == T_AP_AXIS  && m_anatomy == "Tibia")
    {
        emit signalCollectLine(currentUrl, m_anatomy);

        //re registeration

        m_ptStorageTibia.clear();
        tibiaGeneratedPatches_mp.clear();
        tibiaGeneratedPatches_lp.clear();
        tibiaGeneratedPatches_tr.clear();

        qDebug() << "All tibia patches removed.";
        if (m_surfaceGlyphActor_MedialPlat){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPlat);
            m_surfaceGlyphActor_MedialPlat = nullptr;
        }

        if (m_surfaceGlyphActor_LateralPlat){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPlat);
            m_surfaceGlyphActor_LateralPlat = nullptr;
        }
        if (m_surfaceGlyphActor_Tuberosity){
            m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_Tuberosity);
            m_surfaceGlyphActor_Tuberosity = nullptr;
        }

        m_landmarkMeshesTib.clear();
        auto emptyPolyData = vtkSmartPointer<vtkPolyData>::New();
        appendPatchTibia->GetOutput()->ShallowCopy(emptyPolyData);
        appendPatchTibia->Update();

        emit signalPolydata(m_anatomy, tibData);
        emit signalPatchPolydata(m_anatomy, appendPatchTibia->GetOutput());

    }
}



void RegImplImageless::convertAsciiSTLtoBinary(const QString& inputAsciiPath, const QString& outputBinaryPath)
{
    vtkSmartPointer<vtkSTLReader> reader = vtkSmartPointer<vtkSTLReader>::New();
    reader->SetFileName(inputAsciiPath.toStdString().c_str());
    reader->Update();

    vtkSmartPointer<vtkSTLWriter> writer = vtkSmartPointer<vtkSTLWriter>::New();
    writer->SetFileName(outputBinaryPath.toStdString().c_str());
    writer->SetInputData(reader->GetOutput());
    writer->SetFileTypeToBinary();
    writer->Write();
}



vtkSmartPointer<vtkPoints> RegImplImageless::getImagePointsFromSTL(const QString& stlPath)
{
    SPDLOG_INFO("getImagePointsFromSTL");

    QString cleanName = QFileInfo(stlPath).fileName().remove(".stl");

    QString csvPath;
    if (type_knee == "L") {

        csvPath = QDir::currentPath()+"/ScalingDatabase/Femur-LeftKnee-Data.csv";
        SPDLOG_INFO("getImagePointsFromSTL , {}", csvPath.toUtf8().constData());
    } else {

        csvPath = QDir::currentPath()+"/ScalingDatabase/Femur-RightKnee-Data.csv";
        SPDLOG_INFO("getImagePointsFromSTL , {}", csvPath.toUtf8().constData());
    }

    QFile file(csvPath);
    vtkSmartPointer<vtkPoints> imglandmarkpts = vtkSmartPointer<vtkPoints>::New();

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "CSV file could not be opened:" << csvPath;
        SPDLOG_ERROR("getImagePointsFromSTL::CSV file could not be opened , {}", csvPath.toUtf8().constData());
        return imglandmarkpts;
    }

    QTextStream in(&file);
    QString headerLine = in.readLine();

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList tokens = line.split(',');

        if (tokens.size() < 28)
            continue;

        QString source = tokens[0].trimmed();

        if (source == cleanName) {
            for (int i = 1; i + 2 < 28; i += 3) {
                double x = tokens[i].toDouble();
                double y = tokens[i + 1].toDouble();
                double z = tokens[i + 2].toDouble();
                imglandmarkpts->InsertNextPoint(x, y, z);
            }
            break;
        }
    }

    if (imglandmarkpts->GetNumberOfPoints() == 0) {
        qWarning() << "STL path not found in CSV landmark database:" << stlPath;
        SPDLOG_ERROR("getImagePointsFromSTL::TL path not found in CSV landmark database , {}", stlPath.toUtf8().constData());
    }

    return imglandmarkpts;
}




vtkSmartPointer<vtkPoints> RegImplImageless::getImagePointsFromSTL_Tibia(const QString& stlPath)
{
    SPDLOG_INFO("getImagePointsFromSTL_Tibia");

    QString csvPath;
    if (type_knee == "L") {
        csvPath = QDir::currentPath()+"/ScalingDatabase/Tibia-LeftKnee-Data.csv";
        SPDLOG_INFO("getImagePointsFromSTL_Tibia, {}",csvPath.toUtf8().constData());
    } else {
        csvPath = QDir::currentPath()+"/ScalingDatabase/Tibia-RightKnee-Data.csv";
        SPDLOG_INFO("getImagePointsFromSTL_Tibia, {}",csvPath.toUtf8().constData());
    }

    QString cleanName = QFileInfo(stlPath).fileName().remove(".stl");
    QFile file(csvPath);
    vtkSmartPointer<vtkPoints> imglandmarkpts = vtkSmartPointer<vtkPoints>::New();

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "CSV file could not be opened:" << csvPath;
        SPDLOG_WARN("getImagePointsFromSTL_Tibia::CSV file could not be opened, {}",csvPath.toUtf8().constData());
        return imglandmarkpts;
    }

    QTextStream in(&file);
    QString headerLine = in.readLine(); // skip header

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList tokens = line.split(',');

        if (tokens.size() < 21)
            continue;

        QString source = tokens[0].trimmed();
        if (source == cleanName) {
            for (int i = 1; i + 2 < 19; i += 3) {  // 18 values = 6 points
                double x = tokens[i].toDouble();
                double y = tokens[i + 1].toDouble();
                double z = tokens[i + 2].toDouble();
                imglandmarkpts->InsertNextPoint(x, y, z);
            }
            break;
        }
    }

    if (imglandmarkpts->GetNumberOfPoints() == 0) {
        SPDLOG_WARN("getImagePointsFromSTL_Tibia::TL path not found in CSV tibia landmark database, {}",stlPath.toUtf8().constData());
        qWarning() << "STL path not found in CSV tibia landmark database:" << stlPath;
    }

    return imglandmarkpts;
}






//QString RegImplImageless::getClosestSTLPath(double measuredMA, double measuredTEA)
//{


//    QFile file("");

//    if (type_knee == "L") {
//        file.setFileName(QDir::currentPath()+"/ScalingDatabase/Femur-LeftKnee-Data.csv");
//    } else {
//        file.setFileName(QDir::currentPath()+"/ScalingDatabase/Femur-RightKnee-Data.csv");
//    }

//    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
//        return "CSV file could not be opened.";
//    }

//    QTextStream in(&file);
//    QString headerLine = in.readLine(); // Skip header

//    double minDistance = std::numeric_limits<double>::max();
//    QString closestSTL;

//    while (!in.atEnd()) {
//        QString line = in.readLine();
//        QStringList tokens = line.split(',');

//        if (tokens.size() < 30) continue; // Ensure all columns exist

//        QString stlName = tokens[0].trimmed();
//        double ma = tokens[28].toDouble();
//        double tea = tokens[29].toDouble();

//        double diffMA = measuredMA - ma;
//        double diffTEA = measuredTEA - tea;
//        double distance = std::sqrt(diffMA * diffMA + diffTEA * diffTEA);

//        if (distance < minDistance) {
//            minDistance = distance;
//            closestSTL = stlName + ".stl";  // append extension if needed
//        }
//    }

//    return closestSTL.isEmpty() ? "No matching STL found" : closestSTL;



//}



//QString RegImplImageless::getClosestSTLPathTibia(double measuredMA, double measuredPA)
//{


//    // Select correct CSV file based on side
//    QString csvPath;
//    if (type_knee == "L") {
//        csvPath = QDir::currentPath()+"/ScalingDatabase/Tibia-LeftKnee-Data.csv";
//    } else {
//        csvPath = QDir::currentPath()+"/ScalingDatabase/Tibia-RightKnee-Data.csv";
//    }

//    QFile file(csvPath);
//    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
//        qWarning() << "CSV file could not be opened:" << csvPath;
//        return "CSV file could not be opened.";
//    }

//    QTextStream in(&file);
//    QString headerLine = in.readLine(); // Skip header

//    double minDistance = std::numeric_limits<double>::max();
//    QString closestSTL;

//    while (!in.atEnd()) {
//        QString line = in.readLine();
//        QStringList tokens = line.split(',');

//        if (tokens.size() < 21) continue;  // Ensure MA and PA columns exist

//        QString stlName = tokens[0].trimmed();
//        double ma = tokens[19].toDouble();  // MA is column index 19
//        double pa = tokens[20].toDouble();  // PA is column index 20

//        double diffMA = measuredMA - ma;
//        double diffPA = measuredPA - pa;
//        double distance = std::sqrt(diffMA * diffMA + diffPA * diffPA);

//        if (distance < minDistance) {
//            minDistance = distance;
//            closestSTL = stlName + ".stl";
//        }
//    }

//    return closestSTL.isEmpty() ? "No matching STL found" : closestSTL;
//}




void RegImplImageless::calculateFemurLengths(const QVector<double>& hipCenter,
                                             const QVector<double>& kneeCenter,
                                             const QVector<double>& medialEpi,
                                             const QVector<double>& lateralEpi)
{
    auto distance = [](const QVector<double>& a, const QVector<double>& b) {
        return std::sqrt(std::pow(a[0] - b[0], 2) +
                std::pow(a[1] - b[1], 2) +
                std::pow(a[2] - b[2], 2));
    };

    MechnicalAxisLengthFemur  = distance(hipCenter, kneeCenter);
    TransEpiCondylarAxisFemur = distance(medialEpi, lateralEpi);

}


void RegImplImageless::calculateTibiaLengths(const QVector<double>& TibialCenter,
                                             const QVector<double>& AnkleCenter,
                                             const QVector<double>& MedialPlat,
                                             const QVector<double>& LateralPlat)
{
    auto distance = [](const QVector<double>& a, const QVector<double>& b) {
        return std::sqrt(std::pow(a[0] - b[0], 2) +
                std::pow(a[1] - b[1], 2) +
                std::pow(a[2] - b[2], 2));
    };

    MechnicalAxisLengthTibia  = distance(AnkleCenter, TibialCenter);
    PlateauAxisTibia = distance(MedialPlat, LateralPlat);

}




void RegImplImageless::switchData()
{

    SPDLOG_INFO("RegImplImageless switchData tibia");
    qDebug()<<" switching data to tibia ... "<<m_direc_tibia;

    vtkSmartPointer<vtkSTLReader> m_vtkstlReaderTibia =vtkSmartPointer<vtkSTLReader>::New();
    m_vtkstlReaderTibia->SetFileName(m_direc_tibia.toStdString().c_str());
    m_vtkstlReaderTibia->Update();

    boneNormalGeneratorT->SetInputConnection(m_vtkstlReaderTibia->GetOutputPort());
    boneNormalGeneratorT->ComputePointNormalsOn();
    boneNormalGeneratorT->ComputeCellNormalsOn();
    boneNormalGeneratorT->Update();

    auto transformBone = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    transformBone->SetTransform(finalTransformTibia);
    transformBone->SetInputData(boneNormalGeneratorT->GetOutput());
    transformBone->Update();

    tibData = transformBone->GetOutput();

}





void RegImplImageless::switchData_f()
{
    SPDLOG_INFO("RegImplImageless switchData femur");
    qDebug()<<" switching data to femur ... "<<m_direc_femur;

    vtkSmartPointer<vtkSTLReader> m_vtkstlReaderFemur =vtkSmartPointer<vtkSTLReader>::New();
    m_vtkstlReaderFemur->SetFileName(m_direc_femur.toStdString().c_str());
    m_vtkstlReaderFemur->Update();

    boneNormalGeneratorF->SetInputConnection(m_vtkstlReaderFemur->GetOutputPort());
    boneNormalGeneratorF->ComputePointNormalsOn();
    boneNormalGeneratorF->ComputeCellNormalsOn();
    boneNormalGeneratorF->Update();

    auto transformBone = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    transformBone->SetTransform(finalTransformFemur);
    transformBone->SetInputData(boneNormalGeneratorF->GetOutput());
    transformBone->Update();

    femurdata = transformBone->GetOutput();

    qDebug()<<" data size "<<femurdata->GetNumberOfPoints();
}

void RegImplImageless::getLoadedStlPath(/*const QString &qstrStlFull,*/ const QString &qstrStlFemur, const QString qstrStlTibia)
{
    SPDLOG_INFO("getLoadedStlPath in RegImplImageless, {} {}",qstrStlFemur.toUtf8().constData(), m_qstrTibiaStl.toUtf8().constData() );
    //m_qstrLoadedStl = qstrStlFull; //full knee
    m_qstrFemurStl = qstrStlFemur;
    m_qstrTibiaStl = qstrStlTibia;
    qDebug()<<"getLoadedStlPath in RegImplImageless"<</*m_qstrLoadedStl<<*/m_qstrFemurStl<<m_qstrTibiaStl;

}

void RegImplImageless::slotIsToolFound(bool status)
{
    // SPDLOG_INFO("slotIsToolFound RegImplImageless");
    isToolVisible = !status;
}

QStringList RegImplImageless::readLandmarkNamesFromFile(const QString &filePath)
{
    SPDLOG_INFO("readLandmarkNamesFromFile RegImplImageless");
    QStringList landmarkNames;
    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            landmarkNames.append(in.readLine().trimmed());
        }
        file.close();
    } else {
        SPDLOG_INFO("Failed to open file RegImplImageless, {}", filePath.toUtf8().constData());
        qDebug() << "Failed to open file:" << filePath;
    }
    return landmarkNames;
}



void RegImplImageless::slotCheckPointStatus(bool status)
{
    SPDLOG_INFO("Checkpoint status recieved RegImplImageless");
    qDebug()<<" checkpoint status recieved RegImplImageless.. "<<status;

    if(status){
        if(m_anatomy == "Femur"){
            isFemCheckPtDone = true;
            qDebug()<<"  status recieved .. "<<status;
        }
        else if (m_anatomy == "Tibia"){
            isTibCheckPtDone = true;
            qDebug()<<"  status recieved .. "<<status;
        }
    }

    emit signalRegInstruction(0, 0, m_anatomy, status);

    if(status)
        emit signalMarkItemDone();

}


void RegImplImageless::onCapturePressed()
{
    SPDLOG_INFO("onCapturePressed RegImplImageless");
    qDebug()<<"RegImplImageless  capture button pressed "<<m_landmarkIndex;

    if(m_windowID == 1){
        if (m_landmarkIndex == F_HIPCENTER && m_anatomy == "Femur"){
            qDebug()<<" hip timer start ";
            SPDLOG_INFO("onCapturePressed hip timer start RegImplImageless");
            m_objHipCenterUI_imgless->clearHipCenterScene();
            emit signalHipCollect(1);

            //re registeration

            m_ptStorageFemur.clear();
            femurGeneratedPatches_md.clear();
            femurGeneratedPatches_ld.clear();
            femurGeneratedPatches_mp.clear();
            femurGeneratedPatches_lp.clear();
            femurGeneratedPatches_ac.clear();

            qDebug() << "All femur patches removed.";
            if (m_surfaceGlyphActor_MedialDistal){
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialDistal);
                m_surfaceGlyphActor_MedialDistal = nullptr;
            }

            if (m_surfaceGlyphActor_LateralDistal){
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralDistal);
                m_surfaceGlyphActor_LateralDistal = nullptr;
            }
            if (m_surfaceGlyphActor_MedialPos){
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPos);
                m_surfaceGlyphActor_MedialPos = nullptr;
            }

            if (m_surfaceGlyphActor_LateralPos){
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPos);
                m_surfaceGlyphActor_LateralPos = nullptr;
            }

            if (m_surfaceGlyphActor_AntCortex){
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_AntCortex);
                m_surfaceGlyphActor_AntCortex=nullptr;
            }

            m_landmarkMeshesFem.clear();
            auto emptyPolyData = vtkSmartPointer<vtkPolyData>::New();
            appendPatchFemur->GetOutput()->ShallowCopy(emptyPolyData);
            appendPatchFemur->Update();

            emit signalPolydata(m_anatomy, femurdata);
            emit signalPatchPolydata(m_anatomy, appendPatchFemur->GetOutput());
            qDebug()<<"appendPatchFemur->GetOutput()"<<appendPatchFemur->GetOutput()->GetNumberOfPoints();

            //end
        }
        else if(m_landmarkIndex > F_WHITESIDE_LINE && m_anatomy == "Femur")
        {
            SPDLOG_INFO("onCapturePressed on Registration click femur RegImplImageless");
            qDebug()<<"on Registration click 10";
            m_isCapturing = true;  // Start capturing points
            m_ptStorageFemur.clear();
            emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, false);
            if(m_landmarkIndex==15)
                emit signalMarkItemDone();

        }

        else if (m_landmarkIndex > T_AP_AXIS && m_anatomy == "Tibia")
        {
            SPDLOG_INFO("onCapturePressed on Registration click tibia RegImplImageless");
            m_isCapturing = true;  // Start capturing points
            m_ptStorageTibia.clear();
            emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, false);
            if(m_landmarkIndex==11)
                emit signalMarkItemDone();
        }



        if(m_anatomy == "Femur"){

            /// for removing glyph
            if (m_landmarkIndex == F_SURF_REG_1 && m_surfaceGlyphActor_MedialDistal) {
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialDistal);
                m_surfaceGlyphActor_MedialDistal = nullptr;

            }
            else if (m_landmarkIndex == F_SURF_REG_2 && m_surfaceGlyphActor_LateralDistal) {
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralDistal);
                m_surfaceGlyphActor_LateralDistal = nullptr;
            }
            else if (m_landmarkIndex == F_SURF_REG_3 && m_surfaceGlyphActor_MedialPos) {
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPos);
                m_surfaceGlyphActor_MedialPos = nullptr;
            }
            else if (m_landmarkIndex == F_SURF_REG_4 && m_surfaceGlyphActor_LateralPos) {
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPos);
                m_surfaceGlyphActor_LateralPos = nullptr;
            }
            else if (m_landmarkIndex == F_SURF_REG_5 && m_surfaceGlyphActor_AntCortex) {
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_AntCortex);
                m_surfaceGlyphActor_AntCortex = nullptr;
            }
        }
        else{
            if (m_landmarkIndex == T_SURF_REG_1 && m_surfaceGlyphActor_MedialPlat) {
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPlat);
                m_surfaceGlyphActor_MedialPlat = nullptr;
            }
            else if (m_landmarkIndex == T_SURF_REG_2 && m_surfaceGlyphActor_LateralPlat) {
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPlat);
                m_surfaceGlyphActor_LateralPlat = nullptr;
            }
            else if (m_landmarkIndex == T_SURF_REG_3 && m_surfaceGlyphActor_Tuberosity) {
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_Tuberosity);
                m_surfaceGlyphActor_Tuberosity = nullptr;
            }
        }
    }
}


void RegImplImageless::mostDistalTibia(){

}


void RegImplImageless::addSphereAxis_Tibia(){

    for (size_t i = 0; i < sphereActors_F.size(); ++i) {
        if (sphereActors_F[i]) {
            m_pvtkRenderer->RemoveActor(sphereActors_F[i]);
        }
    }

    for (size_t i = 0; i < axisActors_F.size(); ++i) {
        if (axisActors_F[i]) {
            m_pvtkRenderer->RemoveActor(axisActors_F[i]);
        }
    }

    for (auto& actor : sphereActors_T) {
        if (actor) {
            m_pvtkRenderer->RemoveActor(actor);
        }
    }
    sphereActors_T.clear();
    for (const WorldLandmarkPoint &landmark : m_objBoneScaling->worldlandmarkPointsTibia_imgless) {
        qDebug() << "CAMREA POINTS --- Femur :: Thumbnail ID:"
                 << landmark.thumbnailID
                 << "Coordinates:"
                 << landmark.coordinates[0] << landmark.coordinates[1] << landmark.coordinates[2]
                 << " landmarkname: "<<landmark.landmarkName;
    }


    for (size_t i = 0; i <=m_objBoneScaling->worldlandmarkPointsTibia_imgless.size(); ++i) {




        if (!(i == 0 || i == 1 || i == 2 || i == 5|| i == 6)) {
            continue;
        }

        auto sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        sphereSource->SetCenter(m_objBoneScaling->worldlandmarkPointsTibia_imgless[i].coordinates);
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


        m_pvtkRenderer->AddActor(actor);


        sphereActors_T.push_back(actor);
    }


    //line


    for (auto& actor : axisActors_T) {
        m_pvtkRenderer->RemoveActor(actor);

    }
    axisActors_T.clear();

    // ---- Precompute midpoint of malleoli ----
    std::array<double,3> malleolusMid = {
        (m_objBoneScaling->worldlandmarkPointsTibia_imgless[3].coordinates[0] + m_objBoneScaling->worldlandmarkPointsTibia_imgless[4].coordinates[0]) / 2.0,
        (m_objBoneScaling->worldlandmarkPointsTibia_imgless[3].coordinates[1] + m_objBoneScaling->worldlandmarkPointsTibia_imgless[4].coordinates[1]) / 2.0,
        (m_objBoneScaling->worldlandmarkPointsTibia_imgless[3].coordinates[2] + m_objBoneScaling->worldlandmarkPointsTibia_imgless[4].coordinates[2]) / 2.0
    };

    // ---- Axis definitions ----
    std::vector<std::tuple<std::array<double,3>, std::array<double,3>, double,double,double>> axisDefs_T;

    // Mechanical axis (red): tibia center [0] → midpoint of malleoli
    axisDefs_T.push_back({
                             { m_objBoneScaling->worldlandmarkPointsTibia_imgless[0].coordinates[0],
                               m_objBoneScaling->worldlandmarkPointsTibia_imgless[0].coordinates[1],
                               m_objBoneScaling->worldlandmarkPointsTibia_imgless[0].coordinates[2] },
                             malleolusMid,
                             1.0, 1.0, 1.0
                         });

    // Plateau axis (green): medial [3] ↔ lateral [4]
    axisDefs_T.push_back({
                             { m_objBoneScaling->worldlandmarkPointsTibia_imgless[1].coordinates[0],
                               m_objBoneScaling->worldlandmarkPointsTibia_imgless[1].coordinates[1],
                               m_objBoneScaling->worldlandmarkPointsTibia_imgless[1].coordinates[2] },
                             { m_objBoneScaling->worldlandmarkPointsTibia_imgless[2].coordinates[0],
                               m_objBoneScaling->worldlandmarkPointsTibia_imgless[2].coordinates[1],
                               m_objBoneScaling->worldlandmarkPointsTibia_imgless[2].coordinates[2] },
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


        m_pvtkRenderer->AddActor(actor);


        axisActors_T.push_back(actor);
    }


}



bool RegImplImageless::eventFilter(QObject* watched, QEvent* event)
{
     if (watched == m_pvtkWidget)
         {
             if (event->type() == QEvent::Gesture)
             {
                 QGestureEvent* gestureEvent = static_cast<QGestureEvent*>(event);

                 if (QGesture* pinch = gestureEvent->gesture(Qt::PinchGesture))
                 {

                     handlePinchGesture(static_cast<QPinchGesture*>(pinch));

                     return true;
                 }


             }

         }

    return QWidget::eventFilter(watched, event);
}


void RegImplImageless::handlePinchGesture(QPinchGesture *gesture)
{

    vtkCamera* camera = m_pvtkRenderer->GetActiveCamera();

    if (camera)
    {
        double zoomFactor = gesture->scaleFactor();
        camera->Dolly(zoomFactor);
        m_pvtkRenderer->ResetCameraClippingRange();

        m_pvtkWidget->update();
        m_pvtkWidget->GetRenderWindow()->Render();        

    }
}


void RegImplImageless::addSphereAxis()
{

    for (size_t i = 0; i < m_objBoneScaling->worldlandmarkPointsFemur_imgless.size(); ++i) {



        auto sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        sphereSource->SetCenter(m_objBoneScaling->worldlandmarkPointsFemur_imgless[i].coordinates);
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

        m_pvtkRenderer->AddActor(actor);


        sphereActors_F.push_back(actor);
    }


    //LINE


    for (auto& actor : axisActors_F) {
        m_pvtkRenderer->RemoveActor(actor);

    }
    axisActors_F.clear();

    std::vector<std::pair<int,int>> axisDefs = {
        {0, 1},   // Mechanical axis
        {2, 3},   // TEA axis (example indices)
    };

    for (const auto& def : axisDefs)
    {
        int idx1 = def.first;
        int idx2 = def.second;

        auto lineSource = vtkSmartPointer<vtkLineSource>::New();
        lineSource->SetPoint1(m_objBoneScaling->worldlandmarkPointsFemur_imgless[idx1].coordinates);
        lineSource->SetPoint2(m_objBoneScaling->worldlandmarkPointsFemur_imgless[idx2].coordinates);
        lineSource->Update();

        auto lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        lineMapper->SetInputConnection(lineSource->GetOutputPort());

        auto actor = vtkSmartPointer<vtkActor>::New();
        actor->SetMapper(lineMapper);
        actor->GetProperty()->SetColor(1.0, 1.0, 1.0);   // White
        actor->GetProperty()->SetLineWidth(4.0);
        actor->GetProperty()->LightingOff();

        m_pvtkRenderer->AddActor(actor);
        axisActors_F.push_back(actor);
    }


}

void RegImplImageless::mostDistalFemur(){

    SPDLOG_INFO("mostDistalFemur, {}", m_landmarkIndex);
    qDebug() << "the landmark in most distal is" << m_landmarkIndex;

    //    if(m_pvtkRenderer->HasViewProp(distalActor)){
    //        m_pvtkRenderer->RemoveActor(distalActor);
    //    }

    if (m_landmarkIndex == F_SURF_REG_1){

        auto patch = m_surfacePointsPolyData_MedialDistal;

        if (!patch || patch->GetNumberOfPoints() == 0) {
            SPDLOG_ERROR("mostDistalFemur::No points in distal patch");
            qDebug() << "No points in distal patch!";
            return;   // or handle accordingly
        }

        double minX = std::numeric_limits<double>::infinity();
        double mostDistalPoint[3];

        qDebug() << "All points in distal patch:";

        for (vtkIdType i = 0; i < patch->GetNumberOfPoints(); ++i)
        {
            double pt[3];
            patch->GetPoint(i, pt);

            if (pt[0] < minX) {
                minX = pt[0];
                mostDistalPoint[0] = pt[0];
                mostDistalPoint[1] = pt[1];
                mostDistalPoint[2] = pt[2];
            }

        }


        qDebug() << "Most Distal point found is:"
                 << mostDistalPoint[0] << ", "
                 << mostDistalPoint[1] << ", "
                 << mostDistalPoint[2];

        SPDLOG_INFO("mostDistalFemur::Most Distal point found is, {} {} {}", mostDistalPoint[0], mostDistalPoint[1], mostDistalPoint[2] );

        Eigen::Vector4d distalPointHomo(
                    mostDistalPoint[0],
                mostDistalPoint[1],
                mostDistalPoint[2],
                1.0
                );

        Eigen::Vector4d transformedHomo = trasnformationmatrix_point_femur.inverse() * distalPointHomo;
        Eigen::Vector3d transformedPoint = transformedHomo.head<3>();

        double transformedPointArray[3] = {
            transformedPoint[0],
            transformedPoint[1],
            transformedPoint[2]
        };


        m_objBoneScaling->writeWorldCoordinatesToStruct_mostDistal(transformedPointArray, 5, "Femoral Medial Distal Condyle", "Femur");
        emit transformedlandmark_transfer(m_objBoneScaling->worldlandmarkPointsFemur_imgless);


        //        vtkSmartPointer<vtkSphereSource> distalSphere = vtkSmartPointer<vtkSphereSource>::New();
        //        distalSphere->SetRadius(2.5);
        //        distalSphere->SetCenter(mostDistalPoint);
        //        distalSphere->SetThetaResolution(12);
        //        distalSphere->SetPhiResolution(12);

        //        vtkSmartPointer<vtkPolyDataMapper> distalMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        //        distalMapper->SetInputConnection(distalSphere->GetOutputPort());

        //        distalActor->SetMapper(distalMapper);
        //        distalActor->GetProperty()->SetColor(1.0, 0.0, 0.0); // red
        //        m_pvtkRenderer->AddActor(distalActor);
        //        m_pvtkRenderer->Render();



    }


    if (m_landmarkIndex == F_SURF_REG_2){



        auto patch = m_surfacePointsPolyData_LateralDistal;

        if (!patch || patch->GetNumberOfPoints() == 0) {
            SPDLOG_ERROR("mostDistalFemur::No points in distal patch");
            qDebug() << "No points in distal patch!";
            return;   // or handle accordingly
        }

        double minX = std::numeric_limits<double>::infinity();
        double mostDistalPoint[3];

        qDebug() << "All points in distal patch:";

        for (vtkIdType i = 0; i < patch->GetNumberOfPoints(); ++i)
        {
            double pt[3];
            patch->GetPoint(i, pt);

            if (pt[0] < minX) {
                minX = pt[0];
                mostDistalPoint[0] = pt[0];
                mostDistalPoint[1] = pt[1];
                mostDistalPoint[2] = pt[2];
            }
        }

        qDebug() << "Most Distal point found is:"
                 << mostDistalPoint[0] << ", "
                 << mostDistalPoint[1] << ", "
                 << mostDistalPoint[2];

        Eigen::Vector4d distalPointHomo(
                    mostDistalPoint[0],
                mostDistalPoint[1],
                mostDistalPoint[2],
                1.0
                );
        SPDLOG_INFO("mostDistalFemur::Most Distal point found is, {} {} {}", mostDistalPoint[0], mostDistalPoint[1], mostDistalPoint[2] );


        Eigen::Vector4d transformedHomo = trasnformationmatrix_point_femur.inverse() * distalPointHomo;
        Eigen::Vector3d transformedPoint = transformedHomo.head<3>();

        double transformedPointArray[3] = {
            transformedPoint[0],
            transformedPoint[1],
            transformedPoint[2]
        };


        m_objBoneScaling->writeWorldCoordinatesToStruct_mostDistal(transformedPointArray, 6, "Femoral Lateral Distal Condyle", "Femur");
        emit transformedlandmark_transfer(m_objBoneScaling->worldlandmarkPointsFemur_imgless);


        //        vtkSmartPointer<vtkSphereSource> distalSphere = vtkSmartPointer<vtkSphereSource>::New();
        //        distalSphere->SetRadius(2.5);
        //        distalSphere->SetCenter(mostDistalPoint);
        //        distalSphere->SetThetaResolution(12);
        //        distalSphere->SetPhiResolution(12);

        //        vtkSmartPointer<vtkPolyDataMapper> distalMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        //        distalMapper->SetInputConnection(distalSphere->GetOutputPort());

        //        distalActor->SetMapper(distalMapper);
        //        distalActor->GetProperty()->SetColor(0.0, 1.0, 0.0); //green
        //        m_pvtkRenderer->AddActor(distalActor);
        //        m_pvtkRenderer->Render();

    }


    if (m_landmarkIndex == F_SURF_REG_3){


        auto patch = m_surfacePointsPolyData_MedialPos;
        if (!patch || patch->GetNumberOfPoints() == 0) {
            SPDLOG_ERROR("mostDistalFemur::No points in distal patch");
            qDebug() << "No points in distal patch!";
            return;   // or handle accordingly
        }
        double minX = -std::numeric_limits<double>::infinity();
        double mostDistalPoint[3];

        qDebug() << "All points in mp patch:";

        for (vtkIdType i = 0; i < patch->GetNumberOfPoints(); ++i)
        {
            double pt[3];
            patch->GetPoint(i, pt);

            if (pt[2] > minX) {
                minX = pt[2];
                mostDistalPoint[0] = pt[0];
                mostDistalPoint[1] = pt[1];
                mostDistalPoint[2] = pt[2];
            }
        }

        qDebug() << "Most MEDIAL POS point found is:"
                 << mostDistalPoint[0] << ", "
                 << mostDistalPoint[1] << ", "
                 << mostDistalPoint[2];
        SPDLOG_INFO("mostDistalFemur::Most Distal point found is, {} {} {}", mostDistalPoint[0], mostDistalPoint[1], mostDistalPoint[2] );


        Eigen::Vector4d distalPointHomo(
                    mostDistalPoint[0],
                mostDistalPoint[1],
                mostDistalPoint[2],
                1.0
                );

        Eigen::Vector4d transformedHomo = trasnformationmatrix_point_femur.inverse() * distalPointHomo;
        Eigen::Vector3d transformedPoint = transformedHomo.head<3>();

        double transformedPointArray[3] = {
            transformedPoint[0],
            transformedPoint[1],
            transformedPoint[2]
        };


        m_objBoneScaling->writeWorldCoordinatesToStruct_mostDistal(transformedPointArray, 7, "Femoral Medial Posterior Condyle", "Femur");
        emit transformedlandmark_transfer(m_objBoneScaling->worldlandmarkPointsFemur_imgless);


        //        vtkSmartPointer<vtkSphereSource> distalSphere = vtkSmartPointer<vtkSphereSource>::New();
        //        distalSphere->SetRadius(2.5);
        //        distalSphere->SetCenter(mostDistalPoint);
        //        distalSphere->SetThetaResolution(12);
        //        distalSphere->SetPhiResolution(12);

        //        vtkSmartPointer<vtkPolyDataMapper> distalMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        //        distalMapper->SetInputConnection(distalSphere->GetOutputPort());

        //        distalActor->SetMapper(distalMapper);
        //        distalActor->GetProperty()->SetColor(1.0, 1.0, 0.0);
        //        m_pvtkRenderer->AddActor(distalActor);
        //        m_pvtkRenderer->Render();

    }

    if (m_landmarkIndex == F_SURF_REG_4){



        auto patch = m_surfacePointsPolyData_LateralPos;
        if (!patch || patch->GetNumberOfPoints() == 0) {
            SPDLOG_ERROR("mostDistalFemur::No points in distal patch");
            qDebug() << "No points in distal patch!";
            return;   // or handle accordingly
        }
        double minX = -std::numeric_limits<double>::infinity();
        double mostDistalPoint[3];

        qDebug() << "All points in lp patch:";

        for (vtkIdType i = 0; i < patch->GetNumberOfPoints(); ++i)
        {
            double pt[3];
            patch->GetPoint(i, pt);

            if (pt[2] > minX) {
                minX = pt[2];
                mostDistalPoint[0] = pt[0];
                mostDistalPoint[1] = pt[1];
                mostDistalPoint[2] = pt[2];
            }
        }

        qDebug() << "Most lateral POS point found is:"
                 << mostDistalPoint[0] << ", "
                 << mostDistalPoint[1] << ", "
                 << mostDistalPoint[2];
        SPDLOG_INFO("mostDistalFemur::Most Distal point found is, {} {} {}", mostDistalPoint[0], mostDistalPoint[1], mostDistalPoint[2] );


        Eigen::Vector4d distalPointHomo(
                    mostDistalPoint[0],
                mostDistalPoint[1],
                mostDistalPoint[2],
                1.0
                );

        Eigen::Vector4d transformedHomo = trasnformationmatrix_point_femur.inverse() * distalPointHomo;
        Eigen::Vector3d transformedPoint = transformedHomo.head<3>();

        double transformedPointArray[3] = {
            transformedPoint[0],
            transformedPoint[1],
            transformedPoint[2]
        };


        m_objBoneScaling->writeWorldCoordinatesToStruct_mostDistal(transformedPointArray, 8, "Femoral Lateral Posterior Condyle", "Femur");
        emit transformedlandmark_transfer(m_objBoneScaling->worldlandmarkPointsFemur_imgless);


        //        vtkSmartPointer<vtkSphereSource> distalSphere = vtkSmartPointer<vtkSphereSource>::New();
        //        distalSphere->SetRadius(2.5);
        //        distalSphere->SetCenter(mostDistalPoint);
        //        distalSphere->SetThetaResolution(12);
        //        distalSphere->SetPhiResolution(12);

        //        vtkSmartPointer<vtkPolyDataMapper> distalMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        //        distalMapper->SetInputConnection(distalSphere->GetOutputPort());

        //        distalActor->SetMapper(distalMapper);
        //        distalActor->GetProperty()->SetColor(0.0, 1.0, 1.0);
        //        m_pvtkRenderer->AddActor(distalActor);
        //        m_pvtkRenderer->Render();

    }


    qDebug() << "\n After overwriting femur landmark index 10:";

    for (int i = 0; i < m_objBoneScaling->worldlandmarkPointsFemur_imgless.size(); ++i) {
        const auto& coord = m_objBoneScaling->worldlandmarkPointsFemur_imgless[i].coordinates;
        qDebug().nospace() << "Index " << i << ": ["
                           << coord[0] << ", "
                           << coord[1] << ", "
                           << coord[2] << "]";
    }




}




void RegImplImageless::onCaptureReleased()
{
    SPDLOG_INFO("onCaptureReleased RegImplImageless");
    qDebug()<<" capture button released " << appendPatchFemur->GetOutput()->GetNumberOfPoints()
           <<appendPatchTibia->GetOutput()->GetNumberOfPoints();

    if(m_windowID == 1){
        m_isCapturing = false;

        if (m_landmarkIndex == F_HIPCENTER && m_anatomy == "Femur"){
            SPDLOG_INFO("Hip data processing completed  RegImplImageless");
            emit signalHipCollect(0);
            qDebug() << "Hip data processing completed successfully.";
        }

        else if(m_landmarkIndex > F_WHITESIDE_LINE && m_landmarkIndex < F_SURF_REG_5 && m_anatomy == "Femur" /*&& !ToolMarker_status_imageless*/)
        {
            insertSortedUnique(m_collectedSurfaceVecFemur, m_landmarkIndex-9);

            SPDLOG_INFO("on capture released >8 <13 femur RegImplImageless");
            boneGeneration(m_ptStorageFemur);
            mostDistalFemur();
            emit signalSurfaceThumbnail(m_isCapturing);
            m_ptStorageFemur.clear();
        }
        else if (m_landmarkIndex == F_SURF_REG_5 && m_anatomy ==  "Femur" /*&& !ToolMarker_status_imageless*/)
        {
            insertSortedUnique(m_collectedSurfaceVecFemur, m_landmarkIndex-9);

            SPDLOG_INFO("on capture released =13 femur RegImplImageless");
            boneGeneration(m_ptStorageFemur);
            emit signalSurfaceThumbnail(m_isCapturing);
            m_ptStorageFemur.clear();

            saveLandmarksToFile(m_objBoneScaling->worldlandmarkPointsFemur_imgless, "landmarks2_mostDistal.txt");
            emit signalPath(m_anatomy);


        }


        else if (m_landmarkIndex > T_AP_AXIS && m_landmarkIndex < T_SURF_REG_3  && m_anatomy == "Tibia" /*&& !ToolMarker_status_imageless*/)
        {
            insertSortedUnique(m_collectedSurfaceVecTibia, m_landmarkIndex-7);

            SPDLOG_INFO("on capture released >6 <9 tibia RegImplImageless");
            qDebug()<<" m_landmarkIndex capture "<<m_landmarkIndex;
            boneGeneration(m_ptStorageTibia);
            //            mostDistalTibia();
            emit signalSurfaceThumbnail(m_isCapturing);
        }
        else if (m_landmarkIndex == T_SURF_REG_3  && m_anatomy == "Tibia" /*&& !ToolMarker_status_imageless*/)
        {
            insertSortedUnique(m_collectedSurfaceVecTibia, m_landmarkIndex-7);

            SPDLOG_INFO("on capture released =9 Tibia RegImplImageless");
            qDebug()<<" m_landmarkIndex capture "<<m_landmarkIndex;
            boneGeneration(m_ptStorageTibia);
            emit signalSurfaceThumbnail(m_isCapturing);
            emit signalPath(m_anatomy);

        }
    }
}



void RegImplImageless::saveSTL(QString anatomy, vtkPolyData* poly)
{
    SPDLOG_INFO("saveSTL::Save scaled output");
    qDebug()<<" Save scaled outputs "<<poly->GetNumberOfPoints() <<anatomy;

    if(anatomy == "Femur")
    {
        SPDLOG_INFO("saveSTL::Save femur output, {}", femurpath.toUtf8().constData());
        qDebug()<<" Save scaled outputs femur "<<femurpath;

        if (QFile::exists(femurpath)) {
            if (!QFile::remove(femurpath)) {
                SPDLOG_WARN("saveSTL::Failed to delete existing file, {}", femurpath.toUtf8().constData());
                qWarning() << "Failed to delete existing file:" << femurpath;
                return;
            }
        }
        auto femurWriter = vtkSmartPointer<vtkSTLWriter>::New();
        femurWriter->SetFileName(femurpath.toStdString().c_str());
        femurWriter->SetInputData(poly);
        femurWriter->SetFileTypeToBinary();
        femurWriter->Write();
    }

    else
    {
        SPDLOG_INFO("saveSTL::Save scaled outputs tibia, {}", tibiapath.toUtf8().constData());
        qDebug()<<" Save scaled outputs tibia "<<tibiapath;

        if (QFile::exists(tibiapath)) {
            if (!QFile::remove(tibiapath)) {
                SPDLOG_WARN("saveSTL::Failed to delete existing file, {}", tibiapath.toUtf8().constData());
                qWarning() << "Failed to delete existing file:" << tibiapath;
                return;
            }
        }

        auto tibiaWriter = vtkSmartPointer<vtkSTLWriter>::New();
        tibiaWriter->SetFileName(tibiapath.toStdString().c_str());
        tibiaWriter->SetInputData(poly);
        tibiaWriter->SetFileTypeToBinary();
        tibiaWriter->Write();
    }
}



void SavePointsToFileImgless(vtkSmartPointer<vtkPolyData> polydata, const std::string& filename)
{
    SPDLOG_INFO("SavePointsToFileImgless");
    // Open file in truncation mode to clear existing content
    std::ofstream file(filename, std::ios::trunc);
    if (!file.is_open())
    {
        SPDLOG_WARN("Error: Could not open file  for writng, {}", filename);
        std::cerr << "Error: Could not open file " << filename << " for writing!" << std::endl;
        return;
    }

    vtkSmartPointer<vtkPoints> points = polydata->GetPoints();
    if (!points)
    {
        SPDLOG_WARN("No points found in polydata");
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
    SPDLOG_INFO("Saved points to , {}", filename);
    std::cout << "Saved " << points->GetNumberOfPoints() << " points to " << filename << std::endl;
}

// Helper: check if points form a reasonably ellipse-like distribution
bool RegImplImageless::isEllipseLike(vtkSmartPointer<vtkPoints> pts)
{

    SPDLOG_INFO("isEllipseLike");
    if (pts->GetNumberOfPoints() < 10) return false;  // need enough samples

    Eigen::MatrixXd X(pts->GetNumberOfPoints(), 3);
    for (vtkIdType i = 0; i < pts->GetNumberOfPoints(); ++i) {
        double p[3];
        pts->GetPoint(i, p);
        X.row(i) << p[0], p[1], p[2];
    }

    // Center
    Eigen::Vector3d mean = X.colwise().mean();
    for (int i=0; i<X.rows(); ++i)
        X.row(i) -= mean.transpose();

    // PCA → project to dominant 2D plane
    Eigen::Matrix3d cov = X.transpose() * X;
    Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> es(cov);
    Eigen::MatrixXd proj = X * es.eigenvectors().rightCols(2);

    // Covariance in 2D
    Eigen::Vector2d mean2 = proj.colwise().mean();
    Eigen::MatrixXd centered = proj.rowwise() - mean2.transpose();
    Eigen::Matrix2d cov2 = centered.transpose() * centered;
    Eigen::SelfAdjointEigenSolver<Eigen::Matrix2d> es2(cov2);

    double lambda1 = es2.eigenvalues()(1);
    double lambda2 = es2.eigenvalues()(0);
    if (lambda2 <= 1e-6) return false;

    double axisRatio = sqrt(lambda1 / lambda2);  // major/minor axis

    // Angular spread + radii
    std::vector<double> angles;
    std::vector<double> radii;
    for (int i=0; i<proj.rows(); ++i) {
        double dx = proj(i,0)-mean2(0);
        double dy = proj(i,1)-mean2(1);
        double r = std::sqrt(dx*dx + dy*dy);
        double a = std::atan2(dy, dx);
        if (a < 0) a += 2*M_PI;  // normalize
        angles.push_back(a);
        radii.push_back(r);
    }

    std::sort(angles.begin(), angles.end());
    double angularSpan = angles.back() - angles.front();

    // ✅ Compute largest angular gap (to reject C-shapes)
    double maxGap = 0.0;
    for (size_t i=1; i<angles.size(); ++i)
        maxGap = std::max(maxGap, angles[i] - angles[i-1]);
    maxGap = std::max(maxGap, 2*M_PI - (angles.back() - angles.front()));

    // Radial variance
    double meanR = std::accumulate(radii.begin(), radii.end(), 0.0) / radii.size();
    double varR = 0.0;
    for (double r : radii) varR += (r-meanR)*(r-meanR);
    varR /= radii.size();
    double stdR = std::sqrt(varR);

    qDebug() << "axisRatio:" << axisRatio
             << "angularSpan(deg):" << angularSpan*180.0/M_PI
             << "maxGap(deg):" << maxGap*180.0/M_PI
             << "radial std%:" << (stdR/meanR)*100.0;

    // ✅ Balanced strictness
    return (
                axisRatio >= 1.0 && axisRatio <= 5.0 &&   // reasonable elongation
                angularSpan > (7.0 * M_PI / 6.0) &&       // >210° total coverage
                maxGap < (M_PI / 2.0) &&                  // no gap larger than 90° → avoids "C" shapes
                (stdR/meanR) < 0.5                        // radial variation < 50%
                );
}


bool RegImplImageless::CheckSurfaceCoverage(
        vtkSmartPointer<vtkPolyData> surfacePolyData,
        const double landmark[3],
double radius,
int minRequiredPoints
) // minimum number of octants that must have points
{

    SPDLOG_INFO("CheckSurfaceCoverage");

    int minOctantsFilled = 4;
    if (!surfacePolyData || !surfacePolyData->GetPoints())
        return false;

    vtkPoints* pts = surfacePolyData->GetPoints();
    int countInside = 0;
    std::vector<int> octantCounts(8, 0);

    for (vtkIdType i = 0; i < pts->GetNumberOfPoints(); ++i) {
        double p[3];
        pts->GetPoint(i, p);

        double dx = p[0] - landmark[0];
        double dy = p[1] - landmark[1];
        double dz = p[2] - landmark[2];

        if (dx*dx + dy*dy + dz*dz <= radius*radius) {
            ++countInside;

            // Determine octant
            int oct = 0;
            if (dx >= 0) oct |= 1;
            if (dy >= 0) oct |= 2;
            if (dz >= 0) oct |= 4;
            octantCounts[oct]++;
        }
    }

    int filledOctants = 0;
    for (int c : octantCounts) if (c > 0) filledOctants++;

    qDebug() << "CheckSurfaceCoverage: Points inside radius:" << countInside
             << "/" << pts->GetNumberOfPoints()
             << "Required:" << minRequiredPoints
             << "Points per octant:" << octantCounts
             << "Filled octants:" << filledOctants
             << "/" << octantCounts.size();

    //        // --- Sphere Visualization: reuse if exists ---
    //        if (!m_sphereActor) {
    //            // First time: create sphere actor
    //            auto sphereSource = vtkSmartPointer<vtkSphereSource>::New();
    //            sphereSource->SetCenter(landmark[0], landmark[1], landmark[2]);
    //            sphereSource->SetRadius(radius);
    //            sphereSource->SetThetaResolution(50);
    //            sphereSource->SetPhiResolution(50);
    //            sphereSource->Update();

    //            auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    //            mapper->SetInputConnection(sphereSource->GetOutputPort());

    //            m_sphereActor = vtkSmartPointer<vtkActor>::New();
    //            m_sphereActor->SetMapper(mapper);
    //            m_sphereActor->GetProperty()->SetColor(1.0, 0.0, 0.0); // red
    //            m_sphereActor->GetProperty()->SetOpacity(0.3);

    //            m_pvtkRenderer->AddActor(m_sphereActor);
    //        }

    return (countInside >= minRequiredPoints && filledOctants >= minOctantsFilled);
}




void RegImplImageless::boneGeneration(std::vector<std::array<double, 3>> m_ptStorage)
{
    SPDLOG_INFO("boneGeneration");
    qDebug()<<" generating bone "<<m_ptStorage.size();

    vtkSmartPointer<vtkPoints> PatchPts = vtkSmartPointer<vtkPoints>::New();


    if(m_ptStorage.size() != 0){

        auto filteredPoints = clusterFilter(m_ptStorage, neighbourhood_raidus, minPts);

        SPDLOG_INFO("after filtering , {}", filteredPoints.size());

        qDebug()<<" after filtering : "<<filteredPoints.size();

        for (const auto& pt : filteredPoints)
            PatchPts->InsertNextPoint(pt[0], pt[1], pt[2]);
    }else{
        SPDLOG_ERROR("m_ptStorage.size() zero ");
        return;

    }



    //        if (!isEllipseLike(PatchPts)) {
    //            qDebug() << "Rejected cluster: not ellipse-like";
    //            PatchPts->Reset();
    //            isellipse = false;
    //        }else{
    //            isellipse = true;
    //        }

    //        m_ptStorage.clear();
    //        for (vtkIdType i = 0; i < PatchPts->GetNumberOfPoints(); ++i) {
    //            double p[3];
    //            PatchPts->GetPoint(i, p);
    //            m_ptStorage.push_back({p[0], p[1], p[2]});
    //        }



    if(m_anatomy == "Femur"){


        if(m_landmarkIndex == F_SURF_REG_1 ){
            m_surfacePointsPolyData_MedialDistal->Initialize();
            m_surfacePointsPolyData_MedialDistal->SetPoints(PatchPts);

            //        if(isellipse == true){

            double md[3];
            regtransfromedpts->GetPoint(4, md);
            qDebug() << "RegTransformedPts [4] coordinates:"
                     << md[0] << md[1] << md[2];



            double radius = 7.0;
            bool ok = CheckSurfaceCoverage(m_surfacePointsPolyData_MedialDistal,
                                           md,
                                           radius,100);
            if (!ok) {
                QMessageBox *msgBox = new QMessageBox(
                            QMessageBox::Warning,
                            "Warning",
                            "Surface points do not sufficiently cover the critical area!",
                            QMessageBox::NoButton,
                            nullptr
                            );

                msgBox->setStandardButtons(QMessageBox::NoButton);
                msgBox->setWindowModality(Qt::NonModal);   // keep app usable
                msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

                // Auto close after 2 seconds
                QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

                msgBox->show();

                SPDLOG_ERROR("Surface points do not sufficiently cover the critical area, {} {}",
                             m_landmarkIndex,
                             m_anatomy.toUtf8().constData());
            }



            //        }

        }else if(m_landmarkIndex == F_SURF_REG_2){
            m_surfacePointsPolyData_LateralDistal->Initialize();
            m_surfacePointsPolyData_LateralDistal->SetPoints(PatchPts);

            double md[3];
            regtransfromedpts->GetPoint(5, md);
            qDebug() << "RegTransformedPts [4] coordinates:"
                     << md[0] << md[1] << md[2];



            double radius = 7.0;
            bool ok = CheckSurfaceCoverage(m_surfacePointsPolyData_LateralDistal,
                                           md,
                                           radius,100);
            if (!ok) {
                QMessageBox *msgBox = new QMessageBox(
                            QMessageBox::Warning,
                            "Warning",
                            "Surface points do not sufficiently cover the critical area!",
                            QMessageBox::NoButton,
                            nullptr
                            );

                msgBox->setStandardButtons(QMessageBox::NoButton);
                msgBox->setWindowModality(Qt::NonModal);   // keep app usable
                msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

                // Auto close after 2 seconds
                QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

                msgBox->show();

                SPDLOG_ERROR("Surface points do not sufficiently cover the critical area, {} {}",
                             m_landmarkIndex,
                             m_anatomy.toUtf8().constData());
            }



        }else if(m_landmarkIndex == F_SURF_REG_3){
            m_surfacePointsPolyData_MedialPos->Initialize();
            m_surfacePointsPolyData_MedialPos->SetPoints(PatchPts);

            double md[3];
            regtransfromedpts->GetPoint(6, md);
            qDebug() << "RegTransformedPts [4] coordinates:"
                     << md[0] << md[1] << md[2];



            double radius = 7.0;
            bool ok = CheckSurfaceCoverage(m_surfacePointsPolyData_MedialPos,
                                           md,
                                           radius,100);
            if (!ok) {
                QMessageBox *msgBox = new QMessageBox(
                            QMessageBox::Warning,
                            "Warning",
                            "Surface points do not sufficiently cover the critical area!",
                            QMessageBox::NoButton,
                            nullptr
                            );

                msgBox->setStandardButtons(QMessageBox::NoButton);
                msgBox->setWindowModality(Qt::NonModal);   // keep app usable
                msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

                // Auto close after 2 seconds
                QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

                msgBox->show();

                SPDLOG_ERROR("Surface points do not sufficiently cover the critical area, {} {}",
                             m_landmarkIndex,
                             m_anatomy.toUtf8().constData());
            }




        }else if(m_landmarkIndex == F_SURF_REG_4){
            m_surfacePointsPolyData_LateralPos->Initialize();
            m_surfacePointsPolyData_LateralPos->SetPoints(PatchPts);

            double md[3];
            regtransfromedpts->GetPoint(7, md);
            qDebug() << "RegTransformedPts [4] coordinates:"
                     << md[0] << md[1] << md[2];



            double radius = 7.0;
            bool ok = CheckSurfaceCoverage(m_surfacePointsPolyData_LateralPos,
                                           md,
                                           radius,100);
            if (!ok) {
                QMessageBox *msgBox = new QMessageBox(
                            QMessageBox::Warning,
                            "Warning",
                            "Surface points do not sufficiently cover the critical area!",
                            QMessageBox::NoButton,
                            nullptr
                            );

                msgBox->setStandardButtons(QMessageBox::NoButton);
                msgBox->setWindowModality(Qt::NonModal);   // keep app usable
                msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

                // Auto close after 2 seconds
                QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

                msgBox->show();

                SPDLOG_ERROR("Surface points do not sufficiently cover the critical area, {} {}",
                             m_landmarkIndex,
                             m_anatomy.toUtf8().constData());
            }


        }else if(m_landmarkIndex == F_SURF_REG_5){
            m_surfacePointsPolyData_AntCortex->Initialize();
            m_surfacePointsPolyData_AntCortex->SetPoints(PatchPts);

            double md[3];
            regtransfromedpts->GetPoint(8, md);
            qDebug() << "RegTransformedPts [4] coordinates:"
                     << md[0] << md[1] << md[2];



            double radius = 7.0;
            bool ok = CheckSurfaceCoverage(m_surfacePointsPolyData_AntCortex,
                                           md,
                                           radius,100);
            if (!ok) {
                QMessageBox *msgBox = new QMessageBox(
                            QMessageBox::Warning,
                            "Warning",
                            "Surface points do not sufficiently cover the critical area!",
                            QMessageBox::NoButton,
                            nullptr
                            );

                msgBox->setStandardButtons(QMessageBox::NoButton);
                msgBox->setWindowModality(Qt::NonModal);   // keep app usable
                msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

                // Auto close after 2 seconds
                QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

                msgBox->show();

                SPDLOG_ERROR("Surface points do not sufficiently cover the critical area, {} {}",
                             m_landmarkIndex,
                             m_anatomy.toUtf8().constData());
            }



        }
    }else if(m_anatomy == "Tibia"){



        if(m_landmarkIndex == T_SURF_REG_1){
            m_surfacePointsPolyData_MedialPlat->Initialize();
            m_surfacePointsPolyData_MedialPlat->SetPoints(PatchPts);

            double md[3];
            regtransfromedpts_tibia->GetPoint(1, md);
            qDebug() << "RegTransformedPts [4] coordinates:"
                     << md[0] << md[1] << md[2];



            double radius = 7.0;
            bool ok = CheckSurfaceCoverage(m_surfacePointsPolyData_MedialPlat,
                                           md,
                                           radius,100);
            if (!ok) {
                QMessageBox *msgBox = new QMessageBox(
                            QMessageBox::Warning,
                            "Warning",
                            "Surface points do not sufficiently cover the critical area!",
                            QMessageBox::NoButton,
                            nullptr
                            );

                msgBox->setStandardButtons(QMessageBox::NoButton);
                msgBox->setWindowModality(Qt::NonModal);   // keep app usable
                msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

                // Auto close after 2 seconds
                QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

                msgBox->show();

                SPDLOG_ERROR("Surface points do not sufficiently cover the critical area, {} {}",
                             m_landmarkIndex,
                             m_anatomy.toUtf8().constData());
            }



        }else if(m_landmarkIndex == T_SURF_REG_2){
            if(!m_surfaceGlyphActor_LateralPlat){


                qDebug() << "Creating Lateral Plateau actor";

                m_allSurfacePoints_LateralPlat = vtkSmartPointer<vtkPoints>::New();
                m_surfacePointsPolyData_LateralPlat = vtkSmartPointer<vtkPolyData>::New();
                m_surfacePointsPolyData_LateralPlat->SetPoints(m_allSurfacePoints_LateralPlat);

                m_sphereSource_LateralPlat = vtkSmartPointer<vtkSphereSource>::New();
                m_sphereSource_LateralPlat->SetRadius(0.7);
                m_sphereSource_LateralPlat->SetThetaResolution(12);
                m_sphereSource_LateralPlat->SetPhiResolution(12);
                m_sphereSource_LateralPlat->Update();

                m_surfaceGlyphMapper_LateralPlat = vtkSmartPointer<vtkGlyph3DMapper>::New();
                m_surfaceGlyphMapper_LateralPlat->SetInputData(m_surfacePointsPolyData_LateralPlat);
                m_surfaceGlyphMapper_LateralPlat->SetSourceConnection(m_sphereSource_LateralPlat->GetOutputPort());
                m_surfaceGlyphMapper_LateralPlat->ScalarVisibilityOff();

                m_surfaceGlyphActor_LateralPlat = vtkSmartPointer<vtkActor>::New();
                m_surfaceGlyphActor_LateralPlat->SetMapper(m_surfaceGlyphMapper_LateralPlat);
                m_surfaceGlyphActor_LateralPlat->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                m_pvtkRenderer->AddActor(m_surfaceGlyphActor_LateralPlat);

                return;

            }
            m_surfacePointsPolyData_LateralPlat->Initialize();
            m_surfacePointsPolyData_LateralPlat->SetPoints(PatchPts);


            double md[3];
            regtransfromedpts_tibia->GetPoint(2, md);
            qDebug() << "RegTransformedPts [4] coordinates:"
                     << md[0] << md[1] << md[2];



            double radius = 7.0;
            bool ok = CheckSurfaceCoverage(m_surfacePointsPolyData_LateralPlat,
                                           md,
                                           radius,100);
            if (!ok) {
                QMessageBox *msgBox = new QMessageBox(
                            QMessageBox::Warning,
                            "Warning",
                            "Surface points do not sufficiently cover the critical area!",
                            QMessageBox::NoButton,
                            nullptr
                            );

                msgBox->setStandardButtons(QMessageBox::NoButton);
                msgBox->setWindowModality(Qt::NonModal);   // keep app usable
                msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

                // Auto close after 2 seconds
                QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

                msgBox->show();

                SPDLOG_ERROR("Surface points do not sufficiently cover the critical area, {} {}",
                             m_landmarkIndex,
                             m_anatomy.toUtf8().constData());
            }


        }else if(m_landmarkIndex == T_SURF_REG_3){
            if (!m_surfaceGlyphActor_Tuberosity)
            {
                qDebug() << "Creating Tubersoity actor";

                m_allSurfacePoints_Tuberosity = vtkSmartPointer<vtkPoints>::New();
                m_surfacePointsPolyData_Tuberosity = vtkSmartPointer<vtkPolyData>::New();
                m_surfacePointsPolyData_Tuberosity->SetPoints(m_allSurfacePoints_Tuberosity);

                m_sphereSource_Tuberosity = vtkSmartPointer<vtkSphereSource>::New();
                m_sphereSource_Tuberosity->SetRadius(0.7);
                m_sphereSource_Tuberosity->SetThetaResolution(12);
                m_sphereSource_Tuberosity->SetPhiResolution(12);
                m_sphereSource_Tuberosity->Update();

                m_surfaceGlyphMapper_Tuberosity = vtkSmartPointer<vtkGlyph3DMapper>::New();
                m_surfaceGlyphMapper_Tuberosity->SetInputData(m_surfacePointsPolyData_Tuberosity);
                m_surfaceGlyphMapper_Tuberosity->SetSourceConnection(m_sphereSource_Tuberosity->GetOutputPort());
                m_surfaceGlyphMapper_Tuberosity->ScalarVisibilityOff();

                m_surfaceGlyphActor_Tuberosity = vtkSmartPointer<vtkActor>::New();
                m_surfaceGlyphActor_Tuberosity->SetMapper(m_surfaceGlyphMapper_Tuberosity);
                m_surfaceGlyphActor_Tuberosity->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                m_pvtkRenderer->AddActor(m_surfaceGlyphActor_Tuberosity);
                return;
            }

            m_surfacePointsPolyData_Tuberosity->Initialize();
            m_surfacePointsPolyData_Tuberosity->SetPoints(PatchPts);


            double md[3];
            regtransfromedpts_tibia->GetPoint(5, md);
            qDebug() << "RegTransformedPts [4] coordinates:"
                     << md[0] << md[1] << md[2];



            double radius = 7.0;
            bool ok = CheckSurfaceCoverage(m_surfacePointsPolyData_Tuberosity,
                                           md,
                                           radius,100);
            if (!ok) {
                QMessageBox *msgBox = new QMessageBox(
                            QMessageBox::Warning,
                            "Warning",
                            "Surface points do not sufficiently cover the critical area!",
                            QMessageBox::NoButton,
                            nullptr
                            );

                msgBox->setStandardButtons(QMessageBox::NoButton);
                msgBox->setWindowModality(Qt::NonModal);   // keep app usable
                msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

                // Auto close after 2 seconds
                QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

                msgBox->show();

                SPDLOG_ERROR("Surface points do not sufficiently cover the critical area, {} {}",
                             m_landmarkIndex,
                             m_anatomy.toUtf8().constData());
            }

        }
    }

    delunay3D(PatchPts);
}


std::vector<std::array<double, 3>> RegImplImageless::clusterFilter(
        const std::vector<std::array<double, 3>>& points,
        double eps,                // eps defines the maximum distance between two points for them to be considered neighbors in the clustering.
        int minPts)                // minimum number of neighbors (within eps) required for a point to be considered a core point in a cluster.
{
    SPDLOG_INFO("clusterFilter");


    qDebug() << "from config : " << eps << "  " << minPts;

    int n = points.size();
    std::vector<int> labels(n, -1); // -1 = unvisited
    int clusterId = 0;

    auto distance = [&](int i, int j) {
        double dx = points[i][0] - points[j][0];
        double dy = points[i][1] - points[j][1];
        double dz = points[i][2] - points[j][2];
        return sqrt(dx*dx + dy*dy + dz*dz);
    };

    for (int i = 0; i < n; ++i) {
        if (labels[i] != -1) continue;
        std::vector<int> neighbors;

        for (int j = 0; j < n; ++j) {
            if (distance(i, j) < eps)
                neighbors.push_back(j);
        }

        if (neighbors.size() < minPts) {
            labels[i] = -2; // noise
            continue;
        }

        std::queue<int> q;
        for (int idx : neighbors) q.push(idx);
        while (!q.empty()) {
            int p = q.front(); q.pop();
            if (labels[p] == -2) labels[p] = clusterId; // turn noise into border
            if (labels[p] != -1) continue;
            labels[p] = clusterId;

            std::vector<int> newNeighbors;
            for (int j = 0; j < n; ++j) {
                if (distance(p, j) < eps)
                    newNeighbors.push_back(j);
            }
            if (newNeighbors.size() >= minPts) {
                for (int idx : newNeighbors) q.push(idx);
            }
        }
        clusterId++;
    }

    std::unordered_map<int,int> clusterCounts;
    for (int lbl : labels) if (lbl >= 0) clusterCounts[lbl]++;

    int bestCluster = -1, maxSize = 0;
    for (auto& kv : clusterCounts) {
        if (kv.second > maxSize) {
            maxSize = kv.second;
            bestCluster = kv.first;
        }
    }

    std::vector<std::array<double, 3>> filtered;
    for (int i = 0; i < n; ++i) {
        if (labels[i] == bestCluster)
            filtered.push_back(points[i]);
    }


    auto computeSpread = [&](const std::vector<std::array<double, 3>>& pts) {
        if (pts.empty()) return 0.0;
        double minX=1e9, minY=1e9, minZ=1e9, maxX=-1e9, maxY=-1e9, maxZ=-1e9;
        for (auto& p : pts) {
            minX = std::min(minX, p[0]); maxX = std::max(maxX, p[0]);
            minY = std::min(minY, p[1]); maxY = std::max(maxY, p[1]);
            minZ = std::min(minZ, p[2]); maxZ = std::max(maxZ, p[2]);
        }
        double dx = maxX - minX;
        double dy = maxY - minY;
        double dz = maxZ - minZ;
        return std::sqrt(dx*dx + dy*dy + dz*dz);
    };

    double spread = computeSpread(filtered);
    if (spread < 5.0) {
        qDebug() << "Cluster rejected: tool not moved enough, spread=" << spread;
        SPDLOG_INFO("Cluster rejected: tool not moved enough");
        filtered.clear();
    }


//    if(m_anatomy == "Femur"){


//    // ---- bounds filtering (at the very end) ----
//    if (!filtered.empty()) {
//        double bounds[6];
//        clippedActorf->GetBounds(bounds);  // your clipped femur actor

//        std::vector<std::array<double, 3>> inBounds;
//        for (auto& p : filtered) {
//            if (p[0] >= bounds[0] && p[0] <= bounds[1] &&
//                p[1] >= bounds[2] && p[1] <= bounds[3] &&
//                p[2] >= bounds[4] && p[2] <= bounds[5]) {
//                inBounds.push_back(p);
//            }
//        }

//        if (inBounds.size() != filtered.size()) {
//            qDebug() << "Filtered " << (filtered.size() - inBounds.size())
//                     << " points outside femur bounds";
//        }

//        filtered.swap(inBounds);  // replace with in-bounds points only
//    }
//    }else{

//        // ---- bounds filtering (at the very end) ----
//        if (!filtered.empty()) {
//            double bounds[6];
//            clippedActort->GetBounds(bounds);  // your clipped femur actor

//            std::vector<std::array<double, 3>> inBounds;
//            for (auto& p : filtered) {
//                if (p[0] >= bounds[0] && p[0] <= bounds[1] &&
//                    p[1] >= bounds[2] && p[1] <= bounds[3] &&
//                    p[2] >= bounds[4] && p[2] <= bounds[5]) {
//                    inBounds.push_back(p);
//                }
//            }

//            if (inBounds.size() != filtered.size()) {
//                qDebug() << "Filtered " << (filtered.size() - inBounds.size())
//                         << " points outside femur bounds";
//            }

//            filtered.swap(inBounds);  // replace with in-bounds points only
//        }

//    }

//    // ---- SECOND-LEVEL DBSCAN inside filtered to split subclusters (tight eps) ----
//    if (filtered.empty()) return filtered;

//    const double eps2 = eps * 0.5;                  // tighter neighbourhood to separate streaks
//    const int minPts2 = std::max(3, minPts / 2);    // smaller minPts for subclusters

//    int m = (int)filtered.size();
//    std::vector<int> subLabels(m, -1); // -1 unvisited, -2 noise
//    int subId = 0;

//    auto distFiltered = [&](int i, int j) {
//        double dx = filtered[i][0] - filtered[j][0];
//        double dy = filtered[i][1] - filtered[j][1];
//        double dz = filtered[i][2] - filtered[j][2];
//        return std::sqrt(dx*dx + dy*dy + dz*dz);
//    };

//    // --- run DBSCAN on filtered again ---
//    for (int i = 0; i < m; ++i) {
//        if (subLabels[i] != -1) continue;
//        std::vector<int> neighbors;
//        for (int j = 0; j < m; ++j) {
//            if (distFiltered(i, j) < eps2)
//                neighbors.push_back(j);
//        }
//        if ((int)neighbors.size() < minPts2) {
//            subLabels[i] = -2;
//            continue;
//        }
//        std::queue<int> q;
//        for (int idx : neighbors) q.push(idx);
//        while (!q.empty()) {
//            int p = q.front(); q.pop();
//            if (subLabels[p] == -2) subLabels[p] = subId;
//            if (subLabels[p] != -1) continue;
//            subLabels[p] = subId;
//            std::vector<int> newNeighbors;
//            for (int j = 0; j < m; ++j) {
//                if (distFiltered(p, j) < eps2)
//                    newNeighbors.push_back(j);
//            }
//            if ((int)newNeighbors.size() >= minPts2) {
//                for (int idx : newNeighbors) q.push(idx);
//            }
//        }
//        subId++;
//    }

//    // collect subclusters
//    std::unordered_map<int, std::vector<int>> subClusters;
//    for (int i = 0; i < m; ++i) {
//        if (subLabels[i] >= 0) subClusters[subLabels[i]].push_back(i);
//    }

//    // ---- detect and remove only dangling elongated subclusters ----
//    const double elongation_thresh = 15.0;   // λmax/λmid must be very high
//    const size_t min_abs_size_keep = 15;     // absolute size safeguard
//    const double rel_size_fraction = 0.20;   // relative safeguard

//    // find largest subcluster id (main dense patch)
//    int largestId = -1;
//    size_t largestSz = 0;
//    for (auto &kv : subClusters) {
//        if (kv.second.size() > largestSz) {
//            largestSz = kv.second.size();
//            largestId = kv.first;
//        }
//    }

//    // helper: min distance between two sets of points
//    auto computeMinDist = [&](const std::vector<int> &a, const std::vector<int> &b) {
//        double minD = 1e9;
//        for (int i : a) {
//            for (int j : b) {
//                double dx = filtered[i][0] - filtered[j][0];
//                double dy = filtered[i][1] - filtered[j][1];
//                double dz = filtered[i][2] - filtered[j][2];
//                double d2 = dx*dx + dy*dy + dz*dz;
//                if (d2 < minD) minD = d2;
//            }
//        }
//        return std::sqrt(minD);
//    };

//    std::unordered_set<int> removeSubIds;
//    for (auto &kv : subClusters) {
//        const int id = kv.first;
//        const std::vector<int> &idxs = kv.second;
//        size_t sz = idxs.size();

//        if (id == largestId) continue; // keep main cluster
//        if (sz < 3) { removeSubIds.insert(id); continue; }

//        // PCA
//        Eigen::MatrixXd mat((int)sz, 3);
//        for (int r = 0; r < (int)sz; ++r) {
//            mat(r,0) = filtered[idxs[r]][0];
//            mat(r,1) = filtered[idxs[r]][1];
//            mat(r,2) = filtered[idxs[r]][2];
//        }
//        Eigen::Vector3d mean = mat.colwise().mean();
//        Eigen::MatrixXd centered = mat.rowwise() - mean.transpose();
//        Eigen::Matrix3d cov = (centered.adjoint() * centered) / double(sz - 1);
//        Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> solver(cov);
//        Eigen::Vector3d evals = solver.eigenvalues();
//        double lmax = evals(2), lmid = evals(1);
//        double elongation = lmax / (lmid + 1e-12);

//        // distance from main cluster
//        double distToMain = computeMinDist(idxs, subClusters[largestId]);

//        // thresholds
//        size_t rel_thresh = std::max<size_t>(min_abs_size_keep,
//                                             (size_t)std::ceil(rel_size_fraction * m));
//        double dist_thresh = eps * 1.5; // require clear gap

//        if (elongation > elongation_thresh && sz <= rel_thresh && distToMain > dist_thresh) {
//            SPDLOG_INFO("Removing dangling subcluster id={} size={} elong={} distToMain={}",
//                        id, (int)sz, elongation, distToMain);
//            removeSubIds.insert(id);
//        }
//    }

//    // Build cleaned list
//    std::vector<std::array<double, 3>> cleaned;
//    cleaned.reserve(m);
//    for (int i = 0; i < m; ++i) {
//        int lbl = subLabels[i];
//        if (lbl >= 0) {
//            if (removeSubIds.find(lbl) == removeSubIds.end()) {
//                cleaned.push_back(filtered[i]);
//            }
//        }
//    }

//    // Safety: require at least 70% retained
//    if ((int)cleaned.size() < (int)std::ceil(0.7 * (double)m)) {
//        SPDLOG_INFO("Cleaning removed too many points (kept {} / {}), reverting to original cluster",
//                    (int)cleaned.size(), (int)m);
//        return filtered;
//    }

//    SPDLOG_INFO("clusterFilter: original_best_size={} cleaned_size={}", (int)m, (int)cleaned.size());
//    return cleaned;

    return filtered;

}

void RegImplImageless::delunay3D(vtkPoints* PatchPts)
{

    SPDLOG_INFO("delunay3D ");
    qDebug() << " delumar " << PatchPts->GetNumberOfPoints();

    vtkSmartPointer<vtkPolyData> pointsPoly =vtkSmartPointer<vtkPolyData>::New();
    pointsPoly->SetPoints(PatchPts);
    auto verts = vtkSmartPointer<vtkCellArray>::New();
    for (vtkIdType i = 0; i < PatchPts->GetNumberOfPoints(); ++i) {
        verts->InsertNextCell(1, &i);
    }
    pointsPoly->SetVerts(verts);
    pointsPoly->Modified();


    auto outlierRemoval = vtkSmartPointer<vtkRadiusOutlierRemoval>::New();
    outlierRemoval->SetInputData(pointsPoly);
    outlierRemoval->SetRadius(5.0);         // adjust based on your data scale
    outlierRemoval->SetNumberOfNeighbors(5); // minimum neighbors required
    outlierRemoval->Update();

    vtkSmartPointer<vtkPCANormalEstimation> normalEstimation = vtkSmartPointer<vtkPCANormalEstimation>::New();
    normalEstimation->SetInputData(outlierRemoval->GetOutput());
    normalEstimation->SetSampleSize(20);
    normalEstimation->SetNormalOrientationToGraphTraversal();
    normalEstimation->Update();

    vtkSmartPointer<vtkDelaunay3D> del3d = vtkSmartPointer<vtkDelaunay3D>::New();
    del3d->SetInputData(normalEstimation->GetOutput());
    del3d->SetAlpha(6.5); //or 7 giving better output
    del3d->SetTolerance(0.01);
    del3d->SetBoundingTriangulation(false);
    del3d->Update();

    vtkSmartPointer<vtkGeometryFilter> geomFilter = vtkSmartPointer<vtkGeometryFilter>::New();
    geomFilter->SetInputConnection(del3d->GetOutputPort());
    geomFilter->Update();

    vtkSmartPointer<vtkTriangleFilter> triangleFilter = vtkSmartPointer<vtkTriangleFilter>::New();
    triangleFilter->SetInputConnection(geomFilter->GetOutputPort());
    triangleFilter->Update();

    vtkSmartPointer<vtkPolyData> finalMesh = triangleFilter->GetOutput();

    if (m_anatomy == "Femur") {
        //        appendPatchFemur->AddInputData(finalMesh);
        //        appendPatchFemur->Update();


        //        if(m_landmarkIndex == F_SURF_REG_1)
        //        femurGeneratedPatches_ld.push_back(finalMesh);
        //        if(m_landmarkIndex == F_SURF_REG_2)
        //            femurGeneratedPatches_ld.push_back(finalMesh);
        //        if(m_landmarkIndex== F_SURF_REG_3)
        //            femurGeneratedPatches_mp.push_back(finalMesh);
        //        if(m_landmarkIndex== F_SURF_REG_4)
        //            femurGeneratedPatches_lp.push_back(finalMesh);
        //        if(m_landmarkIndex== F_SURF_REG_5)
        //            femurGeneratedPatches_ac.push_back(finalMesh);



        if (m_landmarkIndex >= F_SURF_REG_1 && m_landmarkIndex <= F_SURF_REG_5) {
            // Deep copy the mesh to ensure separate memory
            vtkSmartPointer<vtkPolyData> newMesh = vtkSmartPointer<vtkPolyData>::New();
            newMesh->DeepCopy(finalMesh);

            // Overwrite or insert mesh for the given landmark index
            m_landmarkMeshesFem[m_landmarkIndex] = newMesh;

            qDebug() << "Updated mesh for landmark index:" << m_landmarkIndex;
        }


        appendPatchFemur->RemoveAllInputs();

        for (int i = F_SURF_REG_1; i <= F_SURF_REG_5; ++i) {
            if (m_landmarkMeshesFem.find(i) != m_landmarkMeshesFem.end()) {
                vtkSmartPointer<vtkPolyData> storedMesh = m_landmarkMeshesFem[i];
                appendPatchFemur->AddInputData(storedMesh);
            }
        }

        appendPatchFemur->Update();
        emit signalPatchPolydata(m_anatomy, appendPatchFemur->GetOutput());

    } else {
        //        appendPatchTibia->AddInputData(finalMesh);
        //        appendPatchTibia->Update();


        //        if(m_landmarkIndex == T_SURF_REG_1)
        //            tibiaGeneratedPatches_mp.push_back(finalMesh);
        //        if(m_landmarkIndex == T_SURF_REG_2)
        //            tibiaGeneratedPatches_lp.push_back(finalMesh);
        //        if(m_landmarkIndex== T_SURF_REG_3)
        //            tibiaGeneratedPatches_tr.push_back(finalMesh);



        if (m_landmarkIndex >= T_SURF_REG_1 && m_landmarkIndex <= T_SURF_REG_3) {
            // Deep copy the mesh to ensure separate memory
            vtkSmartPointer<vtkPolyData> newMesh = vtkSmartPointer<vtkPolyData>::New();
            newMesh->DeepCopy(finalMesh);

            // Overwrite or insert mesh for the given landmark index
            m_landmarkMeshesTib[m_landmarkIndex] = newMesh;

            qDebug() << "Updated mesh for landmark index:" << m_landmarkIndex;
        }


        appendPatchTibia->RemoveAllInputs();

        for (int i = T_SURF_REG_1; i <= T_SURF_REG_3; ++i) {
            if (m_landmarkMeshesTib.find(i) != m_landmarkMeshesTib.end()) {
                vtkSmartPointer<vtkPolyData> storedMesh = m_landmarkMeshesTib[i];
                appendPatchTibia->AddInputData(storedMesh);
            }
        }

        appendPatchTibia->Update();

        emit signalPatchPolydata(m_anatomy, appendPatchTibia->GetOutput());
    }

}




void RegImplImageless::slotRefSpaceCoords_Femur(Eigen::Vector4d pt)
{

    SPDLOG_INFO("slotRefSpaceCoords_Femur");
    qDebug()<< "img less slotRefSpaceCoords_Femur pt -----------------------------"<<pt[0]<<pt[1]<<pt[2]<<" landmark id "<<m_landmarkIndex;
    Eigen::Vector4d transformedHomogenousPoint = eigenMatFem * pt;

    Eigen::Vector3d transformedPointToolLoc(
                transformedHomogenousPoint.x() / transformedHomogenousPoint.w(),
                transformedHomogenousPoint.y() / transformedHomogenousPoint.w(),
                transformedHomogenousPoint.z() / transformedHomogenousPoint.w());

    double m_refCoordPt[3];
    m_refCoordPt[0] = transformedPointToolLoc.x();
    m_refCoordPt[1] = transformedPointToolLoc.y();
    m_refCoordPt[2] = transformedPointToolLoc.z();

    double capturedPt[3] = {pt[0], pt[1], pt[2]};

    if (m_landmarkIndex <= F_ANT_CORTEX) {
        qDebug()<<" this ";
        m_objBoneScaling->writeWorldCoordinatesToStruct(capturedPt, m_landmarkIndex, m_regUiLandmarkName, m_anatomy);
        emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, true);
    }

    isRe_regDoneFem = true;
    gifContainer->hide();
    movie->stop();
}

void RegImplImageless::slotRefSpaceCoords_Tibia(Eigen::Vector4d pt)
{
    SPDLOG_INFO("slotRefSpaceCoords_Tibia");
    qDebug()<<" img less slotRefSpaceCoords_Tibia:: m_landmarkIndex "<<m_landmarkIndex;
    Eigen::Vector4d transformedHomogenousPoint_t = eigenMatTib * pt;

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

    if (m_landmarkIndex <= T_PCL) {
        m_objBoneScaling->writeWorldCoordinatesToStruct(capturedPt, m_landmarkIndex, m_regUiLandmarkName, m_anatomy);
        emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, true);
    }
    isRe_regDoneTib = true;
    gifContainer->hide();
    movie->stop();
}



void RegImplImageless::landmarkpointsslot(QHash<int, AnatomyData> landmarkData)
{
    SPDLOG_INFO("landmarkpointsslot");
    annotationlandmarkPoints.clear();
    annotationlandmarkPoints= landmarkData;

    //    qDebug()<<"inside landmarkpointsslot";
    for (auto it = annotationlandmarkPoints.begin(); it != annotationlandmarkPoints.end(); ++it)
    {
        landmarkannoatateddata =it.value();  // Return the AnatomyData if boneName matches
    }
}

void RegImplImageless::configValues(const QStringList &values)
{
    //    qDebug() << "Received configuration values:" << values;
    SPDLOG_INFO("configValues");
    QStringList keys = { "windowWidth", "windowLevel","sr", "point1OP", "point2OP" , "point3OP"," point4OP","point5OP", "point6OP", "point7OP" , "point8OP",
                         "point1CT "," point2CT" ,"point3CT"," point4CT", "point5CT","point6CT","point7CT" };
    for (int i = 0; i < values.size() && i < keys.size(); ++i) {
        valueMap.insert(keys[i], values[i]);
    }
}

void RegImplImageless::slotHipCenterDone( QList<double> hipcenter)
{
    SPDLOG_INFO("slotHipCenterDone");
    qDebug()<<" hip done ----- here ---- ";

    emit signalRegInstruction(1, m_landmarkIndex, m_anatomy, true);
    isRe_regDoneFem = true;
    gifContainer->hide();
    movie->stop();
}

void RegImplImageless::slotSHowHideAxes()
{
    axes->SetVisibility(!(axes->GetVisibility()));
}


QString RegImplImageless::isAllThumbailsDone(std::vector<int> vecotr)
{
    SPDLOG_INFO("isAllThumbailsDone");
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



void RegImplImageless::showMarkers()
{
    qDebug()<<" to show markers on right window";
}


void RegImplImageless::onRegistrationClicked()
{
    SPDLOG_INFO("onRegistrationClicked imageless");
    qDebug()<<" reg img less ";

    qDebug() << "the type of knee selected by aamir is : " << type_knee;

    QString currentUrl = QString("http://%1:%2/GetCameraData")
            .arg(serverIP)
            .arg(serverPort);

    m_regUiLandmarkName = LandmarkNames[m_landmarkIndex];

    emit signalCurrentURL(currentUrl, m_anatomy, m_landmarkIndex);
    emit signalRegVals(m_landmarkIndex, m_anatomy, m_regUiLandmarkName);

    m_REGSurfaceActorTibia->SetVisibility(false);
    m_REGSurfaceActorFemur->SetVisibility(false);
    m_pvtkRenderer->RemoveActor(surfaceActorF);
    m_pvtkRenderer->RemoveActor(surfaceActorT);


    int value = m_landmarkIndex;

    if(m_anatomy == "Femur")
    {

        if (m_surfaceGlyphActor_MedialDistal)
            m_surfaceGlyphActor_MedialDistal->SetVisibility(true);

        if (m_surfaceGlyphActor_LateralDistal)
            m_surfaceGlyphActor_LateralDistal->SetVisibility(true);

        if (m_surfaceGlyphActor_MedialPos)
            m_surfaceGlyphActor_MedialPos->SetVisibility(true);

        if (m_surfaceGlyphActor_LateralPos)
            m_surfaceGlyphActor_LateralPos->SetVisibility(true);

        if (m_surfaceGlyphActor_AntCortex)
            m_surfaceGlyphActor_AntCortex->SetVisibility(true);

        if (m_surfaceGlyphActor_MedialPlat)
            m_surfaceGlyphActor_MedialPlat->SetVisibility(false);

        if (m_surfaceGlyphActor_LateralPlat)
            m_surfaceGlyphActor_LateralPlat->SetVisibility(false);

        if (m_surfaceGlyphActor_Tuberosity)
            m_surfaceGlyphActor_Tuberosity->SetVisibility(false);


        SPDLOG_INFO("onRegistrationClicked Femur");
        if (value == F_HIPCENTER)
        {
            SPDLOG_INFO("onRegistrationClicked hip center");
            emit signalHipSelected_imless(1);
            emit boneipacitybtn(0);

            emit signalhidedelete();
            qDebug() << "Index is 1: hip center.";
            stack->setCurrentIndex(2);

            errorTextLabel->setVisible(true);
            errorTextLabel->setText("Error: ");

            QString path = m_qstrFemImgPath  + QString::number(m_landmarkIndex) + ".png";
            qDebug()<<"image"<<path;
            displayImage(path);

            insertSortedUnique(m_ptIndexVecFemur, m_landmarkIndex);

            if(isRe_regDoneFem){
                appendPatchFemur->RemoveAllInputs();
                appendPatchFemur->Update();

                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialDistal);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralDistal);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPos);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPos);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_AntCortex);
            }
        }

        else if (value > F_HIPCENTER && value <= F_WHITESIDE_LINE)
        {

            SPDLOG_INFO("onRegistrationClicked hip thumbnail between 2 and 8");

            insertSortedUnique(m_ptIndexVecFemur, m_landmarkIndex);

            for (auto actor : m_surfPtActorsF)
                m_pvtkRenderer->RemoveActor(actor);
            for (auto actor : m_surfPtActorsT)
                m_pvtkRenderer->RemoveActor(actor);

            emit signalHipSelected_imless(0);
            emit boneipacitybtn(0);

            emit signalhidedelete();
            stack->setCurrentIndex(2);

            errorTextLabel->setVisible(false);

            QString path = m_qstrFemImgPath  + QString::number(m_landmarkIndex) + ".png";
            qDebug()<<"image"<<path;
            displayImage(path);

            if(isRe_regDoneFem)
            {
                appendPatchFemur->RemoveAllInputs();
                appendPatchFemur->Update();

                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialDistal);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralDistal);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPos);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPos);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_AntCortex);
            }
        }


        else if (value == F_SURF_REG_1)
        {
            SPDLOG_INFO("onRegistrationClicked hip thumbnail 9");

            stack->setCurrentIndex(1);

            missingCheck();
            if(missing_check){
                return;
            }

            errorTextLabel->setVisible(false);


            for (size_t i = 0; i < sphereActors_T.size(); ++i) {
                if (sphereActors_T[i]) {
                    m_pvtkRenderer->RemoveActor(sphereActors_T[i]);
                }
            }

            for (size_t i = 0; i < axisActors_T.size(); ++i) {
                if (axisActors_T[i]) {
                    m_pvtkRenderer->RemoveActor(axisActors_T[i]);
                }
            }

            for (auto& actor : sphereActors_F) {
                if (actor) {
                    m_pvtkRenderer->RemoveActor(actor);
                }
            }

            for (auto& actor : axisActors_F) {
                if (actor) {
                    m_pvtkRenderer->RemoveActor(actor);
                }
            }
            sphereActors_F.clear();




            m_surfaceLabel->show();
            m_surfaceLabel->setText(getLandmarkLabelText());

            qDebug() << "Index is 9: surface.";
            stack->setCurrentIndex(1);
            emit signalHipSelected_imless(1);
            emit boneipacitybtn(1);
            emit signalshowdelete();

            if(isRe_regDoneFem){
                qDebug()<<" re-registration ";

                for (size_t i = 0; i < sphereActors_T.size(); ++i) {
                    if (sphereActors_T[i]) {
                        m_pvtkRenderer->RemoveActor(sphereActors_T[i]);
                    }
                }

                for (size_t i = 0; i < axisActors_T.size(); ++i) {
                    if (axisActors_T[i]) {
                        m_pvtkRenderer->RemoveActor(axisActors_T[i]);
                    }
                }

                for (auto& actor : sphereActors_F) {
                    if (actor) {
                        m_pvtkRenderer->RemoveActor(actor);
                    }
                }
                sphereActors_F.clear();

                if (m_pvtkRenderer->HasViewProp(clippedActort))
                {
                    m_pvtkRenderer->RemoveActor(clippedActort);
                }

                if (m_pvtkRenderer->HasViewProp(clippedActorf))
                {
                    m_pvtkRenderer->RemoveActor(clippedActorf);
                }

                regtransfromedpts->Reset();

                QString dirPath = QDir::currentPath() + "/BoneGenExe/dir/Patient_parameters_Femur.csv";
                writePointsToCSV(m_objBoneScaling->worldlandmarkPointsFemur_imgless_init, dirPath, type_knee, Gender);



                loadingDialog->show();

                QEventLoop loop;
                connect(m_objBoneSynthesisThread->m_objBoneSynthesis, &BoneSynthesis::finishedFem, &loop, &QEventLoop::quit);

                QString outputFolder = QDir::currentPath() + "/BoneGenExe/dir/output/";

                deleteFiles(outputFolder, "Femur");

                emit signalRunMatlabExe(m_anatomy); // Starts thread

                loop.exec(); // Waits here until finishedSignal is emitted

                boneGenExefail =  bonegenerationoutputcheck(outputFolder, "Femur");
                if (boneGenExefail)
                {
                    emit signalMissingElementSelection("Femur", {"1"});
                    return;
                }

                //m_direc_femur = QDir::currentPath() + "/BoneGenExe/dir/output/Femur DistalBone.stl";
                m_direc_femur = outputFolder + "Femur DistalBone.stl";

                saveLandmarksToFile(m_objBoneScaling->worldlandmarkPointsFemur_imgless_init, "landmark0_init.txt");

                ConvertCordinateSys();

                saveLandmarksToFile(m_objBoneScaling->worldlandmarkPointsFemur_imgless, "landmarks1_coordsys.txt");

                for (const WorldLandmarkPoint &landmark : m_objBoneScaling->worldlandmarkPointsFemur_imgless) {
                    auto pt =landmark.coordinates;
                    regtransfromedpts->InsertNextPoint(pt[0],pt[1],pt[2]);
                }

                switchData_f();

                saveSTL(m_anatomy, femurdata);

                emit signalPolydata(m_anatomy, femurdata);
                isRe_regDoneFem = false;
            }

            gifContainer->show();
            movie->start();

            m_REGSurfaceMapperfem->SetInputData(femurdata);
            m_REGSurfaceMapperfem->SetScalarVisibility(false);
            m_REGSurfaceMapperfem->Update();

            m_REGSurfaceActorFemur->SetMapper(m_REGSurfaceMapperfem);
            // m_REGSurfaceActorFemur->GetProperty()->SetOpacity(0.5);
            m_REGSurfaceActorFemur->GetProperty()->SetOpacity(transStatus_f ? 0.5 : 1.0);

            m_REGSurfaceActorFemur->SetVisibility(true);

            m_stlActorTool->SetVisibility(true);

            insertSortedUnique(m_landmarkindexVecFemur, m_landmarkIndex-9);

            clipBone(femurdata, value-2, m_anatomy); //after index change -1


            addSphereAxis();
            setFemurCamera_Surface(value);
            emit transformedlandmark_transfer(m_objBoneScaling->worldlandmarkPointsFemur_imgless);

            qDebug() << "Printing all femur init landmarks:";

            for (int i = 0; i < m_objBoneScaling->worldlandmarkPointsFemur_imgless_init.size(); ++i) {
                const auto& lm = m_objBoneScaling->worldlandmarkPointsFemur_imgless_init[i];
                qDebug() << "Index:" << i
                         << "Name:" << lm.landmarkName
                         << "ThumbnailID:" << lm.thumbnailID
                         << "Coordinates:" << lm.coordinates[0]
                         << lm.coordinates[1]
                         << lm.coordinates[2];
            }

        }
        else if (value > F_SURF_REG_1 )
        {

            gifContainer->show();
            movie->start();

            stack->setCurrentIndex(1);

            missingCheck();
            if(missing_check){
                return;
            }

            errorTextLabel->setVisible(false);


            for (size_t i = 0; i < sphereActors_T.size(); ++i) {
                if (sphereActors_T[i]) {
                    m_pvtkRenderer->RemoveActor(sphereActors_T[i]);
                }
            }

            for (size_t i = 0; i < axisActors_T.size(); ++i) {
                if (axisActors_T[i]) {
                    m_pvtkRenderer->RemoveActor(axisActors_T[i]);
                }
            }

            for (auto& actor : sphereActors_F) {
                if (actor) {
                    m_pvtkRenderer->RemoveActor(actor);
                }
            }

            for (auto& actor : axisActors_F) {
                if (actor) {
                    m_pvtkRenderer->RemoveActor(actor);
                }
            }
            sphereActors_F.clear();





            stack->setCurrentIndex(1);

            if(m_pvtkRenderer->HasViewProp(AxislineActor)){
                m_pvtkRenderer->RemoveActor(AxislineActor);
            }
            SPDLOG_INFO("onRegistrationClicked point thumbnail >9");
            m_surfaceLabel->setText(getLandmarkLabelText());

            emit signalshowdelete();
            emit signalHipSelected_imless(1);
            emit boneipacitybtn(1);

            qDebug()<<"on Registration click 10";

            m_REGSurfaceActorFemur->SetVisibility(true);
            m_stlActorTool->SetVisibility(true);


            insertSortedUnique(m_landmarkindexVecFemur, m_landmarkIndex-10);

            clipBone(femurdata, value-2, m_anatomy); // clipping part
            addSphereAxis();

            setFemurCamera_Surface(value);


        }

    }

    else  if(m_anatomy == "Tibia")
    {
        errorTextLabel->setVisible(false);

        if (m_surfaceGlyphActor_MedialDistal)
            m_surfaceGlyphActor_MedialDistal->SetVisibility(false);

        if (m_surfaceGlyphActor_LateralDistal)
            m_surfaceGlyphActor_LateralDistal->SetVisibility(false);

        if (m_surfaceGlyphActor_MedialPos)
            m_surfaceGlyphActor_MedialPos->SetVisibility(false);

        if (m_surfaceGlyphActor_LateralPos)
            m_surfaceGlyphActor_LateralPos->SetVisibility(false);

        if (m_surfaceGlyphActor_AntCortex)
            m_surfaceGlyphActor_AntCortex->SetVisibility(false);

        if (m_surfaceGlyphActor_MedialPlat)
            m_surfaceGlyphActor_MedialPlat->SetVisibility(true);

        if (m_surfaceGlyphActor_LateralPlat)
            m_surfaceGlyphActor_LateralPlat->SetVisibility(true);

        if (m_surfaceGlyphActor_Tuberosity)
            m_surfaceGlyphActor_Tuberosity->SetVisibility(true);


        SPDLOG_INFO("onRegistrationClicked Tibia");
        if (value >= T_KNEECENTER && value <= T_AP_AXIS)
        {

            SPDLOG_INFO("onRegistrationClicked Tibia thumbnail  b/w 1 and 8");

            insertSortedUnique(m_ptIndexVecTibia, m_landmarkIndex);

            emit signalHipSelected_imless(0);
            emit boneipacitybtn(0);

            emit signalhidedelete();

            stack->setCurrentIndex(2);

            qDebug() << "testing imageless value" << value;

            QString path = m_qstrTibImgPath  + QString::number(m_landmarkIndex) + ".png";
            qDebug()<<"image"<<path;
            displayImage(path);

            if(isRe_regDoneTib)
            {
                appendPatchTibia->RemoveAllInputs();
                appendPatchTibia->Update();

                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_MedialPlat);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_LateralPlat);
                m_pvtkRenderer->RemoveActor(m_surfaceGlyphActor_Tuberosity);
            }

        }

        else if (value == T_SURF_REG_1)
        {
            SPDLOG_INFO("onRegistrationClicked Tibia thumbnail =8");

            stack->setCurrentIndex(1);

            missingCheck();
            if(missing_check){
                return;
            }

            for (size_t i = 0; i < sphereActors_F.size(); ++i) {
                if (sphereActors_F[i]) {
                    m_pvtkRenderer->RemoveActor(sphereActors_F[i]);
                }
            }

            for (size_t i = 0; i < axisActors_F.size(); ++i) {
                if (axisActors_F[i]) {
                    m_pvtkRenderer->RemoveActor(axisActors_F[i]);
                }
            }

            for (auto& actor : sphereActors_T) {
                if (actor) {
                    m_pvtkRenderer->RemoveActor(actor);
                }
            }

            for (auto& actor : axisActors_T) {
                if (actor) {
                    m_pvtkRenderer->RemoveActor(actor);
                }
            }
            sphereActors_T.clear();



            m_surfaceLabel->show();
            m_surfaceLabel->setText(getLandmarkLabelText());

            emit signalHipSelected_imless(1);
            emit boneipacitybtn(1);

            emit signalshowdelete();
            stack->setCurrentIndex(1);

            if(isRe_regDoneTib){

                qDebug()<<" generating fem ";

                for (size_t i = 0; i < sphereActors_F.size(); ++i) {
                    if (sphereActors_F[i]) {
                        m_pvtkRenderer->RemoveActor(sphereActors_F[i]);
                    }
                }

                for (size_t i = 0; i < axisActors_F.size(); ++i) {
                    if (axisActors_F[i]) {
                        m_pvtkRenderer->RemoveActor(axisActors_F[i]);
                    }
                }

                for (auto& actor : sphereActors_T) {
                    if (actor) {
                        m_pvtkRenderer->RemoveActor(actor);
                    }
                }
                sphereActors_T.clear();



                if (m_pvtkRenderer->HasViewProp(clippedActort)) {
                    m_pvtkRenderer->RemoveActor(clippedActort);
                }

                if (m_pvtkRenderer->HasViewProp(clippedActorf)) {
                    m_pvtkRenderer->RemoveActor(clippedActorf);
                }



                regtransfromedpts_tibia->Reset();

                QString dirPath = QDir::currentPath() + "/BoneGenExe/dir/Patient_parameters_Tibia.csv";
                writePointsToCSV(m_objBoneScaling->worldlandmarkPointsTibia_imgless_init, dirPath, type_knee, Gender);


                loadingDialog->show();

                QEventLoop loop;
                connect(m_objBoneSynthesisThread->m_objBoneSynthesis, &BoneSynthesis::finishedTib, &loop, &QEventLoop::quit);

                QString outputFolder = QDir::currentPath() + "/BoneGenExe/dir/output/";

                deleteFiles(outputFolder, "Tibia");

                emit signalRunMatlabExe(m_anatomy); // Starts thread

                loop.exec(); // Waits here until finishedSignal is emitted

                boneGenExefail =  bonegenerationoutputcheck(outputFolder, "Tibia");
                if (boneGenExefail)
                {
                    emit signalMissingElementSelection("Tibia", {"1"});
                    return;
                }


                //m_direc_tibia = QDir::currentPath() + "/BoneGenExe/dir/output/Tibia ProximalBone.stl";
                m_direc_tibia = outputFolder + "Tibia ProximalBone.stl";

                saveLandmarksToFile(m_objBoneScaling->worldlandmarkPointsTibia_imgless_init, "targetInitial_landmarksTib.txt");

                ConvertCordinateSys();

                saveLandmarksToFile(m_objBoneScaling->worldlandmarkPointsTibia_imgless, "targetTransformed_landmarksTib.txt");

                for (const WorldLandmarkPoint &landmark : m_objBoneScaling->worldlandmarkPointsTibia_imgless) {
                    auto pt =landmark.coordinates;
                    regtransfromedpts_tibia->InsertNextPoint(pt[0],pt[1],pt[2]);
                }

                switchData();

                saveSTL(m_anatomy, tibData);

                emit signalPolydata(m_anatomy, tibData);
                isRe_regDoneTib = false;
            }

            gifContainer->show();
            movie->start();

            m_REGSurfaceMappertib->SetInputData(tibData);
            m_REGSurfaceMappertib->SetScalarVisibility(false);
            m_REGSurfaceMappertib->Update();

            m_REGSurfaceActorTibia->SetMapper(m_REGSurfaceMappertib);
            //m_REGSurfaceActorTibia->GetProperty()->SetOpacity(0.5);
            m_REGSurfaceActorTibia->GetProperty()->SetOpacity(transStatus_t ? 0.5 : 1.0);
            m_REGSurfaceActorTibia->SetVisibility(true);
            //            m_REGSurfaceActorFemur->SetVisibility(true);

            m_stlActorTool->SetVisibility(true);

            insertSortedUnique(m_landmarkindexVecTibia, m_landmarkIndex-7);


            clipBone(tibData, value-1, m_anatomy); // clipping part

            addSphereAxis_Tibia();
            setTibiaCamera_Surface(value);
            emit transformedlandmark_transfer_tibia(m_objBoneScaling->worldlandmarkPointsTibia_imgless);

        }
        else if (value > T_SURF_REG_1) {
            SPDLOG_INFO("onRegistrationClicked Tibia thumbnail >8");

            gifContainer->show();
            movie->start();

            stack->setCurrentIndex(1);

            missingCheck();
            if(missing_check){
                return;
            }

            for (size_t i = 0; i < sphereActors_F.size(); ++i) {
                if (sphereActors_F[i]) {
                    m_pvtkRenderer->RemoveActor(sphereActors_F[i]);
                }
            }

            for (size_t i = 0; i < axisActors_F.size(); ++i) {
                if (axisActors_F[i]) {
                    m_pvtkRenderer->RemoveActor(axisActors_F[i]);
                }
            }

            for (auto& actor : sphereActors_T) {
                if (actor) {
                    m_pvtkRenderer->RemoveActor(actor);
                }
            }

            for (auto& actor : axisActors_T) {
                if (actor) {
                    m_pvtkRenderer->RemoveActor(actor);
                }
            }
            sphereActors_T.clear();



            stack->setCurrentIndex(1);

            m_surfaceLabel->show();
            m_surfaceLabel->setText(getLandmarkLabelText());



            if(m_pvtkRenderer->HasViewProp(AxislineActor)){
                m_pvtkRenderer->RemoveActor(AxislineActor);
            }

            emit signalHipSelected_imless(1);
            emit boneipacitybtn(1);
            emit signalshowdelete();

            qDebug()<<"on Registration click 8";

            m_REGSurfaceActorTibia->SetVisibility(true);
            m_stlActorTool->SetVisibility(true);

            insertSortedUnique(m_landmarkindexVecTibia, m_landmarkIndex-7);

            clipBone(tibData, value-1, m_anatomy); // clipping part
            addSphereAxis_Tibia();
            setTibiaCamera_Surface(value);

        }
    }
}

void RegImplImageless::clipBone(vtkPolyData *poly, int landmarkid, QString anatomy)
{
    SPDLOG_INFO("clipBone , {}", landmarkid);
    qDebug() << "clipping";

    double regPt[3];

    // Remove previously clipped actors if present
    if (m_pvtkRenderer->HasViewProp(clippedActort)) {
        m_pvtkRenderer->RemoveActor(clippedActort);
    }

    if (m_pvtkRenderer->HasViewProp(clippedActorf)) {
        m_pvtkRenderer->RemoveActor(clippedActorf);
    }

    if (m_anatomy == "Femur") {

        if (regtransfromedpts->GetNumberOfPoints() > 0) {
            if (landmarkid == 9) {
                regtransfromedpts->GetPoint(4, regPt);
            } else if (landmarkid == 10) {
                regtransfromedpts->GetPoint(5, regPt);
            } else if (landmarkid == 11) {
                regtransfromedpts->GetPoint(6, regPt);
            } else if (landmarkid == 12) {
                regtransfromedpts->GetPoint(7, regPt);
            } else if (landmarkid == 13) {
                regtransfromedpts->GetPoint(8, regPt);
            }
        }

        // Define bounding box sizes (used for ellipsoid radii)
        std::vector<std::array<double, 3>> bbSizeArray = {
            {40, 60, 20},   // fmr srf 1
            {40, 60, 20},   // fmr srf 2
            {40, 20, 40},   // fmr srf 3
            {40, 20, 40},   // fmr srf 4
            {40, 20, 40}    // fmr srf 5
        };

        // Setup ellipsoid (via vtkQuadric)
        vtkSmartPointer<vtkQuadric> quadric = vtkSmartPointer<vtkQuadric>::New();

        if (!m_landmarkindexVecFemur.empty()) {
            int index = m_landmarkindexVecFemur[0];  // Using first active index

            qDebug()<<" index in clipbone "<<index;

            double cx = regPt[0];
            double cy = regPt[1];
            double cz = regPt[2];

            // Radii for the ellipsoid (half the bounding box size)
            double rx = bbSizeArray[index][0] / 2.0;
            double ry = bbSizeArray[index][1] / 2.0;
            double rz = bbSizeArray[index][2] / 2.0;

            // Define ellipsoid equation using vtkQuadric
            quadric->SetCoefficients(
                        1.0 / (rx * rx),         // x^2
                        1.0 / (ry * ry),         // y^2
                        1.0 / (rz * rz),         // z^2
                        0.0,                     // xy
                        0.0,                     // yz
                        0.0,                     // xz
                        -2.0 * cx / (rx * rx),   // x
                        -2.0 * cy / (ry * ry),   // y
                        -2.0 * cz / (rz * rz),   // z
                        (cx * cx) / (rx * rx) + (cy * cy) / (ry * ry) + (cz * cz) / (rz * rz) - 1.0 // constant
                        );
        }

        // Clip using the ellipsoid function
        vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
        clipper->SetInputData(poly);               // poly is your femur model
        clipper->SetClipFunction(quadric);         // ellipsoid shape
        clipper->InsideOutOn();                    // keep inside of the ellipsoid
        clipper->Update();

        // Set up mapper and actor
        clippedMapperf->SetInputData(clipper->GetOutput());
        clippedActorf->SetMapper(clippedMapperf);
        clippedActorf->GetProperty()->SetColor(0.0, 1, 1);
        clippedActorf->GetProperty()->SetOpacity(0.5);
        clippedActorf->Modified();

        m_pvtkRenderer->AddActor(clippedActorf);
    }

    else { // Tibia

        SPDLOG_INFO("clipBone tibia , {}", landmarkid);
        qDebug() << "landmark id in tibia " << landmarkid;

        if (regtransfromedpts_tibia->GetNumberOfPoints() > 0) {
            if (landmarkid == 8) {
                regtransfromedpts_tibia->GetPoint(1, regPt);
            } else if (landmarkid == 9) {
                regtransfromedpts_tibia->GetPoint(2, regPt);
            } else if (landmarkid == 10) {
                regtransfromedpts_tibia->GetPoint(5, regPt);
            }
        }

        std::vector<std::array<double, 3>> bbSizeArray = {
            {35, 40, 32},   // tibia srf 1 - smaller
            {35, 40, 32},   // tibia srf 2 - smaller
            {40, 20, 40}    // tibia srf 3
        };

        if (!m_landmarkindexVecTibia.empty()) {
            int index = m_landmarkindexVecTibia[0]; // use first active index

            double cx = regPt[0];
            double cy = regPt[1];
            double cz = regPt[2];

            double rx = bbSizeArray[index][0] / 2.0;
            double ry = bbSizeArray[index][1] / 2.0;
            double rz = bbSizeArray[index][2] / 2.0;

            vtkSmartPointer<vtkQuadric> quadric = vtkSmartPointer<vtkQuadric>::New();

            quadric->SetCoefficients(
                        1.0 / (rx * rx),         // x^2
                        1.0 / (ry * ry),         // y^2
                        1.0 / (rz * rz),         // z^2
                        0.0,                     // xy
                        0.0,                     // yz
                        0.0,                     // xz
                        -2.0 * cx / (rx * rx),   // x
                        -2.0 * cy / (ry * ry),   // y
                        -2.0 * cz / (rz * rz),   // z
                        (cx * cx) / (rx * rx) + (cy * cy) / (ry * ry) + (cz * cz) / (rz * rz) - 1.0
                        );

            vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
            clipper->SetInputData(poly);
            clipper->SetClipFunction(quadric);
            clipper->InsideOutOn();
            clipper->Update();

            clippedMappert->SetInputData(clipper->GetOutput());
            clippedActort->SetMapper(clippedMappert);
            clippedActort->GetProperty()->SetColor(0.0, 1, 1);
            clippedActort->GetProperty()->SetOpacity(0.5);
            clippedActort->Modified();

            m_pvtkRenderer->AddActor(clippedActort);
        }
    }
}
//void RegImplImageless::setFemurCamera_Surface(int value)
//{
//    SPDLOG_INFO("setFemurCamera_Surface");

//    if (regtransfromedpts->GetNumberOfPoints() > 0) {
//        double kneecenter[3];
//        regtransfromedpts->GetPoint(1,kneecenter);

//        double medial_epi[3];
//        regtransfromedpts->GetPoint(2,medial_epi);

//        double lateral_epi[3];
//        regtransfromedpts->GetPoint(3,lateral_epi);

//        double medial_pos[3];
//        regtransfromedpts->GetPoint(6,medial_pos);

//        double lateral_pos[3];
//        regtransfromedpts->GetPoint(7,lateral_pos);

//        vtkSmartPointer<vtkCamera> camera = m_pvtkRenderer->GetActiveCamera();
//        m_pvtkRenderer->ResetCamera();

//        double focalPoint[3] = {
//            kneecenter[0],
//            kneecenter[1],
//            kneecenter[2]
//        };

//        double epicondyleAxis[3] = {
//            lateral_epi[0] - medial_epi[0],
//            lateral_epi[1] - medial_epi[1],
//            lateral_epi[2] - medial_epi[2]
//        };
//        vtkMath::Normalize(epicondyleAxis);

//        double viewUpTemp[3] = {0, 1, 0};

//        double anteriorDirection[3] = {
//            -(viewUpTemp[1] * epicondyleAxis[2] - viewUpTemp[2] * epicondyleAxis[1]),
//            -(viewUpTemp[2] * epicondyleAxis[0] - viewUpTemp[0] * epicondyleAxis[2]),
//            -(viewUpTemp[0] * epicondyleAxis[1] - viewUpTemp[1] * epicondyleAxis[0])
//        };
//        vtkMath::Normalize(anteriorDirection);

//        double cameraDistance = 150.0;

//        double cameraPosition[3] = {
//            focalPoint[0] + cameraDistance * anteriorDirection[0],
//            focalPoint[1] + cameraDistance * anteriorDirection[1],
//            focalPoint[2] + cameraDistance * anteriorDirection[2]
//        };

//        double posteriorCondyleMidPoint[3] = {
//            (medial_pos[0] + lateral_pos[0]) / 2.0,
//            (medial_pos[1] + lateral_pos[1]) / 2.0,
//            (medial_pos[2] + lateral_pos[2]) / 2.0
//        };

//        double viewUpVector[3] = {
//            posteriorCondyleMidPoint[0] - focalPoint[0],
//            posteriorCondyleMidPoint[1] - focalPoint[1],
//            posteriorCondyleMidPoint[2] - focalPoint[2]
//        };
//        vtkMath::Normalize(viewUpVector);

//        camera->SetViewUp(-viewUpVector[0], -viewUpVector[1], -viewUpVector[2]);
//        camera->SetPosition(cameraPosition);
//        camera->SetFocalPoint(focalPoint);
//        camera->SetViewAngle(70);
//        camera->SetClippingRange(0.1, 2000.0);

//        if (value == 11 || value == 12){
//            camera->Elevation(-72);
//        }
//    }

//}

//void RegImplImageless::setTibiaCamera_Surface(int value)
//{
//    SPDLOG_INFO("setTibiaCamera_Surface");
//    if (regtransfromedpts_tibia->GetNumberOfPoints() > 0) {
//        double tibial_center[3];
//        regtransfromedpts_tibia->GetPoint(0,tibial_center);

//        double medial_mall[3];
//        regtransfromedpts_tibia->GetPoint(1,medial_mall);

//        double lateral_mall[3];
//        regtransfromedpts_tibia->GetPoint(2,lateral_mall);

//        double medial_plat[3];
//        regtransfromedpts_tibia->GetPoint(3,medial_plat);

//        double lateral_plat[3];
//        regtransfromedpts_tibia->GetPoint(4,lateral_plat);

//        vtkSmartPointer<vtkCamera> camera = m_pvtkRenderer->GetActiveCamera();
//        m_pvtkRenderer->ResetCamera();

//        double focalPoint[3] = {
//            tibial_center[0],
//            tibial_center[1],
//            tibial_center[2]
//        };

//        double tibialAxis[3] = {
//            medial_plat[0] - lateral_plat[0],
//            medial_plat[1] - lateral_plat[1],
//            medial_plat[2] - lateral_plat[2]
//        };

//        double norm = sqrt(tibialAxis[0]*tibialAxis[0] + tibialAxis[1]*tibialAxis[1] + tibialAxis[2]*tibialAxis[2]);
//        tibialAxis[0] /= norm;
//        tibialAxis[1] /= norm;
//        tibialAxis[2] /= norm;

//        double viewUp[3] = {0, 1, 0};

//        double anteriorDirection[3] = {
//            -(viewUp[1]*tibialAxis[2] - viewUp[2]*tibialAxis[1]),
//            -(viewUp[2]*tibialAxis[0] - viewUp[0]*tibialAxis[2]),
//            -(viewUp[0]*tibialAxis[1] - viewUp[1]*tibialAxis[0])
//        };

//        norm = sqrt(anteriorDirection[0]*anteriorDirection[0] + anteriorDirection[1]*anteriorDirection[1] + anteriorDirection[2]*anteriorDirection[2]);
//        anteriorDirection[0] /= norm;
//        anteriorDirection[1] /= norm;
//        anteriorDirection[2] /= norm;

//        double cameraDistance = 150.0;
//        double cameraPosition[3] = {
//            focalPoint[0] + cameraDistance * anteriorDirection[0],
//            focalPoint[1] + cameraDistance * anteriorDirection[1],
//            focalPoint[2] + cameraDistance * anteriorDirection[2]
//        };

//        double viewUpVector[3] = {
//            lateral_mall[0] - focalPoint[0],
//            lateral_mall[1] - focalPoint[1],
//            lateral_mall[2] - focalPoint[2]
//        };

//        norm = sqrt(viewUpVector[0]*viewUpVector[0] + viewUpVector[1]*viewUpVector[1] + viewUpVector[2]*viewUpVector[2]);
//        viewUpVector[0] /= norm;
//        viewUpVector[1] /= norm;
//        viewUpVector[2] /= norm;

//        camera->SetViewUp(-viewUpVector[0], -viewUpVector[1], -viewUpVector[2]);
//        camera->SetPosition(cameraPosition);
//        camera->SetFocalPoint(focalPoint);
//        camera->SetViewAngle(70);
//        camera->SetClippingRange(0.1, 2000.0);

//        if(value == 9){
//            camera->Roll(140);
//            camera->Elevation(-70);
//        }
//    }
//}


void RegImplImageless::setFemurCamera_Surface(int value)
{
    SPDLOG_INFO("setFemurCamera_Surface,{}", value);

    if (regtransfromedpts->GetNumberOfPoints() > 0) {


        vtkSmartPointer<vtkCamera> camera = m_pvtkRenderer->GetActiveCamera();
        double bounds[6];
        m_REGSurfaceActorFemur->GetBounds(bounds);
        double center[3];
        center[0] = (bounds[0] + bounds[1]) * 0.5;
        center[1] = (bounds[2] + bounds[3]) * 0.5;
        center[2] = (bounds[4] + bounds[5]) * 0.5;
        double maxLength = std::max({bounds[1] - bounds[0],
                                     bounds[3] - bounds[2],
                                     bounds[5] - bounds[4]});
        camera->SetFocalPoint(center[0], center[1], center[2]);
        camera->SetPosition(-center[0] - 73, center[1], center[2]);
        camera->SetViewUp(0, 0, -1);
        camera->SetParallelProjection(false);
        m_pvtkRenderer->ResetCameraClippingRange();


        if (value == 13 || value == 14) {

            camera->SetPosition(-1000.0, 0.0, 0.0);
            camera->SetFocalPoint(20.0, 0.0, 12.0);
            camera->SetViewUp(0, 0.0, -1.0);
            camera->SetParallelProjection(true);
            camera->SetParallelScale(35);
            camera->Zoom(0.9);
            camera->Elevation(-72);
            m_pvtkRenderer->ResetCameraClippingRange();

        }
        if(value == 15){
            camera->SetPosition(-1000.0, 0.0, 0.0);
            camera->SetFocalPoint(20.0, 0.0, 12.0);
            camera->SetViewUp(0, 0.0, -1.0);
            camera->SetParallelProjection(true);
            camera->SetParallelScale(35);
            camera->Zoom(0.9);
            camera->Elevation(+80); //anterior cortex
            m_pvtkRenderer->ResetCameraClippingRange();
        }



    }
}



void RegImplImageless::setTibiaCamera_Surface(int value)
{
    SPDLOG_INFO("setTibiaCamera_Surface, {}", value);
    qDebug() << "value is : " << value;

    if (regtransfromedpts_tibia->GetNumberOfPoints() > 0)
    {

//        vtkSmartPointer<vtkCamera> camera = m_pvtkRenderer->GetActiveCamera();
//        camera->SetPosition(-1000.0, 0.0, 0.0);
//        camera->SetFocalPoint(0.0, 0.0, -12.0);
//        camera->SetViewUp(0.0, 0.0, 1.0);
//        camera->SetParallelProjection(true);
//        camera->SetParallelScale(40.0);
//        camera->Zoom(0.9);
//        m_pvtkRenderer->ResetCameraClippingRange();


        vtkSmartPointer<vtkCamera> camera = m_pvtkRenderer->GetActiveCamera();

        double bounds[6];
        m_REGSurfaceActorTibia->GetBounds(bounds);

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
        camera->SetFocalPoint(center[0], center[1], center[2]);
        camera->SetPosition(-center[0] - 70, center[1], center[2]);
        camera->SetViewUp(0.0, 0.0, 1.0);

        camera->SetParallelProjection(false);
        m_pvtkRenderer->ResetCameraClippingRange();



        // Handle condition
        if (value == 11)
        {

            camera->SetPosition(40.0, 0.0, -1000.0);
            camera->SetFocalPoint(40.0, 0.0, 0.0);
            camera->SetViewUp(-1.0, 0.0, 0.0);
            camera->SetParallelProjection(true);
            camera->SetParallelScale(42);
            camera->Zoom(0.9);
            m_pvtkRenderer->ResetCameraClippingRange();

        }



    }
}

//void RegImplImageless::runMatlabEXE()
//{

//    if(m_anatomy== "Femur"){
//        qDebug()<<" executing femur exe ..";

//        QProcess process;

//        // Path to your MATLAB compiled EXE
//        QString program = QDir::currentPath() + "/BoneGenExe/dir/Femur/femur.exe";

//        QElapsedTimer timer;
//        timer.start();

//        // Start and wait for it to finish
//        process.start(program);

//        if (!process.waitForStarted()) {
//            qDebug() << "Start failed:" << process.errorString();
//        }

//        // Send the directory path automatically (simulate user typing)
//        QString dirPath = QDir::currentPath() + "/BoneGenExe/dir\n";   // <-- path you want to give
//        process.write(dirPath.toUtf8());
//        process.waitForBytesWritten();

//        process.waitForFinished(-1); // -1 means wait indefinitely

//        qint64 elapsedMs = timer.elapsed();
//        // Get standard output and error
//        QString output = process.readAllStandardOutput();
//        QString error = process.readAllStandardError();

//        qDebug() << "Output:" << output;
//        qDebug() << "Error:" << error;

//        qDebug() << "Execution time (ms):" << elapsedMs;
//        qDebug() << "Execution time (s):" << (elapsedMs / 1000.0);


//        m_direc_femur = QDir::currentPath() + "/BoneGenExe/dir/output/Femur FullBone.stl";



//    }
//    else {
//        qDebug()<<" executing tibia exe ..";

//        QProcess process;

//        // Path to your MATLAB compiled EXE
//        QString program = QDir::currentPath() + "/BoneGenExe/dir/Tibia/tibia.exe";

//        QElapsedTimer timer;
//        timer.start();

//        // Start and wait for it to finish
//        process.start(program);

//        if (!process.waitForStarted()) {
//            qDebug() << "Start failed:" << process.errorString();
//        }

//        // Send the directory path automatically (simulate user typing)
//        QString dirPath = QDir::currentPath() + "/BoneGenExe/dir\n";   // <-- path you want to give
//        process.write(dirPath.toUtf8());
//        process.waitForBytesWritten();

//        process.waitForFinished(-1); // -1 means wait indefinitely

//        qint64 elapsedMs = timer.elapsed();
//        // Get standard output and error
//        QString output = process.readAllStandardOutput();
//        QString error = process.readAllStandardError();

//        qDebug() << "Output:" << output;
//        qDebug() << "Error:" << error;

//        qDebug() << "Execution time (ms):" << elapsedMs;
//        qDebug() << "Execution time (s):" << (elapsedMs / 1000.0);


//        m_direc_tibia = QDir::currentPath() + "/BoneGenExe/dir/output/Tibia FullBone.stl";

//    }

//}


vtkSmartPointer<vtkPolyData> RegImplImageless::applySplineTransform(vtkPoints* sourcepoints, vtkPoints* targetpoints, QString m_anatomy)
{
    SPDLOG_INFO("applySplineTransform");
    qDebug()<<"inside Spline transform";
    vtkSmartPointer<vtkThinPlateSplineTransform> tps = vtkSmartPointer<vtkThinPlateSplineTransform>::New();
    tps->SetSourceLandmarks(sourcepoints);
    tps->SetTargetLandmarks(targetpoints);
    tps->SetBasisToR(); // Thin Plate Spline basis function

    vtkSmartPointer<vtkTransformPolyDataFilter> splietransformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    if (m_anatomy == "Femur")
        splietransformFilter->SetInputConnection(m_vtkstlReaderFemur->GetOutputPort());
    else if(m_anatomy == "Tibia")
        splietransformFilter->SetInputConnection(m_vtkstlReaderTibia->GetOutputPort());

    splietransformFilter->SetTransform(tps);
    splietransformFilter->Update();




    return splietransformFilter->GetOutput();


}

void RegImplImageless::saveTooltipPoint(const QString& filePath, double x, double y, double z) {
    static bool fileCleared = false;  // Ensures clearing happens only once

    SPDLOG_INFO("saveTooltipPoint");

    // Skip zero point
    if (x == 0.0 && y == 0.0 && z == 0.0) {
        qWarning() << "Skipping origin point (0, 0, 0)";

        SPDLOG_INFO("saveTooltipPoint Skipping origin point (0, 0, 0)");
        return;
    }

    QFile file(filePath);

    // Clear file only on the first call
    if (!fileCleared) {
        if (file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
            file.close();
            SPDLOG_INFO("saveTooltipPoint Cleared existing file contents, {}", filePath.toUtf8().constData());
            qDebug() << "Cleared existing file contents at" << filePath;
            fileCleared = true;
        } else {
            SPDLOG_WARN("saveTooltipPoint Failed to clear file, {}", filePath.toUtf8().constData());
            qWarning() << "Failed to clear file:" << file.errorString();
            return;
        }
    }

    // Open again in append mode to write the new point
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        SPDLOG_WARN("saveTooltipPoint FCould not open file for appending, {}", filePath.toUtf8().constData());
        qWarning() << "Could not open file for appending:" << file.errorString();
        return;
    }

    QTextStream out(&file);
    out.setRealNumberNotation(QTextStream::FixedNotation);
    out.setRealNumberPrecision(3);
    out << x << " " << y << " " << z << "\n";
    file.close();

    //qDebug() << "Appended point to" << filePath << ":" << x << y << z;

}




void RegImplImageless::slotToolOrientFemur(Eigen::Matrix4d tf_femur, Eigen::Vector4d point)
{

    //QElapsedTimer timer;
    //timer.start();

    SPDLOG_INFO("slotToolOrientFemur ");
    m_lastToolPoint_Femur = point;
    m_toolPointReceived_Femur = true;


    tf_femur = eigenMatFem * tf_femur;
    t_stlImgF = tf_femur * alignSTLtool;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, t_stlImgF(i, j));
        }
    }

    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(newVtkMatrix);

    m_stlActorTool->SetUserTransform(transformMatstlinRef);


    if (m_isCapturing) {

        if(m_ptStorageFemur.size()==/*2000*/minnoofsurfpts){
            emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, true);
        }



        Eigen::Vector4d transformedHomogenousPoint = eigenMatFem * point;
        Eigen::Vector3d transformedPointToolLoc(
                    transformedHomogenousPoint.x() / transformedHomogenousPoint.w(),
                    transformedHomogenousPoint.y() / transformedHomogenousPoint.w(),
                    transformedHomogenousPoint.z() / transformedHomogenousPoint.w()
                    );

        double m_toolLoc[3] = {
            transformedPointToolLoc.x(),
            transformedPointToolLoc.y(),
            transformedPointToolLoc.z()
        };

        double distance = 0.0;

        for (int i = 0; i < 3; ++i) {
            double diff = m_toolLoc[i] - m_toolLocPrev[i];
            distance += diff * diff;
        }
        distance = std::sqrt(distance);

        m_toolLocPrev[0] = m_toolLoc[0];
        m_toolLocPrev[1] = m_toolLoc[1];
        m_toolLocPrev[2] = m_toolLoc[2];

        qDebug()<<" config_Registration ... "<<distanceThreshold;

        if (distance > distanceThreshold) {

            if (m_landmarkIndex == F_SURF_REG_1)  // Medial Distal
            {

                m_ptStorageFemur.push_back({m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]});
                emit signalSurfacePtCount(m_ptStorageFemur.size());

                saveTooltipPoint(QDir::currentPath() + "/femsurfacepoints.txt", m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]);

                qDebug()<<"point collecetion"<<m_toolLoc[0]<<m_toolLoc[1]<<m_toolLoc[2]<<m_ptStorageFemur.size();

                if (!m_surfaceGlyphActor_MedialDistal)
                {
                    qDebug() << "Creating Medial Distal actor";

                    m_allSurfacePoints_MedialDistal = vtkSmartPointer<vtkPoints>::New();
                    m_surfacePointsPolyData_MedialDistal = vtkSmartPointer<vtkPolyData>::New();
                    m_surfacePointsPolyData_MedialDistal->SetPoints(m_allSurfacePoints_MedialDistal);

                    m_sphereSource_MedialDistal = vtkSmartPointer<vtkSphereSource>::New();
                    m_sphereSource_MedialDistal->SetRadius(0.7);
                    m_sphereSource_MedialDistal->SetThetaResolution(12);
                    m_sphereSource_MedialDistal->SetPhiResolution(12);
                    m_sphereSource_MedialDistal->Update();

                    m_surfaceGlyphMapper_MedialDistal = vtkSmartPointer<vtkGlyph3DMapper>::New();
                    m_surfaceGlyphMapper_MedialDistal->SetInputData(m_surfacePointsPolyData_MedialDistal);
                    m_surfaceGlyphMapper_MedialDistal->SetSourceConnection(m_sphereSource_MedialDistal->GetOutputPort());
                    m_surfaceGlyphMapper_MedialDistal->ScalarVisibilityOff();

                    m_surfaceGlyphActor_MedialDistal = vtkSmartPointer<vtkActor>::New();
                    m_surfaceGlyphActor_MedialDistal->SetMapper(m_surfaceGlyphMapper_MedialDistal);
                    m_surfaceGlyphActor_MedialDistal->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                    m_pvtkRenderer->AddActor(m_surfaceGlyphActor_MedialDistal);
                }

                m_allSurfacePoints_MedialDistal->InsertNextPoint(m_toolLoc);
                m_surfacePointsPolyData_MedialDistal->Modified();
                //m_openGlRenWin->Render();
            }


            else if (m_landmarkIndex == F_SURF_REG_2)  // Lateral Distal
            {

                qDebug() << "entered 10";


                m_ptStorageFemur.push_back({m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]});
                emit signalSurfacePtCount(m_ptStorageFemur.size());
                saveTooltipPoint(QDir::currentPath() + "/femsurfacepoints.txt", m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]);

                if (!m_surfaceGlyphActor_LateralDistal)
                {
                    qDebug() << "Creating Lateral Distal actor";

                    m_allSurfacePoints_LateralDistal = vtkSmartPointer<vtkPoints>::New();
                    m_surfacePointsPolyData_LateralDistal = vtkSmartPointer<vtkPolyData>::New();
                    m_surfacePointsPolyData_LateralDistal->SetPoints(m_allSurfacePoints_LateralDistal);

                    m_sphereSource_LateralDistal = vtkSmartPointer<vtkSphereSource>::New();
                    m_sphereSource_LateralDistal->SetRadius(0.7);
                    m_sphereSource_LateralDistal->SetThetaResolution(12);
                    m_sphereSource_LateralDistal->SetPhiResolution(12);
                    m_sphereSource_LateralDistal->Update();

                    m_surfaceGlyphMapper_LateralDistal = vtkSmartPointer<vtkGlyph3DMapper>::New();
                    m_surfaceGlyphMapper_LateralDistal->SetInputData(m_surfacePointsPolyData_LateralDistal);
                    m_surfaceGlyphMapper_LateralDistal->SetSourceConnection(m_sphereSource_LateralDistal->GetOutputPort());
                    m_surfaceGlyphMapper_LateralDistal->ScalarVisibilityOff();

                    m_surfaceGlyphActor_LateralDistal = vtkSmartPointer<vtkActor>::New();
                    m_surfaceGlyphActor_LateralDistal->SetMapper(m_surfaceGlyphMapper_LateralDistal);
                    m_surfaceGlyphActor_LateralDistal->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                    m_pvtkRenderer->AddActor(m_surfaceGlyphActor_LateralDistal);
                }

                m_allSurfacePoints_LateralDistal->InsertNextPoint(m_toolLoc);
                m_surfacePointsPolyData_LateralDistal->Modified();
                //m_openGlRenWin->Render();
            }
            else if(m_landmarkIndex == F_SURF_REG_3){


                qDebug() << "entered 11";

                m_ptStorageFemur.push_back({m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]});
                emit signalSurfacePtCount(m_ptStorageFemur.size());
                saveTooltipPoint(QDir::currentPath() + "/femsurfacepoints.txt", m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]);

                if (!m_surfaceGlyphActor_MedialPos)
                {
                    qDebug() << "Creating Medial Pos actor";

                    m_allSurfacePoints_MedialPos = vtkSmartPointer<vtkPoints>::New();
                    m_surfacePointsPolyData_MedialPos = vtkSmartPointer<vtkPolyData>::New();
                    m_surfacePointsPolyData_MedialPos->SetPoints(m_allSurfacePoints_MedialPos);

                    m_sphereSource_MedialPos = vtkSmartPointer<vtkSphereSource>::New();
                    m_sphereSource_MedialPos->SetRadius(0.7);
                    m_sphereSource_MedialPos->SetThetaResolution(12);
                    m_sphereSource_MedialPos->SetPhiResolution(12);
                    m_sphereSource_MedialPos->Update();

                    m_surfaceGlyphMapper_MedialPos = vtkSmartPointer<vtkGlyph3DMapper>::New();
                    m_surfaceGlyphMapper_MedialPos->SetInputData(m_surfacePointsPolyData_MedialPos);
                    m_surfaceGlyphMapper_MedialPos->SetSourceConnection(m_sphereSource_MedialPos->GetOutputPort());
                    m_surfaceGlyphMapper_MedialPos->ScalarVisibilityOff();

                    m_surfaceGlyphActor_MedialPos = vtkSmartPointer<vtkActor>::New();
                    m_surfaceGlyphActor_MedialPos->SetMapper(m_surfaceGlyphMapper_MedialPos);
                    m_surfaceGlyphActor_MedialPos->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                    m_pvtkRenderer->AddActor(m_surfaceGlyphActor_MedialPos);
                }

                m_allSurfacePoints_MedialPos->InsertNextPoint(m_toolLoc);
                m_surfacePointsPolyData_MedialPos->Modified();
                //m_openGlRenWin->Render();

            }

            else if(m_landmarkIndex == F_SURF_REG_4){


                qDebug() << "entered 12";

                m_ptStorageFemur.push_back({m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]});
                emit signalSurfacePtCount(m_ptStorageFemur.size());
                saveTooltipPoint(QDir::currentPath() + "/femsurfacepoints.txt", m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]);

                if (!m_surfaceGlyphActor_LateralPos)
                {
                    qDebug() << "Creating Lateral Pos actor";

                    m_allSurfacePoints_LateralPos = vtkSmartPointer<vtkPoints>::New();
                    m_surfacePointsPolyData_LateralPos = vtkSmartPointer<vtkPolyData>::New();
                    m_surfacePointsPolyData_LateralPos->SetPoints(m_allSurfacePoints_LateralPos);

                    m_sphereSource_LateralPos = vtkSmartPointer<vtkSphereSource>::New();
                    m_sphereSource_LateralPos->SetRadius(0.7);
                    m_sphereSource_LateralPos->SetThetaResolution(12);
                    m_sphereSource_LateralPos->SetPhiResolution(12);
                    m_sphereSource_LateralPos->Update();

                    m_surfaceGlyphMapper_LateralPos = vtkSmartPointer<vtkGlyph3DMapper>::New();
                    m_surfaceGlyphMapper_LateralPos->SetInputData(m_surfacePointsPolyData_LateralPos);
                    m_surfaceGlyphMapper_LateralPos->SetSourceConnection(m_sphereSource_LateralPos->GetOutputPort());
                    m_surfaceGlyphMapper_LateralPos->ScalarVisibilityOff();

                    m_surfaceGlyphActor_LateralPos = vtkSmartPointer<vtkActor>::New();
                    m_surfaceGlyphActor_LateralPos->SetMapper(m_surfaceGlyphMapper_LateralPos);
                    m_surfaceGlyphActor_LateralPos->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                    m_pvtkRenderer->AddActor(m_surfaceGlyphActor_LateralPos);
                }

                m_allSurfacePoints_LateralPos->InsertNextPoint(m_toolLoc);
                m_surfacePointsPolyData_LateralPos->Modified();
                //m_openGlRenWin->Render();

            }


            else if(m_landmarkIndex == F_SURF_REG_5){


                qDebug() << "entered 13";

                m_ptStorageFemur.push_back({m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]});
                emit signalSurfacePtCount(m_ptStorageFemur.size());
                saveTooltipPoint(QDir::currentPath() + "/femsurfacepoints.txt", m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]);

                if (!m_surfaceGlyphActor_AntCortex)
                {
                    qDebug() << "Creating Ant cortex actor";

                    m_allSurfacePoints_AntCortex = vtkSmartPointer<vtkPoints>::New();
                    m_surfacePointsPolyData_AntCortex = vtkSmartPointer<vtkPolyData>::New();
                    m_surfacePointsPolyData_AntCortex->SetPoints(m_allSurfacePoints_AntCortex);

                    m_sphereSource_AntCortex = vtkSmartPointer<vtkSphereSource>::New();
                    m_sphereSource_AntCortex->SetRadius(0.7);
                    m_sphereSource_AntCortex->SetThetaResolution(12);
                    m_sphereSource_AntCortex->SetPhiResolution(12);
                    m_sphereSource_AntCortex->Update();

                    m_surfaceGlyphMapper_AntCortex = vtkSmartPointer<vtkGlyph3DMapper>::New();
                    m_surfaceGlyphMapper_AntCortex->SetInputData(m_surfacePointsPolyData_AntCortex);
                    m_surfaceGlyphMapper_AntCortex->SetSourceConnection(m_sphereSource_AntCortex->GetOutputPort());
                    m_surfaceGlyphMapper_AntCortex->ScalarVisibilityOff();

                    m_surfaceGlyphActor_AntCortex = vtkSmartPointer<vtkActor>::New();
                    m_surfaceGlyphActor_AntCortex->SetMapper(m_surfaceGlyphMapper_AntCortex);
                    m_surfaceGlyphActor_AntCortex->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                    m_pvtkRenderer->AddActor(m_surfaceGlyphActor_AntCortex);
                }

                m_allSurfacePoints_AntCortex->InsertNextPoint(m_toolLoc);
                m_surfacePointsPolyData_AntCortex->Modified();
                //m_openGlRenWin->Render();
            }
        }
    }

}



void RegImplImageless::slotToolOrientTibia(Eigen::Matrix4d  tf_tibia, Eigen::Vector4d point)
{
    SPDLOG_INFO("slotToolOrientTibia ");

    m_lastToolPoint_Tibia = point;
    m_toolPointReceived_Tibia = true;

    tf_tibia = eigenMatTib * tf_tibia;
    t_stlImgT = tf_tibia * alignSTLtool;

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrix->SetElement(i, j, t_stlImgT(i, j));
        }
    }
    vtkSmartPointer<vtkTransform>   transformMatstlinRef = vtkSmartPointer<vtkTransform>::New();
    transformMatstlinRef->SetMatrix(newVtkMatrix);

    m_stlActorTool->SetUserTransform(transformMatstlinRef);



    if (m_isCapturing) {

        if(m_ptStorageTibia.size()==/*2000*/minnoofsurfpts){
            emit signalRegInstruction(m_windowID, m_landmarkIndex, m_anatomy, true);
        }


        Eigen::Vector4d transformedHomogenousPoint = eigenMatTib * point;
        Eigen::Vector3d transformedPointToolLoc(
                    transformedHomogenousPoint.x() / transformedHomogenousPoint.w(),
                    transformedHomogenousPoint.y() / transformedHomogenousPoint.w(),
                    transformedHomogenousPoint.z() / transformedHomogenousPoint.w());

        double m_toolLoc[3];
        m_toolLoc[0] = transformedPointToolLoc.x();
        m_toolLoc[1] = transformedPointToolLoc.y();
        m_toolLoc[2] = transformedPointToolLoc.z();

        double distance = 0.0;

        for (int i = 0; i < 3; ++i) {
            double diff = m_toolLoc[i] - m_toolLocPrevT[i];
            distance += diff * diff;
        }
        distance = std::sqrt(distance);

        m_toolLocPrevT[0] = m_toolLoc[0];
        m_toolLocPrevT[1] = m_toolLoc[1];
        m_toolLocPrevT[2] = m_toolLoc[2];

        if (distance > distanceThreshold) {

            if(m_landmarkIndex == T_SURF_REG_1)
            {


                m_ptStorageTibia.push_back({m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]});

                emit signalSurfacePtCount(m_ptStorageTibia.size());

                saveTooltipPoint(QDir::currentPath() + "/tibsurfacepoints.txt", m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]);

                if(!m_surfaceGlyphActor_MedialPlat)
                {

                    qDebug() << "Creating Medial Plateau actor";

                    m_allSurfacePoints_MedialPlat = vtkSmartPointer<vtkPoints>::New();
                    m_surfacePointsPolyData_MedialPlat = vtkSmartPointer<vtkPolyData>::New();
                    m_surfacePointsPolyData_MedialPlat->SetPoints(m_allSurfacePoints_MedialPlat);

                    m_sphereSource_MedialPlat = vtkSmartPointer<vtkSphereSource>::New();
                    m_sphereSource_MedialPlat->SetRadius(0.7);
                    m_sphereSource_MedialPlat->SetThetaResolution(12);
                    m_sphereSource_MedialPlat->SetPhiResolution(12);
                    m_sphereSource_MedialPlat->Update();

                    m_surfaceGlyphMapper_MedialPlat = vtkSmartPointer<vtkGlyph3DMapper>::New();
                    m_surfaceGlyphMapper_MedialPlat->SetInputData(m_surfacePointsPolyData_MedialPlat);
                    m_surfaceGlyphMapper_MedialPlat->SetSourceConnection(m_sphereSource_MedialPlat->GetOutputPort());
                    m_surfaceGlyphMapper_MedialPlat->ScalarVisibilityOff();

                    m_surfaceGlyphActor_MedialPlat = vtkSmartPointer<vtkActor>::New();
                    m_surfaceGlyphActor_MedialPlat->SetMapper(m_surfaceGlyphMapper_MedialPlat);
                    m_surfaceGlyphActor_MedialPlat->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                    m_pvtkRenderer->AddActor(m_surfaceGlyphActor_MedialPlat);

                }

                m_allSurfacePoints_MedialPlat->InsertNextPoint(m_toolLoc);
                m_surfacePointsPolyData_MedialPlat->Modified();
                //m_openGlRenWin->Render();

            }

            else if (m_landmarkIndex == T_SURF_REG_2) {


                m_ptStorageTibia.push_back({m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]});

                emit signalSurfacePtCount(m_ptStorageTibia.size());

                saveTooltipPoint(QDir::currentPath() + "/tibsurfacepoints.txt", m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]);

                if(!m_surfaceGlyphActor_LateralPlat){


                    qDebug() << "Creating Lateral Plateau actor";

                    m_allSurfacePoints_LateralPlat = vtkSmartPointer<vtkPoints>::New();
                    m_surfacePointsPolyData_LateralPlat = vtkSmartPointer<vtkPolyData>::New();
                    m_surfacePointsPolyData_LateralPlat->SetPoints(m_allSurfacePoints_LateralPlat);

                    m_sphereSource_LateralPlat = vtkSmartPointer<vtkSphereSource>::New();
                    m_sphereSource_LateralPlat->SetRadius(0.7);
                    m_sphereSource_LateralPlat->SetThetaResolution(12);
                    m_sphereSource_LateralPlat->SetPhiResolution(12);
                    m_sphereSource_LateralPlat->Update();

                    m_surfaceGlyphMapper_LateralPlat = vtkSmartPointer<vtkGlyph3DMapper>::New();
                    m_surfaceGlyphMapper_LateralPlat->SetInputData(m_surfacePointsPolyData_LateralPlat);
                    m_surfaceGlyphMapper_LateralPlat->SetSourceConnection(m_sphereSource_LateralPlat->GetOutputPort());
                    m_surfaceGlyphMapper_LateralPlat->ScalarVisibilityOff();

                    m_surfaceGlyphActor_LateralPlat = vtkSmartPointer<vtkActor>::New();
                    m_surfaceGlyphActor_LateralPlat->SetMapper(m_surfaceGlyphMapper_LateralPlat);
                    m_surfaceGlyphActor_LateralPlat->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                    m_pvtkRenderer->AddActor(m_surfaceGlyphActor_LateralPlat);

                }

                m_allSurfacePoints_LateralPlat->InsertNextPoint(m_toolLoc);
                m_surfacePointsPolyData_LateralPlat->Modified();
                //m_openGlRenWin->Render();


            }
            else if(m_landmarkIndex == T_SURF_REG_3){


                m_ptStorageTibia.push_back({m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]});

                emit signalSurfacePtCount(m_ptStorageTibia.size());

                saveTooltipPoint(QDir::currentPath() + "/tibsurfacepoints.txt", m_toolLoc[0], m_toolLoc[1], m_toolLoc[2]);


                if (!m_surfaceGlyphActor_Tuberosity)
                {
                    qDebug() << "Creating Tubersoity actor";

                    m_allSurfacePoints_Tuberosity = vtkSmartPointer<vtkPoints>::New();
                    m_surfacePointsPolyData_Tuberosity = vtkSmartPointer<vtkPolyData>::New();
                    m_surfacePointsPolyData_Tuberosity->SetPoints(m_allSurfacePoints_Tuberosity);

                    m_sphereSource_Tuberosity = vtkSmartPointer<vtkSphereSource>::New();
                    m_sphereSource_Tuberosity->SetRadius(0.7);
                    m_sphereSource_Tuberosity->SetThetaResolution(12);
                    m_sphereSource_Tuberosity->SetPhiResolution(12);
                    m_sphereSource_Tuberosity->Update();

                    m_surfaceGlyphMapper_Tuberosity = vtkSmartPointer<vtkGlyph3DMapper>::New();
                    m_surfaceGlyphMapper_Tuberosity->SetInputData(m_surfacePointsPolyData_Tuberosity);
                    m_surfaceGlyphMapper_Tuberosity->SetSourceConnection(m_sphereSource_Tuberosity->GetOutputPort());
                    m_surfaceGlyphMapper_Tuberosity->ScalarVisibilityOff();

                    m_surfaceGlyphActor_Tuberosity = vtkSmartPointer<vtkActor>::New();
                    m_surfaceGlyphActor_Tuberosity->SetMapper(m_surfaceGlyphMapper_Tuberosity);
                    m_surfaceGlyphActor_Tuberosity->GetProperty()->SetColor(0.0, 1.0, 1.0);  // Yellow

                    m_pvtkRenderer->AddActor(m_surfaceGlyphActor_Tuberosity);
                }

                m_allSurfacePoints_Tuberosity->InsertNextPoint(m_toolLoc);
                m_surfacePointsPolyData_Tuberosity->Modified();
                //m_openGlRenWin->Render();
            }
        }
    }
}


void RegImplImageless::loadStlTool()
{
    SPDLOG_INFO("loadStlTool ");
    qDebug()<<"RegImplImageless load stl tool ";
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

    m_stlActorTool->GetProperty()->SetColor(0.0, 1.0, 1.0); // color for the tool
    m_stlActorTool->GetProperty()->SetOpacity(1);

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

void RegImplImageless::readPointBasedTransformationMatrixFemur()
{

    SPDLOG_INFO("readPointBasedTransformationMatrixFemur ");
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


void RegImplImageless::readPointBasedTransformationMatrixTibia()
{
    SPDLOG_INFO("readPointBasedTransformationMatrixTibia ");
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







QVector<QVector3D> RegImplImageless::readCoordinatesFromFile(const QString &filePath)
{
    SPDLOG_INFO("readCoordinatesFromFile ");
    QVector<QVector3D> points; // Vector to store points

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        SPDLOG_INFO("readCoordinatesFromFile:Error opening file,{} ", filePath.toUtf8().constData());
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
            SPDLOG_INFO("readCoordinatesFromFile:Invalid value encountered,{} ", filePath.toUtf8().constData());
            qDebug() << "Invalid value encountered:" << line;
        }
    }
    file.close();
    return  points;
}

void RegImplImageless::slotPatientGender(QString qstrPatGender)
{


    Gender = qstrPatGender.toUpper();
    qDebug()<<"Obtained gender in reg imgless impl"<<qstrPatGender;
    CommonStorage::instance().set_Gender(Gender);
}

void RegImplImageless::deleteFiles(const QString &folderPath, const QString &keyword)
{
    SPDLOG_INFO("Deleting files containing '{}' in: {}",
                keyword.toUtf8().constData(),
                folderPath.toUtf8().constData());

    qDebug() << "Deleting files containing" << keyword << "in:" << folderPath;

    QDir dir(folderPath);
    if (!dir.exists()) {
        qDebug() << "Output folder does not exist:" << folderPath;
        SPDLOG_WARN("Output folder does not exist: {}", folderPath.toUtf8().constData());
        return;
    }

    QFileInfoList entries = dir.entryInfoList(QDir::Files | QDir::NoDotAndDotDot);
    for (const QFileInfo &entry : entries) {
        if (entry.fileName().contains(keyword, Qt::CaseInsensitive)) {
            QFile file(entry.absoluteFilePath());
            if (file.remove()) {
                qDebug() << "Deleted file:" << entry.fileName();
                SPDLOG_INFO("Deleted file: {}", entry.fileName().toUtf8().constData());
            } else {
                qDebug() << "Failed to delete:" << entry.fileName();
                SPDLOG_INFO("Failed to delete: {}", entry.fileName().toUtf8().constData());
            }
        }
    }
}


bool RegImplImageless::bonegenerationoutputcheck(const QString &folderPath, const QString &keyword)
{
    SPDLOG_INFO("bonegenerationoutputcheck");
    qDebug()<<"Inside bonegenerationoutputcheck";
    QDir dir(folderPath);

    if (!dir.exists()) {
        qDebug() << "Directory does not exist:" << folderPath;
        SPDLOG_WARN("Directory does not exist: {}", folderPath.toUtf8().constData());
        return false;
    }

    // Get all entries excluding "." and ".."
    QFileInfoList entries = dir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries);

    for (const QFileInfo &entry : entries) {
        if (entry.fileName().endsWith(".stl", Qt::CaseInsensitive) &&
                entry.fileName().contains(keyword, Qt::CaseInsensitive))
        {
            qDebug() << "Found entry with keyword" << keyword << ":" << entry.fileName();
            SPDLOG_INFO("Found entry with keyword {}: {}", keyword.toUtf8().constData(), entry.fileName().toUtf8().constData());
            return false;
        }
    }

    QString msg = "Error in generating bone. Please register again" ;
    QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Bone generation failed", msg);
    msgBox->setStandardButtons(QMessageBox::Ok);
    msgBox->setAttribute(Qt::WA_DeleteOnClose);
    msgBox->show();

    qDebug() << "No entries with keyword" << keyword << "found in:" << folderPath;
    SPDLOG_INFO("No entries with keyword {} found in: {}", keyword.toUtf8().constData(), folderPath.toUtf8().constData());
    return true;
}



