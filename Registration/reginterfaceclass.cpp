#include "reginterfaceclass.h"

RegInterfaceClass::RegInterfaceClass(QWidget *parent) : QWidget(parent)
{
    qDebug()<<"RegInterfaceClass";
    SPDLOG_INFO("RegInterfaceClass");
    //initialise class objects
    m_objRegUI = new RegistrationUI;
    m_objCheckpt = new CheckpointImg;
    m_objRegImplmt = new RegImplementation;
    m_objVerificationUi = new verificationui;

    //add fiducial marker class
    //    m_objfiducialsWindow = new fiducialswindow;

    //    m_objRegUI->m_qvtkToolwin->SetRenderWindow(m_objfiducialsWindow->m_openGLToolWin);

    m_qswDisplay = new QStackedWidget;
    m_qswDisplay->insertWidget(0,m_objRegImplmt); //reg implementation class
    m_qswDisplay->insertWidget(1,m_objVerificationUi); //verific widget class
    m_qswDisplay->insertWidget(2,m_objCheckpt); //checkpoint widget class
    m_qswDisplay->setCurrentIndex(2);

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(m_qswDisplay,75);
    mainLayout->addWidget(m_objRegUI,25);
    this->setLayout(mainLayout);

    connect(m_objRegUI, &RegistrationUI::signalTableSelection,
            this,&RegInterfaceClass::itemSelectedInTable);

    connect(m_objRegUI->m_qtbwRegistration,&QTabWidget::currentChanged,
            this,&RegInterfaceClass::regTabChanged);
    regTabChanged(0);  //force emit Femur tab selected signal

    //get which thumbnail was selected
    connect(m_objRegUI, &RegistrationUI::signalThumbnailSelection,
            m_objRegImplmt,&RegImplementation::thumbnailSelected);
  //  connect(m_objRegUI, &RegistrationUI::signalThumbnailSelection,
       //     this,&RegInterfaceClass::slotRender);

    connect(m_objRegImplmt, &RegImplementation::signalVerificationUi,
            m_objVerificationUi, &verificationui::slotShowTransformedPoints);


    connect(m_objRegImplmt, &RegImplementation::signalshowdelete,
            m_objRegUI, &RegistrationUI::showDeleteButton);
    connect(m_objRegImplmt, &RegImplementation::signalhidedelete,
            m_objRegUI, &RegistrationUI::hideDeleteButton);
    // capture button click,press and release event
    connect(m_objRegUI->m_qpbCaptureReg, &QPushButton::clicked,
            m_objRegImplmt,&RegImplementation::onCaptureClicked);
    connect(m_objRegUI->m_qpbCaptureReg, &QPushButton::pressed,
            m_objRegImplmt,&RegImplementation::onCapturePressed);
    connect(m_objRegUI->m_qpbCaptureReg, &QPushButton::released,
            m_objRegImplmt,&RegImplementation::onCaptureReleased);


    //delete button press event//anu
    connect(m_objRegUI->m_qpbDeleteReg, &QPushButton::clicked, m_objRegImplmt, &RegImplementation::onDeleteClicked);


    connect(m_objRegUI->m_qpbCaptureRegStatic, &QPushButton::clicked, this, &RegInterfaceClass::onStaticClicked);

    //    connect(m_objRegImplmt, &RegImplementation::signalCheckptCaptureClicked, m_objCheckpt, &Checkpoint::slotCheckptCaptureClicked);
    connect(m_objRegImplmt->m_objHipCenterUI, &HipCenterUI::signalNumHipPtsCollected, m_objRegUI, &RegistrationUI::slotNumHipPtsCollected);

    connect(m_objRegImplmt, &RegImplementation::signalHipSelected, m_objRegUI, &RegistrationUI::visualiseProgressBar);



    connect(m_objRegImplmt, &RegImplementation::signalShowFemur, m_objRegImplmt, &RegImplementation::slotShowFemur);
    connect(m_objRegImplmt, &RegImplementation::signalCurrentURL, this, &RegInterfaceClass::slotCurrentURL);




    //anagha
    connect(m_objRegImplmt, &RegImplementation::signalRegInstruction,
            m_objRegUI, &RegistrationUI::slotThumbnailStatus);

    connect(m_objRegImplmt, &RegImplementation::signalSurfaceThumbnail,
            m_objRegUI, &RegistrationUI::slotSurfaceThumbnailStatus);

}


void RegInterfaceClass::onStaticClicked()
{
    qDebug()<<" static clicked img based "<<m_landmarkIndexINTRFC<<m_currentUrlINTRFC;
    SPDLOG_INFO("onStaticClicked");

    if(m_landmarkIndexINTRFC == 1){
    static_clicked_image = 1;
    m_objRegImplmt->objjsonOtherData.sendRequestOther(m_currentUrlINTRFC, m_anatomyINTRFC);
    }
}

void RegInterfaceClass::slotCurrentURL(QString currentUrl, QString m_anatomy, int m_landmarkIndex)
{

     SPDLOG_INFO("slotCurrentURL");
    if(m_landmarkIndex == 1 && m_anatomy == "Femur"){
    m_objRegUI->m_qpbCaptureRegStatic->setVisible(true);

    }
    else {
        m_objRegUI->m_qpbCaptureRegStatic->setVisible(false);

    }

    qDebug()<<" slotCurrentURL  ";

    m_currentUrlINTRFC = currentUrl;
    m_anatomyINTRFC = m_anatomy;
    m_landmarkIndexINTRFC = m_landmarkIndex;
}







//checks whether checkpoint/reg/verification is selected
void RegInterfaceClass::itemSelectedInTable(const QString &anatomy, int tableIndex)
{
    // Skip blank rows by adjusting the table index for non-blank items (even indices only: 0, 2, 4...)
    if (tableIndex % 2 == 0)
    {
        tableIndex /= 2;
    }
    SPDLOG_INFO("ItemSelectedInTable RegInterfaceClass, {} {}",anatomy.toUtf8().constData(), tableIndex );
    qDebug() << "itemSelectedInTable RegInterfaceClass" << anatomy << tableIndex;
    m_objRegImplmt->m_anatomy = anatomy;
    m_objRegImplmt->m_windowID = tableIndex;
//    m_objRegImplmt->m_objJsonDataSurface->m_objRestAPIController->objcameraData->m_qstrAnatomy = anatomy;


    m_objRegUI->m_anatomy = anatomy;
    m_objRegUI->m_windowID = tableIndex;


    if (m_objRegImplmt->m_anatomy == "Femur" || m_objRegImplmt->m_anatomy == "Tibia")
    {
        m_objRegImplmt->LandmarkNames = m_objRegImplmt->readLandmarkNamesFromFile(m_objRegImplmt->m_anatomy == "Femur" ? m_objRegImplmt->femurLandmarklist : m_objRegImplmt->TibiaLandmarklist);
        m_objRegImplmt->LandmarkNamesVer = m_objRegImplmt->readLandmarkNamesFromFile(m_objRegImplmt->m_anatomy == "Femur" ? m_objRegImplmt->femurLandmarklistVer : m_objRegImplmt->TibiaLandmarklistVer);


        switch (tableIndex)
        {
        case 0:  // Checkpoint

            //reset ver selection sttus
            m_isVerSel = false;
            qDebug()<<"m_objRegImplmt->m_anatomy"<<m_objRegImplmt->m_anatomy;

            m_objRegUI->m_qpbCaptureReg->setVisible(true);
            m_objRegUI->m_qswThumbnail->setCurrentIndex(m_objRegImplmt->m_anatomy == "Femur" ? 0 : 0);
            m_objRegUI->m_qswThumbnail->hide();
            m_objVerificationUi->startRenderingTimerV->stop();

            m_qswDisplay->setCurrentIndex(2);
            //m_objCheckpt->setCheckpointImage(m_anatomy == "Femur" ? "Femur" : "Tibia");
            m_objCheckpt->m_qswCheckpt->setCurrentIndex(m_objRegImplmt->m_anatomy == "Femur" ? 0 : 1);

            //onCheckpointClicked();//
            m_objRegImplmt->m_regUiLandmarkName = m_objRegImplmt->LandmarkNames[0];
            if(!m_objRegUI->isFirstTime){
                m_objRegUI->eventlogger->info("Registration {} Checkpoint", m_objRegImplmt->m_anatomy.toStdString());
                m_objRegUI->eventlogger->flush();
            }
            emit m_objRegImplmt->signalRegInstruction(0,0,"", false);
            m_objRegUI->m_qpbCaptureRegStatic->setVisible(false);


            break;


        case 1:  // Registration

            //reset ver selection status
            m_isVerSel = false;

            m_objRegUI->m_qswThumbnail->setCurrentIndex(m_objRegImplmt->m_anatomy == "Femur" ? 1 : 3);
            m_objRegUI->m_qswThumbnail->show();
            m_qswDisplay->setCurrentIndex(0);

            m_objRegUI->m_qpbCaptureReg->setVisible(true);


            //anagha added 17-01-2025
            if(m_objRegImplmt->m_anatomy == "Femur")
            {
                if( m_objRegUI->m_blFRindex1 == true)
                {
                     SPDLOG_INFO("Femur Reg index 1... first time" );
                    qDebug()<<"Femur Reg index 1... first time";
                    m_objRegUI->initialThumbIndex = m_objRegUI->modelRegFemur->index(0,0);

                    // Set the item as selected; show in blue colour
                    m_objRegUI->m_qtableviewRegFemur->selectionModel()->select(m_objRegUI->initialThumbIndex,
                                                                               QItemSelectionModel::Select | QItemSelectionModel::Rows);
                    m_objRegUI->m_qtableviewRegFemur->setCurrentIndex(m_objRegUI->initialThumbIndex);
                    m_objRegUI->onItemClicked1(m_objRegUI->initialThumbIndex);
                    m_objRegUI->m_blFRindex1 = false; //reset flag after first time

                    m_objRegImplmt->m_REGSurfaceActorFemur->SetVisibility(false);

                    m_objRegImplmt->m_REGSurfaceActorTibia->SetVisibility(false);

                }
                else {
                    m_objRegUI->m_qtableviewRegFemur->setCurrentIndex(m_objRegUI->m_qtableviewRegFemur->currentIndex());
                    m_objRegUI->onItemClicked1(m_objRegUI->m_qtableviewRegFemur->currentIndex());
                }
                //                emit m_objRegImplmt->signalShowFemur(true);
            }

            else if(m_objRegImplmt->m_anatomy == "Tibia")
            {
                if( m_objRegUI->m_blTRindex1 == true)
                {
                    qDebug()<<"Tibia Reg index 1... first time";
                     SPDLOG_INFO("Tibia Reg index 1... first time" );
                    m_objRegUI->initialThumbIndex = m_objRegUI->modelRegTibia->index(0,0);
                    m_objRegUI->m_qtableviewRegTibia->selectionModel()->select(m_objRegUI->initialThumbIndex,
                                                                               QItemSelectionModel::Select | QItemSelectionModel::Rows);
                    m_objRegUI->m_qtableviewRegTibia->setCurrentIndex(m_objRegUI->initialThumbIndex);
                    m_objRegUI->onItemClicked3(m_objRegUI->initialThumbIndex);
                    m_objRegUI->m_blTRindex1 = false; //reset flag after first time
                }
                else {
                    m_objRegUI->m_qtableviewRegTibia->setCurrentIndex(m_objRegUI->m_qtableviewRegTibia->currentIndex());
                    m_objRegUI->onItemClicked3(m_objRegUI->m_qtableviewRegTibia->currentIndex());
                }
                //                emit m_objRegImplmt->signalShowFemur(false);
            }
            break;

        case 2:  // Verification

            //set ver selection status as true
            m_isVerSel = true;

            m_objRegUI->m_qswThumbnail->setCurrentIndex(m_objRegImplmt->m_anatomy == "Femur" ? 2 : 4);
            m_qswDisplay->setCurrentIndex(1);
            m_objRegUI->m_qswThumbnail->show();
//            m_objVerificationUi->tMatPtFemur = m_objRegImplmt->trasnformationmatrix_point_femur;
//            m_objVerificationUi->tMatPtTibia = m_objRegImplmt->trasnformationmatrix_point_tibia;
            m_objVerificationUi->tMatSurfaceFemur = m_objRegImplmt->icpEigenMatrixF;
            m_objVerificationUi->tMatSurfaceTibia = m_objRegImplmt->icpEigenMatrixT;

            m_objRegUI->m_qpbCaptureReg->setVisible(false);
            m_objRegUI->m_qpbCaptureRegStatic->setVisible(false);

            //added on 17-01-2025 to set first index as selected
            if(m_objRegImplmt->m_anatomy == "Femur")
            {
                m_objRegUI->m_qpbDeleteReg->setVisible(false);
                if( m_objRegUI->m_blFVindex1 == true)
                {
                     SPDLOG_INFO("Femur Ver index 1... first time" );
                    qDebug()<<"Femur Ver index 1... first time";
                    m_objRegUI->initialThumbIndex = m_objRegUI->modelVerFemur->index(0,0);
                    m_objRegUI->m_qtableviewVerFemur->selectionModel()->select(m_objRegUI->initialThumbIndex,
                                                                               QItemSelectionModel::Select | QItemSelectionModel::Rows);
                    m_objRegUI->m_qtableviewVerFemur->setCurrentIndex(m_objRegUI->initialThumbIndex);
                    m_objRegUI->onItemClicked2(m_objRegUI->initialThumbIndex);
                    m_objRegUI->m_blFVindex1 = false; //reset flag after first time
                }
                else {
                    m_objRegUI->m_qtableviewVerFemur->setCurrentIndex(m_objRegUI->m_qtableviewVerFemur->currentIndex());
                    m_objRegUI->onItemClicked2(m_objRegUI->m_qtableviewVerFemur->currentIndex());
                }
            }
            else if(m_objRegImplmt->m_anatomy == "Tibia")
            {
                m_objRegUI->m_qpbDeleteReg->setVisible(false);
                if( m_objRegUI->m_blTVindex1 == true)
                {
                     SPDLOG_INFO("Tibia ver index 1... first time" );
                    qDebug()<<"Tibia Ver index 1... first time";
                    m_objRegUI->initialThumbIndex = m_objRegUI->modelVerTibia->index(0,0);
                    m_objRegUI->m_qtableviewVerTibia->selectionModel()->select(m_objRegUI->initialThumbIndex,
                                                                               QItemSelectionModel::Select | QItemSelectionModel::Rows);
                    m_objRegUI->m_qtableviewVerTibia->setCurrentIndex(m_objRegUI->initialThumbIndex);
                    m_objRegUI->onItemClicked4(m_objRegUI->initialThumbIndex);
                    m_objRegUI->m_blTVindex1 = false; //reset flag after first time
                }
                else {
                    m_objRegUI->m_qtableviewVerTibia->setCurrentIndex(m_objRegUI->m_qtableviewVerTibia->currentIndex());
                    m_objRegUI->onItemClicked4(m_objRegUI->m_qtableviewVerTibia->currentIndex());
                }
            }

            m_objRegImplmt->m_verUiLandmarkName = m_objRegImplmt->LandmarkNamesVer[0];

            emit m_objRegImplmt->signalVerificationUi(m_objRegImplmt->m_anatomy, 1, m_objRegImplmt->m_verUiLandmarkName);

            break;

        default:
            qDebug() << "Warning: Unknown tableIndex" << tableIndex;
            break;
        }

        qDebug()<<"-------------------------------------Is verification selected?"<<m_isVerSel<<anatomy;

        emit signalSelVer(m_isVerSel,anatomy,tableIndex); //emit ver sel status to mainwindow to trigger rmse calc

    }
    else
    {
        qDebug() << "Warning: Unknown anatomy" << anatomy;
    }

    update();

}

//    // Restore the last selected index when the tab is switched
void RegInterfaceClass::regTabChanged(int index)
{
    if (index == 0) // Femur Tab
    {
        m_objRegUI->isFemurSelected = true;

        //        m_objRegUI->qlblF->setVisible(true);
        //        m_objRegUI->qlblP->setVisible(true);
        //        m_objRegUI->qlblT->setVisible(false);

        m_objRegUI->m_qtbwRegistration->setCurrentIndex(0);
        qDebug()<<"Tab changed to Femur**********";
         SPDLOG_INFO("Tab changed to Femur, Registration" );
        QModelIndex currentIndex = m_objRegUI->m_qtableviewFemurReg->selectionModel()->currentIndex();
        if (!currentIndex.isValid())
        {
            qDebug() << "Invalid selection in Femur";
             SPDLOG_INFO("Invalid selection in Femur" );
            return;
        }
        int selectedRow = currentIndex.row();
        if (selectedRow % 2 == 0)
        {
            selectedRow /= 2;
        }
        //        qDebug()<<"selectedRow in F"<<selectedRow;

        if (selectedRow < 0 || selectedRow > 2) // Assuming only rows 0, 1, and 2 are valid
        {
            qDebug() << "Out-of-range selection for Femur with row" << selectedRow;
            SPDLOG_INFO("Out-of-range selection for Femur with row" );
            return;
        }
        switch (selectedRow)
        {
        case 0:
            qDebug() << " case 0";

            m_objRegUI->m_qswThumbnail->setCurrentIndex(0);
            m_objRegUI->m_qswThumbnail->hide();

            m_qswDisplay->setCurrentIndex(2);
            //m_objCheckpt->setCheckpointImage("Femur");
            m_objCheckpt->m_qswCheckpt->setCurrentIndex(0);
            m_objRegImplmt->externalslotforHideDelete();
            break;
        case 1:
            qDebug() << " case 1";

            m_objRegUI->m_qswThumbnail->setCurrentIndex(1);
            m_objRegUI->m_qswThumbnail->show();
            m_qswDisplay->setCurrentIndex(0);

            break;
        case 2:
            qDebug() << " case 2";
             m_objRegImplmt->externalslotforHideDelete();
            m_objRegUI->m_qswThumbnail->setCurrentIndex(2);
            m_objRegUI->m_qswThumbnail->show();
            m_qswDisplay->setCurrentIndex(1);
            break;
        }

        emit m_objRegUI->signalTableSelection("Femur", selectedRow * 2);

        // render only if data is present
        if (m_objRegImplmt->bool_dataLoaded)
        {
            //            emit m_objRegImplmt->signalShowFemur(true);
            m_objRegImplmt->m_landmarkIndex = m_objRegImplmt->m_FemurLastThumbnailIndex;
            m_objRegImplmt->onRegistrationClicked();
        }
    }

    else if (index == 1) // Tibia Tab
    {
        m_objRegUI->m_qpbDeleteReg->setVisible(false);
        m_objRegUI->isFemurSelected = false;

        //        m_objRegUI->qlblF->setVisible(false);
        //        m_objRegUI->qlblP->setVisible(true);
        //        m_objRegUI->qlblT->setVisible(true);
        //        m_objRegUI->qsliderT->setVisible(true);
        //        m_objRegUI->qsliderF->setVisible(false);

        m_objRegUI-> m_qtbwRegistration->setCurrentIndex(1);
        qDebug()<<"Tab changed to Tibia********";
        SPDLOG_INFO("Tab changed to Tibia, Registration" );
        QModelIndex currentIndex = m_objRegUI->m_qtableviewTibiaReg->selectionModel()->currentIndex();
        if (!currentIndex.isValid())
        {
            qDebug() << "Invalid selection in Tibia";
            SPDLOG_INFO("Invalid selection in Tibia" );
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
            qDebug() << "Out-of-range selection for Tibia with row" << selectedRow;
            SPDLOG_INFO("Out-of-range selection for Tibia with row" );
            return;
        }
        switch (selectedRow)
        {
        case 0:
            qDebug() << " case 0";

            m_objRegUI->m_qswThumbnail->setCurrentIndex(0);
            m_objRegUI->m_qswThumbnail->hide();
            m_qswDisplay->setCurrentIndex(2);
            //                        m_objCheckpt->setCheckpointImage("Tibia");
            m_objCheckpt->m_qswCheckpt->setCurrentIndex(1);
            break;
        case 1:
            qDebug() << " case 1";

            m_objRegUI->m_qswThumbnail->setCurrentIndex(3);
            m_objRegUI->m_qswThumbnail->show();
            m_qswDisplay->setCurrentIndex(0);
            //here

            //            emit m_objRegUI->signalThumbnailSelection("Tibia Registration","R", m_objRegImplmt->m_TibiaLastThumbnailIndex);

            break;
        case 2:

            qDebug() << " case 2";

            m_objRegUI->m_qswThumbnail->setCurrentIndex(4);
            m_objRegUI->m_qswThumbnail->show();
            m_qswDisplay->setCurrentIndex(1);
            break;
        }

        //qDebug() << "Thumbnail stack index for Tibia:" << m_qswThumbnail->currentIndex();
        emit m_objRegUI->signalTableSelection("Tibia", selectedRow * 2);


        if (m_objRegImplmt->bool_dataLoaded)
        {
            //            emit m_objRegImplmt->signalShowFemur(false);
            m_objRegImplmt->m_landmarkIndex = m_objRegImplmt->m_TibiaLastThumbnailIndex;
            m_objRegImplmt->onRegistrationClicked();
        }
    }

}


void RegInterfaceClass::startRender(/*QString from, QString item, int landmarkIndex*/)
{
    qDebug()<<" slotRender ";
    SPDLOG_INFO("startRender Reg" );
    m_objRegImplmt->startRenderingTimerR->start();
    m_objVerificationUi->startRenderingTimerV->start();

}


void RegInterfaceClass::stopRender()
{
    qDebug()<<" stop render in reg ";
     SPDLOG_INFO("stopRender Reg" );

    m_objRegImplmt->startRenderingTimerR->stop();
    m_objVerificationUi->startRenderingTimerV->stop();
}

