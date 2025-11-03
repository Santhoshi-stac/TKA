#include "manualinterfaceclass.h"

ManualInterfaceClass::ManualInterfaceClass(QWidget *parent) : QWidget(parent)
{
    m_objManualUI = new ManualSegUI;
    m_objSegFemur = new ManualSegFemurProc;
    m_objSegTibia = new ManualSegTibiaProc;

    m_qswMPR = new QStackedWidget;
    m_qswMPR->insertWidget(0, m_objSegFemur);
    m_qswMPR->insertWidget(1, m_objSegTibia );

    qhblMain = new QHBoxLayout;
    qhblMain->addWidget(m_qswMPR,3);
    qhblMain->addWidget(m_objManualUI,1);
    this->setLayout(qhblMain);

    // connect(m_objManualUI->m_qtbwAnnotation, &QTabWidget::currentChanged, this, &ManualInterfaceClass::segTabChanged);
    connect(this, &ManualInterfaceClass::signalDicomBlend,this, &ManualInterfaceClass::changeMPRData);
    //connect(m_objManualUI->btnSegmentFemur, &QPushButton::clicked, m_objSegFemur, &ManualSegFemurProc::onSegmentFemurClicked);
    //connect(m_objManualUI->btnSegmentTibia, &QPushButton::clicked, m_objSegTibia, &ManualSegTibiaProc::onSegmentTibiaClicked);

    connect(m_objManualUI->femurButton, &QPushButton::clicked, [=]() {
        m_objManualUI->tibiaButton->setChecked(false);
        qDebug() << "load femur MPR";
        m_isFemurSelected = true;
        //m_objSegFemur->updateMPRFemur();
        m_qswMPR->setCurrentIndex(0);
    });

    connect(m_objManualUI->tibiaButton, &QPushButton::clicked, [=]() {
        m_objManualUI->femurButton->setChecked(false);
        qDebug() << "load tibia MPR";
        m_isFemurSelected = false;
        //m_objSegTibia->updateMPRTibia();
        m_qswMPR->setCurrentIndex(1);
    });

    connect(m_objManualUI->segmentButton, &QPushButton::clicked, this, &ManualInterfaceClass::onSegmentClicked);



    QString basePath = QDir::currentPath();
    QString femmask = basePath + "/ManualSegmentation/Femur_Mask";
    QString tibmask = basePath + "/ManualSegmentation/Tibia_Mask";
    QString femmult = basePath + "/ManualSegmentation/Femur_Mult";
    QString tibmult = basePath + "/ManualSegmentation/Tibia_Mult";
    QDir(femmask).removeRecursively();
    QDir().mkpath(femmask);

    QDir(femmult).removeRecursively();
    QDir().mkpath(femmult);

    QDir(tibmask).removeRecursively();
    QDir().mkpath(tibmask);

    QDir(tibmult).removeRecursively();
    QDir().mkpath(tibmult);






    //------------------------ FEMUR CONNECTS -------------------//
    //commented
    m_objSegFemur->m_objsagittalView->setsagittalbrushsize(m_objManualUI->m_brushRadius);
    m_objSegFemur->m_objaxialView->setaxialbrushsize(m_objManualUI->m_brushRadius);
    m_objSegFemur->m_objcoronalView->setcoronalbrushsize(m_objManualUI->m_brushRadius);

    qDebug()<<"Sag brush radius"<<m_objSegFemur->m_objsagittalView->R<<"Axial"<<m_objSegFemur->m_objaxialView->R;


    connect(m_objManualUI->increaseBrushButton, &QPushButton::clicked, this, [=]() {
        if (m_objManualUI->m_brushRadius + m_objManualUI->step <= m_objManualUI->maxRadius) {
            m_objManualUI->m_brushRadius += m_objManualUI->step;
            m_objManualUI->brushValueLabel->setText(QString::number(m_objManualUI->m_brushRadius, 'f', 1) + " px");
            m_objSegFemur->m_objsagittalView->setsagittalbrushsize(m_objManualUI->m_brushRadius);
            m_objSegFemur->m_objaxialView->setaxialbrushsize(m_objManualUI->m_brushRadius);
            m_objSegFemur->m_objcoronalView->setcoronalbrushsize(m_objManualUI->m_brushRadius);
        }
    });

    connect(m_objManualUI->decreaseBrushButton, &QPushButton::clicked, this, [=]() {
        if (m_objManualUI->m_brushRadius - m_objManualUI->step >= m_objManualUI->minRadius) {
            m_objManualUI->m_brushRadius -= m_objManualUI->step;
            m_objManualUI->brushValueLabel->setText(QString::number(m_objManualUI->m_brushRadius, 'f', 1) + " px");
            m_objSegFemur->m_objsagittalView->setsagittalbrushsize(m_objManualUI->m_brushRadius);
            m_objSegFemur->m_objaxialView->setaxialbrushsize(m_objManualUI->m_brushRadius);
            m_objSegFemur->m_objcoronalView->setcoronalbrushsize(m_objManualUI->m_brushRadius);
        }
    });

    connect(m_objSegFemur->m_objaxialView ,&SegClassAxialView::paintedorremoved,m_objSegFemur, &ManualSegFemurProc::updateviews);
    connect(m_objSegFemur->m_objcoronalView ,&SegClassCoronalView::paintedorremoved,m_objSegFemur, &ManualSegFemurProc::updateviews);
    connect(m_objSegFemur->m_objsagittalView ,&SegClassSagittalView::paintedorremoved,m_objSegFemur, &ManualSegFemurProc::updateviews);


    connect(m_objManualUI->undoButton, &QPushButton::clicked, this, [this]() {
        m_objSegFemur->m_objaxialView->UndoLastStroke();
    });
    connect(m_objManualUI->undoButton, &QPushButton::clicked, this, [this]() {
        m_objSegFemur->m_objcoronalView->UndoLastStroke();
    });

    connect(m_objManualUI->undoButton, &QPushButton::clicked, this, [this]() {
        m_objSegFemur->m_objsagittalView->UndoLastStroke();
    });

    //------------------------ TIBIA  CONNECTS -------------------//

    //commented
    m_objSegTibia->m_objsagittalView->setsagittalbrushsize(m_objManualUI->m_brushRadius);
    m_objSegTibia->m_objaxialView->setaxialbrushsize(m_objManualUI->m_brushRadius);
    m_objSegTibia->m_objcoronalView->setcoronalbrushsize(m_objManualUI->m_brushRadius);

    qDebug()<<"Sag brush radius"<<m_objSegTibia->m_objsagittalView->R<<"Axial"<<m_objSegTibia->m_objaxialView->R;


    connect(m_objManualUI->increaseBrushButton, &QPushButton::clicked, this, [=]() {
        if (m_objManualUI->m_brushRadius + m_objManualUI->step <= m_objManualUI->maxRadius) {
            m_objManualUI->m_brushRadius += m_objManualUI->step;
            m_objManualUI->brushValueLabel->setText(QString::number(m_objManualUI->m_brushRadius, 'f', 1) + " px");
            m_objSegTibia->m_objsagittalView->setsagittalbrushsize(m_objManualUI->m_brushRadius);
            m_objSegTibia->m_objaxialView->setaxialbrushsize(m_objManualUI->m_brushRadius);
            m_objSegTibia->m_objcoronalView->setcoronalbrushsize(m_objManualUI->m_brushRadius);
        }
    });

    connect(m_objManualUI->decreaseBrushButton, &QPushButton::clicked, this, [=]() {
        if (m_objManualUI->m_brushRadius - m_objManualUI->step >= m_objManualUI->minRadius) {
            m_objManualUI->m_brushRadius -= m_objManualUI->step;
            m_objManualUI->brushValueLabel->setText(QString::number(m_objManualUI->m_brushRadius, 'f', 1) + " px");
            m_objSegTibia->m_objsagittalView->setsagittalbrushsize(m_objManualUI->m_brushRadius);
            m_objSegTibia->m_objaxialView->setaxialbrushsize(m_objManualUI->m_brushRadius);
            m_objSegTibia->m_objcoronalView->setcoronalbrushsize(m_objManualUI->m_brushRadius);
        }
    });

    connect(m_objSegTibia->m_objaxialView ,&SegClassAxialView::paintedorremoved,m_objSegTibia, &ManualSegTibiaProc::updateviews);
    connect(m_objSegTibia->m_objcoronalView ,&SegClassCoronalView::paintedorremoved,m_objSegTibia, &ManualSegTibiaProc::updateviews);
    connect(m_objSegTibia->m_objsagittalView ,&SegClassSagittalView::paintedorremoved,m_objSegTibia, &ManualSegTibiaProc::updateviews);


    connect(m_objManualUI->undoButton, &QPushButton::clicked, this, [this]() {
        m_objSegTibia->m_objaxialView->UndoLastStroke();
    });
    connect(m_objManualUI->undoButton, &QPushButton::clicked, this, [this]() {
        m_objSegTibia->m_objcoronalView->UndoLastStroke();
    });

    connect(m_objManualUI->undoButton, &QPushButton::clicked, this, [this]() {
        m_objSegTibia->m_objsagittalView->UndoLastStroke();
    });


    //femur slider connects
    connect(m_objSegFemur->axialSlider, &QSlider::valueChanged, this, &ManualInterfaceClass::sliderAxialF);
    connect(m_objSegFemur->coronalSlider, &QSlider::valueChanged, this, &ManualInterfaceClass::sliderCorF);
    connect(m_objSegFemur->sagittalSlider, &QSlider::valueChanged, this, &ManualInterfaceClass::sliderSagF);

    //tibia slider connects
    connect(m_objSegTibia->axialSlider, &QSlider::valueChanged, this, &ManualInterfaceClass::sliderAxialT);
    connect(m_objSegTibia->coronalSlider, &QSlider::valueChanged, this, &ManualInterfaceClass::sliderCorT);
    connect(m_objSegTibia->sagittalSlider, &QSlider::valueChanged, this, &ManualInterfaceClass::sliderSagT);












    //    //for testing only
    //    QString   femblend = QDir::currentPath() + "/MLSegmentation_v4/output/Femur_Blend";
    //    QString   tibblend = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Blend";
    //    QString   browsepath = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Blend"; //dummy path //not used

    //    getBlendedDcmPath( femblend,  tibblend,  browsepath);






}

void ManualInterfaceClass::getBlendedDcmPath(QString femblend, QString tibblend, QString browsepath)
{
    qDebug() << "getBlendedDcmPath"<<femblend<<tibblend;
    m_qstrMPRFemur = femblend;
    m_qstrMPRTibia = tibblend;

    emit signalDicomBlend(m_qstrMPRFemur,m_qstrMPRTibia);
}

void ManualInterfaceClass::changeMPRData(QString qstrFem, QString qstrTib)
{
    qDebug() << "changeMPRData"<<qstrFem<<qstrTib;

    //QString   outputFemDir = QDir::currentPath() + "/MLSegmentation_v4/output/Femur_Blend";
    //QString   outputTibDir = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Blend";

    QString   outputFemDir = qstrFem;
    QString   outputTibDir = qstrTib;

    m_readerFemur = vtkSmartPointer<vtkDICOMImageReader>::New();
    m_readerFemur->SetDirectoryName(outputFemDir.toStdString().c_str());
    m_readerFemur->Update();
    qDebug()<<"10 c"<<outputFemDir.toStdString().c_str();

    m_readerTibia = vtkSmartPointer<vtkDICOMImageReader>::New();
    m_readerTibia->SetDirectoryName(outputTibDir.toStdString().c_str());
    m_readerTibia->Update();
    qDebug()<<"10 d"<<outputTibDir.toStdString().c_str();

    qDebug() << "end of chanegMPRPath";

    //for femur slider
    m_readerFemur->GetOutput()->GetDimensions(dimsF);
    m_readerFemur->GetOutput()->GetSpacing(spacingF);
    m_readerFemur->GetOutput()->GetOrigin(originF);
    qDebug() << "obtained values - F"<<spacingF[0]<<originF[0];

    //for femur slider
    m_readerTibia->GetOutput()->GetDimensions(dimsT);
    m_readerTibia->GetOutput()->GetSpacing(spacingT);
    m_readerTibia->GetOutput()->GetOrigin(originT);
    qDebug() << "obtained values - T"<<spacingT[0]<<originT[0];

    m_objSegFemur->VolumeRendering(m_readerFemur, "f");
    m_objSegTibia->VolumeRendering(m_readerTibia, "t");

    updateMPRFemur();
    updateMPRTibia();

    m_qswMPR->setCurrentIndex(0);


    emit signalLoadMPRDone();
}

void ManualInterfaceClass::onSegmentClicked()
{
    qDebug() << "onSegmentClicked";
    m_objManualUI->segmentButton->setChecked(true);

    if (m_isFemurSelected)
        m_objSegFemur->onSegmentFemurClicked(); // call Femur segmentation
    else
        m_objSegTibia->onSegmentTibiaClicked(); // call Tibia segmentation

    m_objManualUI->segmentButton->setChecked(false);
}

void ManualInterfaceClass::updateMPRFemur()
{
    qDebug() << "updateFem";

    // Axial's Callback
    cbk->IPW[2] = m_objSegFemur->m_objthreeD->planeWidget[2];
    m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->SetResliceCursor(m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());
    cbk->RCW[2] = m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget();

    cbk->RIV[0] = m_objSegFemur->m_objcoronalView->m_ResliceImageViewerCoronal;
    cbk->RIV[1] = m_objSegFemur->m_objsagittalView->m_ResliceImageViewerSagittal;
    cbk->RIV[2] = m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial;

    m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbk);
    m_objSegFemur->m_objthreeD->planeWidget[2]->AddObserver(vtkCommand::InteractionEvent, cbk);
    m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbk, 1.0);

    // Coronal's Callback
    cbk->IPW[0] = m_objSegFemur->m_objthreeD->planeWidget[0];
    cbk->RCW[0] = m_objSegFemur->m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget();

    m_objSegFemur->m_objcoronalView->m_ResliceImageViewerCoronal->SetResliceCursor(m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());
    m_objSegFemur->m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbk);
    m_objSegFemur->m_objthreeD->planeWidget[0]->AddObserver(vtkCommand::InteractionEvent, cbk);
    m_objSegFemur->m_objcoronalView->m_ResliceImageViewerCoronal->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbk, 1.0);

    // Sagittal's Callback
    cbk->IPW[1] = m_objSegFemur->m_objthreeD->planeWidget[1];
    cbk->RCW[1] = m_objSegFemur->m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget();

    m_objSegFemur->m_objsagittalView->m_ResliceImageViewerSagittal->SetResliceCursor(m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());
    m_objSegFemur->m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbk);
    m_objSegFemur->m_objthreeD->planeWidget[1]->AddObserver(vtkCommand::InteractionEvent, cbk);
    m_objSegFemur->m_objsagittalView->m_ResliceImageViewerSagittal->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbk, 1.0);

    m_objSegFemur->m_objsagittalView->m_ResliceImageViewerSagittal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbk);
    m_objSegFemur->m_objcoronalView->m_ResliceImageViewerCoronal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbk);
    m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbk);

    qDebug() << "End of volumerendering:";

}

void ManualInterfaceClass::updateMPRTibia()
{
    qDebug() << "updateTib o";

    // Axial's Callback
    cbkTibia->IPW[2] = m_objSegTibia->m_objthreeD->planeWidget[2];
    m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->SetResliceCursor(m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());
    cbkTibia->RCW[2] = m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget();

    cbkTibia->RIV[0] = m_objSegTibia->m_objcoronalView->m_ResliceImageViewerCoronal;
    cbkTibia->RIV[1] = m_objSegTibia->m_objsagittalView->m_ResliceImageViewerSagittal;
    cbkTibia->RIV[2] = m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial;

    m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbkTibia);
    m_objSegTibia->m_objthreeD->planeWidget[2]->AddObserver(vtkCommand::InteractionEvent, cbkTibia);
    m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbkTibia, 1.0);

    // Coronal's Callback
    cbkTibia->IPW[0] = m_objSegTibia->m_objthreeD->planeWidget[0];
    cbkTibia->RCW[0] = m_objSegTibia->m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget();

    m_objSegTibia->m_objcoronalView->m_ResliceImageViewerCoronal->SetResliceCursor(m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());
    m_objSegTibia->m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbkTibia);
    m_objSegTibia->m_objthreeD->planeWidget[0]->AddObserver(vtkCommand::InteractionEvent, cbkTibia);
    m_objSegTibia->m_objcoronalView->m_ResliceImageViewerCoronal->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbkTibia, 1.0);

    // Sagittal's Callback
    cbkTibia->IPW[1] = m_objSegTibia->m_objthreeD->planeWidget[1];
    cbkTibia->RCW[1] = m_objSegTibia->m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget();

    m_objSegTibia->m_objsagittalView->m_ResliceImageViewerSagittal->SetResliceCursor(m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());
    m_objSegTibia->m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbkTibia);
    m_objSegTibia->m_objthreeD->planeWidget[1]->AddObserver(vtkCommand::InteractionEvent, cbkTibia);
    m_objSegTibia->m_objsagittalView->m_ResliceImageViewerSagittal->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbkTibia, 1.0);

    m_objSegTibia->m_objsagittalView->m_ResliceImageViewerSagittal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbkTibia);
    m_objSegTibia->m_objcoronalView->m_ResliceImageViewerCoronal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbkTibia);
    m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbkTibia);

    qDebug() << "End of volumerendering:";
}


void ManualInterfaceClass::sliderAxialF(int value)
{
    int zSlice = static_cast<int>((value / 100.0) * (dimsF[2] - 1));

    double zPos = originF[2] + zSlice * spacingF[2];

    // Get current reslice cursor center and set new Z
    double center[3];
    m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor()->GetCenter(center);
    center[2] = zPos;

    // Update reslice cursor center
    m_objSegFemur->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor()->SetCenter(center);

    // Refresh all views
    for (int i = 0; i < 3; ++i)
        cbk->RCW[i]->Render();

    qDebug() << "axialSlider zpos:" << zPos;
}


void ManualInterfaceClass::sliderCorF(int value)
{
    int ySlice = static_cast<int>((value / 100.0) * (dimsF[1] - 1));
    double yPos = originF[1] + ySlice * spacingF[1];

    double center[3];
    m_objSegFemur->m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursor()->GetCenter(center);
    center[1] = yPos;

    m_objSegFemur->m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursor()->SetCenter(center);

    for (int i = 0; i < 3; ++i)
        cbk->RCW[i]->Render();

    qDebug() << "coronalSlider ypos:" << yPos;
}

void ManualInterfaceClass::sliderSagF(int value)
{
    int xSlice = static_cast<int>((value / 100.0) * (dimsF[0] - 1));
    double xPos = originF[0] + xSlice * spacingF[0];

    double center[3];
    m_objSegFemur->m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursor()->GetCenter(center);
    center[0] = xPos;

    m_objSegFemur->m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursor()->SetCenter(center);

    for (int i = 0; i < 3; ++i)
        cbk->RCW[i]->Render();

    qDebug() << "sagittalSlider xpos:" << xPos;
}


void ManualInterfaceClass::sliderAxialT(int value)
{
    if (!m_objSegTibia->m_objaxialView || !m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial)
        return;

    vtkImageData* image = m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->GetInput();
    if (!image) return;

    //    int dims[3];
    //    double spacing[3], origin[3];
    //    image->GetDimensions(dims);
    //    image->GetSpacing(spacing);
    //    image->GetOrigin(origin);

    if (dimsT[2] <= 1) return;

    int zSlice = static_cast<int>((value / 100.0) * (dimsT[2] - 1));
    double zPos = originT[2] + zSlice * spacingT[2];

    double center[3];
    m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor()->GetCenter(center);
    center[2] = zPos;

    m_objSegTibia->m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor()->SetCenter(center);

    if (!cbkTibia) return;
    for (int i = 0; i < 3; ++i)
    {
        if (!cbkTibia->RCW[i]) continue;
        cbkTibia->RCW[i]->Render();
    }

    qDebug() << "axialSlider zSlice:" << zSlice << " zPos:" << zPos;
}

void ManualInterfaceClass::sliderCorT(int value)
{
    int ySlice = static_cast<int>((value / 100.0) * (dimsT[1] - 1));
    double yPos = originT[1] + ySlice * spacingT[1];

    double center[3];
    m_objSegTibia->m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursor()->GetCenter(center);
    center[1] = yPos;

    m_objSegTibia->m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursor()->SetCenter(center);

    for (int i = 0; i < 3; ++i)
        cbkTibia->RCW[i]->Render();

    qDebug() << "coronalSlider ypos:" << yPos;
}

void ManualInterfaceClass::sliderSagT(int value)
{
    int xSlice = static_cast<int>((value / 100.0) * (dimsT[0] - 1));
    double xPos = originT[0] + xSlice * spacingT[0];

    double center[3];
    m_objSegTibia->m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursor()->GetCenter(center);
    center[0] = xPos;

    m_objSegTibia->m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursor()->SetCenter(center);

    for (int i = 0; i < 3; ++i)
        cbkTibia->RCW[i]->Render();

    qDebug() << "sagittalSlider xpos:" << xPos;
}













//dont delete
//void ManualInterfaceClass::segTabChanged(int index)
//{
//    qDebug() << "segTabChanged" << index;

//    m_tabIndex = index;

//    vtkSmartPointer<vtkActor> femurActor = m_objSegFemur->m_objthreeD->GetFemurActor();
//    vtkSmartPointer<vtkActor> tibiaActor = m_objSegTibia->m_objthreeD->GetTibiaActor();

//    if(m_blLoad)// == true)
//    {
//        qDebug() << "changeMPRData FIRST TIME";
//        m_blLoad = false;
//        qDebug() << "tab - femur";


//        m_objSegFemur->VolumeRendering(m_readerFemur, "f");

//        vtkSmartPointer<vtkActor> femurActor = m_objSegFemur->m_objthreeD->GetFemurActor();
//        m_objSegFemur->m_objthreeD->m_3DRenderer->AddActor(femurActor);
//        m_objSegFemur->m_objthreeD->m_3DRenderer->ResetCamera();
//        m_objSegFemur->m_objthreeD->m_3DRenderWindow->Render();

//        emit signalLoadMPRDone();
//    }

//    else
//    {
//        qDebug() << "changeMPRData SECOND, THIRD TIME..."<<m_blLoad;

//        //uncomment
//        try {
//            if (m_objSegFemur->m_objaxialView) {
//                qDebug() <<"a";
//                delete m_objSegFemur->m_objaxialView;
//                m_objSegFemur->m_objaxialView = nullptr;
//            }
//            if (m_objSegFemur->m_objcoronalView) {
//                qDebug() <<"c";
//                delete m_objSegFemur->m_objcoronalView;
//                m_objSegFemur->m_objcoronalView = nullptr;
//            }

//            if (m_objSegFemur->m_objsagittalView) {
//                qDebug() <<"s";
//                delete m_objSegFemur->m_objsagittalView;
//                m_objManualProc->m_objsagittalView = nullptr;
//            }

//            if (m_objManualProc->m_objthreeD) {
//                qDebug() <<"3";
//                delete m_objManualProc->m_objthreeD;
//                m_objManualProc->m_objthreeD = nullptr;
//            }

//            m_objManualProc->m_objaxialView = new SegClassAxialView();
//            m_objManualProc->m_objcoronalView = new SegClassCoronalView();
//            m_objManualProc->m_objsagittalView = new SegClassSagittalView();
//            m_objManualProc->m_objthreeD = new SegClassThreeD();

//            qDebug() <<"4";
//            m_objManualProc->viewerGrid->addWidget(m_objManualProc->m_objaxialView->m_VTKWidgetAxial, 0, 0);
//            m_objManualProc->viewerGrid->addWidget(m_objManualProc->m_objcoronalView->m_VTKWidgetCoronal, 0, 1);
//            m_objManualProc->viewerGrid->addWidget(m_objManualProc->m_objsagittalView->m_VTKWidgetSagittal, 1, 0);
//            m_objManualProc->viewerGrid->addWidget(m_objManualProc->m_objthreeD->m_VTK3DWidget, 1, 1);

//            m_objManualProc->m_objthreeD->RemoveBoneActor();

//            qDebug() <<"5 3";

//            // Set initial brush size for each view

//            m_objManualProc->m_objsagittalView->setsagittalbrushsize(m_objManualUI->m_brushRadius);
//            m_objManualProc->m_objaxialView->setaxialbrushsize(m_objManualUI->m_brushRadius);
//            m_objManualProc->m_objcoronalView->setcoronalbrushsize(m_objManualUI->m_brushRadius);

//            qDebug() <<"6";

//            connect(m_objManualUI->increaseBrushButton, &QPushButton::clicked, this, [=]() {
//                if (m_objManualUI->m_brushRadius + m_objManualUI->step <= m_objManualUI->maxRadius) {
//                    m_objManualUI->m_brushRadius += m_objManualUI->step;
//                    m_objManualUI->brushValueLabel->setText(QString::number(m_objManualUI->m_brushRadius, 'f', 1) + " px");
//                    m_objManualProc->m_objsagittalView->setsagittalbrushsize(m_objManualUI->m_brushRadius);
//                    m_objManualProc->m_objaxialView->setaxialbrushsize(m_objManualUI->m_brushRadius);
//                    m_objManualProc->m_objcoronalView->setcoronalbrushsize(m_objManualUI->m_brushRadius);
//                }
//            });

//            connect(m_objManualUI->decreaseBrushButton, &QPushButton::clicked, this, [=]() {
//                if (m_objManualUI->m_brushRadius - m_objManualUI->step >= m_objManualUI->minRadius) {
//                    m_objManualUI->m_brushRadius -= m_objManualUI->step;
//                    m_objManualUI->brushValueLabel->setText(QString::number(m_objManualUI->m_brushRadius, 'f', 1) + " px");
//                    m_objManualProc->m_objsagittalView->setsagittalbrushsize(m_objManualUI->m_brushRadius);
//                    m_objManualProc->m_objaxialView->setaxialbrushsize(m_objManualUI->m_brushRadius);
//                    m_objManualProc->m_objcoronalView->setcoronalbrushsize(m_objManualUI->m_brushRadius);
//                }
//            });

//            qDebug() <<"m_objManualUI->m_spinBrushRadius->value()"<<m_objManualUI->m_spinBrushRadius->value();

//            qDebug() <<"7";

//            connect(m_objManualProc->m_objaxialView ,&SegClassAxialView::paintedorremoved,m_objManualProc, &ManualSegProc::updateviews);
//            connect(m_objManualProc->m_objcoronalView ,&SegClassCoronalView::paintedorremoved,m_objManualProc, &ManualSegProc::updateviews);
//            connect(m_objManualProc->m_objsagittalView ,&SegClassSagittalView::paintedorremoved,m_objManualProc, &ManualSegProc::updateviews);


//            if (m_tabIndex == 0)
//            {
//                qDebug() << "load femur MPR";
//                //m_objManualProc->RemoveBoneActor();
//                vtkSmartPointer<vtkActor> femurActor = m_objManualProc->m_objthreeD->GetFemurActor();
//                m_objManualProc->VolumeRendering(m_readerFemur, "f");

//                m_objManualProc->m_objthreeD->m_3DRenderer->AddActor(femurActor);
//                m_objManualProc->m_objthreeD->m_3DRenderer->ResetCamera();
//                m_objManualProc->m_objthreeD->m_3DRenderWindow->Render();


//                 qDebug() << "3d render 4 ";
//            }
//            else
//            {
//                qDebug() << "load tibia MPR";

//                //m_objManualProc->RemoveBoneActor();
//                vtkSmartPointer<vtkActor> tibiaActor = m_objManualProc->m_objthreeD->GetTibiaActor();
//                m_objManualProc->VolumeRendering(m_readerTibia, "t");

//                m_objManualProc->m_objthreeD->m_3DRenderer->AddActor(tibiaActor);
//                m_objManualProc->m_objthreeD->m_3DRenderer->ResetCamera();
//                m_objManualProc->m_objthreeD->m_3DRenderWindow->Render();
//            }

//            qDebug() <<"8";
//        }

//        catch (const std::exception& e)
//        {
//            qDebug() << "Exception caught during tab switch:" << e.what();
//        }
//        catch (...)
//        {
//            qDebug() << "Unknown crash occurred during tab switch!";
//        }
//    }
//}
