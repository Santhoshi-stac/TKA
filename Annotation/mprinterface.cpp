#include "mprinterface.h"

MPRInterface::MPRInterface(QWidget *parent) : QWidget(parent)
{
    m_objsavelandmark = new savelandmark;
    m_objlandmarkpoints = new LandmarkPoints;
    m_qMdiAreaforMPR = new QMdiArea;

    QVBoxLayout *Lay= new QVBoxLayout;
    Lay->addWidget(m_qMdiAreaforMPR);
    this->setLayout(Lay);

    m_objthreeDView= new threeDView;
    m_objthreeDView->setObjectName("m_objthreeDView");
    m_objthreeDView->setStyleSheet ( "QWidget#m_objthreeDView"
                                     "{"
                                     "background-color: black;"
                                     "}");
    //    m_objthreeDView=  threeDView:: getInstance();
    connect(m_objthreeDView, &threeDView::hideTDV, this, &MPRInterface::hindTheSubWindow);
    connect(m_objthreeDView, &threeDView::maxTDV, this, &MPRInterface::maxTheSubWindow);

    m_objaxialView = new axialView;
    //    m_objaxialView=  axialView:: getInstance();
    connect(m_objaxialView, &axialView::hideAxial, this, &MPRInterface::hindTheSubWindow);
    connect(m_objaxialView, &axialView::maxAxial, this, &MPRInterface::maxTheSubWindow);

    //    //Axial's Callback
    //    m_objthreeDView->m_objmainpage->cbk->IPW[0] = m_objthreeDView->m_objmainpage->planeWidget[0];
    //    m_objthreeDView->m_objmainpage->cbk->RCW[0] = m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget();
    //    m_objaxialView->m_objClassAxialView-> m_ResliceImageViewerAxial->SetResliceCursor(m_objaxialView->m_objClassAxialView-> m_ResliceImageViewerAxial->GetResliceCursor());
    //    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent,  m_objthreeDView->m_objmainpage->cbk);
    //    m_objthreeDView->m_objmainpage->planeWidget[0]->AddObserver(vtkCommand::InteractionEvent, m_objthreeDView->m_objmainpage->cbk);
    //    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->AddObserver(vtkResliceImageViewer::SliceChangedEvent, m_objthreeDView->m_objmainpage->cbk);

    m_objCoronalView= new CoronalView;
    //    m_objCoronalView=  CoronalView:: getInstance();
    connect(m_objCoronalView, &CoronalView::hideCoronal, this, &MPRInterface::hindTheSubWindow);
    connect(m_objCoronalView, &CoronalView::maxCoronal, this, &MPRInterface::maxTheSubWindow);

    //    //Coronal's callback
    //    m_objthreeDView->m_objmainpage->cbk->IPW[1] = m_objthreeDView->m_objmainpage->planeWidget[1];
    //    m_objthreeDView->m_objmainpage->cbk->RCW[1] = m_objCoronalView->m_objClassCoronalView ->m_ResliceImageViewerCoronal->GetResliceCursorWidget();
    //    m_objCoronalView->m_objClassCoronalView-> m_ResliceImageViewerCoronal->SetResliceCursor(m_objaxialView->m_objClassAxialView-> m_ResliceImageViewerAxial->GetResliceCursor());
    //    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent,  m_objthreeDView->m_objmainpage->cbk);
    //    m_objthreeDView->m_objmainpage->planeWidget[1]->AddObserver(vtkCommand::InteractionEvent, m_objthreeDView->m_objmainpage->cbk);
    //    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, m_objthreeDView->m_objmainpage->cbk);

    m_objsagitalView= new sagitalView;
    //    m_objsagitalView=  sagitalView :: getInstance();
    connect(m_objsagitalView, &sagitalView::hideSagital, this, &MPRInterface::hindTheSubWindow);
    connect(m_objsagitalView, &sagitalView::maxSagital, this, &MPRInterface::maxTheSubWindow);

    //    //Sagittal's callback
    //    m_objthreeDView->m_objmainpage->cbk->IPW[2] = m_objthreeDView->m_objmainpage->planeWidget[2];
    //    m_objthreeDView->m_objmainpage->cbk->RCW[2] = m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget();
    //    m_objsagitalView->m_objClassSagittalView-> m_ResliceImageViewerSagittal->SetResliceCursor(m_objaxialView->m_objClassAxialView-> m_ResliceImageViewerAxial->GetResliceCursor());
    //    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent,  m_objthreeDView->m_objmainpage->cbk);
    //    m_objthreeDView->m_objmainpage->planeWidget[2]->AddObserver(vtkCommand::InteractionEvent, m_objthreeDView->m_objmainpage->cbk);
    //    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, m_objthreeDView->m_objmainpage->cbk);

    m_objsubwindowCustAxial= new subwindowCust;
    m_objsubwindowCustAxial->setObjectName("m_objsubwcust");
    m_objsubwindowCustAxial->setWindowFlags(Qt::WindowTitleHint | Qt::FramelessWindowHint);
    m_objsubwindowCustAxial->setAttribute(Qt::WA_DeleteOnClose);
    m_objsubwindowCustAxial->setStyleSheet("subwindowCust{border-right: 2px solid #1a1a1a;border-bottom: 2px solid #1a1a1a; background: #000000 ;}");
    m_objsubwindowCustAxial->setWidget(m_objaxialView);
    m_listmdisubwindow.append(m_objsubwindowCustAxial);
    //m_qMdiAreaforMPR->addSubWindow(m_objsubwindowCustAxial)->setWindowState(Qt::WindowMaximized);
    m_objsubwindowCustAxial->show();
    m_qMdiAreaforMPR->tileSubWindows();
    m_qMdiAreaforMPR->setViewMode(QMdiArea::SubWindowView);
    m_qMdiAreaforMPR->showMaximized();
    m_qMdiAreaforMPR->adjustSize();//

    m_objsubwindowCustCoronal= new subwindowCust();
    m_objsubwindowCustCoronal->setObjectName("m_objsubwcust");
    m_objsubwindowCustCoronal->setStyleSheet("#m_objsubwcust{border-right:2px solid #1a1a1a; background: #000000;}");
    m_objsubwindowCustCoronal->setWindowFlags(Qt::WindowTitleHint | Qt:: FramelessWindowHint);
    m_objsubwindowCustCoronal->setAttribute(Qt::WA_DeleteOnClose);
    m_objsubwindowCustCoronal->setWidget(m_objCoronalView);
    m_listmdisubwindow.append(m_objsubwindowCustCoronal);
    //m_qMdiAreaforMPR->addSubWindow(m_objsubwindowCustCoronal)->setWindowState(Qt::WindowMaximized) ;
    m_objsubwindowCustCoronal->show();
    m_qMdiAreaforMPR->tileSubWindows();
    m_qMdiAreaforMPR->setViewMode(QMdiArea::SubWindowView);
    m_qMdiAreaforMPR->showMaximized();
    m_qMdiAreaforMPR->adjustSize();//

    m_objsubwindowCustSagittal= new subwindowCust();
    m_objsubwindowCustSagittal->setObjectName("m_objsubwcust");
     m_objsubwindowCustSagittal->setStyleSheet("#m_objsubwcust{border-left: 2px solid #1a1a1a; background: #000000;}");
    m_objsubwindowCustSagittal->setWindowFlags(Qt::WindowTitleHint | Qt:: FramelessWindowHint);
    m_objsubwindowCustSagittal->setAttribute(Qt::WA_DeleteOnClose);
    m_objsubwindowCustSagittal->setWidget(m_objsagitalView);
    m_listmdisubwindow.append(m_objsubwindowCustSagittal);
    //m_qMdiAreaforMPR->addSubWindow(m_objsubwindowCustSagittal)->setWindowState(Qt::WindowMaximized) ;
    m_objsubwindowCustSagittal->show();
    m_qMdiAreaforMPR->tileSubWindows();
    m_qMdiAreaforMPR->setViewMode(QMdiArea::SubWindowView);
    m_qMdiAreaforMPR->showMaximized();
    m_qMdiAreaforMPR->adjustSize();

    m_objsubwindowCustThreeD= new subwindowCust();
    m_objsubwindowCustThreeD->setObjectName("m_objsubwcust");
    m_objsubwindowCustThreeD->setStyleSheet("#m_objsubwcust{border-bottom: 2px solid #1a1a1a; background: #000000;}");
    m_objsubwindowCustThreeD->setWindowFlags(Qt::WindowTitleHint | Qt:: FramelessWindowHint);
    m_objsubwindowCustThreeD->setAttribute(Qt::WA_DeleteOnClose);
    m_objsubwindowCustThreeD->setWidget(m_objthreeDView);
    m_listmdisubwindow.append(m_objsubwindowCustSagittal);
    //m_qMdiAreaforMPR->addSubWindow(m_objsubwindowCustThreeD)->setWindowState(Qt::WindowMaximized) ;
    m_objsubwindowCustThreeD->show();
    m_qMdiAreaforMPR->tileSubWindows();
    m_qMdiAreaforMPR->setViewMode(QMdiArea::SubWindowView);
    m_qMdiAreaforMPR->showMaximized();
    m_qMdiAreaforMPR->adjustSize();


    m_qMdiAreaforMPR->setContentsMargins(0,0,0,0);


    //MPR view order
    m_qMdiAreaforMPR->addSubWindow(m_objsubwindowCustSagittal)->setWindowState(Qt::WindowMaximized) ;
    m_qMdiAreaforMPR->addSubWindow(m_objsubwindowCustCoronal)->setWindowState(Qt::WindowMaximized) ;
    m_qMdiAreaforMPR->addSubWindow(m_objsubwindowCustThreeD)->setWindowState(Qt::WindowMaximized) ;
    m_qMdiAreaforMPR->addSubWindow(m_objsubwindowCustAxial)->setWindowState(Qt::WindowMaximized);

    //anagha
    connect(this, &MPRInterface::signalDcmDirectory,
            this,&MPRInterface::setMPRConnections);

    // save picked points from windows to xml
    connect(this, &MPRInterface::signalPickedPt,
            m_objsavelandmark , &savelandmark::slotLandmarkPoint);
    // save picked points from windows to data class landmark- Parvathy
    connect(this, &MPRInterface::signalPickedPt,
            m_objlandmarkpoints , &LandmarkPoints::slotLandmarkPoint);

    //checking if point is selected in coronal view
    connect(m_objCoronalView->m_objClassCoronalView, &ClassCoronalView::pointinCoronal,
            this , &MPRInterface::slotpointincoronal);

    //emit the picked signal from any of the classes(A,C,S,3D) to this slot
    connect(m_objaxialView->m_objClassAxialView, &ClassAxialView::signalPickedPtAxial,
            this , &MPRInterface::updateSlice);
    //    connect(m_objaxialView,&axialView::signalPickedPtAxial,
    //            this , &mdiHolderMPR::updateSlice);
    connect(m_objCoronalView->m_objClassCoronalView, &ClassCoronalView::signalPickedPtCoronal,
            this , &MPRInterface::updateSlice);
    connect(m_objsagitalView->m_objClassSagittalView, &ClassSagittalView::signalPickedPtSagittal,
            this , &MPRInterface::updateSlice);
    connect(m_objthreeDView->m_objThreeDRender, &ThreeDRender::signalPickedPt3D,
            this , &MPRInterface::updateSlice);

//    //Reset wl/ww in ACS
    connect(m_objaxialView->m_qpbResetWlWw, &QPushButton::clicked,
            this, &MPRInterface::resetWlWwAx);
    connect(m_objCoronalView->m_qpbResetWlWw, &QPushButton::clicked,
            this, &MPRInterface::resetWlWwCor);
    connect(m_objsagitalView->m_qpbResetWlWw, &QPushButton::clicked,
            this, &MPRInterface::resetWlWwSag);


    //Pass the slice number at which clipping should happen for stitched data
    connect(this ,&MPRInterface::signalslicenoClip,
            m_objthreeDView->m_objThreeDRender ,&ThreeDRender::slotclipsliceno);




    //    selectedAnatomies.insert("Femur_1_Hip Centre");//manually add hip center to qset
    slotAnatomyAnnotation("Femur", 1, "Hip Centre");



    vtkSmartPointer<ResliceCursorCallback> callback = vtkSmartPointer<ResliceCursorCallback>::New();
    callback->SetViewers(m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial,
                         m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal,
                         m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal);

    // Add observer to one or all widgets, e.g., axial widget:
    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget()->AddObserver(
        vtkCommand::InteractionEvent, callback);

    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget()->AddObserver(
        vtkCommand::InteractionEvent, callback);

    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget()->AddObserver(
        vtkCommand::InteractionEvent, callback);
}

void MPRInterface::setMPRConnections(QString qstrDicomPath, QString fullpath, QString selKnee)
{
    //m_qstrDcmDir = qstrDicomPath; //3d; segmented path
    m_qstrfullpath = fullpath; //acs //fullpath
    m_qstrselKnee = selKnee; //knee side

    qDebug()<<"full path in setMPRConnections "<<fullpath<<qstrDicomPath<<selKnee << m_typeSelection;

    //load segmented femur/tibia in 3D view
    //phantom
    if(m_typeSelection == "Test")
    {
        qDebug()<<"obtained selection is Phantom in setmprconnections"<<m_qstrfullpath;

         vtkSmartPointer<vtkDICOMImageReader> reader = vtkSmartPointer<vtkDICOMImageReader>::New();
         vtkSmartPointer<vtkDICOMImageReader> readerACS = vtkSmartPointer<vtkDICOMImageReader>::New();

        reader->SetDirectoryName(m_qstrfullpath.toUtf8().constData()); //full 3d
        qDebug()<<"Dicom dir in setMPRConnections : "<<reader->GetDirectoryName();
         qDebug()<<"Dicom phantom 2";
        reader->Update();
        qDebug()<<"Dicom phantom 2";
        double scalarRange[2];
        scalarRange[0] = reader->GetOutput()->GetPointData()->GetScalars()->GetRange()[0];
        qDebug()<<"Dicom phantom 2";
        scalarRange[1] = reader->GetOutput()->GetPointData()->GetScalars()->GetRange()[1];

        qDebug() << "ScalarRange : " << scalarRange[0] << ", " << scalarRange[1];

        double winwidth = scalarRange[1] - scalarRange[0];
        double winlevel = (scalarRange[0] + scalarRange[1])/2;
        qDebug()<<"Obtained wl/ww in sag"<<winwidth<<winlevel;

        //calculate the offset for coronal
        int* dims = reader->GetOutput()->GetDimensions();
        imgwidth = dims[0];
        double* pxspacing= reader->GetOutput()->GetSpacing();
        pixelspacing= pxspacing[0];
        offsetcoronal = imgwidth * pixelspacing;

        m_objthreeDView->m_objThreeDRender->Femur3D();
        m_objthreeDView->m_objThreeDRender->Tibia3D();

        //load unsegmented knee in ACS
        readerACS->SetDirectoryName(m_qstrfullpath.toUtf8().constData());
        qDebug()<<"Dicom dir in setMPRConnections(ACS) :"<<readerACS->GetDirectoryName();
        readerACS->Update();


        vtkNew<vtkImageMedian3D> medianfilter;
        medianfilter->SetInputData(reader->GetOutput());
        medianfilter->SetKernelSize(3, 3, 3) ;
        medianfilter->Update();

      //  m_ResliceImageViewerAxial->SetInputData(medianfilter->GetOutput());

     //  m_vtkreslicecursor->SetImage(medianfilter->GetOutput());  // from your DICOM reader
       m_vtkreslicecursor->SetThickMode(false);
    //   m_vtkreslicecursor->SetCenter(medianfilter->GetOutput()->GetCenter());
       m_vtkreslicecursor->Modified();

          m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->SetResliceModeToAxisAligned();
          m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->SetResliceModeToAxisAligned();
           m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->SetResliceModeToAxisAligned();

        m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->SetResliceCursor(m_vtkreslicecursor);
        m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->SetResliceCursor(m_vtkreslicecursor);
        m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->SetResliceCursor(m_vtkreslicecursor);

        m_objaxialView->m_objClassAxialView->axialView(readerACS,m_qstrselKnee);
        m_objCoronalView->m_objClassCoronalView->coronalView(readerACS,m_qstrselKnee);
        m_objsagitalView->m_objClassSagittalView->sagittalView(readerACS);
        qDebug()<<"/end of / obtained selection is Phantom in setmprconnections";
    }

    //patient
    else /*if(m_typeSelection == "Patient")*/
    {
        qDebug()<<"obtained selection is Patient in setmprconnections";

        QString qstrSeriespath =  QDir::currentPath() + "/SeriesData";

        //call the stitching function
        vtkSmartPointer<vtkImageData> sticheddata = stichPatientData(qstrSeriespath);
        vtkSmartPointer<vtkImageData> sticheddatafemur = imageAppendFemur->GetOutput()/*stichPatientDataFemur(qstrSeriespath)*/;
        vtkSmartPointer<vtkImageData> sticheddataTibia =imageAppendTibia->GetOutput() /*stichPatientDataTibia(qstrSeriespath)*/;
         vtkSmartPointer<vtkImageData> sticheddatafemurstl = imageAppendFemurStl->GetOutput();/* stichFemurStl(qstrSeriespath);*/
        vtkSmartPointer<vtkImageData> sticheddataTibiastl = imageAppendTibiaStl->GetOutput()/*stichTibiaStl(qstrSeriespath)*/;

        //calculate the offset for coronal
        int* dims = sticheddata->GetDimensions();
        imgwidth = dims[0];
        double* pxspacing= sticheddata->GetSpacing();
        pixelspacing= pxspacing[0];
        offsetcoronal = imgwidth * pixelspacing;

        if(m_typeSelection == "Phantom")
         {
            m_objthreeDView->m_objThreeDRender->Femur3D(sticheddatafemur, -850,2);            
            m_objthreeDView->m_objThreeDRender->Tibia3D(sticheddataTibia, -850, 2);
             m_objthreeDView->m_objThreeDRender->FemurStlWrite(sticheddatafemurstl, -1023,2);
            m_objthreeDView->m_objThreeDRender->TibiaStlWrite(sticheddataTibiastl, -1023, 2);
        }
        else if(m_typeSelection == "Patient")
        {
            m_objthreeDView->m_objThreeDRender->Femur3D(sticheddatafemur, 300, -300);
             m_objthreeDView->m_objThreeDRender->FemurStlWrite(sticheddatafemurstl, -1023, 2);
            m_objthreeDView->m_objThreeDRender->Tibia3D(sticheddataTibia, 300, -300);
            m_objthreeDView->m_objThreeDRender->TibiaStlWrite(sticheddataTibiastl, -1023, 2);
        }

        emit  signalclipsliceno(m_infemurdim, m_intibdim,m_infemurhip, m_intibankle);

       // m_vtkreslicecursor->SetImage(sticheddata);  // from your DICOM reader
        m_vtkreslicecursor->SetThickMode(false);
        m_vtkreslicecursor->SetCenter(sticheddata->GetCenter());
        m_vtkreslicecursor->Modified();

        m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->SetResliceCursor(m_vtkreslicecursor);
        m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->SetResliceCursor(m_vtkreslicecursor);
        m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->SetResliceCursor(m_vtkreslicecursor);


        m_objaxialView->m_objClassAxialView->axialView(sticheddata,m_qstrselKnee);
        m_objCoronalView->m_objClassCoronalView->coronalView(sticheddata,m_qstrselKnee);
        m_objsagitalView->m_objClassSagittalView->sagittalView(sticheddata);
        qDebug()<<"/end of/ obtained selection is Patient in setmprconnections";

        emit sigdcmStitchData(sticheddatafemur,sticheddataTibia );
    }






    //Axial's Callback




   // cbk->IPW[2] = m_objthreeDView->m_objThreeDRender->planeWidget[2];
   // RCW[0] = m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget();
    //    cbk->RCW[2] = m_objaxialView->m_objClassAxialView->m_ResliceImageViewerCom->GetResliceCursorWidget();
    qDebug()<<"axial callback 1";

  // m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbk);
  // m_objthreeDView->m_objThreeDRender->planeWidget[2]->AddObserver(vtkCommand::InteractionEvent, cbk);
    //m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbk,1.0);
 //   m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbk);


    qDebug()<<"axial callback 2";




    //Coronal's Callback



  //  cbk->IPW[1] =  m_objthreeDView->m_objThreeDRender->planeWidget[1];
 //   m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->SetResliceCursor(m_objaxialView->m_objClassAxialView-> m_ResliceImageViewerAxial->GetResliceCursor());
 //   RCW[1] = m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget();


    qDebug()<<"cornoal callback 1";

 //   m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbk);
 //   m_objthreeDView->m_objThreeDRender->planeWidget[1]->AddObserver(vtkCommand::InteractionEvent, cbk);
 //   m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbk);
    //    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCom->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbk,1.0);




    qDebug()<<"coronal callback 2";





    //Sagittal's Callback

  //  cbk->IPW[0] = m_objthreeDView->m_objThreeDRender->planeWidget[0];
 //  m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->SetResliceCursor(m_objaxialView->m_objClassAxialView-> m_ResliceImageViewerAxial->GetResliceCursor());
  // RCW[2] = m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget();

  // m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbk);
  //  m_objthreeDView->m_objThreeDRender->planeWidget[0]->AddObserver(vtkCommand::InteractionEvent, cbk);
    //    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerCom->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbk,1.0);
  //m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbk);

   qDebug()<<"sagital callback 1";


//    //Axial
//    RCW[2] = m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget();

//    //Coronal
//    //commented by dhanyasree
//    //m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->SetResliceCursor(m_objaxialView->m_objClassAxialView-> m_ResliceImageViewerAxial->GetResliceCursor());
//    RCW[0] = m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget();

//    //Sagittal
//    //commented by dhanyasree
//    //m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->SetResliceCursor(m_objaxialView->m_objClassAxialView-> m_ResliceImageViewerAxial->GetResliceCursor());
//    RCW[1] = m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget();

    //added by anagha  //recheck
    // m_objthreeDView->m_objThreeDRender->m_3DRenderWindow->GetInteractor()->Render();

    //----------------dhanyasree; custom mouse interactions(as per srs)----------//
    sliceCenter1_coronal = RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->GetCenter();
    sliceCenter2_sagittal= RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->GetCenter();
    sliceCenter3_axial =RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->GetCenter();

    qDebug()<<sliceCenter1_coronal[0]<<sliceCenter1_coronal[1]<<sliceCenter1_coronal[2]<<"  coronal";
    qDebug()<<sliceCenter2_sagittal[0]<<sliceCenter2_sagittal[1]<<sliceCenter2_sagittal[2]<<"  sagital";
    qDebug()<<sliceCenter3_axial[0]<<sliceCenter3_axial[1]<<sliceCenter3_axial[2]<<"  axial";




    vtkSmartPointer<ResliceCursorCallbackaxial> recallback =     vtkSmartPointer<ResliceCursorCallbackaxial>::New();
    recallback->ResliceCursorWidget =m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget();
    recallback->CircleActor = m_objaxialView->m_objClassAxialView->toolVisualizer.circleAssembly;
    recallback->CircleActorsagital = m_objsagitalView->m_objClassSagittalView->toolVisualizer.circleAssembly;
    recallback->CircleActorcoronal = m_objCoronalView->m_objClassCoronalView->toolVisualizer.circleAssembly;

    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget()->AddObserver(vtkCommand::InteractionEvent, recallback);
    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget()->AddObserver(vtkCommand::InteractionEvent, recallback);
    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget()->AddObserver(vtkCommand::InteractionEvent, recallback);

    //SliceSlot(); //sync slices in all windows when scrolling in one window //[disabled as it is technically incorrect]
}

vtkSmartPointer<vtkImageData> MPRInterface::stichPatientData(QString fullSeriesPath)
{
    qDebug()<<"path for stiching"<<fullSeriesPath;
    imageAppend->SetAppendAxis(2);
      imageAppendTibia->SetAppendAxis(2);
      imageAppendFemur->SetAppendAxis(2);
      imageAppendTibiaStl->SetAppendAxis(2);
      imageAppendFemurStl->SetAppendAxis(2);

    QDir seriesDir(fullSeriesPath);
    // Check if the directory exists
    if (!seriesDir.exists()) {
        qWarning() << "The parent directory does not exist!";
        // return;
    }

    QDir rootDir(fullSeriesPath);
    QStringList subfolderslist = rootDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);



    // Loop through each subfolder
    for (const QString &folderName : subfolderslist)
    {
        // Check if the folder is "Hip", "Knee", or "Ankle"
        if (folderName == "Hip")
        {
            qDebug()<<"Hip";
            QString fullPath = fullSeriesPath + "/" + folderName;
            qDebug() << "Subfolder full path: " << fullPath;

            vtkSmartPointer<vtkDICOMImageReader> dicomReader = vtkSmartPointer<vtkDICOMImageReader>::New();
            dicomReader->SetDirectoryName(fullPath.toStdString().c_str());
            dicomReader->Update();

            auto origin = dicomReader->GetOutput()->GetSpacing();
            qDebug()<< "Origin: " << origin[0]<<origin[1]<<origin[2] ;

            originhip = dicomReader->GetImagePositionPatient();
            IPPhip= originhip[2];

            int* dim1 ;
            double* origin1;
            double* spacingimage ;

            vtkImagedatahip =  /*dicomReader->GetOutput();*/resamplePatientdata(dicomReader->GetOutput());  // Get the resampled image
            dim1 = vtkImagedatahip->GetDimensions();
            origin1 = vtkImagedatahip->GetOrigin();




            qDebug() << "Hip data dimesnions"<<vtkImagedatahip->GetDimensions()[0]<<vtkImagedatahip->GetDimensions()[1]
                     <<vtkImagedatahip->GetDimensions()[2];
            qDebug()<<"originhip data dicom"<<originhip[2]<<IPPhip;
        }

        else if (folderName == "Knee")
        {
            QString fullPath = fullSeriesPath + "/" + folderName;
            qDebug() << "Subfolder full path: " << fullPath;
            vtkSmartPointer<vtkDICOMImageReader> dicomReader = vtkSmartPointer<vtkDICOMImageReader>::New();
            dicomReader->SetDirectoryName(fullPath.toStdString().c_str());

            dicomReader->Update();

            int* dim2 ;
            double* origin2;
            double* spacingimage ;
            originknee = dicomReader->GetImagePositionPatient();



            vtkImagedataknee = /*dicomReader->GetOutput();*/resamplePatientdata(dicomReader->GetOutput()); // Get the resampled image
            dim2 = vtkImagedataknee->GetDimensions();
            origin2 = vtkImagedataknee->GetOrigin();
            spacingimage =vtkImagedataknee->GetSpacing();
            spacingHip =vtkImagedataknee->GetSpacing();

            poslastknee = (dim2[2]*spacingimage[2])+originknee[2];
           qDebug()<<"dim1[2]"<<dim2[2]<<"spacingimage"<<spacingimage[2]<<"origiknee "<<originknee[2];
           qDebug()<<"poslastknee "<<poslastknee;


            qDebug() << "Knee data dimensions"<<dim2[0]<<dim2[1]<<dim2[2];

            /******** 130.947 102.258 317.108****** 109.452 56.1672 503.944*********/
        }

        else if (folderName == "Ankle")
        {
            QString fullPath = fullSeriesPath + "/" + folderName;
            qDebug() << "Subfolder full path: " << fullPath;
            vtkSmartPointer<vtkDICOMImageReader> dicomReader = vtkSmartPointer<vtkDICOMImageReader>::New();
            dicomReader->SetDirectoryName(fullPath.toStdString().c_str());
            dicomReader->Update();

            originankle = dicomReader->GetImagePositionPatient();

            qDebug()<<"origin ankle dicom"<<originankle[2];

            int* dim3 ;
            double* origin3;
            double* spacingimage ;
            vtkImagedataankle = /*dicomReader->GetOutput();*/ resamplePatientdata(dicomReader->GetOutput());// Get the resampled image
            dim3 = vtkImagedataankle->GetDimensions();
            origin3 = vtkImagedataankle->GetOrigin();
            spacingAnkle=vtkImagedataankle->GetSpacing();
            qDebug() << "Ankle data dimensions."<<dim3[0]<<dim3[1]<<dim3[2];


            // poslastknee = dim2[2]*(spacingimage[2])+originknee[2];
             poslastankle = dim3[2]*(spacingAnkle[2])+originankle[2];

             qDebug()<<"poslastankle"<<poslastankle;


        }else if (folderName == "Femur")
        {
            QString fullPath = fullSeriesPath + "/" + folderName;
            qDebug() << "Subfolder full path: " << fullPath;
            vtkSmartPointer<vtkDICOMImageReader> dicomReader = vtkSmartPointer<vtkDICOMImageReader>::New();
            dicomReader->SetDirectoryName(fullPath.toStdString().c_str());
            dicomReader->Update();


            vtkImagedatafemur =/* dicomReader->GetOutput();*/  resamplePatientdata(dicomReader->GetOutput()); // Get the resampled image


        }
        else if (folderName == "Tibia")
        {
            QString fullPath = fullSeriesPath + "/" + folderName;
            qDebug() << "Subfolder full path: " << fullPath;
            vtkSmartPointer<vtkDICOMImageReader> dicomReader = vtkSmartPointer<vtkDICOMImageReader>::New();
            dicomReader->SetDirectoryName(fullPath.toStdString().c_str());
            dicomReader->Update();



            vtkImagedatatibia = /*dicomReader->GetOutput();*/ resamplePatientdata(dicomReader->GetOutput()); // Get the resampled image



        }
        else if (folderName == "FemurMask")
        {
            QString fullPath = fullSeriesPath + "/" + folderName;
            qDebug() << "Subfolder full path: " << fullPath;
            vtkSmartPointer<vtkDICOMImageReader> dicomReader = vtkSmartPointer<vtkDICOMImageReader>::New();
            dicomReader->SetDirectoryName(fullPath.toStdString().c_str());
            dicomReader->Update();


            vtkImagedatafemurstl = /*dicomReader->GetOutput();*/ resamplePatientdata(dicomReader->GetOutput());// Get the resampled image


        }
        else if (folderName == "TibiaMask")
        {
            QString fullPath = fullSeriesPath + "/" + folderName;
            qDebug() << "Subfolder full path: " << fullPath;
            vtkSmartPointer<vtkDICOMImageReader> dicomReader = vtkSmartPointer<vtkDICOMImageReader>::New();
            dicomReader->SetDirectoryName(fullPath.toStdString().c_str());
            dicomReader->Update();


            vtkImagedatatibiastl = /*dicomReader->GetOutput();*/  resamplePatientdata(dicomReader->GetOutput());// Get the resampled image

             qDebug()<<"poslastankle"<<poslastankle;


        }

    }




    Hipdataconv->SetDimensions(vtkImagedatahip->GetDimensions()[0], vtkImagedatahip->GetDimensions()[1], vtkImagedatahip->GetDimensions()[2]);

     Hipdataconv->AllocateScalars(VTK_SHORT, 1);
       qDebug()<<"Hipdataconv 2";

    Hipdataconv->DeepCopy(vtkImagedatahip);
       qDebug()<<"Hipdataconv 3";

    int* dimshipcon = Hipdataconv->GetDimensions();
     qDebug()<<"Hipdataconv 1";

    // Fill all pixels with the value
    for (int z = 0; z < dimshipcon[2]; z++)
    {
        for (int y = 0; y < dimshipcon[1]; y++)
        {
            for (int x = 0; x < dimshipcon[0]; x++)
            {
                short* pixel = static_cast<short*>(Hipdataconv->GetScalarPointer(x, y, z));
                pixel[0] = static_cast<short>(-1024); // Set pixel to 600
            }
        }
    }


     kneedataconv->SetDimensions(vtkImagedataankle->GetDimensions()[0], vtkImagedataankle->GetDimensions()[1], vtkImagedataankle->GetDimensions()[2]);
       kneedataconv->AllocateScalars(VTK_SHORT, 1);
     kneedataconv->DeepCopy(vtkImagedataankle);



    int* dimskneecon = kneedataconv->GetDimensions();

    // Fill all pixels with the value
    for (int z = 0; z < dimskneecon[2]; z++)
    {
        for (int y = 0; y < dimskneecon[1]; y++)
        {
            for (int x = 0; x < dimskneecon[0]; x++)
            {
                short* pixel = static_cast<short*>(kneedataconv->GetScalarPointer(x, y, z));
                pixel[0] = static_cast<short>(-1024); // Set pixel to 600
            }
        }
    }



    //calculate no of slices for the emoty image data-Phantom

    qDebug()<<"Hip last cal"<<originhip[2]<<poslastknee<<spacingHip[2]<<IPPhip;

//     noofsliceship = (originhip[2]-poslastknee)/spacingHip[2];
         noofsliceship = (IPPhip-poslastknee)/m_dippdiff;
     hipemptyslices = qRound( std::abs(noofsliceship) );

    qDebug()<<"no of slices after hip"<<hipemptyslices;

    emptyimageDatahip->SetOrigin(originhip[0], originhip[1],originhip[2]+hipemptyslices);
    emptyimageDatahip->SetSpacing(spacingHip);
    emptyimageDatahip->SetDimensions(512, 512,hipemptyslices);

    // Set scalar type and number of components (1 for grayscale)
         emptyimageDatahip->AllocateScalars(VTK_SHORT, 1);

         int* dims = emptyimageDatahip->GetDimensions();

         // Fill all pixels with the value
         for (int z = 0; z < dims[2]; z++)
         {
             for (int y = 0; y < dims[1]; y++)
             {
                 for (int x = 0; x < dims[0]; x++)
                 {
                     short* pixel = static_cast<short*>(emptyimageDatahip->GetScalarPointer(x, y, z));
                     pixel[0] = static_cast<short>(-1024); // Set pixel to 600
                 }
             }
         }

    imageAppend->AddInputData(vtkImagedatahip);
    imageAppend->AddInputData(emptyimageDatahip);
    imageAppend->AddInputData(vtkImagedataknee);


     noofslicesknee = (originknee[2]-poslastankle)/m_dippdiff;
//     noofslicesknee = (originknee[2]-poslastankle)/spacingHip[2];
     kneeemptyslices = qRound(std::abs(noofslicesknee));

    qDebug()<<"no of slices after knee patient"<<originknee[2]<<poslastankle<<spacingHip[2]<<kneeemptyslices;


    emptyimageDataknee->SetOrigin(originknee[0], originknee[1],originknee[2]+kneeemptyslices);
    emptyimageDataknee->SetSpacing(spacingHip);
    emptyimageDataknee->SetDimensions(512, 512,kneeemptyslices);

    // Set scalar type and number of components (1 for grayscale)
         emptyimageDataknee->AllocateScalars(VTK_SHORT, 1);

         int* dimsknee = emptyimageDataknee->GetDimensions();

         // Fill all pixels with the value
         for (int z = 0; z < dimsknee[2]; z++)
         {
             for (int y = 0; y < dimsknee[1]; y++)
             {
                 for (int x = 0; x < dimsknee[0]; x++)
                 {
                     short* pixel = static_cast<short*>(emptyimageDataknee->GetScalarPointer(x, y, z));
                     pixel[0] = static_cast<short>(-1024); // Set pixel to 600
                 }
             }
         }

    imageAppend->AddInputData(emptyimageDataknee);
    imageAppend->AddInputData(vtkImagedataankle);
    imageAppend->Update();

    qDebug()<<"Patient data vtkImagedatahip"<<vtkImagedatahip->GetDimensions()[2];
    qDebug()<<"emptyimageDatahip"<<emptyimageDatahip->GetDimensions()[2];
    qDebug()<<"vtkImagedataknee"<<vtkImagedataknee->GetDimensions()[2];
    qDebug()<<"emptyimageDataknee"<<emptyimageDataknee->GetDimensions()[2];
    qDebug()<<"vtkImagedataankle"<<vtkImagedataankle->GetDimensions()[2];

    qDebug()<<"imageAppend dicom"<<imageAppend->GetOutput()->GetDimensions()[0]<<imageAppend->GetOutput()->GetDimensions()[1]<<imageAppend->GetOutput()->GetDimensions()[2];



    imageAppendFemur->AddInputData(vtkImagedatahip);
    imageAppendFemur->AddInputData(emptyimageDatahip);
    imageAppendFemur->AddInputData(vtkImagedatafemur);
    imageAppendFemur->AddInputData(emptyimageDataknee);
    imageAppendFemur->AddInputData(kneedataconv);
    imageAppendFemur->Update();

    m_infemurdim = vtkImagedatahip->GetDimensions()[2]+emptyimageDatahip->GetDimensions()[2]+vtkImagedatafemur->GetDimensions()[2];
    m_infemurhip= vtkImagedatahip->GetDimensions()[2];
    qDebug()<<"dimension for clippingm_infemurdim"<<m_infemurdim<<m_infemurhip;

    qDebug()<<"Patient data vtkImagedatahip"<<vtkImagedatahip->GetDimensions()[2];
    qDebug()<<"emptyimageDatahip"<<emptyimageDatahip->GetDimensions()[2];
    qDebug()<<"vtkImagedataknee"<<vtkImagedatafemur->GetDimensions()[2];
    qDebug()<<"emptyimageDataknee"<<emptyimageDataknee->GetDimensions()[2];
    qDebug()<<"vtkImagedataankle"<<vtkImagedataankle->GetDimensions()[2];

    qDebug()<<"imageAppendFemur "<<imageAppendFemur->GetOutput()->GetDimensions()[0]<<imageAppendFemur->GetOutput()->GetDimensions()[1]<<imageAppendFemur->GetOutput()->GetDimensions()[2];


    imageAppendTibia->AddInputData(Hipdataconv);
    imageAppendTibia->AddInputData(emptyimageDatahip);
    imageAppendTibia->AddInputData(vtkImagedatatibia);
    imageAppendTibia->AddInputData(emptyimageDataknee);
    imageAppendTibia->AddInputData(vtkImagedataankle);
    imageAppendTibia->Update();

    m_intibdim = vtkImagedatahip->GetDimensions()[2]+emptyimageDatahip->GetDimensions()[2];
    m_intibankle =vtkImagedatahip->GetDimensions()[2]+emptyimageDatahip->GetDimensions()[2]+vtkImagedatatibia->GetDimensions()[2];
    qDebug()<<"dimension for m_intibdim"<<m_intibdim<<m_intibankle;


    qDebug()<<"Patient data vtkImagedatahip"<<vtkImagedatahip->GetDimensions()[2];
    qDebug()<<"emptyimageDatahip"<<emptyimageDatahip->GetDimensions()[2];
    qDebug()<<"vtkImagedataknee"<<vtkImagedatatibia->GetDimensions()[2];
    qDebug()<<"emptyimageDataknee"<<emptyimageDataknee->GetDimensions()[2];
    qDebug()<<"vtkImagedataankle"<<vtkImagedataankle->GetDimensions()[2];

    qDebug()<<"imageAppendTibia "<<imageAppendTibia->GetOutput()->GetDimensions()[0]<<imageAppendTibia->GetOutput()->GetDimensions()[1]<<imageAppendTibia->GetOutput()->GetDimensions()[2];



    imageAppendFemurStl->AddInputData(Hipdataconv);
    imageAppendFemurStl->AddInputData(emptyimageDatahip);
    imageAppendFemurStl->AddInputData(vtkImagedatafemurstl);
   imageAppendFemurStl->AddInputData(emptyimageDataknee);
  //  imageAppendFemurStl->AddInputData(vtkImagedataankle);
    imageAppendFemurStl->Update();

    qDebug()<<"Patient data vtkImagedatahip"<<vtkImagedatahip->GetDimensions()[2];
    qDebug()<<"emptyimageDatahip"<<emptyimageDatahip->GetDimensions()[2];
    qDebug()<<"vtkImagedataknee"<<vtkImagedatafemurstl->GetDimensions()[2];
    qDebug()<<"emptyimageDataknee"<<emptyimageDataknee->GetDimensions()[2];
    qDebug()<<"vtkImagedataankle"<<vtkImagedataankle->GetDimensions()[2];

    qDebug()<<"imageAppendFemurStl "<<imageAppendFemurStl->GetOutput()->GetDimensions()[0]<<imageAppendFemurStl->GetOutput()->GetDimensions()[1]<<imageAppendFemurStl->GetOutput()->GetDimensions()[2];


    imageAppendTibiaStl->AddInputData(Hipdataconv);
    imageAppendTibiaStl->AddInputData(emptyimageDatahip);
    imageAppendTibiaStl->AddInputData(vtkImagedatatibiastl);
    imageAppendTibiaStl->AddInputData(emptyimageDataknee);
    imageAppendTibiaStl->AddInputData(kneedataconv);
    imageAppendTibiaStl->Update();

    qDebug()<<"Patient data vtkImagedatahip"<<vtkImagedatahip->GetDimensions()[2];
    qDebug()<<"emptyimageDatahip"<<emptyimageDatahip->GetDimensions()[2];
    qDebug()<<"vtkImagedataknee"<<vtkImagedatatibiastl->GetDimensions()[2];
    qDebug()<<"emptyimageDataknee"<<emptyimageDataknee->GetDimensions()[2];
    qDebug()<<"vtkImagedataankle"<<vtkImagedataankle->GetDimensions()[2];

    qDebug()<<"imageAppendTibia "<<imageAppendTibiaStl->GetOutput()->GetDimensions()[0]<<imageAppendTibiaStl->GetOutput()->GetDimensions()[1]<<imageAppendTibiaStl->GetOutput()->GetDimensions()[2];


    emit  signalslicenoClip(m_infemurdim, m_intibdim,m_infemurhip, m_intibankle);



    return imageAppend->GetOutput();
}



























vtkSmartPointer<vtkImageData> MPRInterface::resamplePatientdata(vtkSmartPointer<vtkImageData> imagedata)
{
    qDebug()<<"inside resamplePatientdata"<<imagedata->GetDimensions()[0]
           <<imagedata->GetDimensions()[1]<<imagedata->GetDimensions()[2];
    qDebug()<<"before resamplePatientdata origin"<<imagedata->GetOrigin()[0]
           <<imagedata->GetOrigin()[1]<<imagedata->GetOrigin()[2];

    vtkSmartPointer<vtkImageResample> resample = vtkSmartPointer<vtkImageResample>::New();
    // Find the smallest spacing across all images for a consistent resampling
    double commonSpacing[3] = { std::numeric_limits<double>::max(), std::numeric_limits<double>::max(), std::numeric_limits<double>::max() };

    // Get the minimum spacing from all images (you can customize this logic)
    for (size_t i = 0; i <3; ++i) {
        // Assuming vtkImage has been created
        double* currentSpacing = imagedata->GetSpacing();
        for (int j = 0; j < 3; ++j) {
            commonSpacing[j] = std::min(commonSpacing[j], currentSpacing[j]);
        }
    }

    // Set the resampling filter parameters
    resample->SetInputData(imagedata);

    qDebug()<<"Resample Patient Data"<<m_dippdiff;
    // Use the common spacing for resampling all images
    resample->SetOutputSpacing(commonSpacing[0],commonSpacing[1],m_dippdiff);
    // Automatically calculate the output size based on the common spacing
    resample->Update(); // Let the filter calculate the output size
    qDebug()<<"Resample Patient Data"<<m_dippdiff;
    vtkSmartPointer<vtkImageData> imagedataresampled = vtkSmartPointer<vtkImageData>::New();

    imagedataresampled->SetOrigin(imagedata->GetOrigin());
    imagedataresampled->SetSpacing(imagedata->GetSpacing());
    imagedataresampled = resample->GetOutput();
    qDebug()<<"after resamplePatientdata"<<imagedataresampled->GetDimensions()[0]<<imagedataresampled->GetDimensions()[1]<<imagedataresampled->GetDimensions()[2];
    qDebug()<<"after resamplePatientdata origin"<<imagedataresampled->GetOrigin()[0]<<imagedataresampled->GetOrigin()[1]<<imagedataresampled->GetOrigin()[2];

    return imagedataresampled;
}

//added by anagha
void MPRInterface::slotAnatomyAnnotation(QString bone_name, int anatomyid, const QString& anatomy)
{
    qDebug()<<"***********slotAnatomyAnnotation"<<anatomyid<<anatomy<<bone_name;

    QString anatomyKey = bone_name + "_" + QString::number(anatomyid) + "_" + anatomy;
    qDebug()<<"anatomyKey"<<anatomyKey;

    //obtain the camera configuration for the selected landmark item
    obtainedConfig = getConfigForAnatomy(anatomyid,bone_name);
    setViewDirection(bone_name); //set view for femur/tibia

    isRepeatSelection = selectedAnatomies.contains(anatomyKey);

    pointchecked = false; //reset flag to enable checkmark when captured
    emit signalpointselected(pointchecked);

    if (isRepeatSelection) //retrieve the points
    {
        qDebug() << "isRepeatSelection in annotation??"<<isRepeatSelection;
        qDebug()<<"Parse for "<<bone_name<<anatomyid<<anatomy;

        // If anatomy was previously selected, retrieve the coordinates and show on slice
        std::array<double, 3> point = parseXML("Landmark.xml", bone_name, anatomyid, anatomy);
        //std::array<double, 3> point = retrievePoints( bone_name, anatomyid, anatomy);

        qDebug() << "Coordinates found in xml file:" << point[0] << point[1] << point[2];

        // Check if the point is valid (not 0,0,0)
        if (point[0] == 0.0 && point[1] == 0.0 && point[2] == 0.0)
        {
            qDebug() << "Warning: Parsed point from xml is (0,0,0).";
            isRepeatSelection = false;  // Reset flag to prevent incorrect assumptions

            //remove the point from 3d
            m_objthreeDView->m_objThreeDRender->m_3DRenderer->RemoveActor(threedpt_actor);
            m_objthreeDView->m_objThreeDRender->m_3DRenderWindow->Render();

            //remove the point from 2d
            m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->RemoveActor(crosshair_actorA);
            m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer()->RemoveActor(crosshair_actorC);
            m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->RemoveActor(crosshair_actorS);
            m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->Render();
            m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer()->Render();
            m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->Render();

            RCW[2]->GetInteractor()->Render();
            RCW[1]->GetInteractor()->Render();
            RCW[0]->GetInteractor()->Render();
        }
        else
        {
            qDebug() << "calling updateSlice(point);.";
            updateSlice(point);  // Reset flag to prevent incorrect assumptions
        }
    }
    else
    {
        qDebug() << "Not isRepeatSelection in annotation";//<<isRepeatSelection;
        // First-time selection, add to the set
        selectedAnatomies.insert(anatomyKey);

        //remove crosshair when no point is there.
        //remove the point from 3d
        if(threedpt_actor)
        {
            m_objthreeDView->m_objThreeDRender->m_3DRenderer->RemoveActor(threedpt_actor);
            m_objthreeDView->m_objThreeDRender->m_3DRenderWindow->Render();
        }

        m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->RemoveActor(crosshair_actorA);
        m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer()->RemoveActor(crosshair_actorC);
        m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->RemoveActor(crosshair_actorS);

       RCW[1] = m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget();
       RCW[0] = m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget();
       RCW[2] = m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget();

        m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderWindow()->Render();
        m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderWindow()->Render();
        m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderWindow()->Render();

        //        RCW[2]->GetInteractor()->Render();
        //        RCW[0]->GetInteractor()->Render();
        //        RCW[1]->GetInteractor()->Render();
    }
}

void MPRInterface::setViewDirection(const QString& anatomy)
{
    qDebug()<<"setViewDirection";

    //m_objthreeDView->m_objThreeDRender->m_3DRenderer->ResetCamera();

//    qDebug()<<"********config values obtained for setting 3d view in mpr"
//    <<obtainedConfig.direction[0]<<obtainedConfig.direction[1]<<obtainedConfig.direction[2]
//    <<obtainedConfig.viewUp[0]<<obtainedConfig.viewUp[1]<<obtainedConfig.viewUp[2]
//    <<obtainedConfig.location[0]<<obtainedConfig.location[1]<<obtainedConfig.location[2];

    CameraConfig configF1 = m_objthreeDView->m_objThreeDRender->getConfigForAnatomy("Femur", 1); //hip centre
    CameraConfig configF2 = m_objthreeDView->m_objThreeDRender->getConfigForAnatomy("Femur", 2); //femoral knee centre
    CameraConfig configT1 = m_objthreeDView->m_objThreeDRender->getConfigForAnatomy("Tibia", 1); //tibial knee centre
    CameraConfig configT5 = m_objthreeDView->m_objThreeDRender->getConfigForAnatomy("Tibia", 5); //tiia med malleoli
    CameraConfig configT6 = m_objthreeDView->m_objThreeDRender->getConfigForAnatomy("Tibia", 6); //tibia lat malleoli

    double p0[3] = {configF1.location[0], configF1.location[1], configF1.location[2]};
    double p1[3] = {configF2.location[0], configF2.location[1], configF2.location[2]};
    double p2[3] = {configT1.location[0], configT1.location[1], configT1.location[2]};
    double p3[3] = {configT5.location[0], configT5.location[1], configT5.location[2]};
    double p4[3] = {configT6.location[0], configT6.location[1], configT6.location[2]};

//    qDebug() << "p0 (F1):" << p0[0] << p0[1] << p0[2];
//    qDebug() << "p1 (F2):" << p1[0] << p1[1] << p1[2];
//    qDebug() << "p2 (T1):" << p2[0] << p2[1] << p2[2];
//    qDebug() << "p3 (T5):" << p3[0] << p3[1] << p3[2];
//    qDebug() << "p4 (T6):" << p4[0] << p4[1] << p4[2];

    //femoral axis
    m_femoralAxis[0] =  p1[0] - p0[0];
    m_femoralAxis[1] =  p1[1] - p0[1];
    m_femoralAxis[2] =  p1[2] - p0[2];
    //qDebug() << "Femoral axis:" << m_femoralAxis[0] << m_femoralAxis[1] << m_femoralAxis[2];

    //tibial axis
    double midPtMalleoli[3] = { (p3[0] + p4[0]) / 2, (p3[1] + p4[1]) / 2, (p3[2] + p4[2]) / 2 };
    m_tibialAxis[0] =  p2[0] - midPtMalleoli[0];
    m_tibialAxis[1] =  p2[1] - midPtMalleoli[1];
    m_tibialAxis[2] =  p2[2] - midPtMalleoli[2] ;
    //qDebug() << "Tibial axis:" << m_tibialAxis[0] << m_tibialAxis[1] << m_tibialAxis[2];

    double direction[3];
    if(anatomy == "Femur")
    {
        direction[0] = m_femoralAxis[0];
        direction[1] = m_femoralAxis[1];
        direction[2] = m_femoralAxis[2];
    }
    else
    {
        direction[0] = m_tibialAxis[0];
        direction[1] = m_tibialAxis[1];
        direction[2] = m_tibialAxis[2];
    }
    //qDebug() << "direction of axis:" << direction[0] << direction[1] << direction[2];
    vtkMath::Normalize(direction);

    // Rotate the direction vector based on input angles
    double rotatedDirection[3] = { direction[0], direction[1], direction[2] };
    RotateVector(rotatedDirection, obtainedConfig.viewUp[0], obtainedConfig.viewUp[1], obtainedConfig.viewUp[2]);
    vtkMath::Normalize(rotatedDirection);

    // Set camera position after rotation
    m_objthreeDView->m_objThreeDRender->m_3DRenderer->GetActiveCamera()->SetPosition(
            obtainedConfig.location[0] + rotatedDirection[0]*1000,
            obtainedConfig.location[1] + rotatedDirection[1]*1000,
            obtainedConfig.location[2] + rotatedDirection[2]*1000);

     m_objthreeDView->m_objThreeDRender->m_3DRenderer->GetActiveCamera()->
             SetFocalPoint(obtainedConfig.location[0], obtainedConfig.location[1], obtainedConfig.location[2]);

     RotateVector(obtainedConfig.direction, obtainedConfig.viewUp[0], obtainedConfig.viewUp[1], obtainedConfig.viewUp[2]);
     vtkMath::Normalize(obtainedConfig.direction);
     m_objthreeDView->m_objThreeDRender->m_3DRenderer->GetActiveCamera()->SetViewUp(obtainedConfig.direction);


     m_objthreeDView->m_objThreeDRender->m_3DRenderWindow->Render();
     m_objthreeDView->m_objThreeDRender->m_3DInteractor->ReInitialize();


}

CameraConfig MPRInterface::getConfigForAnatomy(int id, const QString &anatomy)
{
    m_objthreeDView->m_objThreeDRender->loadConfigMap();

    return m_objthreeDView->m_objThreeDRender->getConfigForAnatomy(anatomy, id);
}

void MPRInterface::showCrossHairsAxial(std::array<double, 3> pt, vtkRenderer *renderer)
{
    //qDebug()<<"axial corsshair pt"<<pt[0]<<pt[1]<<pt[3];

    vtkSmartPointer<vtkAppendPolyData> crosshair_appendFilter = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkPolyDataMapper> crosshair_mapper = vtkSmartPointer<vtkPolyDataMapper>::New();

    // Create line sources for the axial crosshair
    axialLine1->SetPoint1(pt[0] - 5.0, pt[1], pt[2]);
    axialLine1->SetPoint2(pt[0] + 5.0, pt[1], pt[2]);

    axialLine2->SetPoint1(pt[0], pt[1] - 5.0, pt[2]);
    axialLine2->SetPoint2(pt[0], pt[1] + 5.0, pt[2]);

    // Append the lines to create combined crosshairs
    crosshair_appendFilter->AddInputConnection(axialLine1->GetOutputPort());
    crosshair_appendFilter->AddInputConnection(axialLine2->GetOutputPort());
    crosshair_appendFilter->Update();

    crosshair_mapper->SetInputConnection(crosshair_appendFilter->GetOutputPort());

    crosshair_actorA->SetMapper(crosshair_mapper);
    crosshair_actorA->GetProperty()->SetColor(1.0, 1.0, 0.0); // yellow color for the crosshair
    crosshair_actorA->GetProperty()->SetLineWidth(3.0);

    renderer->AddActor(crosshair_actorA);

    renderer->Render();
}

void MPRInterface::showCrossHairsCoronal(std::array<double, 3> pt, vtkRenderer *renderer)
{
    //qDebug()<<"coronal crosshair pt"<<pt[0]<<pt[1]<<pt[3];

    vtkSmartPointer<vtkAppendPolyData> crosshair_appendFilter = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkPolyDataMapper> crosshair_mapper = vtkSmartPointer<vtkPolyDataMapper>::New();

    // Create line sources for the coronal crosshair

    coronalLine1->SetPoint1(offsetcoronal-pt[0] - 5.0, pt[1],pt[2]); // pt[0] - 5.0, 0.0, pt[2] was working! don't know why
    coronalLine1->SetPoint2(offsetcoronal-pt[0] + 5.0, pt[1], pt[2]);

    coronalLine2->SetPoint1(offsetcoronal-pt[0], pt[1], pt[2] - 5.0);
    coronalLine2->SetPoint2(offsetcoronal-pt[0], pt[1], pt[2] + 5.0);

    // Append the lines to create combined crosshairs
    crosshair_appendFilter->AddInputConnection(coronalLine1->GetOutputPort());
    crosshair_appendFilter->AddInputConnection(coronalLine2->GetOutputPort());
    crosshair_appendFilter->Update();

    crosshair_mapper->SetInputConnection(crosshair_appendFilter->GetOutputPort());

    crosshair_actorC->SetMapper(crosshair_mapper);
    crosshair_actorC->GetProperty()->SetColor(1.0, 1.0, 0.0); // yellow color for the crosshair
    crosshair_actorC->GetProperty()->SetLineWidth(3.0);

    renderer->AddActor(crosshair_actorC);
    renderer->Render();
}

void MPRInterface::showCrossHairsSagittal(std::array<double, 3> pt, vtkRenderer *renderer)
{
    //qDebug()<<"sagittal corsshair pt"<<pt[0]<<pt[1]<<pt[3];


    vtkSmartPointer<vtkAppendPolyData> crosshair_appendFilter = vtkSmartPointer<vtkAppendPolyData>::New();
    vtkSmartPointer<vtkPolyDataMapper> crosshair_mapper = vtkSmartPointer<vtkPolyDataMapper>::New();

    // Create line sources for the sagittal crosshair
    sagittalLine1->SetPoint1(pt[0], pt[1] - 5.0, pt[2]);
    sagittalLine1->SetPoint2(pt[0], pt[1] + 5.0, pt[2]);

    sagittalLine2->SetPoint1(pt[0], pt[1], pt[2] - 5.0);
    sagittalLine2->SetPoint2(pt[0], pt[1], pt[2] + 5.0);

    // Append the lines to create combined crosshairs
    crosshair_appendFilter->AddInputConnection(sagittalLine1->GetOutputPort());
    crosshair_appendFilter->AddInputConnection(sagittalLine2->GetOutputPort());
    crosshair_appendFilter->Update();

    crosshair_mapper->SetInputConnection(crosshair_appendFilter->GetOutputPort());

    crosshair_actorS->SetMapper(crosshair_mapper);
    crosshair_actorS->GetProperty()->SetColor(1.0, 1.0, 0.0); // yellow color for the crosshair
    crosshair_actorS->GetProperty()->SetLineWidth(3.0);

    renderer->AddActor(crosshair_actorS);
    renderer->Render();
}

void MPRInterface::SetDicomDirectory(QString qstrDcmDir,QString fullpath, QString selKnee)
{
    QString dcmPath = qstrDcmDir;
    QString fullPath = fullpath;
    QString SelKnee = selKnee;
    qDebug()<<"SetDicomDirectory in mdiHolderMPR "<<dcmPath<<fullPath;
    emit signalDcmDirectory(dcmPath,fullPath, SelKnee);
}

//checking if poitn
void MPRInterface::slotpointincoronal(bool coronalpoint)
{
    pointincoronal = coronalpoint;
}

void MPRInterface::resetWlWwAx()
{
    m_objaxialView->m_qpbResetWlWw->setChecked(false);

    ////////////////
    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->ResetCamera(); //test

    //    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetInteractorStyle()->
    //            InvokeEvent(vtkCommand::ResetWindowLevelEvent,this);//commented

    //m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetInteractorStyle()->InvokeEvent(vtkCommand::ResetCameraClippingRangeEvent,this); //

    qDebug() << "Parallel scale in Ax reset slot set to:" << m_objaxialView->m_objClassAxialView->m_parallelScale;
    //    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->Reset(); // this removes crosshair

    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->
            SetParallelScale(m_objaxialView->m_objClassAxialView->m_parallelScale);

    qDebug()<<"WW and WL when resetting in Axial : "<<m_objaxialView->m_objClassAxialView->m_winWidth
           <<m_objaxialView->m_objClassAxialView->m_winLevel;


    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->SetColorWindow(m_objaxialView->m_objClassAxialView->m_winWidth);
    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->SetColorLevel(m_objaxialView->m_objClassAxialView->m_winLevel);


    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->
            SetFocalPoint(m_mdiPickedPt[0], m_mdiPickedPt[1], m_mdiPickedPt[2]);//


    //testing only
//    if (m_mdiPickedPt[0] != 0.0 && m_mdiPickedPt[1] != 0.0 && m_mdiPickedPt[2] != 0.0)
//    {
//        m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->
//                                    SetFocalPoint(m_mdiPickedPt[0], m_mdiPickedPt[1], m_mdiPickedPt[2]);
//    }
//    else {
//        m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->
//                                    SetFocalPoint(0, 0, 0);
//    }


    m_objaxialView->m_objClassAxialView->m_RenderWindowAxial->Render();
    //RCW[2]->GetInteractor()->Render();
}

void MPRInterface::resetWlWwCor()
{
    m_objCoronalView->m_qpbResetWlWw->setChecked(false);

    ////////////////
    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer()->ResetCamera(); //test



    //m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetInteractorStyle()->InvokeEvent(vtkCommand::ResetWindowLevelEvent,this);

    qDebug() << "Parallel scale in Cor reset slot set to:" << m_objCoronalView->m_objClassCoronalView->m_parallelScale;
    //m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->Reset();// this removes crosshair
    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->
                                    SetParallelScale(m_objCoronalView->m_objClassCoronalView->m_parallelScale);

//qDebug()<<"reset in coronal"<<m_objCoronalView->m_objClassCoronalView->m_winWidth<<m_objCoronalView->m_objClassCoronalView->m_winLevel;

    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->SetColorWindow(m_objCoronalView->m_objClassCoronalView->m_winWidth);
    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->SetColorLevel(m_objCoronalView->m_objClassCoronalView->m_winLevel);




  //  m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer()->ResetCamera(); ///// testing






    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->
            SetFocalPoint(offsetcoronal-m_mdiPickedPt[0], m_mdiPickedPt[1], m_mdiPickedPt[2]);



    m_objCoronalView->m_objClassCoronalView->m_RenderWindowCoronal->Render();
    //RCW[0]->GetInteractor()->Render(); //
}

void MPRInterface::resetWlWwSag()
{
    m_objsagitalView->m_qpbResetWlWw->setChecked(false);

    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->ResetCamera(); //test




    //m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetInteractorStyle()->InvokeEvent(vtkCommand::ResetWindowLevelEvent,this);

    qDebug() << "Parallel scale in Sag reset slot set to:" << m_objsagitalView->m_objClassSagittalView->m_parallelScale;
    //m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->Reset(); // this removes crosshair
    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->
                                    SetParallelScale(m_objsagitalView->m_objClassSagittalView->m_parallelScale);


    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->SetColorWindow(m_objsagitalView->m_objClassSagittalView->m_winWidth);
    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->SetColorLevel(m_objsagitalView->m_objClassSagittalView->m_winLevel);



    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->
                    SetFocalPoint(m_mdiPickedPt[0], m_mdiPickedPt[1], m_mdiPickedPt[2]);

    m_objsagitalView->m_objClassSagittalView->m_RenderWindowSagittal->Render();
    //RCW[1]->GetInteractor()->Render();
}

void MPRInterface::slotIPPDiff(double ippdiif)
{
    m_dippdiff = ippdiif;
    qDebug()<<"IPP Difference"<<m_dippdiff;
}

//for 3d : draw a sphere at received position
//for acs : set reslice origin to picked pos; pass picked pos to draw crosshair at that loc
//for saving point : emit signal to save in xml file/annotation object class
//void MPRInterface::updateSlice(std::array<double, 3> pt)
//{
//    //parvathy- for checking if point is selected in mpr
//    pointchecked = true;
//    emit signalpointselected(pointchecked);
//    //pointchecked = false;

//    //    if (!isRepeatSelection)
//    //    {
//    //        emit signalpointselected(true);
//    //    }

////added
//    //std::array<double,3> dataPt = pt;          // start with the incoming pt
//   // dataPt[0] = offsetcoronal - dataPt[0];   // flip X back to data coords


//    threedpt->SetRadius(4.0);
//    threedpt_mapper->SetInputConnection(threedpt->GetOutputPort());
//    threedpt_actor->SetMapper(threedpt_mapper);
//    threedpt_actor->GetProperty()->SetColor(1.0, 0.0, 0.0); // red color

//    m_objthreeDView->m_objThreeDRender->m_3DRenderer->AddActor(threedpt_actor);



//    //parvathy -//check if point is selected from coronal, if true, subtrct the offset before saving to xml
//    if (pointincoronal )
//    {
//        m_mdiPickedPt ={ offsetcoronal-pt[0],pt[1],pt[2]}; //

//        //dataPt[0] = offsetcoronal - dataPt[0];   // flip X back to data coords
//        //m_mdiPickedPt  = dataPt;



//        pointincoronal=false;
//        showCrossHairsAxial(m_mdiPickedPt, m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer());
//        showCrossHairsCoronal(m_mdiPickedPt, m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer());
//        showCrossHairsSagittal(m_mdiPickedPt, m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer());
//        threedpt->SetCenter(m_mdiPickedPt[0],m_mdiPickedPt[1],m_mdiPickedPt[2]);
////        showCrossHairsAxial(dataPt, m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer());
////        showCrossHairsCoronal(dataPt, m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer());
////        showCrossHairsSagittal(dataPt, m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer());
////        threedpt->SetCenter(dataPt[0],dataPt[1],dataPt[2]);



//        //threedpt->SetCenter(pt[0],pt[1],pt[2]);
////        threedpt->SetRadius(4.0);
////        threedpt_mapper->SetInputConnection(threedpt->GetOutputPort());
////        threedpt_actor->SetMapper(threedpt_mapper);
////        threedpt_actor->GetProperty()->SetColor(1.0, 0.0, 0.0); // red color
////        m_objthreeDView->m_objThreeDRender->m_3DRenderer->AddActor(threedpt_actor);




//        for (int i = 0; i < 3; ++i)
//        {
//            auto rc = RCW[i]->GetResliceCursorRepresentation()->GetResliceCursor();
//            rc->SetCenter (m_mdiPickedPt.data());               // <- use the same coords
//            rc->GetPlane(i)->SetOrigin(m_mdiPickedPt.data());
//            rc->Update();
//        }

//        m_objaxialView   ->m_objClassAxialView   ->m_ResliceImageViewerAxial   ->GetRenderer()->GetActiveCamera()->SetFocalPoint(m_mdiPickedPt.data());
//        m_objCoronalView ->m_objClassCoronalView ->m_ResliceImageViewerCoronal ->GetRenderer()->GetActiveCamera()->SetFocalPoint(m_mdiPickedPt.data());
//        m_objsagitalView ->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->SetFocalPoint(m_mdiPickedPt.data());
//        m_objthreeDView  ->m_objThreeDRender     ->m_3DRenderer                ->GetActiveCamera()->SetFocalPoint(m_mdiPickedPt.data());




//        RCW[0]->GetInteractor()->Render();
//        RCW[1]->GetInteractor()->Render();
//        RCW[2]->GetInteractor()->Render();

//    }
//    else
//    {

//        m_mdiPickedPt = pt;
//        pointincoronal= false;
//        showCrossHairsAxial(m_mdiPickedPt, m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer());
//        showCrossHairsCoronal(m_mdiPickedPt, m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer());
//        showCrossHairsSagittal(m_mdiPickedPt, m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer());
//        threedpt->SetCenter(m_mdiPickedPt[0],m_mdiPickedPt[1],m_mdiPickedPt[2]);


//        for(int i=0; i<2; i++)
//        {
//            vtkResliceCursor* resliceCursor = RCW[i]->GetResliceCursorRepresentation()->GetResliceCursor();
//             resliceCursor->SetCenter(pt[0], pt[1], pt[2]);
//              resliceCursor->GetPlane(i)->SetOrigin(pt[0], pt[1], pt[2]);
//    //        resliceCursor->SetCenter(m_mdiPickedPt[0], m_mditransformedPt[1], m_mdiPickedPt[2]);
//    //        resliceCursor->GetPlane(i)->SetOrigin(m_mdiPickedPt[0], m_mdiPickedPt[1], m_mdiPickedPt[2]);

//            resliceCursor->Update();
//        }


//        m_objaxialView   ->m_objClassAxialView   ->m_ResliceImageViewerAxial   ->GetRenderer()->GetActiveCamera()->SetFocalPoint(m_mdiPickedPt.data());
//        m_objCoronalView ->m_objClassCoronalView ->m_ResliceImageViewerCoronal ->GetRenderer()->GetActiveCamera()->SetFocalPoint(m_mdiPickedPt.data());
//        m_objsagitalView ->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->SetFocalPoint(m_mdiPickedPt.data());
//        m_objthreeDView  ->m_objThreeDRender     ->m_3DRenderer                ->GetActiveCamera()->SetFocalPoint(m_mdiPickedPt.data());




//        RCW[0]->GetInteractor()->Render();
//        RCW[1]->GetInteractor()->Render();
//        RCW[2]->GetInteractor()->Render();



//    }

//    qDebug()<<"Update slice -end of if/else";

////    //threedpt->SetCenter(pt[0],pt[1],pt[2]);
////    threedpt->SetRadius(4.0);
////    threedpt_mapper->SetInputConnection(threedpt->GetOutputPort());
////    threedpt_actor->SetMapper(threedpt_mapper);
////    threedpt_actor->GetProperty()->SetColor(1.0, 0.0, 0.0); // red color
////    m_objthreeDView->m_objThreeDRender->m_3DRenderer->AddActor(threedpt_actor);

//   // for(int i=0; i<3; i++)
////    for(int i=0; i<2; i++)
////    {
////        vtkResliceCursor* resliceCursor = RCW[i]->GetResliceCursorRepresentation()->GetResliceCursor();
////        // resliceCursor->SetCenter(pt[0], pt[1], pt[2]);
////        //  resliceCursor->GetPlane(i)->SetOrigin(pt[0], pt[1], pt[2]);
//////        resliceCursor->SetCenter(m_mdiPickedPt[0], m_mditransformedPt[1], m_mdiPickedPt[2]);
//////        resliceCursor->GetPlane(i)->SetOrigin(m_mdiPickedPt[0], m_mdiPickedPt[1], m_mdiPickedPt[2]);

////        resliceCursor->SetCenter (dataPt.data());               // <- use the same coords
////            resliceCursor->GetPlane(i)->SetOrigin(dataPt.data());
////        resliceCursor->Update();
////    }

//   // vtkResliceCursor* resliceCursorCor = RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor();

////    resliceCursorCor->SetCenter(pt[0], pt[1], pt[2]);
////    resliceCursorCor->GetPlane(0)->SetOrigin(pt[0], pt[1], pt[2]);
////    resliceCursorCor->Update();


//    //anagha added on 15-01-2025
//    //dynamic zoom on the annotated point
////    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->SetFocalPoint(pt[0], pt[1], pt[2]);
////    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->SetFocalPoint(offsetcoronal-pt[0], pt[1], pt[2]);
////    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->SetFocalPoint(pt[0], pt[1], pt[2]);
////    m_objthreeDView->m_objThreeDRender->m_3DRenderer->GetActiveCamera()->SetFocalPoint(pt[0], pt[1], pt[2]);










////    m_objthreeDView->m_objThreeDRender->m_3DRenderWindow->GetInteractor()->Render();
////    RCW[0]->GetInteractor()->Render();
////    RCW[1]->GetInteractor()->Render();
////    RCW[2]->GetInteractor()->Render();

//    // Emit signal only if it is not a repeat selection(to avoid overwriting)
//    if (!isRepeatSelection)
//    {
//        emit signalPickedPt(m_mdiPickedPt);
//    }

//    isRepeatSelection = false;;
//    qDebug()<<"isRepeatSelection current val"<<isRepeatSelection;
//}


void MPRInterface::updateSlice(std::array<double,3> ptIn)
{
    pointchecked = true;
    emit signalpointselected(pointchecked);

    qDebug()<<"Update slice";

    std::array<double,3> dataPt = ptIn;          // start with the incoming pt
    if (pointincoronal)                          // click came from coronal
        dataPt[0] = offsetcoronal - dataPt[0];   // flip X back to data coords

    m_mdiPickedPt  = dataPt;
    pointincoronal = false;                      // reset for next pick

    showCrossHairsAxial   (dataPt, m_objaxialView   ->m_objClassAxialView   ->m_ResliceImageViewerAxial   ->GetRenderer());
    showCrossHairsCoronal (dataPt, m_objCoronalView ->m_objClassCoronalView ->m_ResliceImageViewerCoronal ->GetRenderer());
    showCrossHairsSagittal(dataPt, m_objsagitalView ->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer());

    threedpt->SetCenter (dataPt[0], dataPt[1], dataPt[2]);
    threedpt->SetRadius (4.0);
    threedpt_mapper->SetInputConnection(threedpt->GetOutputPort());
    threedpt_actor ->SetMapper (threedpt_mapper);
    threedpt_actor ->GetProperty()->SetColor(1.0, 0.0, 0.0);
    m_objthreeDView->m_objThreeDRender->m_3DRenderer->AddActor(threedpt_actor);

       qDebug()<<"Update slice"<<dataPt[0]<<dataPt[1]<<dataPt[2];


    for (int i = 0; i < 3; ++i)
    {
        auto rc =RCW[i]->GetResliceCursorRepresentation()->GetResliceCursor();
        rc->SetCenter (dataPt.data());               // <- use the same coords
        rc->GetPlane(i)->SetOrigin(dataPt.data());
        rc->Update();
    }

        qDebug()<<"Update slice";

    m_objaxialView   ->m_objClassAxialView   ->m_ResliceImageViewerAxial   ->GetRenderer()->GetActiveCamera()->SetFocalPoint(dataPt.data());
    m_objCoronalView ->m_objClassCoronalView ->m_ResliceImageViewerCoronal ->GetRenderer()->GetActiveCamera()->SetFocalPoint(dataPt.data());
    m_objsagitalView ->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->SetFocalPoint(dataPt.data());
    m_objthreeDView  ->m_objThreeDRender     ->m_3DRenderer                ->GetActiveCamera()->SetFocalPoint(dataPt.data());

    m_objthreeDView->m_objThreeDRender->m_3DRenderWindow->GetInteractor()->Render();
    RCW[0]->GetInteractor()->Render();
    RCW[1]->GetInteractor()->Render();
   RCW[2]->GetInteractor()->Render();

    if (!isRepeatSelection)
        emit signalPickedPt(m_mdiPickedPt);

    isRepeatSelection = false;
}

void MPRInterface::RotateVector(double* vector, double angleX, double angleY, double angleZ)
{
    double radX = DegreesToRadians(angleX);
    double radY = DegreesToRadians(angleY);
    double radZ = DegreesToRadians(angleZ);

    // Rotation around X-axis
    double tempY = vector[1] * cos(radX) - vector[2] * sin(radX);
    double tempZ = vector[1] * sin(radX) + vector[2] * cos(radX);
    vector[1] = tempY;
    vector[2] = tempZ;

    // Rotation around Y-axis
    double tempX = vector[0] * cos(radY) + vector[2] * sin(radY);
    tempZ = -vector[0] * sin(radY) + vector[2] * cos(radY);
    vector[0] = tempX;
    vector[2] = tempZ;

    // Rotation around Z-axis
    tempX = vector[0] * cos(radZ) - vector[1] * sin(radZ);
    tempY = vector[0] * sin(radZ) + vector[1] * cos(radZ);
    vector[0] = tempX;
    vector[1] = tempY;
}




//anagha ; to view already annotated points
// Function to parse XML and get the XYZ point based on bone name, anatomy ID, and anatomy
std::array<double, 3> MPRInterface::parseXML(const std::string& filename, const QString& boneName,
                                             int anatomyID,  QString anatomy)
{
    qDebug() << "parseXML"<<anatomy;
    std::array<double, 3> point = {};  // Initialize with empty values (0, 0, 0)

    // Load the XML file
    vtkSmartPointer<vtkXMLDataElement> root = vtkXMLUtilities::ReadElementFromFile(filename.c_str());
    if (!root) {
        qDebug() << "Failed to load XML file:" << QString::fromStdString(filename);
        return point;  // Return an empty array if file loading fails
    }

    bool found = false;

    for (int i = 0; i < root->GetNumberOfNestedElements(); ++i)
    {
        vtkXMLDataElement* element = root->GetNestedElement(i);
        if (!element) continue;

        // Retrieve and compare attributes
        const char* xmlBoneName = element->GetAttribute("bone_name");
        const char* xmlAnatomy = element->GetAttribute("anatomy");
        int xmlAnatomyID = 0;
        element->GetScalarAttribute("anatomyid", xmlAnatomyID);

        // Perform exact match check on all attributes
        if (xmlBoneName && xmlAnatomy &&
                boneName == QString(xmlBoneName) &&
                anatomyID == xmlAnatomyID &&
                anatomy == QString(xmlAnatomy))
            // If all conditions match, retrieve the coordinates
        {
            double x = 0, y = 0, z = 0;
            element->GetScalarAttribute("x", x);
            element->GetScalarAttribute("y", y);
            element->GetScalarAttribute("z", z);

            point = {x, y, z};
            found = true;
            break;
        }
    }

    if (!found) {
        qDebug() << "No matching point found in XML for:" << boneName << anatomyID << anatomy;
    } else {
        qDebug() << "Found coordinates for" << boneName << anatomyID << anatomy << ":" << point[0] << point[1] << point[2];
    }

    return point;
}



std::array<double, 3> MPRInterface::parseXML(const std::string &filename, const QString &boneName, int anatomyID)
{
    std::array<double, 3> point = {};  // Initialize with empty values (0, 0, 0)

    // Load the XML file
    vtkSmartPointer<vtkXMLDataElement> root = vtkXMLUtilities::ReadElementFromFile(filename.c_str());
    if (!root) {
        qDebug() << "Failed to load XML file:" << QString::fromStdString(filename);
        return point;  // Return an empty array if file loading fails
    }

    bool found = false;

    for (int i = 0; i < root->GetNumberOfNestedElements(); ++i)
    {
        vtkXMLDataElement* element = root->GetNestedElement(i);
        if (!element) continue;

        // Retrieve and compare attributes
        const char* xmlBoneName = element->GetAttribute("bone_name");
        int xmlAnatomyID = 0;
        element->GetScalarAttribute("anatomyid", xmlAnatomyID);

        // Perform loose match check on all attributes
        if (xmlBoneName && boneName == QString(xmlBoneName) && anatomyID == xmlAnatomyID)
        // If conditions match, retrieve the coordinates
        {
            double x = 0, y = 0, z = 0;
            element->GetScalarAttribute("x", x);
            element->GetScalarAttribute("y", y);
            element->GetScalarAttribute("z", z);

            point = {x, y, z};
            found = true;
            break;
        }
    }

    if (!found) {
        qDebug() << "No matching point found in XML for:" << boneName << anatomyID << anatomyID;
    } else {
        qDebug() << "Found coordinates for" << boneName << anatomyID << anatomyID << ":" << point[0] << point[1] << point[2];
    }

    return point;
}

std::array<double, 3> MPRInterface::retrievePoints( const QString& boneName, int anatomyID,  QString anatomy)
{
    qDebug() << "retrievePoints"<<anatomy;
    std::array<double, 3> point = {};  // Initialize with empty values (0, 0, 0)

    bool found = false;

    annotationlandmarkPoints= m_objlandmarkpoints->landmarkData;

    for (auto it = annotationlandmarkPoints.begin(); it != annotationlandmarkPoints.end(); ++it) {


        landmarkannoatateddata =it.value();  // Return the AnatomyData if boneName matches
        if (landmarkannoatateddata.anatomy == anatomy && landmarkannoatateddata.anatomyId==anatomyID && landmarkannoatateddata.boneName==boneName)
        {
            double x = 0, y = 0, z = 0;
            x= landmarkannoatateddata.x;
            y= landmarkannoatateddata.y;
            z= landmarkannoatateddata.z;
            point = {x, y, z};
            found = true;
            break;
        }

    }


    if (!found) {
        qDebug() << "No matching point found in XML for:" << boneName << anatomyID << anatomy;
    } else {
        qDebug() << "Found coordinates for" << boneName << anatomyID << anatomy << ":" << point[0] << point[1] << point[2];
    }

    return point;
}


void MPRInterface::hindTheSubWindow()
{
    m_qMdiAreaforMPR->activeSubWindow()->hide();
    refreshWindow();
}

void MPRInterface::maxTheSubWindow()
{
    qDebug()<<"MDIEg maxTheSubWindow-Strat";
    if(isActiveSubWinMin)
    {
        qDebug()<<"MDIEg maxTheSubWindow-isActiveSubWinMin";
        m_qMdiAreaforMPR->activeSubWindow()->showMaximized();
        isActiveSubWinMin=false;
    }
    else
    {
        qDebug()<<"MDIEg maxTheSubWindow-isActiveSubWinMin else";
        m_qMdiAreaforMPR->activeSubWindow()->showNormal();
        isActiveSubWinMin=true;
        refreshWindow();
    }
    qDebug()<<"MDIEg maxTheSubWindow-end";
}

void MPRInterface::refreshWindow()
{
    qDebug()<<"MDIEg refreshwindow-Strat";
    m_qMdiAreaforMPR->subWindowList(QMdiArea::CreationOrder);
    m_qMdiAreaforMPR->activateNextSubWindow();
    m_qMdiAreaforMPR->setActivationOrder(QMdiArea::CreationOrder);
    m_qMdiAreaforMPR->tileSubWindows();
    m_qMdiAreaforMPR->setViewMode(QMdiArea::SubWindowView);
    m_qMdiAreaforMPR->showMaximized();
    qDebug()<<"MDIEg refreshwindow-End";
}

void MPRInterface::EnablePointSelection()
{
    qDebug()<<"Enable point selection";

    //m_blPointSelected = false;

    // to visualise points on windows
    //    connect(m_objaxialView->m_objClassAxialView, &ClassAxialView::signalPickedPtAxial,
    //            this , &mdiHolderMPR::updateSlice);
    //    connect(m_objCoronalView->m_objClassCoronalView, &ClassCoronalView::signalPickedPtCoronal,
    //            this , &mdiHolderMPR::updateSlice);
    //    connect(m_objsagitalView->m_objClassSagittalView, &ClassSagittalView::signalPickedPtSagittal,
    //            this , &mdiHolderMPR::updateSlice);
    //    connect(m_objthreeDView->m_objThreeDRender, &ThreeDRender::signalPickedPt3D,
    //            this , &mdiHolderMPR::updateSlice);

}

//dhanyasree
void MPRInterface::SliceSlot()
{
    qDebug()<<"SliceSlot commented for now";
    connect(m_objaxialView->m_objClassAxialView, &ClassAxialView::axeSlice,
            this , &MPRInterface::sliceChangeByaxial);
    connect(m_objCoronalView->m_objClassCoronalView, &ClassCoronalView::corSlice,
            this , &MPRInterface::sliceChangeBycoronal);
    connect(m_objsagitalView->m_objClassSagittalView, &ClassSagittalView::sagSlice,
            this , &MPRInterface::sliceChangeBysagital);

}
void MPRInterface::sliceChangeByaxial(double* centre)
{
    RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(sliceCenter1_coronal[0],centre[2],sliceCenter1_coronal[2]);
    RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[2],sliceCenter2_sagittal[1],sliceCenter2_sagittal[2]);
    RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[0],centre[1],centre[2]);

    RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->Update();
    RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->Update();
    RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->Update();

    RCW[0]->GetInteractor()->Render();
    RCW[1]->GetInteractor()->Render();
    RCW[2]->GetInteractor()->Render();
}

void MPRInterface::sliceChangeBycoronal(double *centre)
{
    RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[0],centre[1],centre[2]);
    RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[1],sliceCenter2_sagittal[1],sliceCenter2_sagittal[2]);
    RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(sliceCenter3_axial[0],sliceCenter3_axial[1],centre[1]);

    RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->Update();
    RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->Update();
    RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->Update();

    RCW[0]->GetInteractor()->Render();
    RCW[1]->GetInteractor()->Render();
    RCW[2]->GetInteractor()->Render();
}
void MPRInterface::sliceChangeBysagital(double *centre)
{
    RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(sliceCenter1_coronal[0],centre[0],sliceCenter1_coronal[2]);
    RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[0],centre[1],centre[2]);
    RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(sliceCenter3_axial[0],sliceCenter3_axial[1],centre[0]);

    RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->Update();
    RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->Update();
    RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->Update();

    RCW[0]->GetInteractor()->Render();
    RCW[1]->GetInteractor()->Render();
    RCW[2]->GetInteractor()->Render();
}

//reset ACS views together
void MPRInterface::setMPRreset()
{
    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetInteractorStyle()->InvokeEvent(vtkCommand::ResetWindowLevelEvent,this);
    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetInteractorStyle()->InvokeEvent(vtkCommand::ResetWindowLevelEvent,this);
    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetInteractorStyle()->InvokeEvent(vtkCommand::ResetWindowLevelEvent,this);

    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->Reset();
    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->Reset();
    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->Reset();

    m_objCoronalView->m_objClassCoronalView->m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->Zoom(1.2);
    m_objsagitalView->m_objClassSagittalView->m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->Zoom(1.2);
    m_objaxialView->m_objClassAxialView->m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->Zoom(1.2);

    RCW[0]->GetInteractor()->Render();
    RCW[1]->GetInteractor()->Render();
    RCW[2]->GetInteractor()->Render();
}

void MPRInterface::ClipTibiaFemur(int index)
{
    //qDebug() << "Tibia and femur ready to clip"<<index;

    m_annotTabIndex = index;
    double bounds_3d[6];

    if (m_annotTabIndex == 0)
    {
        qDebug()<<"ClipTibiaFemur index for Femur"<<"tab index"<<index;

        m_objthreeDView->m_objThreeDRender->RemoveBoneActor();
       // m_objthreeDView->m_objThreeDRender->m_3DRenderer->RemoveActor(threedpt_actor);

        vtkSmartPointer<vtkActor> femurActor = m_objthreeDView->m_objThreeDRender->GetFemurActor();
        m_objthreeDView->m_objThreeDRender->m_3DRenderer->AddActor(femurActor);


        femurActor->GetBounds(bounds_3d);  // bounds: [xmin, xmax, ymin, ymax, zmin, zmax]



        //pass bounds to orientation markers
        double bounds1[6]; //invalid result 1 -1 1 -1 1 -1
        m_objthreeDView->m_objThreeDRender->boneActorfemur->GetBounds(bounds1);
        // qDebug()<<"bounds of the segmented femur : "<<bounds1[0]<<bounds1[1]<<bounds1[2]
        //<<bounds1[3]<<bounds1[4]<<bounds1[5];
        m_objthreeDView->m_objThreeDRender->setOrienActPos(bounds1);


    }

    else if (m_annotTabIndex == 1)
    {
        qDebug()<<"ClipTibiaFemur index for Tibia"<<"tab index"<<index;

       // m_objthreeDView->m_objThreeDRender->m_3DRenderer->RemoveActor(threedpt_actor);
        m_objthreeDView->m_objThreeDRender->RemoveBoneActor();

        vtkSmartPointer<vtkActor> tibiaActor = m_objthreeDView->m_objThreeDRender->GetTibiaActor();
        m_objthreeDView->m_objThreeDRender->m_3DRenderer->AddActor(tibiaActor);

        tibiaActor->GetBounds(bounds_3d);  // bounds: [xmin, xmax, ymin, ymax, zmin, zmax]


        //getting bounds from vtk actor
        double bounds2[6];
        tibiaActor->GetBounds(bounds2);
        //qDebug()<<"bounds of the segmented actor in cliptibia : "<<bounds2[0]<<bounds2[1]<<bounds2[2]
        //<<bounds2[3]<<bounds2[4]<<bounds2[5];
        m_objthreeDView->m_objThreeDRender->setOrienActPos(bounds2);
    }


    //m_objthreeDView->m_objThreeDRender->m_3DRenderer->ResetCamera(); //

    //m_objthreeDView->m_objThreeDRender->m_3DRenderer->RemoveAllLights();
    //m_objthreeDView->m_objThreeDRender->m_3DRenderer->AutomaticLightCreationOff();


    m_objthreeDView->m_objThreeDRender->m_3DRenderer->GetActiveCamera()->ParallelProjectionOn();
    m_objthreeDView->m_objThreeDRender->m_3DRenderer->GetActiveCamera()->SetParallelScale(48); //50

    //m_objthreeDView->m_objThreeDRender->m_3DRenderer->ResetCameraClippingRange();


    //-------------- set clipping range ---------------//
    // Calculate the distance from the camera to the bounding box
    double diagonal = sqrt(
                        pow(bounds_3d[1] - bounds_3d[0], 2) +
                        pow(bounds_3d[3] - bounds_3d[2], 2) +
                        pow(bounds_3d[5] - bounds_3d[4], 2));

    // Set the clipping range
    double nearClip = diagonal * 0.1;  // Near clipping plane should be a fraction of the diagonal
    double farClip = diagonal * 10.0;  // Far clipping plane should be larger

    // Ensure clipping planes are within reasonable bounds
    nearClip = std::max(nearClip, 1.0); // Avoid setting near clipping plane to zero
    farClip = std::max(farClip, nearClip + 1.0); // Ensure far plane is further than near plane

    m_objthreeDView->m_objThreeDRender->m_3DRenderer->GetActiveCamera()->SetClippingRange(nearClip,farClip+500);

    //------------------------------------------------//




    m_objthreeDView->m_objThreeDRender->m_3DRenderWindow->Render();
    m_objthreeDView->m_objThreeDRender->m_3DInteractor->Initialize(); //

    //    m_objthreeDView->m_objThreeDRender->m_3DRenderWindow->Render();
    //    m_objthreeDView->m_objThreeDRender->m_3DInteractor->Start();
}
