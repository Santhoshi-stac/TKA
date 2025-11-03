#include "reginterfaceimgless.h"

RegInterfaceImgless::RegInterfaceImgless(QWidget *parent) : QWidget(parent)
{
    SPDLOG_INFO("RegInterfaceClass imageless");
    qDebug()<<"RegInterfaceClass";

    //initialise class objects
    m_objCheckptImgless = new CheckpointImgless;
    m_objRegUIImgless = new  RegUIImageless;
    m_objRegImplmtImgless = new RegImplImageless;
    m_objVerifImgless = new VerificationImageless;

    //add fiducial marker class
    //    m_objfiducialsWindow = new fiducialswindow;
    //    m_objRegUI->m_qvtkToolwin->SetRenderWindow(m_objfiducialsWindow->m_openGLToolWin);

    m_qswDisplay = new QStackedWidget;
    m_qswDisplay->insertWidget(0,m_objRegImplmtImgless); //reg implementation class
    m_qswDisplay->insertWidget(1,m_objVerifImgless); //verific widget class
    m_qswDisplay->insertWidget(2,m_objCheckptImgless); //checkpoint widget class

    m_qswDisplay->setCurrentIndex(2);

    QVBoxLayout *mainVLayout = new QVBoxLayout;
    mainVLayout->addWidget(m_qswDisplay,79);
    mainVLayout->addWidget(m_objRegUIImgless->m_progressBar,1);
    mainVLayout->addWidget(m_objRegUIImgless->m_qswThumbnail,20);


    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addLayout(mainVLayout,75);
    mainLayout->addWidget(m_objRegUIImgless ,25);
    this->setLayout(mainLayout);

    connect(m_objRegUIImgless, &RegUIImageless::signalTableSelection,
            this,&RegInterfaceImgless::itemSelectedInTable);

    connect(m_objRegUIImgless->m_qtbwRegistration,&QTabWidget::currentChanged,
            this,&RegInterfaceImgless::regTabChanged);
    regTabChanged(0);  //force emit Femur tab selected signal






    //get which thumbnail was selected
    connect(m_objRegUIImgless, &RegUIImageless::signalThumbnailSelection,
            m_objRegImplmtImgless,&RegImplImageless::thumbnailSelected);
    // connect(m_objRegUIImgless, &RegUIImageless::signalThumbnailSelection,
    //       this,&RegInterfaceImgless::slotRender);

    connect(m_objRegImplmtImgless, &RegImplImageless::signalVerificationUi,
            m_objVerifImgless, &VerificationImageless::slotShowTransformedPoints);

    connect(m_objRegImplmtImgless, &RegImplImageless::signalshowdelete,
            m_objRegUIImgless, &RegUIImageless::showDeleteButton);
    connect(m_objRegImplmtImgless, &RegImplImageless::signalhidedelete,
            m_objRegUIImgless, &RegUIImageless::hideDeleteButton);
    // capture button click,press and release event
    connect(m_objRegUIImgless->m_qpbCaptureReg, &QPushButton::clicked,
            m_objRegImplmtImgless,&RegImplImageless::onCaptureClicked);
    connect(m_objRegUIImgless->m_qpbCaptureReg, &QPushButton::pressed,
            m_objRegImplmtImgless,&RegImplImageless::onCapturePressed);
    connect(m_objRegUIImgless->m_qpbCaptureReg, &QPushButton::released,
            m_objRegImplmtImgless,&RegImplImageless::onCaptureReleased);

    connect(m_objRegUIImgless->m_qpbVerifCheckpoint, &QPushButton::clicked, m_objRegImplmtImgless, &RegImplImageless::onVerifyCheckptClicked);

    //santhoshi
    connect(m_objRegImplmtImgless,  &RegImplImageless::rmsecalculated,
            m_objCheckptImgless, &CheckpointImgless::setRMSEValue);



    //    connect(m_objRegImplmtImgless, &RegImplImageless::signalCheckptCaptureClicked, m_objCheckptImgless, &Checkpoint::slotCheckptCaptureClicked);
    connect(m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::signalNumHipPtsCollected, m_objRegUIImgless, &RegUIImageless::slotNumHipPtsCollected);

    //santhoshi
    connect(m_objRegUIImgless, &RegUIImageless::progressbarCollectionComplete,
            m_objRegImplmtImgless, &RegImplImageless::slotProgressbarcompletioninstruction);

    connect(m_objRegImplmtImgless, &RegImplImageless::signalHipSelected_imless, m_objRegUIImgless, &RegUIImageless::visualiseProgressBar_imgless);
    connect(m_objRegImplmtImgless, &RegImplImageless::boneipacitybtn, m_objRegUIImgless, &RegUIImageless::visualiseboneopacity);

    connect(m_objRegUIImgless->m_qpbCaptureRegStatic, &QPushButton::clicked, this, &RegInterfaceImgless::onStaticClicked);

    connect(m_objRegImplmtImgless, &RegImplImageless::signalCurrentURL, this, &RegInterfaceImgless::slotCurrentURL);
    connect(m_objRegImplmtImgless, &RegImplImageless::signalSurfacePtCount, m_objRegUIImgless, &RegUIImageless::slotSurfacePtCount);

    connect(m_objRegImplmtImgless, &RegImplImageless::signalPolydata,
            m_objVerifImgless, &VerificationImageless::slotPolydata);
    connect(m_objRegImplmtImgless, &RegImplImageless::signalSurfaceThumbnail,
            m_objRegUIImgless, &RegUIImageless::slotSurfaceThumbnailStatus);
    //anagha
    connect(m_objRegImplmtImgless, &RegImplImageless::signalRegInstruction,
            m_objRegUIImgless, &RegUIImageless::slotThumbnailStatus);

    connect(m_objRegUIImgless,&RegUIImageless::typeofknee_signal,m_objRegImplmtImgless,&RegImplImageless::storing_typeOfknee);



    //----------------for footpedal implementation, mehnaz-----------------------------------------
    keyFilter = new KeyCEventFilter(this);

    connect(m_objRegImplmtImgless, &RegImplImageless::signalRegInstruction, this, [=](int m_windowID, int m_landmarkIndex, QString anatomy, bool done){
        qDebug() << "Is capture setting lambda " << done;
        if(done)
            m_objRegUIImgless->isCapture = false;
    });

    connect(keyFilter, &KeyCEventFilter::keyCPressed, this, [&](){
        if(m_objRegUIImgless->isCapture)
            m_objRegUIImgless->onCaptureClicked();
    });
    connect(keyFilter, &KeyCEventFilter::keyCPressed, this, [&](){
        if(m_objRegUIImgless->isCapture)
            m_objRegImplmtImgless->onCapturePressed();
    });
    connect(keyFilter, &KeyCEventFilter::keyCPressed, this, [&](){
        if(m_objRegUIImgless->isCapture)
            m_objRegImplmtImgless->onCaptureClicked();
    });
    connect(keyFilter, &KeyCEventFilter::keyCReleased, this, [&](){
        m_objRegImplmtImgless->onCaptureReleased();
    });
    connect(keyFilter, &KeyCEventFilter::keyCPressed, this, [&](){
        if(!m_objRegUIImgless->isCapture){
            m_objRegUIImgless->m_qpbNext->click();
            if(m_objRegUIImgless->m_qtbwRegistration->currentIndex() ==0){
                if(m_objRegUIImgless->m_qtableviewFemurReg->selectionModel()->currentIndex().row()!= 4)
                    m_objRegUIImgless->isCapture = true;
            }
            else{
                if(m_objRegUIImgless->m_qtableviewTibiaReg->selectionModel()->currentIndex().row()!= 4){
                    m_objRegUIImgless->isCapture = true;
                }
            }
        }
    });

    connect(m_objRegUIImgless->m_qtableviewRegFemur, &QListView::clicked, this, [&](){
        m_objRegUIImgless->isCapture = true;
        this->setFocusPolicy(Qt::StrongFocus);
        this->setFocus();
        this->installEventFilter(keyFilter);
    });
    connect(m_objRegUIImgless->m_qtableviewRegTibia, &QListView::clicked, this, [&](){
        m_objRegUIImgless->isCapture = true;
        this->setFocusPolicy(Qt::StrongFocus);
        this->setFocus();
        this->installEventFilter(keyFilter);
    });
    connect(m_objRegUIImgless->m_qtableviewFemurReg, &QListView::clicked, this, [&](){
        if(m_objRegUIImgless->m_qtableviewFemurReg->selectionModel()->currentIndex().row()== 4){
            m_objRegUIImgless->isCapture = false;
        }
        this->setFocusPolicy(Qt::StrongFocus);
        this->setFocus();
        this->installEventFilter(keyFilter);
    });
    connect(m_objRegUIImgless->m_qtableviewTibiaReg, &QListView::clicked, this, [&](){
        if(m_objRegUIImgless->m_qtableviewTibiaReg->selectionModel()->currentIndex().row()== 4){
            m_objRegUIImgless->isCapture = false;
        }
        this->setFocusPolicy(Qt::StrongFocus);
        this->setFocus();
        this->installEventFilter(keyFilter);
    });

    //----------------------------------------------------------------------------------------

    connect(m_objRegUIImgless->m_axisBtntoggle, &QPushButton::clicked,
            m_objRegImplmtImgless, [this](){ m_objVerifImgless->onAxisButtonClicked(); });

    //   connect(m_objRegUIImgless->m_boneopacBtnToggle, &QPushButton::clicked,
    //            m_objVerifImgless, &VerificationImageless::onBoneopacityBtnClicked);

    //    connect(m_objRegUIImgless->m_boneopacBtnToggle, &QPushButton::clicked,
    //            m_objRegImplmtImgless,&RegImplImageless::onBoneopacityBtnClickedreg);

    connect(m_objRegUIImgless->m_boneopacBtnToggle, &QPushButton::clicked,
            this, &RegInterfaceImgless::onBoneOpacityButtonClicked);



    connect(m_objRegImplmtImgless, &RegImplImageless::signalMarkItemDone, m_objRegUIImgless, &RegUIImageless::markItemDone);
    connect(m_objVerifImgless, &VerificationImageless::signalMarkItemDone, m_objRegUIImgless, &RegUIImageless::markItemDone);

    connect(m_objRegImplmtImgless, &RegImplImageless::signalMissingElementSelection, m_objRegUIImgless, &RegUIImageless::slotMissingElementSelection);

    connect(m_objRegImplmtImgless, &RegImplImageless::signalPath,
            m_objVerifImgless, &VerificationImageless::slotPath);


    connect (this,&RegInterfaceImgless:: signalSelectedAnatomy,  m_objRegImplmtImgless, &RegImplImageless::orientationmarker );




    connect(m_objRegImplmtImgless->m_objHipCenterUI_imgless, &HipCenterUI_imgless::signalClearProgress,
            m_objRegUIImgless, &RegUIImageless::slotClearProgress);

}


void RegInterfaceImgless::onStaticClicked()
{
    SPDLOG_INFO("onStaticClicked image less");
    qDebug()<<" static clicked image less "<<m_landmarkIndexINTRFC<<m_currentUrlINTRFC;

    if(m_landmarkIndexINTRFC == 1){
        static_clicked = 1;
        emit m_objRegImplmtImgless->signalPointCollectreq(m_currentUrlINTRFC, m_anatomyINTRFC);
    }
}


void RegInterfaceImgless::onBoneOpacityButtonClicked()
{
    if (m_isVerSel) {
        // Verification mode
        m_objVerifImgless->onBoneopacityBtnClicked();
    } else {
        // Registration mode
        m_objRegImplmtImgless->onBoneopacityBtnClickedreg();

    }
}




void RegInterfaceImgless::slotCurrentURL(QString currentUrl, QString m_anatomy, int m_landmarkIndex)
{

    SPDLOG_INFO("slotCurrentURL image less");
    if(m_landmarkIndex == 1 && m_anatomy == "Femur"){
        m_objRegUIImgless->m_qpbCaptureRegStatic->setVisible(true);

    }
    else {
        m_objRegUIImgless->m_qpbCaptureRegStatic->setVisible(false);
    }

    qDebug()<<" slotCurrentURL  ";

    m_currentUrlINTRFC = currentUrl;
    m_anatomyINTRFC = m_anatomy;
    m_landmarkIndexINTRFC = m_landmarkIndex;
}

void RegInterfaceImgless::slotWorkflowMode(QString qstrImageMode)
{
    SPDLOG_INFO("slotWorkflowMode image less");
    qDebug()<<" slotWorkflowMode in reg interface "<<m_qstrImageMode;

    m_qstrImageMode = qstrImageMode;
}

void RegInterfaceImgless::slotResetData()
{
    SPDLOG_INFO("Reseting registration and verification");

    QString currentDir = QDir::currentPath();

    QDir dir(currentDir);
    if (!dir.exists("BoneModel")) {
        dir.mkdir("BoneModel");
    }

    QString femurpath = dir.filePath("BoneModel/FemurImageLess.stl");
    QString tibiapath = dir.filePath("BoneModel/TibiaImageLess.stl");

    QFile femurFile(femurpath);
    if (femurFile.exists()) {
        if (!femurFile.remove()) {
            qDebug() << "Failed to delete femur file.";
        } else {
            qDebug() << "Femur file deleted successfully.";
        }
    }

    QFile tibiaFile(tibiapath);
    if (tibiaFile.exists()) {
        if (!tibiaFile.remove()) {
            qDebug() << "Failed to delete tibia file.";
        } else {
            qDebug() << "Tibia file deleted successfully.";
        }
    }

    auto emptyPolyData = vtkSmartPointer<vtkPolyData>::New();
    emptyPolyData->Initialize();  // ensures it has no points, no cells
    qDebug()<<" reset registration .. ";
    m_objRegUIImgless->m_progressBar->reset();
    m_objRegUIImgless->isNewReg = true;
    m_objRegUIImgless->loadNewData();

    m_objRegImplmtImgless->m_landmarkIndex = 1;
    m_objRegImplmtImgless->isRe_regDoneFem = false;
    m_objRegImplmtImgless->isRe_regDoneTib = false;
    m_objRegImplmtImgless->transStatus_f = true;

    regTabChanged(0);

    m_objRegUIImgless->initialThumbIndex = m_objRegUIImgless->modelRegFemur->index(0,0);

    // Set the item as selected; show in blue colour
    m_objRegUIImgless->m_qtableviewRegFemur->selectionModel()->select(m_objRegUIImgless->initialThumbIndex,
                                                                      QItemSelectionModel::Select | QItemSelectionModel::Rows);
    m_objRegUIImgless->m_qtableviewRegFemur->setCurrentIndex(m_objRegUIImgless->initialThumbIndex);
    m_objRegUIImgless->onItemClicked1(m_objRegUIImgless->initialThumbIndex);

    m_objRegUIImgless->initialThumbIndex = m_objRegUIImgless->modelRegTibia->index(0,0);
    m_objRegUIImgless->m_qtableviewRegTibia->selectionModel()->select(m_objRegUIImgless->initialThumbIndex,
                                                                      QItemSelectionModel::Select | QItemSelectionModel::Rows);
    m_objRegUIImgless->m_qtableviewRegTibia->setCurrentIndex(m_objRegUIImgless->initialThumbIndex);
    m_objRegUIImgless->onItemClicked3(m_objRegUIImgless->initialThumbIndex);

    m_objRegUIImgless->m_objCustomTableView->m_captureIndexes.clear();


    emit m_objRegUIImgless->signalTableSelection("Femur", 0);

    emit m_objRegUIImgless->signalThumbnailSelection("Femur Registration","R", 1);

    if (m_objRegImplmtImgless->m_pvtkRenderer->HasViewProp(m_objRegImplmtImgless->clippedActort)) {
        m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->clippedActort);
    }

    if (m_objRegImplmtImgless->m_pvtkRenderer->HasViewProp(m_objRegImplmtImgless->clippedActorf)) {
        m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->clippedActorf);
    }

    m_objRegImplmtImgless->femurdata->Initialize();
    m_objRegImplmtImgless->tibData->Initialize();


    for (auto &pt : m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsFemur_imgless_init) {
        pt.coordinates[0] = 0.0;           // reset coordinates
        pt.coordinates[1] = 0.0;
        pt.coordinates[2] = 0.0;
    }

    for (auto &pt : m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsFemur_imgless) {
        pt.coordinates[0] = 0.0;           // reset coordinates
        pt.coordinates[1] = 0.0;
        pt.coordinates[2] = 0.0;
    }

    for (auto &pt : m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsTibia_imgless_init) {
        pt.coordinates[0] = 0.0;           // reset coordinates
        pt.coordinates[1] = 0.0;
        pt.coordinates[2] = 0.0;
    }

    for (auto &pt : m_objRegImplmtImgless->m_objBoneScaling->worldlandmarkPointsTibia_imgless) {
        pt.coordinates[0] = 0.0;           // reset coordinates
        pt.coordinates[1] = 0.0;
        pt.coordinates[2] = 0.0;
    }

    for (auto &pt : m_objVerifImgless->transformedLandmarks_verification) {
        pt.coordinates[0] = 0.0;           // reset coordinates
        pt.coordinates[1] = 0.0;
        pt.coordinates[2] = 0.0;
    }

    for (auto &pt : m_objVerifImgless->transformedLandmarks_verification_tibia) {
        pt.coordinates[0] = 0.0;           // reset coordinates
        pt.coordinates[1] = 0.0;
        pt.coordinates[2] = 0.0;
    }

    m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->m_surfaceGlyphActor_MedialDistal);
    m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->m_surfaceGlyphActor_LateralDistal);
    m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->m_surfaceGlyphActor_MedialPos);
    m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->m_surfaceGlyphActor_LateralPos);
    m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->m_surfaceGlyphActor_AntCortex);

    m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->m_surfaceGlyphActor_MedialPlat);
    m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->m_surfaceGlyphActor_LateralPlat);
    m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->m_surfaceGlyphActor_Tuberosity);

    for (size_t i = 0; i < m_objRegImplmtImgless->sphereActors_T.size(); ++i) {
        if (m_objRegImplmtImgless->sphereActors_T[i]) {
            m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->sphereActors_T[i]);
        }
    }

    for (size_t i = 0; i < m_objRegImplmtImgless->axisActors_T.size(); ++i) {
        if (m_objRegImplmtImgless->axisActors_T[i]) {
            m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(m_objRegImplmtImgless->axisActors_T[i]);
        }
    }

    for (auto& actor : m_objRegImplmtImgless->sphereActors_F) {
        if (actor) {
            m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(actor);
        }
    }

    for (auto& actor : m_objRegImplmtImgless->axisActors_F) {
        if (actor) {
            m_objRegImplmtImgless->m_pvtkRenderer->RemoveActor(actor);
        }
    }
    m_objRegImplmtImgless->sphereActors_F.clear();
    m_objRegImplmtImgless->sphereActors_T.clear();


    /// clearing verification
    m_objVerifImgless->rmseTextActor->SetInput("\n  RMSE           \n");

    m_objRegImplmtImgless->m_landmarkMeshesFem.clear();
    m_objRegImplmtImgless->m_landmarkMeshesTib.clear();
    m_objRegImplmtImgless->appendPatchFemur->RemoveAllInputs();
    m_objRegImplmtImgless->appendPatchFemur->GetOutput()->ShallowCopy(emptyPolyData);
    m_objRegImplmtImgless->appendPatchFemur->Update();
    m_objRegImplmtImgless->appendPatchTibia->RemoveAllInputs();
    m_objRegImplmtImgless->appendPatchTibia->GetOutput()->ShallowCopy(emptyPolyData);
    m_objRegImplmtImgless->appendPatchTibia->Update();

    emit m_objRegImplmtImgless->signalPolydata("Femur", emptyPolyData);
    emit m_objRegImplmtImgless->signalPatchPolydata("Femur", emptyPolyData);
    emit m_objRegImplmtImgless->signalPolydata("Tibia", emptyPolyData);
    emit m_objRegImplmtImgless->signalPatchPolydata("Tibia", emptyPolyData);

    m_objRegImplmtImgless->m_objBoneScaling->m_femurImagelessCaptured.clear();
    m_objRegImplmtImgless->m_objBoneScaling->m_tibiaImagelessCaptured.clear();

    m_objRegImplmtImgless->m_receivedCheckpointPositions = QVector<double>(3, 0.0);
    m_objRegImplmtImgless->m_receivedCheckpointPositions_tibia = QVector<double>(3, 0.0);

    m_objRegImplmtImgless->isFemCheckPtDone = false;
    m_objRegImplmtImgless->isTibCheckPtDone = false;


    QModelIndex index = m_objRegUIImgless->m_qtableviewVerFemur->model()->index(0,0);
    m_objRegUIImgless->m_qtableviewVerFemur->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);

    QModelIndex indexT = m_objRegUIImgless->m_qtableviewVerTibia->model()->index(0,0);
    m_objRegUIImgless->m_qtableviewVerTibia->selectionModel()->setCurrentIndex(indexT, QItemSelectionModel::SelectCurrent);

    m_objRegUIImgless->isCapture = true;
}

//checks whether checkpoint/reg/verification is selected
void RegInterfaceImgless::itemSelectedInTable(const QString &anatomy, int tableIndex)
{
    qDebug()<<" item selected ";

    SPDLOG_INFO("itemSelectedInTable RegInterfaceImgless image less, {} {} ", anatomy.toUtf8().constData(), tableIndex );
    // Skip blank rows by adjusting the table index for non-blank items (even indices only: 0, 2, 4...)
    if (tableIndex % 2 == 0)
    {
        tableIndex /= 2;
    }

    //qDebug() << "itemSelectedInTable RegInterfaceImgless" << anatomy << tableIndex;
    m_objRegImplmtImgless->m_anatomy = anatomy;
    m_objRegImplmtImgless->m_windowID = tableIndex;

    emit signalSelectedAnatomy(anatomy);

    m_objRegUIImgless->m_anatomy = anatomy;
    m_objRegUIImgless->m_windowID = tableIndex;

    if (m_objRegImplmtImgless->m_anatomy == "Femur" || m_objRegImplmtImgless->m_anatomy == "Tibia")
    {
        m_objRegImplmtImgless->LandmarkNames = m_objRegImplmtImgless->readLandmarkNamesFromFile(m_objRegImplmtImgless->m_anatomy == "Femur" ? m_objRegImplmtImgless->femurLandmarklist : m_objRegImplmtImgless->TibiaLandmarklist);
        m_objRegImplmtImgless->LandmarkNamesVer = m_objRegImplmtImgless->readLandmarkNamesFromFile(m_objRegImplmtImgless->m_anatomy == "Femur" ? m_objRegImplmtImgless->femurLandmarklistVer : m_objRegImplmtImgless->TibiaLandmarklistVer);

        switch (tableIndex)
        {
        case 0:  // Checkpoint

            //reset ver selection sttus
            m_isVerSel = false;

            SPDLOG_INFO("itemSelectedInTable RegInterfaceImgless image less checkpoint");
            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(m_objRegImplmtImgless->m_anatomy == "Femur" ? 0 : 0);
            m_objRegUIImgless->m_qswThumbnail->hide();
            //  m_objVerifImgless->startRenderingTimerV->stop();
            m_objRegUIImgless->m_qpbCaptureReg->setVisible(true);
            m_objRegUIImgless->m_axisBtntoggle->setVisible(false);
            m_objRegUIImgless->m_boneopacBtnToggle->setVisible(false);
            m_qswDisplay->setCurrentIndex(2);
            m_objRegUIImgless->m_qpbVerifCheckpoint->setVisible(true);
            m_objCheckptImgless->m_qswCheckpt->setCurrentIndex(m_objRegImplmtImgless->m_anatomy == "Femur" ? 0 : 1);

            //onCheckpointClicked();//
            m_objRegImplmtImgless->m_regUiLandmarkName = m_objRegImplmtImgless->LandmarkNames[0];
            if(!m_objRegUIImgless->isFirstTime){
                m_objRegUIImgless->eventlogger->info("Registration {} Checkpoint", m_objRegImplmtImgless->m_anatomy.toStdString());
                m_objRegUIImgless->eventlogger->flush();
            }
            m_objRegUIImgless->m_qpbCaptureRegStatic->setVisible(false);

            m_objRegUIImgless->m_progressBar->setVisible(false);
            emit m_objRegImplmtImgless->signalHipSelected_imless(0);

            //emit m_objRegImplmtImgless->boneipacitybtn(0);

            if(m_objRegImplmtImgless->m_anatomy == "Femur"){
                if(m_objRegImplmtImgless->isFemCheckPtDone)
                    emit m_objRegImplmtImgless->signalRegInstruction(0, 3, m_objRegImplmtImgless->m_anatomy, true);
                else
                    emit m_objRegImplmtImgless->signalRegInstruction(0,0,"", false);
            }
            else {
                if(m_objRegImplmtImgless->isTibCheckPtDone)
                    emit m_objRegImplmtImgless->signalRegInstruction(0, 3, m_objRegImplmtImgless->m_anatomy, true);
                else
                    emit m_objRegImplmtImgless->signalRegInstruction(0,0,"", false);
            }

            break;

        case 1:  // Registration

            //reset ver selection status
            m_isVerSel = false;

            SPDLOG_INFO("itemSelectedInTable RegInterfaceImgless image less Registration");
            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(m_objRegImplmtImgless->m_anatomy == "Femur" ? 1 : 3);
            m_objRegUIImgless->m_qswThumbnail->show();
            m_qswDisplay->setCurrentIndex(0); //commented
            m_objRegUIImgless->m_qpbCaptureReg->setVisible(true);
            m_objRegUIImgless->m_qpbVerifCheckpoint->setVisible(false);
            m_objRegUIImgless->m_axisBtntoggle->setVisible(false);
            m_objRegUIImgless->m_boneopacBtnToggle->setVisible(false);

            //connect(m_objRegUIImgless->m_boneopacBtnToggle, &QPushButton::clicked,m_objRegImplmtImgless,&RegImplImageless::onBoneopacityBtnClickedreg);
            //            disconnect(m_objRegUIImgless->m_boneopacBtnToggle, &QPushButton::clicked,
            //                    m_objVerifImgless, &VerificationImageless::onBoneopacityBtnClicked);
            //             connect(m_objRegUIImgless->m_boneopacBtnToggle, &QPushButton::clicked,m_objRegImplmtImgless,&RegImplImageless::onBoneopacityBtnClickedreg);


            //anagha added 17-01-2025
            if(m_objRegImplmtImgless->m_anatomy == "Femur")
            {


                if( m_objRegUIImgless->m_blFRindex1 == true)
                {
                    qDebug()<<"Femur Reg index 1... first time"; SPDLOG_INFO("Femur Reg index 1... first time image less ");
                    m_objRegUIImgless->initialThumbIndex = m_objRegUIImgless->modelRegFemur->index(0,0);

                    // Set the item as selected; show in blue colour
                    m_objRegUIImgless->m_qtableviewRegFemur->selectionModel()->select(m_objRegUIImgless->initialThumbIndex,
                                                                                      QItemSelectionModel::Select | QItemSelectionModel::Rows);
                    m_objRegUIImgless->m_qtableviewRegFemur->setCurrentIndex(m_objRegUIImgless->initialThumbIndex);
                    m_objRegUIImgless->onItemClicked1(m_objRegUIImgless->initialThumbIndex);
                    m_objRegUIImgless->m_blFRindex1 = false; //reset flag after first time

                }
                else {
                    m_objRegUIImgless->m_qtableviewRegFemur->setCurrentIndex(m_objRegUIImgless->m_qtableviewRegFemur->currentIndex());
                    m_objRegUIImgless->onItemClicked1(m_objRegUIImgless->m_qtableviewRegFemur->currentIndex());
                }


            }


            else if(m_objRegImplmtImgless->m_anatomy == "Tibia")
            {
                if( m_objRegUIImgless->m_blTRindex1 == true)
                {
                    qDebug()<<"Tibia Reg index 1... first time";SPDLOG_INFO("Tibia Reg index 1... first time image less ");
                    m_objRegUIImgless->initialThumbIndex = m_objRegUIImgless->modelRegTibia->index(0,0);
                    m_objRegUIImgless->m_qtableviewRegTibia->selectionModel()->select(m_objRegUIImgless->initialThumbIndex,
                                                                                      QItemSelectionModel::Select | QItemSelectionModel::Rows);
                    m_objRegUIImgless->m_qtableviewRegTibia->setCurrentIndex(m_objRegUIImgless->initialThumbIndex);
                    m_objRegUIImgless->onItemClicked3(m_objRegUIImgless->initialThumbIndex);
                    m_objRegUIImgless->m_blTRindex1 = false; //reset flag after first time
                }
                else {
                    m_objRegUIImgless->m_qtableviewRegTibia->setCurrentIndex(m_objRegUIImgless->m_qtableviewRegTibia->currentIndex());
                    m_objRegUIImgless->onItemClicked3(m_objRegUIImgless->m_qtableviewRegTibia->currentIndex());
                }
                //                emit m_objRegImplmtImgless->signalShowFemur(false);
            }
            break;

        case 2:  // Verification
            SPDLOG_INFO("itemSelectedInTable RegInterfaceImgless image less Verification");

            m_isVerSel = true;

            //            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(m_objRegImplmtImgless->m_anatomy == "Femur" ? 2 : 4);
            m_qswDisplay->setCurrentIndex(1);
            //            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(0);

            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(m_objRegImplmtImgless->m_anatomy == "Femur" ? 0 : 0);
            m_objRegUIImgless->m_qswThumbnail->hide();


            m_objVerifImgless->tMatPtFemur = m_objRegImplmtImgless->eigenMatFem;
            m_objVerifImgless->tMatPtTibia = m_objRegImplmtImgless->eigenMatTib;

            m_objRegUIImgless->m_qpbCaptureReg->setVisible(false);
            m_objRegUIImgless->m_qpbCaptureRegStatic->setVisible(false);
            m_objRegUIImgless->m_qpbVerifCheckpoint->setVisible(false);
            m_objRegUIImgless->m_axisBtntoggle->setVisible(true);
            m_objRegUIImgless->m_boneopacBtnToggle->setVisible(true);
            //            connect(m_objRegUIImgless->m_boneopacBtnToggle, &QPushButton::clicked,
            //                     m_objVerifImgless, &VerificationImageless::onBoneopacityBtnClicked);

            //            disconnect(m_objRegUIImgless->m_boneopacBtnToggle, &QPushButton::clicked,
            //                    m_objRegImplmtImgless,&RegImplImageless::onBoneopacityBtnClickedreg);



            //connect(m_objRegUIImgless->m_boneopacBtnToggle, &QPushButton::clicked,
            // m_objRegImplmtImgless, [this](){ m_objVerifImgless->onBoneopacityBtnClicked(); });



            m_objRegUIImgless->m_progressBar->setVisible(false);
            emit m_objRegImplmtImgless->signalHipSelected_imless(0);

            emit signalimagelessreg(true); //mehnaz added

            //added on 17-01-2025 to set first index as selected
            if(m_objRegImplmtImgless->m_anatomy == "Femur")
            {
                if( m_objRegUIImgless->m_blFVindex1 == true)
                {
                    qDebug()<<"Femur Ver index 1... first time";SPDLOG_INFO("Femur Ver index 1... first time image less ");
                    m_objRegUIImgless->initialThumbIndex = m_objRegUIImgless->modelVerFemur->index(0,0);
                    m_objRegUIImgless->m_qtableviewVerFemur->selectionModel()->select(m_objRegUIImgless->initialThumbIndex,
                                                                                      QItemSelectionModel::Select | QItemSelectionModel::Rows);
                    m_objRegUIImgless->m_qtableviewVerFemur->setCurrentIndex(m_objRegUIImgless->initialThumbIndex);
                    m_objRegUIImgless->onItemClicked2(m_objRegUIImgless->initialThumbIndex);
                    m_objRegUIImgless->m_blFVindex1 = false; //reset flag after first time
                    m_objRegImplmtImgless->m_objBoneSizeCalculation->setFemurLandmarks(m_objVerifImgless->getFemurLandmarks());
                    m_objRegImplmtImgless-> m_objBoneSizeCalculation->landmarkDataSlotFromWorldCoordinatesFemur();

                }
                else {
                    m_objRegUIImgless->m_qtableviewVerFemur->setCurrentIndex(m_objRegUIImgless->m_qtableviewVerFemur->currentIndex());
                    m_objRegUIImgless->onItemClicked2(m_objRegUIImgless->m_qtableviewVerFemur->currentIndex());
                }
            }
            else if(m_objRegImplmtImgless->m_anatomy == "Tibia")
            {
                if( m_objRegUIImgless->m_blTVindex1 == true)
                {
                    qDebug()<<"Tibia Ver index 1... first time";SPDLOG_INFO("Tibia Ver index 1... first time image less ");
                    m_objRegUIImgless->initialThumbIndex = m_objRegUIImgless->modelVerTibia->index(0,0);
                    m_objRegUIImgless->m_qtableviewVerTibia->selectionModel()->select(m_objRegUIImgless->initialThumbIndex,
                                                                                      QItemSelectionModel::Select | QItemSelectionModel::Rows);
                    m_objRegUIImgless->m_qtableviewVerTibia->setCurrentIndex(m_objRegUIImgless->initialThumbIndex);
                    m_objRegUIImgless->onItemClicked4(m_objRegUIImgless->initialThumbIndex);
                    m_objRegUIImgless->m_blTVindex1 = false; //reset flag after first time
                    m_objRegImplmtImgless->m_objBoneSizeCalculation->setTibiaLandmarks( m_objVerifImgless->getTibiaLandmarks());
                    m_objRegImplmtImgless-> m_objBoneSizeCalculation->landmarkDataSlotFromWorldCoordinatesTibia();

                }
                else {
                    m_objRegUIImgless->m_qtableviewVerTibia->setCurrentIndex(m_objRegUIImgless->m_qtableviewVerTibia->currentIndex());
                    m_objRegUIImgless->onItemClicked4(m_objRegUIImgless->m_qtableviewVerTibia->currentIndex());
                }
            }

            m_objRegImplmtImgless->m_verUiLandmarkName = m_objRegImplmtImgless->LandmarkNamesVer[0];

            emit m_objRegImplmtImgless->signalVerificationUi(m_objRegImplmtImgless->m_anatomy, 1, m_objRegImplmtImgless->m_verUiLandmarkName);

            break;

        default:
            qDebug() << "Warning: Unknown tableIndex" << tableIndex;
            SPDLOG_WARN(" Unknown tableIndex image less , {}", tableIndex);
            break;
        }

        qDebug()<<"-------------------------------------Is verification selected?"<<m_isVerSel<<anatomy;
        SPDLOG_INFO("Is verification selected? {} {}",m_isVerSel, anatomy.toUtf8().constData());


        emit signalSelVer(m_isVerSel,anatomy,tableIndex); //emit ver sel status to mainwindow to trigger rmse calc
    }
    else
    {
        qDebug() << "Warning: Unknown anatomy" << anatomy;
        SPDLOG_WARN(" Unknown anatomy image less , {}", anatomy.toUtf8().constData());
    }

    update();
}

//    // Restore the last selected index when the tab is switched
void RegInterfaceImgless::regTabChanged(int index)
{
    qDebug()<<" tab changed ";
    SPDLOG_INFO("regTabChanged RegInterfaceImgless");

    if (index == 0) // Femur Tab
    {
        SPDLOG_INFO("regTabChanged imagless femur");
        m_objCheckptImgless->setRMSEValue(0.0);

        m_objRegUIImgless->isFemurSelected = true;

        m_objRegUIImgless->m_qtbwRegistration->setCurrentIndex(0);
        qDebug()<<"Tab changed to Femur**********";
        QModelIndex currentIndex = m_objRegUIImgless->m_qtableviewFemurReg->selectionModel()->currentIndex();
        if (!currentIndex.isValid())
        {
            SPDLOG_WARN("Invalid selection in femur");
            qDebug() << "Invalid selection in Femur";
            return;
        }
        int selectedRow = currentIndex.row();
        if (selectedRow % 2 == 0)
        {
            selectedRow /= 2;
        }

        if (selectedRow < 0 || selectedRow > 2) // Assuming only rows 0, 1, and 2 are valid
        {
            SPDLOG_WARN("Out-of-range selection for Femur with row");
            qDebug() << "Out-of-range selection for Femur with row" << selectedRow;
            return;
        }
        switch (selectedRow)
        {
        case 0:
            qDebug() << " case 0";
            SPDLOG_INFO("case 0");

            m_objRegUIImgless->m_progressBar->setVisible(false);
            emit m_objRegImplmtImgless->signalHipSelected_imless(0);
            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(0);
            m_objRegUIImgless->m_qswThumbnail->hide();
            m_objRegUIImgless->m_qpbVerifCheckpoint->setVisible(true);

            m_qswDisplay->setCurrentIndex(2);
            //m_objCheckptImglessImgless->setCheckpointImage("Femur");
            m_objCheckptImgless->m_qswCheckpt->setCurrentIndex(0);

            if(m_objRegImplmtImgless->isFemCheckPtDone)
                emit m_objRegImplmtImgless->signalRegInstruction(0, 1, m_objRegImplmtImgless->m_anatomy, true);

            break;
        case 1:
            qDebug() << " case 1";
            SPDLOG_INFO("case 1");

            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(1);
            m_objRegUIImgless->m_qswThumbnail->show();
            m_qswDisplay->setCurrentIndex(0);

            break;
        case 2:
            qDebug() << " case 2";
            SPDLOG_INFO("case 2");

            //            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(2);
            //            m_objRegUIImgless->m_qswThumbnail->show();

            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(0);
            m_objRegUIImgless->m_qswThumbnail->hide();

            m_qswDisplay->setCurrentIndex(1);

            m_objRegUIImgless->m_progressBar->setVisible(false);
            emit m_objRegImplmtImgless->signalHipSelected_imless(0);

            break;
        }

        emit m_objRegUIImgless->signalTableSelection("Femur", selectedRow * 2);

        // render only if data is present
        if (m_objRegImplmtImgless->bool_dataLoaded)
        {
            //            emit m_objRegImplmtImgless->signalShowFemur(true);
            m_objRegImplmtImgless->m_landmarkIndex = m_objRegImplmtImgless->m_FemurLastThumbnailIndex;
            m_objRegImplmtImgless->onRegistrationClicked();
        }

    }

    else if (index == 1) // Tibia Tab
    {
        SPDLOG_INFO("regTabChanged imagless Tibia");
        m_objCheckptImgless->setRMSEValue(0.0);

        m_objRegUIImgless->isFemurSelected = false;

        m_objRegUIImgless-> m_qtbwRegistration->setCurrentIndex(1);
        qDebug()<<"Tab changed to Tibia********";
        QModelIndex currentIndex = m_objRegUIImgless->m_qtableviewTibiaReg->selectionModel()->currentIndex();
        if (!currentIndex.isValid())
        {
            SPDLOG_INFO("Invalid selection in Tibia");
            qDebug() << "Invalid selection in Tibia";
            return;
        }
        int selectedRow = currentIndex.row();
        if (selectedRow % 2 == 0)
        {
            selectedRow /= 2;
        }
        //qDebug()<<"selectedRow in T"<<selectedRow;
        if (selectedRow < 0 || selectedRow > 2) // Assuming only rows 0, 1, and 2 are valid
        {
            SPDLOG_INFO("Out-of-range selection for Tibia with row");
            qDebug() << "Out-of-range selection for Tibia with row" << selectedRow;
            return;
        }
        switch (selectedRow)
        {
        case 0:
            qDebug() << " case 0";
            SPDLOG_INFO("case 0");
            m_objRegUIImgless->m_qpbVerifCheckpoint->setVisible(true);

            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(0);
            m_objRegUIImgless->m_qswThumbnail->hide();
            m_qswDisplay->setCurrentIndex(2);

            m_objRegUIImgless->m_progressBar->setVisible(false);
            emit m_objRegImplmtImgless->signalHipSelected_imless(0);
            m_objCheckptImgless->m_qswCheckpt->setCurrentIndex(1);

            if(m_objRegImplmtImgless->isTibCheckPtDone)
                emit m_objRegImplmtImgless->signalRegInstruction(0, 1, m_objRegImplmtImgless->m_anatomy, true);

            break;
        case 1:
            qDebug() << " case 1";
            SPDLOG_INFO("case 1");

            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(3);
            m_objRegUIImgless->m_qswThumbnail->show();
            m_qswDisplay->setCurrentIndex(0);
            //here
            //            emit m_objRegUI->signalThumbnailSelection("Tibia Registration","R", m_objRegImplmtImgless->m_TibiaLastThumbnailIndex);

            break;
        case 2:

            qDebug() << " case 2";
            SPDLOG_INFO("case 2");

            //            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(4);
            //            m_objRegUIImgless->m_qswThumbnail->show();

            m_objRegUIImgless->m_qswThumbnail->setCurrentIndex(0);
            m_objRegUIImgless->m_qswThumbnail->hide();

            m_qswDisplay->setCurrentIndex(1);

            m_objRegUIImgless->m_progressBar->setVisible(false);
            emit m_objRegImplmtImgless->signalHipSelected_imless(0);

            break;
        }

        //qDebug() << "Thumbnail stack index for Tibia:" << m_qswThumbnail->currentIndex();
        emit m_objRegUIImgless->signalTableSelection("Tibia", selectedRow * 2);

        if (m_objRegImplmtImgless->bool_dataLoaded)
        {
            //            emit m_objRegImplmtImgless->signalShowFemur(false);
            m_objRegImplmtImgless->m_landmarkIndex = m_objRegImplmtImgless->m_TibiaLastThumbnailIndex;
            m_objRegImplmtImgless->onRegistrationClicked();
        }


    }
}

void RegInterfaceImgless::startRender(/*QString from, QString item, int landmarkIndex*/)
{
    SPDLOG_INFO("startRender");
    qDebug()<<" slotRender ";
    m_objRegImplmtImgless->startRenderingTimerR->start();
    m_objVerifImgless->startRenderingTimerV->start();

}


void RegInterfaceImgless::stopRender()
{
    SPDLOG_INFO("stopRender");
    qDebug()<<" stop render in imageless reg ";
    m_objRegImplmtImgless->startRenderingTimerR->stop();
    m_objVerifImgless->startRenderingTimerV->stop();
}
