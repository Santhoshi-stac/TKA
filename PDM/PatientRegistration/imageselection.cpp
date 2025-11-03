#include "imageselection.h"

using SeriesMap = std::map<std::string, std::vector<QString>>;

imageselection::imageselection(QWidget *parent) : QWidget(parent)
{
    //m_objPatientData = new patientdata; //has one other instance
    m_objComputeHU = new ComputeHUValue;

    timer = new QTimer();





    m_qrbtnImageLessBtn = new QCheckBox("Image Less");
    m_qrbtnImageLessBtn->setStyleSheet("font-size:18px; font-family:Inter;");

    m_qrbtnImageBasedBtn = new QCheckBox("Image Based");
    m_qrbtnImageBasedBtn->setStyleSheet("font-size:18px; font-family:Inter;");

QHBoxLayout *qhblImgMode = new QHBoxLayout;
//qhblImgMode->addStretch();

    qhblImgMode->addWidget(m_qrbtnImageLessBtn,2, /*Qt::AlignLeft |*/ Qt::AlignHCenter);
    qhblImgMode->addWidget(m_qrbtnImageBasedBtn,2, Qt::AlignHCenter);


    QLabel *lblselecetdKnee = new QLabel("Knee Side");
    lblselecetdKnee->setStyleSheet({"border:none; font-size:18px; font-family:Inter;"});
    lblselecetdKnee->setAlignment(Qt::AlignCenter);

    m_qcbKnee = new QComboBox;
    m_qcbKnee->setObjectName("kneecomboBox");
    m_qcbKnee->addItem(tr("Select"));
    m_qcbKnee->addItem(tr("Left Knee"));
    m_qcbKnee->addItem(tr("Right Knee"));
    m_qcbKnee->setStyleSheet({"padding:0px; border-radius:0px;font-size:18px; font-family:Inter;"});

    //patient select button for imageless
    m_qpbPatSelect = new QPushButton("Select");
    m_qpbPatSelect->setObjectName("m_SelectButton");
    m_qpbPatSelect->setCheckable(true);
    m_qpbPatSelect->setEnabled(true);
    m_qpbPatSelect->setFocusPolicy(Qt::NoFocus);
    m_qpbPatSelect->setToolTip("Select a patient");

    QHBoxLayout* qhblPat = new QHBoxLayout;
    qhblPat->addStretch();
    qhblPat->addWidget(m_qpbPatSelect);//, Qt::AlignCenter);
    qhblPat->addStretch();


    m_qwPatSelect = new QWidget;
    m_qwPatSelect->setLayout(qhblPat);



    QHBoxLayout *m_qhblcomboboxLayout = new QHBoxLayout;
    m_qhblcomboboxLayout->addWidget(lblselecetdKnee,2);
    m_qhblcomboboxLayout->addWidget(m_qcbKnee,2);


    m_qwDCMWidget = new QVTKOpenGLWidget;
    m_ResliceImageViewer->SetRenderWindow(m_RenderWindow );
    m_qwDCMWidget->GetRenderWindow()->SetInteractor(m_Interaction);
    m_qwDCMWidget->SetRenderWindow(m_ResliceImageViewer->GetRenderWindow());

    m_qwSTLWidget= new QVTKOpenGLWidget;
    m_qwSTLWidget->SetRenderWindow(m_pvtkOpenGLRenWinSTL);

    QHBoxLayout *m_qvblVTKWidgetLayout = new QHBoxLayout;
    m_qvblVTKWidgetLayout->addWidget(m_qwDCMWidget,50);
    m_qvblVTKWidgetLayout->addWidget(m_qwSTLWidget,50);




    m_qbtnBrowseImage = new QPushButton("Browse");
    m_qbtnBrowseImage->setObjectName("m_SelectButton");
    m_qbtnBrowseImage->setCheckable(true);

    m_qbtnPatientData= new QCheckBox("Patient");
    m_qbtnPatientData->setStyleSheet("font-size:18px; font-family:Inter;");
    m_qbtnPatientData->setCheckable(true);

    m_qbtnPhantomData= new QCheckBox("Phantom");
    m_qbtnPhantomData->setStyleSheet("font-size:18px; font-family:Inter;");

    m_qbtnPhantomTest= new QCheckBox("Test");
    m_qbtnPhantomTest->setStyleSheet("font-size:18px; font-family:Inter;");

    buttonGroup = new QButtonGroup;
    buttonGroup->setExclusive(true); // Ensures only one can be checked at a time
    buttonGroup->addButton(m_qbtnPatientData);
    buttonGroup->addButton(m_qbtnPhantomData);
    buttonGroup->addButton(m_qbtnPhantomTest);

    QButtonGroup *btngroupImgmode = new QButtonGroup;
    btngroupImgmode->setExclusive(true); // Ensures only one can be checked at a time
    btngroupImgmode->addButton(m_qrbtnImageLessBtn);
    btngroupImgmode->addButton(m_qrbtnImageBasedBtn);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_qbtnPatientData);
    buttonLayout->addWidget(m_qbtnPhantomData);
    buttonLayout->addWidget(m_qbtnPhantomTest);

    m_qbtnSegmentImage = new QPushButton("Segment");
    m_qbtnSegmentImage->setObjectName("m_SelectButton");
												    m_qbtnSegmentImage->setToolTip("AI Segmentation");
	  
    m_qbtnSegmentImage->setCheckable(true);
    m_qbtnSegmentImage->setVisible(false);

    m_qpbManual = new QPushButton("Manual");
    m_qpbManual->setToolTip("Manual Segmentation");
    m_qpbManual->setObjectName("m_SelectButton");

    QHBoxLayout* qhblSeg = new QHBoxLayout;
    qhblSeg->addWidget(m_qbtnSegmentImage, 1, Qt::AlignLeft);
    qhblSeg->addWidget(m_qpbManual, 1, Qt::AlignLeft);

						    QWidget* qwSeg = new QWidget;
    qwSeg->setLayout(qhblSeg);


    QVBoxLayout* qvblBrowseSeg = new QVBoxLayout;
    //    qvblBrowseSeg->addWidget(m_qbtnBrowseImage, 1, Qt::AlignLeft);
    //    qvblBrowseSeg->addWidget(qwSeg, 1,Qt::AlignLeft);
    qvblBrowseSeg->addWidget(m_qbtnBrowseImage, 80, Qt::AlignCenter);
    qvblBrowseSeg->addWidget(qwSeg, 20, Qt::AlignCenter);
    qwBrowseSeg = new QWidget;
    qwBrowseSeg->setLayout(qvblBrowseSeg);		 


    //anagha added on 18-04-2024
    m_qbtnBrowseImage->setEnabled(false);
    m_qbtnSegmentImage->setEnabled(false);
    m_qpbManual->setEnabled(false);
    m_qpbManual->setCheckable(true);
    m_qpbManual->setVisible(false);

      QVBoxLayout *m_qvblRadioBtnLayout = new QVBoxLayout;
    //    m_qvblRadioBtnLayout->addWidget(m_qrbtnImageLessBtn);
    //    m_qvblRadioBtnLayout->addWidget(m_qrbtnImageBasedBtn);
    m_qvblRadioBtnLayout->addLayout(qhblImgMode);
    m_qvblRadioBtnLayout->addStretch();//added
    m_qvblRadioBtnLayout->addLayout(m_qhblcomboboxLayout);
    m_qvblRadioBtnLayout->addStretch();
    m_qvblRadioBtnLayout->addLayout(buttonLayout);
    //m_qvblRadioBtnLayout->addWidget(m_qbtnBrowseImage,2,Qt::AlignLeft);
    //m_qvblRadioBtnLayout->addLayout(qhblSeg, Qt::AlignLeft);//,1,Qt::AlignLeft);
    m_qvblRadioBtnLayout->addStretch();

    QHBoxLayout *m_hblWidgetLayout = new QHBoxLayout;
    m_hblWidgetLayout->addLayout(m_qvblRadioBtnLayout,30);
    m_hblWidgetLayout->addLayout(m_qvblVTKWidgetLayout,70);



    m_qfbrowseframe = new QFrame;
    m_qfbrowseframe->setFrameShape(QFrame::StyledPanel);
    m_qfbrowseframe->setObjectName("m_qfbrowseframe");

    m_qpvblBrowseLayout = new QVBoxLayout;
    m_qpvblBrowseLayout->setAlignment(Qt::AlignTop);
    m_qfbrowseframe->setLayout(m_hblWidgetLayout);
    m_qpvblBrowseLayout->addWidget(m_qfbrowseframe);
    //m_qfbrowseframe->hide();

    //Browse button click
    connect(m_qbtnBrowseImage, &QPushButton::clicked, this ,&imageselection::BrowseandLoadImage);

    //Segment button click
    connect(m_qbtnSegmentImage, &QPushButton::clicked, this ,&imageselection::segmentExecute);

    m_objaiSegment = new aiSegment;
    connect(this, &imageselection::signalKneeDcmDir, m_objaiSegment, &aiSegment::slotdcmDir);

    // Connect checkboxes to the slot
    connect(m_qbtnPatientData, &QCheckBox::stateChanged, this, &imageselection::onCheckboxToggled);
    connect(m_qbtnPhantomData, &QCheckBox::stateChanged, this, &imageselection::onCheckboxToggled);
    connect(m_qbtnPhantomTest, &QCheckBox::stateChanged, this, &imageselection::onCheckboxToggled);

    connect(m_qrbtnImageLessBtn, &QCheckBox::stateChanged, this, &imageselection::onImageModeToggled);
    connect(m_qrbtnImageBasedBtn, &QCheckBox::stateChanged, this, &imageselection::onImageModeToggled);


    //pass HU value to Ai seg exe
    connect(this, &imageselection::signalPhantomPat,
            m_objaiSegment, &aiSegment::slotPhantomPat);


    //check and load pre seg data
    connect(this, &imageselection::signalLoadPreSegData,
            this, &imageselection::slotLoadPreSegData);

    //to pass the selected knee to gapassm, resection,etc
    connect(m_qcbKnee, &QComboBox::currentTextChanged,
            this, &imageselection::onKneeSideToggled);

}

void imageselection::onCheckboxToggled(int state)
{
    qDebug() << "onCheckboxToggled";

    QCheckBox *senderCheckbox = qobject_cast<QCheckBox *>(sender());

    if (senderCheckbox == m_qbtnPatientData && state == Qt::Checked)
    {
        isPhantom = false;
        m_qbtnPhantomData->setChecked(false);
        m_qbtnPhantomTest->setChecked(false);
        emit chkboxSelectionChanged("Patient");
    }
    else if (senderCheckbox == m_qbtnPhantomData && state == Qt::Checked)
    {
        isPhantom = true;
        m_qbtnPatientData->setChecked(false);
        m_qbtnPhantomTest->setChecked(false);
        emit chkboxSelectionChanged("Phantom");
    }
    else if (senderCheckbox == m_qbtnPhantomTest && state == Qt::Checked)
    {
        isPhantom = true;
        m_qbtnPatientData->setChecked(false);
        m_qbtnPhantomData->setChecked(false);
        emit chkboxSelectionChanged("Test");
    }
}

void imageselection::onImageModeToggled(int state)
{
    //qDebug() << "onImageModeToggled";

    QCheckBox *senderCheckbox = qobject_cast<QCheckBox *>(sender());

    if (senderCheckbox == m_qrbtnImageLessBtn && state == Qt::Checked)
    {
        m_qrbtnImageBasedBtn->setChecked(false);

        m_qbtnBrowseImage->setEnabled(false);
        m_qbtnSegmentImage->setEnabled(false);

        emit signalImageMode("0");
    }

    else if (senderCheckbox == m_qrbtnImageBasedBtn && state == Qt::Checked)
    {
        m_qrbtnImageLessBtn->setChecked(false);

        m_qbtnBrowseImage->setEnabled(false); //edited
        m_qbtnSegmentImage->setEnabled(true);

        emit signalImageMode("1");
    }

}

void imageselection::executeSegInThread()
{
    // rupika thread test
    //    startReading(); //progress bar commented for now
    //    workerThreadSaks = new QThread/*(this)*/;
    //    m_objaiSegment->moveToThread(workerThreadSaks); // Move the worker to the thread

    //    connect(workerThreadSaks, &QThread::started, m_objaiSegment, &aiSegment::doSAKS);
    //    connect(workerThreadSaks,&QThread::finished, workerThreadSaks, &QThread::quit);

    //    workerThreadSaks->start();

    //    if (workerThreadSaks->isFinished()) {
    //        qDebug() << "Thread completed running.";
    //    }

    qDebug() << "executeSegInThread";
    workerThreadSaks = new QThread(this);
    m_objaiSegment->moveToThread(workerThreadSaks); // Move the worker to the thread
    qDebug() << "executeSegInThread - moved Ai obj to thread";

    connect(workerThreadSaks, &QThread::started, m_objaiSegment, &aiSegment::doSAKS);
    connect(m_objaiSegment, &aiSegment::signalSaksDone, workerThreadSaks, &QThread::quit);
    connect(workerThreadSaks, &QThread::finished, this, [](){
        qDebug() << "Thread finished in executeSegInThread";
    });

    workerThreadSaks->start();



    if (!workerThreadSaks->isRunning()) {
        qDebug()<< "Startingthread...";
        workerThreadSaks->start();
        m_objaiSegment->doSAKS();

    } else {
        qDebug()  << "Ai  thread is already running.";
    }

}

void imageselection::BrowseandLoadImage()
{
    m_qsSelectedKnee = m_qcbKnee->currentText();
    m_qbtnBrowseImage->setChecked(true);


    if(m_qsSelectedKnee != "Left Knee" && m_qsSelectedKnee != "Right Knee")
        QMessageBox::warning(this, tr("Warning"), tr("Please select Right or Left knee"));
    else if(!m_qbtnPatientData->isChecked() &&  !m_qbtnPhantomData->isChecked() &&!m_qbtnPhantomTest->isChecked())
        QMessageBox::warning(this, tr("Warning"), tr("Please choose Patient or Phantom or Test"));
    else {
    m_qstrConfig = QDir::currentPath() + "/Config_TKA/config_PhntmPatient.xml"; //dhanyasree

    if (!m_qstrConfig.isEmpty())
    {
        //qDebug()<<"CONFIG";
        if(m_qbtnPatientData->isChecked())
        {
            isPatient=true;
            selected = "Patient";
            qDebug()<<"SELECTED"<<selected;
            readConfigData("Patient", m_qstrConfig,config);
        }
        else if(m_qbtnPhantomData->isChecked())
        {
            isPhantom=true;
            selected = "Phantom";
            qDebug()<<"SELECTED"<<selected;
            readConfigData("Phantom", m_qstrConfig,config);
        }
        else if(m_qbtnPhantomTest->isChecked())
        {
            isTestData=true;
            selected = "Test";
            qDebug()<<"SELECTED"<<selected;
            readConfigData("Phantom", m_qstrConfig,config);
        }
        //qDebug() << "Parsed Config Data:";
        //qDebug() << "Tags: " << config.tags.size();
        for (int i = 0; i < config.tags.size(); ++i) {
            //qDebug() << config.tags[i] << ":" << config.values[i];
        }
        //qDebug() << "Attributes:";
        for (auto it = config.attributes.begin(); it != config.attributes.end(); ++it)
        {
            //qDebug() << it.key() << " : " << it.value();

        }
    }

    if (m_qrbtnImageLessBtn->isChecked()) //Load STL
    {
        m_qsImageMode='0';
        m_qsimagePath = QFileDialog::getOpenFileName(this,
                                                     tr("Please select STL file"), "/home/", tr("STL Files (*.stl)"));

        if (!m_qsimagePath.isEmpty()) {
            QDir dir(m_qsimagePath);

            if (dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot).isEmpty()) {
                qDebug()<<"STL path"<<m_qsimagePath;
                SPDLOG_INFO("STL Image Selected ");
                LoadSTL();
            }
            else
            {
                // Subfolders found
                QMessageBox::warning(nullptr, "Warning", "The selected directory contains subfolders. Please select a folder without subfolders.");
            }
        }
    }

    else if (m_qrbtnImageBasedBtn->isChecked()) //Load Dicom
    {
        //        if (m_qbtnPhantomData->isChecked())
        //        {
        m_qsImageMode='1';
        if(m_qsSelectedKnee != "Left Knee" && m_qsSelectedKnee != "Right Knee")
            QMessageBox::warning(this, tr("Warning"), tr("Please select right or left knee"));
        else if(!m_qbtnPatientData->isChecked() &&  !m_qbtnPhantomData->isChecked() &&!m_qbtnPhantomTest
                ->isChecked())
            QMessageBox::warning(this, tr("Warning"), tr("Please choose patient or phantom"));
        else{
            fileDialog = new QFileDialog(this);
            fileDialog->setWindowTitle("Select DICOM Folder");
            fileDialog->setOption(QFileDialog::DontUseNativeDialog);
            fileDialog->setFileMode(QFileDialog::Directory);
            fileDialog->setOption(QFileDialog::ShowDirsOnly);
            fileDialog->setDirectory("/home");
            fileDialog->setStyleSheet("QListView::item:hover { background-color: rgba(255, 255, 255, 100%); } "
                                      "QTreeView::item:hover { background-color: rgba(255, 255, 255, 100%); }");

            if (fileDialog->exec()) {
                m_qsimagePath = fileDialog->selectedFiles().first();


            }

        }
        //}

        /*
        else if (m_qbtnPatientData->isChecked())
        {


            //---------------- to choose between Directory and "FILE" extension files
            QDialog dialog;
            dialog.setWindowTitle("Select DICOM Source");
            dialog.setFixedSize(300, 150);

            QPushButton *dirButton = new QPushButton("Choose Directory");
            QPushButton *fileButton = new QPushButton("Choose File");

            QVBoxLayout *layout = new QVBoxLayout(&dialog);
            layout->addWidget(dirButton);
            layout->addWidget(fileButton);

            QObject::connect(dirButton, &QPushButton::clicked, [&]() {
                QString dirPath = QFileDialog::getExistingDirectory(
                            &dialog, "Select DICOM Folder", "/home",
                            QFileDialog::ShowDirsOnly |
                            QFileDialog::DontResolveSymlinks |
                            QFileDialog::DontUseNativeDialog);

                if (!dirPath.isEmpty())
                {
                    m_qsimagePath = dirPath;
                    //qDebug()<<"m_qsimagePath dir"<<m_qsimagePath;
                    dialog.accept();  // Close dialog after selection
                }
            });

            QObject::connect(fileButton, &QPushButton::clicked, [&]() {
                QString filePath = QFileDialog::getOpenFileName(
                            &dialog, "Select DICOM File", "/home",
                            //    "/*DICOM Files (*.dcm);;All Files (*)"
                            "All Files (*)");

                if (!filePath.isEmpty())
                {
                    m_qsimagePath = filePath;
                    //qDebug()<<"m_qsimagePath filename"<<m_qsimagePath;
                    dialog.accept();  // Close dialog after selection
                }
            });

            dialog.exec();

        }
*/

        if (!m_qsimagePath.isEmpty())
        {
            //QString fileType = ".dcm";
            QDir dir(m_qsimagePath);
            if (dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot).isEmpty()) //checks if it has any subfolders
            {
                qDebug()<<"'Dicom path"<<m_qsimagePath;
                SPDLOG_INFO("DCM Image Selected ");
                m_qbtnSegmentImage->setVisible(true);
                m_qbtnSegmentImage->setEnabled(true);
                QCoreApplication::processEvents();// Ensure that the UI updates are processed

                if( m_qbtnPhantomTest->isChecked())
                {
                    //load browsed dir and emit path for segmentation
                    qDebug()<<"m_qbtnPhantomData is selected";
                    LoadDCM();
                    getWinLevelWinWidth(m_qsimagePath);

                    m_objComputeHU->loadDicomSeries(m_qsimagePath);//call computehu class
                    m_objComputeHU->computeHUValues();

                    qDebug()<<"computeHUValues is done";

                    emit signalKneeDcmDir(m_qsimagePath);
                }

                else if(m_qbtnPatientData->isChecked() ||m_qbtnPhantomData->isChecked() )
                {
                    qDebug()<<"m_qbtnPatientData is selected";
                    //call series reading function
                    CopySeries(m_qsimagePath);
                    qDebug()<<"CopySeries Fin";

                    //get name of the knee folder from the series
                    QString qstrSeriespath =  QDir::currentPath() + "/SeriesData";
                    getWinLevelWinWidth(qstrSeriespath);

                    QString qstrKneepath = findKneeDirectory(qstrSeriespath);
                    if (!qstrKneepath.isEmpty())
                    {
                        qDebug() << "Found 'Knee' directory at:" << qstrKneepath;
                    }
                    else
                    {
                        qDebug() << "'Knee' directory not found.";
                    }

                    //load knee dir and emit path for segmentation
                    m_qsimagePath = qstrKneepath; //assign the path to this variable

                    m_objComputeHU->loadDicomSeries(m_qsimagePath);
                    m_objComputeHU->computeHUValues();

                    LoadDCM();
                    emit signalKneeDcmDir(m_qsimagePath);
                }
            }

            else
            {
                bool isPreLoaded =                checkBrowsedFolderName(m_qsimagePath);
                qDebug() << "isPreLoaded"<<isPreLoaded;

                if(isPreLoaded == true)
                {
                    emit signalLoadPreSegData(isPreLoaded);
                }
                else {
                    qDebug() << "isPreLoaded"<<isPreLoaded;
                    QStringList dcmSubdirs = getSubdirsWithDcmIfExactlyThree(m_qsimagePath);
                    qDebug() << "dcmSubdirs"<<dcmSubdirs;   if (dcmSubdirs.isEmpty())
                    {
                        QMessageBox::warning(nullptr, "Warning", "The selected directory contains more subfolders. Please select a folder correct subfolders.");
                    }
                    else
                    {




                        m_qbtnSegmentImage->setVisible(true);
                        m_qbtnSegmentImage->setEnabled(true);
                        //QCoreApplication::processEvents();// Ensure that the UI updates are processed

                        IdentifyFromSeparateFolders(dcmSubdirs);
                        QString qstrSeriespath =  QDir::currentPath() + "/SeriesData";
                        QDir::currentPath() + "/SeriesData";

                        QString qstrKneepath = findKneeDirectory(qstrSeriespath);
                        getWinLevelWinWidth(qstrKneepath);
                        if (!qstrKneepath.isEmpty())
                        {
                            qDebug() << "Found 'Knee' directory at:" << qstrKneepath;
                        }
                        else
                        {
                            qDebug() << "'Knee' directory not found.";
                        }

                        //load knee dir and emit path for segmentation
                        m_qsimagePath = qstrKneepath; //assign the path to this variable

                        m_objComputeHU->loadDicomSeries(m_qsimagePath);
                        m_objComputeHU->computeHUValues();

                        LoadDCM();
                        emit signalKneeDcmDir(m_qsimagePath);
                    }
                    // Subfolders found
                }
            }
        }
    }

    else
    {
        QMessageBox::warning(this, tr("Warning"), tr("Please select any one option"));
        //SPDLOG_WARN("Image not seleceted");
    }

    // QTimer::singleShot(5000, messageBox, &QMessageBox::accept); // 3000 ms = 3 seconds
    //m_objPatientData->patientImageData(m_qsimagePath,m_qsSelectedKnee); //commented patientdata class

    m_qbtnBrowseImage->setChecked(false);





    //------------------------------ FOR TESTING ONLY----------------------------//
    m_bpatientfirstload = true;
    emit signalpatientfirsttime(m_bpatientfirstload);
    m_bpatientfirstload= false;


    QString    m_qstrFull = m_qsimagePath;
    QString    qstrfem = QDir::currentPath() + "/MLSegmentation_v4/output/Femur_Mask";
    QString    qstrtib = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Mask";
    QString   m_qstrSelknee = m_qsSelectedKnee;
    QString   qstrfemMult = QDir::currentPath() + "/MLSegmentation_v4/output/Femur";
    QString   qstrtibMult =QDir::currentPath() + "/MLSegmentation_v4/output/Tibia";

    //m_qsKneeSide = "0";
    if(m_qstrKneeSide =="L")
        m_qsKneeSide = "0";
    else
        m_qsKneeSide = "1";

    qDebug() << "Preseg knee side"<<m_qstrKneeSide<<m_qsKneeSide;

    QStringList selectedPatientDetails;
    selectedPatientDetails.append(m_qsImageMode);
    selectedPatientDetails.append(m_qsKneeSide);
    selectedPatientDetails.append(m_qsimagePath); //m_qsimagePath
    selectedPatientDetails.append(qstrfem);
    selectedPatientDetails.append(qstrtib);
    selectedPatientDetails.append(qstrfemMult);
    selectedPatientDetails.append(qstrtibMult);
    //qDebug()<<"selectedPatientDetails"<<selectedPatientDetails;

    emit signalSurgeryDetailsSave(selectedPatientDetails);

//    emit signalKnee("L");
    emit signalKnee(m_qstrKneeSide);


    QString   m_qstrStlFemur = QDir::currentPath() + "/BoneModel/FemurModel.stl";
    QString   m_qstrStlTibia = QDir::currentPath() + "/BoneModel/TibiaModel.stl";
    emit signalLoadedStl( m_qstrStlFemur, m_qstrStlTibia);

    QString  m_qstrDcmFemurBlend = QDir::currentPath() + "/MLSegmentation_v4/output/Femur_Blend";
    QString m_qstrDcmTibiaBlend = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Blend";
    emit signalShowManualSeg(m_qstrDcmFemurBlend,m_qstrDcmTibiaBlend,m_qstrDcmTibiaBlend); //show the seg popup
    qDebug() << "End of loading blended dcm in manual seg";

    emit signalLoadedSeg(m_qstrFull,qstrfem, qstrtib,m_qstrSelknee  );
    emit signalLoadedMultmask(m_qstrFull,qstrfemMult, qstrtibMult, m_qstrSelknee);

    qDebug() << "End of loading dcm for testing(no segmentation)";

    //---------------------------------------------------------------------------//

	}																				   

}

void imageselection:: IdentifyFromSeparateFolders(QStringList folderPaths) //fucntion for sorting the directories
{
    if (folderPaths.size() != 3) {
        std::cerr << "Expected exactly 3 folder paths (hip, knee, ankle candidates)." << std::endl;  //if 3 path is not skip this
        return;
    }


    std::vector<std::string> stdStrings;
    for (const QString& qstr : folderPaths) {
        stdStrings.push_back(qstr.toStdString());
    }


    std::vector<std::tuple<std::string, double>> folderWithZ;

    for (const auto& folder : stdStrings) {
        auto nameGenerator = itk::GDCMSeriesFileNames::New();
        nameGenerator->SetDirectory(folder);

        const auto& seriesUIDs = nameGenerator->GetSeriesUIDs();
        if (seriesUIDs.empty()) {
            std::cerr << "No DICOM series found in: " << folder << std::endl;
            continue;
        }

        auto fileNames = nameGenerator->GetFileNames(seriesUIDs[0]);
        if (fileNames.empty()) {
            std::cerr << "No files in series: " << folder << std::endl;
            continue;
        }

        auto dicomIO = itk::GDCMImageIO::New();
        dicomIO->SetFileName(fileNames[0]);
        dicomIO->ReadImageInformation();

        const auto& dict = dicomIO->GetMetaDataDictionary();
        std::string imgPosStr;
        if (itk::ExposeMetaData<std::string>(dict, "0020|0032", imgPosStr)) {  //get the z pos and then sort according to Z
            std::istringstream ss(imgPosStr);
            double x = 0, y = 0, z = 0;
            ss >> x; ss.ignore(); ss >> y; ss.ignore(); ss >> z;

            folderWithZ.emplace_back(folder, z);
        } else {
            std::cerr << "Could not read Image Position (Patient) from: " << folder << std::endl;
        }
    }

    if (folderWithZ.size() != 3) {
        std::cerr << "Could not extract Z-position from all 3 folders." << std::endl;
        return;
    }

    std::sort(folderWithZ.begin(), folderWithZ.end(),
              [](const auto& a, const auto& b) {
        return std::get<1>(a) < std::get<1>(b);
    });

    anklePath = std::get<0>(folderWithZ[0]);
    kneePath  = std::get<0>(folderWithZ[1]);
    hipPath   = std::get<0>(folderWithZ[2]);

    using ImageIOType = itk::GDCMImageIO;

    auto kneefolderreader = itk::GDCMSeriesFileNames::New();
    kneefolderreader->SetDirectory(kneePath);
    auto imageIO = ImageIOType::New();



    double z1 = 0.0, z2 = 0.0; // To hold Z positions

    std::vector<std::string> seriesUIDs = kneefolderreader->GetSeriesUIDs();
    if (seriesUIDs.empty()) {
        std::cerr << "No DICOM series found in the folder." << std::endl;

    }

    // Read the first series
    std::string seriesUID = seriesUIDs[0];
    std::vector<std::string> fileNames = kneefolderreader->GetFileNames(seriesUID);

    if (fileNames.size() < 2) {
        std::cerr << "Not enough slices in the folder." << std::endl;

    }

    // Loop over the first 2 files
    for (int i = 0; i < 2; ++i) {
        imageIO->SetFileName(fileNames[i]);
        imageIO->ReadImageInformation();

        const auto& dict = imageIO->GetMetaDataDictionary();
        std::string imgPosStr;

        if (itk::ExposeMetaData<std::string>(dict, "0020|0032", imgPosStr)) {
            std::istringstream ss(imgPosStr);
            double x = 0, y = 0, z = 0;
            ss >> x; ss.ignore(); ss >> y; ss.ignore(); ss >> z;
            if (i == 0) z1 = z;
            if (i == 1) z2 = z;

            std::cout << "Image Position (Patient) tag " << i << " position (x, y, z): " << x << ", " << y << ", " << z << std::endl;
        } else {
            std::cerr << "Image Position (Patient) tag not found for slice " << i << std::endl;
        }
    }

    //Calculate the Z-difference
    double zDiff = std::abs(z2 - z1);
    qDebug()<<"emit from 3 folders";
    emit  signalIPPdiff(zDiff);


    QString anklePathstr = QString::fromStdString(anklePath);
    QString kneePathstr = QString::fromStdString(kneePath);
    QString hipPathstr = QString::fromStdString(hipPath);

    QString destFolderankle =   QDir::currentPath() + "/SeriesData/Ankle";
    QString destFolderhip =   QDir::currentPath() + "/SeriesData/Hip";
    QString destFolderknee =   QDir::currentPath() + "/SeriesData/Knee";



    if (copyFileToFolder(anklePathstr,destFolderankle)) {
        qDebug() << "Files copied successfully!";
    } else {
        qDebug() << "Failed to copy files.";
    }


    if (copyFileToFolder(hipPathstr,destFolderhip)) {
        qDebug() << "Files copied successfully!";
    } else {
        qDebug() << "Failed to copy files.";
    }

    if (copyFileToFolder(kneePathstr,destFolderknee)) {
        qDebug() << "Files copied successfully!";
    } else {
        qDebug() << "Failed to copy files.";
    }


}




QStringList imageselection ::getSubdirsWithDcmIfExactlyThree(QString m_directoryPath)
{
    QStringList result;

    qDebug() << "getSubdirsWithDcmIfExactlyThree";

    QDir dir(m_directoryPath);

    QStringList subDirs = dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    if (subDirs.size() != 3)
        return result;

    for (const QString &subdirName : subDirs)
    {
        QDir subdir(dir.filePath(subdirName));
        QStringList dcmFiles = subdir.entryList(QStringList() << "*.dcm" << "*.DCM", QDir::Files);

        if (dcmFiles.isEmpty())
            return QStringList();

        result.append(subdir.absolutePath());
    }

    return result;
}



QString imageselection::findKneeDirectory(const QString &parentPath)
{
    //qDebug()<<"findKneeDirectory";
    QDir parentDir(parentPath);
    if (!parentDir.exists())
    {
        qDebug() << "Parent directory does not exist.";
        return QString();
    }

    QStringList subDirs = parentDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    if (subDirs.contains("Knee", Qt::CaseSensitive)) {
        return parentDir.filePath("Knee");
    }
    return QString();  // Return empty string if "Knee" not found
}

void imageselection::segmentExecute()
{
    qDebug()<<"On Segment button clicked";
    m_qbtnSegmentImage->setEnabled(false);



    //----------- uncomment for deployment--------//
    //    m_bpatientfirstload = true;
    //    emit signalpatientfirsttime(m_bpatientfirstload);
    //    m_bpatientfirstload= false;

    //---------------------------------------------//



    //------------- temp-------------//
    //commented
    // Run WorkFinished() in a separate thread with progress updates
    //    QtConcurrent::run([this]() {
    //        for (int progress = 0; progress <= 100; progress += 25) {  // Increment in steps
    //            QThread::sleep(1);  // Simulate work delay

    //            QMetaObject::invokeMethod(this, [this, progress]() {
    //                progressDialog->setValue(progress);
    //                if (progress == 25) progressDialog->setLabelText("Processing data...");
    //                else if (progress == 50) progressDialog->setLabelText("Running computations...");
    //                else if (progress == 75) progressDialog->setLabelText("Almost done...");
    //            }, Qt::QueuedConnection);
    //        }

    ///     signalOnWorkFinished(m_qsimagePath, m_qsImageMode, m_qsSelectedKnee);

    //        QMetaObject::invokeMethod(this, [this]() {
    //            progressDialog->setValue(100);
    //            progressDialog->setLabelText("Completed");
    //            m_qbtnSegmentImage->setChecked(false); //added on 07-02-2025
    //            m_qbtnSegmentImage->setEnabled(false); //added on 13-02-2025
    //            QTimer::singleShot(500, progressDialog, &QProgressDialog::close);
    //        }, Qt::QueuedConnection);
    //    });

    QString filePath = QDir::currentPath() + "/MLSegmentation_v4/progress.txt";
    QFile file(filePath);
    file.remove();

    startReading();
    executeSegInThread();
}

void imageselection::LoadDCM()
{
    qDebug()<<"Load DCM"<<m_qsimagePath;

    m_pvtkDcmReader=  vtkSmartPointer<vtkDICOMImageReader> ::New();
    qDebug()<<"Dicom directory in ImportDicom"<<m_qsimagePath;
    m_pvtkDcmReader->SetDirectoryName(m_qsimagePath.toUtf8().constData());
    m_pvtkDcmReader->Update();

    //2D
    //m_ResliceImageViewer= vtkSmartPointer<vtkResliceImageViewer>::New();
    m_ResliceImageViewer->SetInputConnection(m_pvtkDcmReader->GetOutputPort());
    m_ResliceImageViewer->SetupInteractor(m_RenderWindow->GetInteractor());

    m_ResliceImageViewer->GetRenderer()->ResetCamera();

    //    //adjust zoom to viewport dimensions
    //    //------------ setting zoom ------------------//
    //    vtkImageData* image = m_ResliceImageViewer->GetInput();
    //    if (!image) {
    //        qDebug() << "No image data!";
    //        return;
    //    }

    //    int extent[6];
    //    image->GetExtent(extent);
    //    double spacing[3];
    //    image->GetSpacing(spacing);
    //    qDebug() << "Image extent:" << extent[0] << extent[1] << extent[2] << extent[3]
    //             << extent[4] << extent[5];

    //    double imageSizeX = (extent[1] - extent[0] + 1) * spacing[0]; // Width of the image
    //    double imageSizeY = (extent[3] - extent[2] + 1) * spacing[1]; // Height of the image

    //    int* windowSize = m_ResliceImageViewer->GetRenderWindow()->GetSize();
    //    double viewportSizeX = windowSize[0]; // Width of the viewport
    //    double viewportSizeY = windowSize[1]; // Height of the viewport

    //    // Compute the aspect ratios
    //    double imageAspectRatio = imageSizeX / imageSizeY;
    //    double viewportAspectRatio = viewportSizeX / viewportSizeY;

    //    // Define the zoom ratio (80%)
    //    double zoomFactor = 0.8;

    //    // Calculate the target parallel scale for consistent zooming
    //    double parallelScale = 0.0;
    //    if (imageAspectRatio > viewportAspectRatio) {
    //        // Image is wider than the viewport, scale based on width
    //        parallelScale = (imageSizeX / 2.0) / viewportAspectRatio;
    //    } else {
    //        // Image is taller than the viewport, scale based on height
    //        parallelScale = imageSizeY / 2.0;
    //    }

    //    parallelScale *= zoomFactor;

    //    m_ResliceImageViewer->GetRenderer()->GetActiveCamera()->SetParallelScale(parallelScale);
    //    qDebug() << "Parallel scale set to:" << parallelScale;
    //-------------------------------------------









    //******************* WL and WW for PHANTOM data ******************//
    //***
    QString windowwidth = getValueFromTag("windowwidth", config);
    QString windowlevel = getValueFromTag("windowlevel", config);
    QString srLower     = getValueFromTag("srLower", config);
    QString srUpper     = getValueFromTag("srUpper", config);
    QString point1OP =  getValueFromTag("VRpoint1OP", config);
    QString point2OP =  getValueFromTag("VRpoint2OP", config);
    QString point3OP =  getValueFromTag("VRpoint3OP", config);
    QString point4OP =  getValueFromTag("VRpoint4OP", config);
    QString point5OP =  getValueFromTag("VRpoint5OP", config);
    QString point6OP =  getValueFromTag("VRpoint6OP", config);
    QString point7OP =  getValueFromTag("VRpoint7OP", config);
    QString point8OP =  getValueFromTag("VRpoint8OP", config);

    double window = windowwidth.toDouble(); //1000
    double level = windowlevel.toDouble(); //40
    m_ResliceImageViewer->SetColorWindow(window);
    m_ResliceImageViewer->SetColorLevel(level);

    //m_ResliceImageViewer->GetRenderer()->GetActiveCamera()->Zoom(2);
    //m_ResliceImageViewer->GetRenderer()->ResetCamera();//
    m_ResliceImageViewer->Render();
    this->update();

    //3D
    mapper->RemoveAllInputs();
    mapper->SetInputConnection(m_pvtkDcmReader->GetOutputPort());
    mapper->SetSampleDistance(0.1);
    mapper->SetAutoAdjustSampleDistances(0);
    mapper->SetBlendModeToComposite();
    mapper->SetSampleDistance(0.1);
    mapper->Update();

    //           opacityFun->AddPoint(0, 0.0);
    //           opacityFun->AddPoint(30, 0.5);
    //           opacityFun->AddPoint(70, 0.3);
    //           opacityFun->AddPoint(125, 0.2);
    //           opacityFun->AddPoint(500, 0.8);
    //           opacityFun->AddPoint(1150, 0.8);
    //           opacityFun->AddPoint(-800, 0.1);
    //           opacityFun->AddPoint(-700, 0.8);//0.8
    //           opacityFun->AddPoint(-500, 0.8);
    //           opacityFun->AddPoint(-200, 0.8);

    //******************* opacity and colour for PHANTOM data ******************//
    auto addPoint = [this](const QString& pointStr) {
        QStringList values = pointStr.split(",");
        if (values.size() == 2) {
            bool ok1, ok2;
            double value1 = values[0].toDouble(&ok1);
            double value2 = values[1].toDouble(&ok2);
            if (ok1 && ok2) {
                opacityFun->AddPoint(value1, value2); // Accessing member function 'opacityFun'
            } else {
                qDebug() << "Failed to convert point values: " << pointStr;
            }
        } else {
            qDebug() << "Invalid format for point: " << pointStr;
        }
    };

    addPoint(point1OP); // -3024, 0.0
    addPoint(point2OP); // -1859, 0.0
    addPoint(point3OP); // -1296, 0.0
    addPoint(point4OP); // -895, 0.0
    addPoint(point5OP); // 621, 1.0
    addPoint(point6OP); // 2212, 0.15
    addPoint(point7OP); // 3492, 1.0
    addPoint(point8OP); // 100, 1.0
    // Create transfer mapping scalar value to color
    //    volumeColor->AddRGBPoint(0, 0.0, 0.0, 0.0);
    //    volumeColor->AddRGBPoint(30, 1.0, 0.5, 0.3);
    //    volumeColor->AddRGBPoint(70, 1.0, 0.8, 0.8);
    //    volumeColor->AddRGBPoint(125, 1.0, 1.0, 0.9);
    //    volumeColor->AddRGBPoint(500, 1.0, 1.0, 0.9);
    //    volumeColor->AddRGBPoint(1150, 1.0, 1.0, 0.9);
    //    volumeColor->AddRGBPoint(-500, 1.0, 1.0, 0.9);
    //    volumeColor->AddRGBPoint(-700, 1.0, 1.0, 0.9);
    //    volumeColor->AddRGBPoint(-800, 1.0, 1.0, 0.9);
    //    volumeColor->AddRGBPoint(-200, 1.0, 1.0, 0.9);


    //**************


    //    volumeColor->AddRGBPoint(-3024, 1.0, 1.0, 1.0);
    //    volumeColor->AddRGBPoint(-1000, 1.0, 1.0, 1.0);

    //    //    volumeColor->AddRGBPoint(621, 0.9, 0.9, 0.8);    // White for low-density bone
    //    //    volumeColor->AddRGBPoint(1500, 0.8, 0.8, 0.9);   // Light grey for denser bone
    //    //    volumeColor->AddRGBPoint(2212, 1.0, 1.0, 0.9);   // Slightly yellowish white for dense bone


    //    volumeColor->AddRGBPoint(621, 0.9, 0.9, 0.8);    // White for low-density bone
    //    volumeColor->AddRGBPoint(1500, 1.0, 1.0, 1.0);   // Light grey for denser bone
    //    volumeColor->AddRGBPoint(2212, 1.0, 1.0, 0.9);   // Slightly yellowish white for dense bone
    //    volumeColor->AddRGBPoint(3492, 1.0, 1.0, 1.0);   // Pure white for very dense bone

    //    volumeColor->AddRGBPoint(-700, 1.0, 1.0, 1.0);

    QString point1CT =  getValueFromTag("VRpoint1CT", config);
    QString point2CT =  getValueFromTag("VRpoint2CT", config);
    QString point3CT =  getValueFromTag("VRpoint3CT", config);
    QString point4CT =  getValueFromTag("VRpoint4CT", config);
    QString point5CT =  getValueFromTag("VRpoint5CT", config);
    QString point6CT =  getValueFromTag("VRpoint6CT", config);
    QString point7CT =  getValueFromTag("VRpoint7CT", config);


    auto addColor = [this](const QString& pointStr) {
        QStringList values = pointStr.split(",");
        if (values.size() == 4) {
            bool ok1, ok2, ok3, ok4;
            double value1 = values[0].toDouble(&ok1);
            double value2 = values[1].toDouble(&ok2);
            double value3 = values[2].toDouble(&ok3);
            double value4 = values[3].toDouble(&ok4);
            if (ok1 && ok2) {
                volumeColor->AddRGBPoint(value1, value2,value3,value4);
            } else {
                qDebug() << "Failed to convert point values: " << pointStr;
            }
        } else {
            qDebug() << "Invalid format for point: " << pointStr;
        }
    };
    addColor(point1CT);
    addColor(point2CT);
    addColor(point3CT);
    addColor(point4CT);
    addColor(point5CT);
    addColor(point6CT);
    addColor(point7CT);

    valuesList << windowwidth << windowlevel<< srLower<<srUpper
               << point1OP << point2OP << point3OP << point4OP << point5OP << point6OP << point7OP << point8OP
               << point1CT << point2CT << point3CT << point4CT << point5CT << point6CT << point7CT;
    emit valuesCollected(valuesList);

    property->RemoveAllObservers();
    property->SetColor(volumeColor);
    property->SetScalarOpacity(opacityFun);
    property->ShadeOn();
    property->SetInterpolationTypeToLinear();

    //property->SetAmbient(200, 0.2);
    //property->SetAmbient(200, 1);

    // Setting the volume
    volume->SetMapper(mapper);
    volume->SetProperty(property);
    volume->Update();

    renderer->AddVolume(volume);
    renderer->GlobalWarningDisplayOff();
    m_pvtkOpenGLRenWinSTL->AddRenderer(renderer);

    renderer->ResetCamera();
    //m_3DRenderer->GetActiveCamera()->Dolly(2);
    //    vtkCamera* camera = renderer->GetActiveCamera();
    //    camera->ParallelProjectionOn();
    //camera->SetParallelScale(120);

    //  renderer->GetActiveCamera()->Azimuth(45);
    renderer->GetActiveCamera()->Elevation(50);
    renderer->GetActiveCamera()->Roll(50);
    //renderer->ResetCamera();
    m_pvtkOpenGLRenWinSTL->Render();
}

void imageselection::LoadSTL()
{
    qDebug()<<"Load STL"<<m_qsimagePath;
    m_pvtkSTLReader->SetFileName(m_qsimagePath.toUtf8().constData());
    m_pvtkSTLReader->Update();
    m_pvtkSTLMapper->SetInputConnection(m_pvtkSTLReader->GetOutputPort());
    m_pvtkSTLActor->SetMapper(m_pvtkSTLMapper);
    m_pvtkSTLActor->GetProperty()->SetDiffuse(0.8);
    m_pvtkSTLActor->GetProperty()->SetSpecular(0.3);
    m_pvtkSTLActor->GetProperty()->SetSpecularPower(60);


    m_pvtkRendererSTL->AddViewProp(m_pvtkSTLActor);
    m_pvtkOpenGLRenWinSTL->AddRenderer(m_pvtkRendererSTL);
    m_pvtkRendererSTL->ResetCamera();
    m_pvtkOpenGLRenWinSTL->Render();
    this->update();
}

void imageselection::updateProgress()
{
    qDebug() << "updateProgress - Started";
    QString filePath = QDir::currentPath() + "/MLSegmentation_v4/progress.txt";
    QFile file(filePath);

    if (!file.exists()) {
        qDebug() << "File does not exist:" << filePath;
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Could not open file for reading:" << filePath;
        return;
    }

    QTextStream in(&file);
    QString lastLine;

    while (!in.atEnd()) {
        lastLine = in.readLine().trimmed();  // Get last valid line and trim spaces
        //qDebug() << "Reading line:" << lastLine;
    }

    file.close();  // Close the file after reading

    if (lastLine.isEmpty()) {
        qDebug() << "No valid progress found!";
        return;
    }

    // Match a line that contains only an integer (e.g., "5", "10", "15"), possibly with leading/trailing whitespace
    QRegularExpression re(R"(^\s*(\d+)\s*$)");
    QRegularExpressionMatch match = re.match(lastLine);

    if (match.hasMatch()) {
        qDebug() << "hasMatch";
        currentProgress = match.captured(1).toInt();
        qDebug() << "Progress:" << currentProgress ;

        // Update progress bar
        progressDialog->setValue(static_cast<int>(currentProgress));
        progressDialog->update();
    }
    else
    {
        qDebug() << "No valid number found in the last line!";
    }

    //        if (currentProgress == 100)
    //        {
    //            timer->stop();
    //            qDebug()<<"progress completed";
    //            progressDialog->setValue(98); //commented by anagha

    //            QtConcurrent::run([this]()
    //            {

    //                 qDebug()<<"entered QtConcurrent slot";
    //                 //emit signal to Run the final function
    //                emit signalOnWorkFinished(m_qsimagePath, m_qsImageMode, m_qsSelectedKnee);
    //            });
    //             // QMetaObject::invokeMethod(progressDialog, "cancel", Qt::QueuedConnection);

    ////progressDialog->close();
    //        }


    //  QMetaObject::invokeMethod(progressDialog, "cancel", Qt::QueuedConnection);


    if (currentProgress == 100)
    {
        timer->stop();
        qDebug() << "progress completed";
        progressDialog->setValue(98); // optional

        QFutureWatcher<void> *watcher = new QFutureWatcher<void>(this);

        // Connect the watcher to close the dialog after work is done
        connect(watcher, &QFutureWatcher<void>::finished, this, [this, watcher]() {
            qDebug() << "QtConcurrent task finished";
            watcher->deleteLater();

            // Safely close the progress dialog from the GUI thread
            if (progressDialog)
                qDebug()<<"close progdial";
            progressDialog->close();
        });

        // Run your task
        QFuture<void> future = QtConcurrent::run([this]() {
            qDebug() << "entered QtConcurrent slot";
            emit signalOnWorkFinished(m_qsimagePath, m_qsImageMode, m_qsSelectedKnee);
        });

        watcher->setFuture(future);
    }
}

void imageselection::startReading()
{
    qDebug()<<"inside startreading";

    // Create the progress dialog
    if (progressDialog == nullptr) {
        progressDialog = new QProgressDialog("Processing...", "Cancel", 0, 100);
        progressDialog->setWindowModality(Qt::WindowModal);  // Ensure it's modal
        progressDialog->setMinimumDuration(0);  // Show immediately
        progressDialog->setValue(0);
        progressDialog->setLabelText("Loading...");
        progressDialog->setAutoClose(false);
        progressDialog->setCancelButton(nullptr);
        progressDialog->setFixedSize(350,100);

        progressDialog->setStyleSheet("QProgressBar {color: black;text-align:center;"
                                      "    background-color: #e0e0e0;" // Background color
                                      "    border: 2px solid #555555;" // Border
                                      "    border-radius: 5px;" // Rounded corners
                                      "}"
                                      "QProgressBar::chunk {"
                                      "    background-color: #76c7c0;" // Color of the progress chunk

                                      "    border-radius: 5px;" // Rounded corners for the chunk
                                      "}"
                                      "QProgressBar::text {"
                                      "    color: black; font-size:12px;"
                                      "}");

        connect(timer, &QTimer::timeout, this, &imageselection::updateProgress);
        timer->start(50); // Update every 500ms

        connect(progressDialog, &QProgressDialog::canceled, this, [=]() {
            qDebug() << "Close called on prgress dialog";
            progressDialog->close();
            progressDialog->deleteLater();
            progressDialog = nullptr;
            timer->stop();
            m_objaiSegment->process->kill();
            m_objaiSegment->process->deleteLater();
        });


    }
}

//parvathy
void imageselection::CopySeries(QString foldername)
{
    //    std::string folderDICOM = foldername.toStdString();
    //    std::cout<<"foldername"<<folderDICOM<<"\n";

    //    QString folderNameDICOM;
    //    folderNameDICOM =       QDir::currentPath() + "/SeriesData";
    //    QDir dir(folderNameDICOM);
    //    qDebug() << "SeriesData path"<<folderNameDICOM;

    //    using PixelType = short;  // Data type based on your DICOM images
    //    constexpr unsigned int Dimension = 3;
    //    using ImageType = itk::Image<PixelType, Dimension>;
    //    auto writer = itk::ImageFileWriter<ImageType>::New();

    //    // Convert ITK image to VTK image
    //    using FilterType = itk::ImageToVTKImageFilter<ImageType>;
    //    using MetaDataStringType = itk::MetaDataObject<std::string>;
    //    auto itkToVtkFilter = FilterType::New();

    //    auto seriesFileNames = itk::GDCMSeriesFileNames::New();
    //    seriesFileNames->SetDirectory(folderDICOM);

    //    std::map<std::string, int> datacollectionarr;
    //    std::vector<std::string> new_names = {"Ankle", "Knee", "Hip"};

    //    // Array to store Series Numbers from each DICOM file
    //    std::vector<std::string> seriesNumbers;

    //    // Create an ITK iterator for the image
    //    typedef itk::ImageRegionConstIterator<ImageType> IteratorType;

    //    // Step 3: Retrieve and print all series UIDs
    //    const auto &seriesUIDs = seriesFileNames->GetSeriesUIDs();
    //    if (seriesUIDs.size() < 2)
    //    {
    //        std::cerr << "There are less than two series in the directory." << std::endl;
    //        QMessageBox::warning(this, tr("Error"), tr("Please select a valid series"));
    //    }

    //    //only go for series reading if there are atleast 2 series
    //    else
    //    {
    //        for (size_t i = 0; i <seriesUIDs.size(); ++i)
    //        {
    //            std::cout << "seriesUIDs.size()" << seriesUIDs.size() << std::endl;
    //            // Step 4: Select Series 2 (index 1 in zero-indexed list)
    //            std::string selectedSeriesUID = seriesUIDs[i];  // Index 1 for Series 2
    //            std::cout << "Selected Series UID: " << selectedSeriesUID << std::endl;

    //            // Step 5: Get file names for the selected series
    //            const auto &fileNames = seriesFileNames->GetFileNames(selectedSeriesUID);

    //            if (fileNames.empty()) {
    //                std::cerr << "File name is empty or invalid. Skipping..." << std::endl;                          // checked
    //                continue;
    //            }

    //            itk::SmartPointer<itk::GDCMImageIO> dicomIO = itk::GDCMImageIO::New();

    //            // Convert std::vector<std::string> to vtkStringArray
    //            vtkSmartPointer<vtkStringArray> fileNamesArray = vtkSmartPointer<vtkStringArray>::New();

    //            for (const std::string& filePath : fileNames)
    //            {
    //                fileNamesArray->InsertNextValue(filePath.c_str());
    //            }

    //            using ReaderType = itk::ImageSeriesReader<ImageType>;
    //            auto reader = ReaderType::New();
    //            reader->SetFileNames(fileNames);
    //            reader->SetImageIO(dicomIO);
    //            reader->Update();

    //            // Get the metadata dictionary from the first DICOM file in the series
    //            const itk::MetaDataDictionary &dictionary = dicomIO->GetMetaDataDictionary();

    //            // Retrieve the series number (0020,0011) from the dictionary
    //            std::string seriesNumber;
    //            try {
    //                itk::ExposeMetaData<std::string>(dictionary, "0020|0011", seriesNumber);
    //                std::cout << "Series Number: " << seriesNumber << std::endl;
    //                seriesNumbers.push_back(seriesNumber);
    //            } catch (...) {
    //                std::cerr << "Failed to extract the Series Number." << std::endl;
    //            }

    //            // DICOM tag for Data Collection Center Position: 0018,9313
    //            std::string tagKey = "0018,9313";  // Correct DICOM tag format

    //            std::string value;
    //            dicomIO->GetValueFromTag("0018|9313", value);
    //            std::cout <<"value"<<value<< std::endl;

    //            std::cout <<"dicomIO origin"<<dicomIO->GetOrigin(0)<<dicomIO->GetOrigin(1)<<dicomIO->GetOrigin(2)<< std::endl;


    //            // DICOM tag for Image patient Position: 0018,9313
    //            std::string IPP;
    //            dicomIO->GetValueFromTag("0020|0032", IPP);
    //            std::cout <<"IPP"<<IPP<< std::endl;




    //            std::string datacollectionpoint = value.substr(value.size() - 4);

    //            // Convert the last four digits to an integer
    //            int datacollectionvalue = std::stoi(datacollectionpoint);

    //            // Create an array and store the integer value
    //            datacollectionarr[seriesNumber]   = {datacollectionvalue};

    //            // Output to verify
    //            std::cout << "The last 4 digits as an integer: " <<seriesNumber<< datacollectionarr[seriesNumber] << std::endl;

    //            //  Step 5: Create a directory for the series (if it doesn't exist)
    //            QString seriesFolder = dir.absoluteFilePath(QString::fromStdString(seriesNumber).trimmed());
    //            if (!dir.exists(seriesFolder)) {
    //                dir.mkpath(seriesFolder);  // Create the folder for this series
    //            }

    //            qDebug()<<"seriesFolder"<<seriesFolder;

    //            //   Step 6: Copy the DICOM files into the series-specific folder
    //            for (const auto &filePath : fileNames) {
    //                std::string fileName = filePath;
    //                std::string fileNameWithoutPath = fileName.substr(fileName.find_last_of("/\\") + 1);  // Extract file name from full path
    //                std::string destPath = seriesFolder.toStdString() + "/" + fileNameWithoutPath;

    //                //                if (!QString::fromStdString(destPath).endsWith(".dcm", Qt::CaseInsensitive)) {
    //                //                    // If the file doesn't have a .dcm extension, append .dcm
    //                //                    destPath.append(".dcm");
    //                //                }

    //                // Copy the file
    //                if (!std::ifstream(filePath)) {
    //                    std::cerr << "Failed to read source file: " << filePath << std::endl;
    //                    continue;
    //                }

    //                if (std::ifstream(destPath)) {
    //                    //  std::cerr << "File already exists in destination: " << destPath << std::endl;
    //                    continue;
    //                }

    //                std::ifstream src(filePath, std::ios::binary);
    //                std::ofstream dest(destPath, std::ios::binary);
    //                dest << src.rdbuf();
    //                //std::cout << "Copied: " << fileName << " to " << destPath << std::endl;
    //            }
    //        }

    //        // Copy map entries to a vector of pairs
    //        std::vector<std::pair<std::string, int>> vec(datacollectionarr.begin(), datacollectionarr.end());

    //        // Sort the vector by value (second element of the pair)
    //        std::sort(vec.begin(), vec.end(), [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b)            	{
    //            return a.second < b.second;  // Sort in ascending order of values
    //        });

    //        for (size_t i = 0; i < vec.size(); ++i) {
    //            std::string folder_name = vec[i].first;
    //            std::cout<<"folder_name"<<folder_name;

    //            // Convert folder_name to QString for Qt usage
    //            QString folder_name_qstr = QString::fromStdString(folder_name).trimmed();
    //            QString new_folder_name = QString::fromStdString(new_names[i]);

    //            QDir folder_path(folderNameDICOM);

    //            //  Step 5: Create a directory for the series (if it doesn't exist)
    //            QString seriesFolder = folder_path.absoluteFilePath(QString::fromStdString(new_names[i]));
    //            if (!folder_path.exists(seriesFolder)) {
    //                folder_path.mkpath(seriesFolder);  // Create the folder for this series
    //            }

    //            QString sourceDir = folder_path.absoluteFilePath(folder_name_qstr);;
    //            QString destDir = seriesFolder;

    //            qDebug()<<"source"<<sourceDir;
    //            qDebug()<<"destDir"<<destDir;

    //            if (copyFiles(sourceDir, destDir)) {
    //                qDebug() << "Files copied successfully!";
    //            } else {
    //                qDebug() << "Failed to copy files.";
    //            }
    //        }

    //        using ImageIOType = itk::GDCMImageIO;
    //        auto kneefolderreader = itk::GDCMSeriesFileNames::New();
    //        QString destFolderknee =   QDir::currentPath() + "/SeriesData/Knee";

    //        kneefolderreader->SetDirectory(destFolderknee.toUtf8().constData());
    //        auto imageIO = ImageIOType::New();



    //        double z1 = 0.0, z2 = 0.0; // To hold Z positions

    //        std::vector<std::string> seriesUIDs = kneefolderreader->GetSeriesUIDs();
    //        if (seriesUIDs.empty()) {
    //            std::cerr << "No DICOM series found in the folder." << std::endl;

    //        }

    //        // Read the first series
    //        std::string seriesUID = seriesUIDs[0];
    //        std::vector<std::string> fileNames = kneefolderreader->GetFileNames(seriesUID);

    //        if (fileNames.size() < 2) {
    //            std::cerr << "Not enough slices in the folder." << std::endl;

    //        }

    //        // Loop over the first 2 files
    //        for (int i = 0; i < 2; ++i) {
    //            imageIO->SetFileName(fileNames[i]);
    //            imageIO->ReadImageInformation();

    //            const auto& dict = imageIO->GetMetaDataDictionary();
    //            std::string imgPosStr;

    //            if (itk::ExposeMetaData<std::string>(dict, "0020|0032", imgPosStr)) {
    //                std::istringstream ss(imgPosStr);
    //                double x = 0, y = 0, z = 0;
    //                ss >> x; ss.ignore(); ss >> y; ss.ignore(); ss >> z;
    //                if (i == 0) z1 = z;
    //                if (i == 1) z2 = z;

    //                std::cout << "Image Position (Patient) tag " << i << " position (x, y, z): " << x << ", " << y << ", " << z << std::endl;
    //            } else {
    //                std::cerr << "Image Position (Patient) tag not found for slice " << i << std::endl;
    //            }
    //        }

    //        //Calculate the Z-difference
    //        double zDiff = std::abs(z2 - z1);
    //        qDebug()<<"emit from single folder";
    //        emit  signalIPPdiff(zDiff);
    //    }




    qDebug()<<"inside copy series";


    QDir inputDir(foldername);
    if (!inputDir.exists())
    {
        qCritical() << "Input folder does not exist!";

    }

    QFileInfoList fileList = inputDir.entryInfoList(QDir::Files);
    if (fileList.empty())
    {
        qCritical() << "No files found in input folder!";

    }
    QString folderNameDICOM;
    folderNameDICOM =       QDir::currentPath() + "/TempSeriesData";

    // Create output folders
    QDir outputDir(folderNameDICOM);
    if (!outputDir.exists())
        outputDir.mkpath(".");



    QDir dir(foldername);
    QStringList filters;
    filters << "*.dcm" << "*"; // adjust if needed
    QFileInfoList allFiles = dir.entryInfoList(filters, QDir::Files);

    SeriesMap seriesMap;

    // Group files by Series Number
    for (const QFileInfo &fileInfo : allFiles) {
        QString filePath = fileInfo.absoluteFilePath();
        std::string seriesNumber = GetSeriesNumber(filePath);
        seriesMap[seriesNumber].push_back(filePath);
    }



    // Copy to output folders
    for (const auto &entry : seriesMap) {


        QString seriesNumberStr = QString::fromStdString(entry.first).trimmed();
        QString seriesFolder = folderNameDICOM + "/Series_" + seriesNumberStr;

        QDir().mkpath(seriesFolder);

        for (const QString &srcFile : entry.second) {
            QFileInfo fi(srcFile);
            QString destPath = seriesFolder + "/" + fi.fileName()+ ".dcm";
            QFile::copy(srcFile, destPath);
        }

        qDebug() << "Copied series" << QString::fromStdString(entry.first)
                 << "to folder:" << seriesFolder;
    }

    QStringList dcmSubdirs = getSubdirsWithDcmIfExactlyThree(folderNameDICOM);

    if (dcmSubdirs.isEmpty())
    {
        QMessageBox::warning(nullptr, "Warning", "The selected directory contains more subfolders. Please select a folder correct subfolders.");
    }
    else
    {
        qDebug() << "dcmSubdirs"<<dcmSubdirs;
        m_qbtnSegmentImage->setVisible(true);
        m_qbtnSegmentImage->setEnabled(true);
        //QCoreApplication::processEvents();// Ensure that the UI updates are processed

        IdentifyFromSeparateFolders(dcmSubdirs);
    }


    if (outputDir.exists()) {
        bool success = outputDir.removeRecursively();
        if (success) {
            qDebug() << "Folder deleted successfully.";
        } else {
            qDebug() << "Failed to delete folder.";
        }
    } else {
        qDebug() << "Folder does not exist.";
    }

}



std::string imageselection:: GetSeriesNumber(const QString &filePath) {
    using ImageType = itk::Image<short, 2>;
    auto imageIO = itk::GDCMImageIO::New();
    auto reader = itk::ImageFileReader<ImageType>::New();

    reader->SetFileName(filePath.toStdString());
    reader->SetImageIO(imageIO);

    try {
        reader->UpdateOutputInformation();
    } catch (itk::ExceptionObject &e) {
        qWarning() << "Failed to read:" << filePath << ":" << e.what();
        return "unknown";
    }

    std::string seriesNumber;
    const itk::MetaDataDictionary &dict = imageIO->GetMetaDataDictionary();
    itk::ExposeMetaData<std::string>(dict, "0020|0011", seriesNumber);

    return seriesNumber;
}


bool imageselection::copyFiles(const QString &sourceDir, const QString &destDir)
{
    QFileInfo sourceInfo(sourceDir.toUtf8().constData());
    if (!sourceInfo.exists()) {
        qWarning() << "The source path does not exist: " << sourceDir;
        return false;
    }

    QDir source(sourceDir);
    if (!source.exists()) {
        qWarning() << "Source directory does not exist!";
        return false;
    }

    // Ensure destination directory exists
    QDir dest(destDir);
    if (!dest.exists()) {
        if (!dest.mkpath(destDir)) {
            qWarning() << "Failed to create destination directory!";
            return false;
        }
    }else{
        // If directory exists remove all the contents
        // Get all entries in the directory (including "." and "..")
        QStringList entries = dest.entryList(QDir::NoDotAndDotDot | QDir::AllEntries);

        foreach (const QString &entry, entries) {
            QString entryPath = dest.absoluteFilePath(entry);


            // Remove file
            if (!dest.remove(entry)) {
                qDebug() << "Failed to remove file:" << entryPath;
                return false;
            }
        }
    }

    // Get list of files
    QFileInfoList files = source.entryInfoList(QDir::Files | QDir::NoDotAndDotDot);

    foreach (const QFileInfo &fileInfo, files) {
        QString srcPath = fileInfo.absoluteFilePath();
        QString destPath = destDir + "/" + fileInfo.fileName();

        if (!QFile::copy(srcPath, destPath)) {
            qWarning() << "Failed to copy file" << srcPath << "to" << destPath;
            return false;
        }
    }

    // Now delete the contents of the source directory
    foreach (const QFileInfo &fileInfo, files) {
        if (!QFile::remove(fileInfo.absoluteFilePath())) {
            qWarning() << "Failed to remove file" << fileInfo.absoluteFilePath();
            return false;
        }
    }

    // After deleting the files, try to remove the source directory
    if (!source.rmdir(sourceDir)) {
        qWarning() << "Failed to remove source directory" << sourceDir;
        return false;
    }
    qDebug() << "Files copied and source directory deleted!";
    return true;
}

bool imageselection:: copyFileToFolder(const QString& sourceFolderPath, const QString& destinationFolderPath) {

    QDir sourceDir(sourceFolderPath);
    if (!sourceDir.exists()) {
        qWarning() << "Source folder does not exist:" << sourceFolderPath;
        return false;
    }




    QDir destDir(destinationFolderPath);
    if (destDir.exists()) {
        //  If not empty, delete all contents
        QStringList entries = destDir.entryList(QDir::NoDotAndDotDot | QDir::AllEntries);
        for (const QString &entry : entries) {
            QString entryPath = destDir.filePath(entry);
            QFileInfo info(entryPath);
            if (info.isDir()) {
                QDir(entryPath).removeRecursively();
            } else {
                QFile::remove(entryPath);
            }
        }
    } else {
        // ? If folder doesn't exist, create it
        if (!destDir.mkpath(".")) {
            qWarning() << "Failed to create destination folder:" << destinationFolderPath;
            return false;
        }
    }

    qDebug()<<"destinationFolderPath"<<destinationFolderPath;

    QStringList files = sourceDir.entryList(QDir::Files);
    bool allCopied = true;

    for (const QString& fileName : files) {
        QString srcFilePath = sourceDir.filePath(fileName);
        QString destFilePath = destDir.filePath(fileName);

        if (QFile::exists(destFilePath)) {
            QFile::remove(destFilePath);
        }



        if (!QFile::copy(srcFilePath, destFilePath)) {
            qWarning() << "Failed to copy:" << srcFilePath << "to" << destFilePath;
            allCopied = false;
        }
    }
    return allCopied;
}





void imageselection::readConfigData(const QString &tagName, const QString &filePath ,Imageconfiguration &config)
{
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Error: Cannot open XML file.";
        return;
    }

    QDomDocument doc;
    if (!doc.setContent(&file)) {
        qDebug() << "Error: Failed to parse XML.";
        file.close();
        return;
    }
    file.close();

    QDomNodeList elements = doc.elementsByTagName(tagName);
    if (elements.isEmpty()) {
        qDebug() << "No data found for tag:" << tagName;
        return;
    }

    QDomNode element = elements.at(0); // Assuming one instance of the tag
    qDebug() << "Data for tag:" << tagName;
    parseElement(element,0,config);
}

void imageselection::parseElement(const QDomNode &node, int depth,Imageconfiguration &config) {
    if (node.isElement()) {
        QDomElement element = node.toElement();
        QString indentation(depth * 4, ' '); // Indentation for clarity


        qDebug() << indentation << "Element:" << element.tagName() << "Text:" << element.text();

        // Store tag name and value
        config.tags.append(element.tagName());
        config.values.append(element.text());

        // Handle attributes specifically for "value" attributes
        if (element.hasAttribute("value")) {
            QString value = element.attribute("value");
            qDebug() << indentation << "    Attribute 'value':" << value;

            // Store the value as a comma-separated string or you can parse it further
            config.attributes.insert(element.tagName(), value);
        }

        // Recursively parse child elements
        QDomNode child = node.firstChild();
        while (!child.isNull()) {
            parseElement(child, depth + 1, config);
            child = child.nextSibling();
        }
    }
}

void imageselection::refreshview()
{
    renderer->RemoveVolume(volume);
    m_pvtkOpenGLRenWinSTL->Render();

    vtkSmartPointer<vtkImageData> emptyImage = vtkSmartPointer<vtkImageData>::New();
    m_ResliceImageViewer->SetInputData(emptyImage);
    //m_ResliceImageViewer->GetRenderer()->RemoveAllViewProps();
    m_ResliceImageViewer->Render();
    m_ResliceImageViewer->Modified();
    m_ResliceImageViewer->GetRenderer()->GetRenderWindow()->Render();

    m_qwDCMWidget->update();
 //added 19-07-2025

    m_qbtnBrowseImage->setEnabled(true);
}

void imageselection::slotLoadPreSegData(bool)
{
    qDebug()<<"slotLoadPreSegData";

    //------------------------------ FOR preseg condition ONLY----------------------------//

    m_bpatientfirstload = true;
    emit signalpatientfirsttime(m_bpatientfirstload);
    m_bpatientfirstload= false;

    QString selectedFolderName = QFileInfo(m_qsimagePath).fileName();
    QString presegSeriesFolder = QDir::currentPath() + "/SeriesData_" + selectedFolderName;
    qDebug() << "Preseg Series Folder Path:" << presegSeriesFolder;
    QDir().mkpath(presegSeriesFolder);

    //change your path here
    QString   m_qstrFull = m_qsimagePath;
    QString   qstrfem = QDir::currentPath() + "/SeriesData_" + selectedFolderName + "/Femur_Mask";
    QString   qstrtib = QDir::currentPath() + "/SeriesData_" + selectedFolderName + "/Tibia_Mask";
    QString   m_qstrSelknee = m_qsSelectedKnee;
    QString   qstrfemMult = QDir::currentPath() + "/SeriesData_" + selectedFolderName + "/Femur";
    QString   qstrtibMult = QDir::currentPath() + "/SeriesData_" + selectedFolderName + "/Tibia";

    //m_qsKneeSide = "0";
    if(m_qstrKneeSide =="L")
        m_qsKneeSide = "0";
    else
        m_qsKneeSide = "1";

    qDebug() << "Preseg knee side"<<m_qstrKneeSide<<m_qsKneeSide;

    QStringList selectedPatientDetails;
    selectedPatientDetails.append(m_qsImageMode);
    selectedPatientDetails.append(m_qsKneeSide);
    selectedPatientDetails.append(m_qsimagePath);
    selectedPatientDetails.append(qstrfem);
    selectedPatientDetails.append(qstrtib);
    selectedPatientDetails.append(qstrfemMult);
    selectedPatientDetails.append(qstrtibMult);
    //qDebug()<<"selectedPatientDetails"<<selectedPatientDetails;
    emit signalSurgeryDetailsSave(selectedPatientDetails);
//    emit signalKnee("L");
    emit signalKnee(m_qstrKneeSide);

    QString   m_qstrStlFemur = QDir::currentPath() + "/BoneModel/FemurModel.stl";
    QString   m_qstrStlTibia = QDir::currentPath() + "/BoneModel/TibiaModel.stl";
    emit signalLoadedStl( m_qstrStlFemur, m_qstrStlTibia);

    //not needed for preseg //dummy datapath given
    QString m_qstrDcmFemurBlend = QDir::currentPath() + "/SeriesData_" + selectedFolderName + "/Femur_Blend";
    QString m_qstrDcmTibiaBlend = QDir::currentPath() + "/SeriesData_" + selectedFolderName + "/Tibia_Blend";
    emit signalShowManualSeg(m_qstrDcmFemurBlend,m_qstrDcmTibiaBlend,m_qstrDcmTibiaBlend); //show the seg popup

    qDebug() << "End of loading blended dcm in manual seg";

    emit signalLoadedSeg(m_qstrFull,qstrfem, qstrtib,m_qstrSelknee  );
    emit signalLoadedMultmask(m_qstrFull,qstrfemMult, qstrtibMult, m_qstrSelknee);

    qDebug() << "End of loading dcm for testing(no segmentation)";

    //---------------------------------------------------------------------------//
}

void imageselection::onKneeSideToggled(QString qstrSide)
{
    qDebug()<<"onKneeSideToggled";
    /*QString qstrKnee*/  m_qstrKneeSide = qstrSide.contains("Right", Qt::CaseInsensitive) ? "R" : "L";
    qDebug()  << "qstrKnee in browse"<</*qstrKnee*/m_qstrKneeSide;
    emit signalSelKnee(/*qstrKnee*/m_qstrKneeSide);           //to pass to Gap assm, resection
    //qDebug() << "passed knee string";
}

void imageselection::getWinLevelWinWidth(const QString& folderPath)
{
    int WL, WW;

    qDebug()<<"getWinLevelWinWidth from tags";
    using ImageType = itk::Image<unsigned short, 3>;

    // Convert QString to std::string
    std::string dicomDirectory = folderPath.toStdString();

    // Create a DICOM file name generator
    using NamesGeneratorType = itk::GDCMSeriesFileNames;
    NamesGeneratorType::Pointer nameGenerator = NamesGeneratorType::New();
    nameGenerator->SetUseSeriesDetails(true);
    nameGenerator->SetRecursive(true);
    nameGenerator->SetDirectory(dicomDirectory);

    // Get all series UIDs (if multiple series exist)
    std::vector<std::string> seriesUIDs = nameGenerator->GetSeriesUIDs();
    std::vector<std::string> fileNames;

    if (seriesUIDs.empty()) {
        qDebug() << "No DICOM series found. Trying to read all files in the directory.";
        fileNames = nameGenerator->GetInputFileNames(); // Read all files directly
    } else {
        //qDebug() << "Multiple series detected. Selecting the first series.";
        fileNames = nameGenerator->GetFileNames(seriesUIDs[0]); // Read first series
    }

    if (fileNames.empty()) {
        qDebug() << "No DICOM files found in directory:" << folderPath;
        return;
    }

    // Set up ITK DICOM reader
    using ReaderType = itk::ImageSeriesReader<ImageType>;
    ReaderType::Pointer reader = ReaderType::New();

    using ImageIOType = itk::GDCMImageIO;
    ImageIOType::Pointer dicomIO = ImageIOType::New();

    reader->SetImageIO(dicomIO);
    reader->SetFileNames(fileNames);

    try {
        reader->Update();
        //qDebug() << "DICOM loaded successfully!";
    } catch (itk::ExceptionObject &e) {
        qDebug() << "Error reading DICOM: " << e.what();
        return;
    }

    itk::MetaDataDictionary &dict = dicomIO->GetMetaDataDictionary();
    std::string winLevel, winWidth;

    const std::string tagWL = "0028|1050";  // Window Level
    const std::string tagWW = "0028|1051";  // Window Width

    if (itk::ExposeMetaData<std::string>(dict, tagWL, winLevel))
    {
        QStringList qstrlistWL = QString::fromStdString(winLevel).split("\\");  //value is like "350\40"  ie 2 presets; take the second one (bone)
        QString qstrWL;

        if (qstrlistWL.size() > 1)
        {  // two values retrieved for patient; take the second one
            qstrWL = qstrlistWL[0]; //
        }
        else
        {  // single value retrieved for phantom
            qstrWL = qstrlistWL[0];
        }

        bool b_wl;
        WL = qstrWL.toInt(&b_wl);


        qDebug()<<"Window Level (WL):"<<WL;
    }
    else
    {
        qDebug() << "Window Level tag not found!";
    }

    if (itk::ExposeMetaData<std::string>(dict, tagWW, winWidth))
    {
        QStringList qstrlistWW = QString::fromStdString(winWidth).split("\\");  //value is like "350\40"  ie 2 presets; take the first one (bone)
        QString qstrWW;

        if (qstrlistWW.size() > 1)
        {  // two values retrieved for patient; take the second one
            qstrWW = qstrlistWW[0];
        }
        else
        {  // single value retrieved for phantom
            qstrWW = qstrlistWW[0];
        }

        bool b_ww;
        WW = qstrWW.toInt(&b_ww);
        qDebug()<<"Window Width (WW):"<<WW;
    }
    else
    {
        qDebug() << "Window Width tag not found!";
    }

    //bone window level = 350-450
    //retrive values from tag and adjust accordingly

    if(isPatient)
    {
        qDebug()<<"WL/WW of Patient";
        if(WL == 350)
        {
            WW = 800;
            emit signalWinLevelWinWidth(WL, WW);
        }
        else/* if (WL > 350 )*/
        {
            //            WL = 350;
            //            WW = 1000;
            emit signalWinLevelWinWidth(WL, WW);
        }

        isPatient = false; //reset flag
        //23-06-2025
        emit signalPhantomPat(m_Pat);

    }
    else if (isPhantom)
    {
        qDebug()<<"WL/WW of Phantom";
        //emit signalWinLevelWinWidth(/*-614, 734*/-500, 800); //760, 4230 //-614,734 //186, 1698
        emit signalWinLevelWinWidth(-614, 734); //760, 4230 //-614,734 //186, 1698

        isPhantom = false; //reset flag
        //23-06-2025
        emit signalPhantomPat(m_Phantom);
    }

}

void imageselection::deleteOutputFolderContents(const QString &baseFolderNamePrefix)
{
    QString basePath = QDir::currentPath();
    QDir dir(basePath);

    QStringList segmentationDirs = dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    QString deletePath;

    for (const QString &entry : segmentationDirs) {
        if (entry.startsWith(baseFolderNamePrefix)) {
            QString potentialOutputPath = basePath + "/" + entry + "/output";
            QDir outputDir(potentialOutputPath);
            if (outputDir.exists()) {
                deletePath = potentialOutputPath;
                break;  // Remove this if you want to apply it to all matching folders
            }
        }
    }

    if (!deletePath.isEmpty()) {
        QDir outputDir(deletePath);
        QFileInfoList files = outputDir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries);

        for (const QFileInfo &fileInfo : files) {
            if (fileInfo.isDir()) {
                QDir(fileInfo.absoluteFilePath()).removeRecursively();
            } else {
                QFile::remove(fileInfo.absoluteFilePath());
            }
        }

        qDebug() << "Deleted all contents in:" << deletePath;
    } else {
        qDebug() << "No output directory found inside any" << baseFolderNamePrefix << "* folder.";
    }
}

bool imageselection::checkBrowsedFolderName(const QString& browsePath)
{
    qDebug() << "checkBrowsedFolderName"<<browsePath;


    QString qstrFolder = QFileInfo(browsePath).fileName();
    qDebug() << "selected folder"<<qstrFolder;
    QStringList qstrlstPreSegData = {"Phan_Sa01_Lt",
                                     "Phan_Sa02_Lt",
                                     "Phan_Sy01_La_Rt",
                                     "Phan_Sy02_Me_Lt",
                                     "Phan_Sy03_Me_Rt",
                                     "Phan_Sy04_Sm_Rt"};

    bool isPreSegFolder = qstrlstPreSegData.contains(qstrFolder);
    qDebug() << "isPreSegFolder"<<isPreSegFolder;


    //bool isSgData = true;
    return  isPreSegFolder;

}
