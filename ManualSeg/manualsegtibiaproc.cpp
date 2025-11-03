#include "manualsegtibiaproc.h"

QVBoxLayout* createTibiaVerticalSliderWithArrows(QSlider* &outSlider, QWidget* parent = nullptr) {
    int sliderWidth = 20;

    QVBoxLayout *layout = new QVBoxLayout;
    layout->setSpacing(0);
    layout->setAlignment(Qt::AlignCenter);

    QLabel *arrowUp = new QLabel("▲", parent);
    arrowUp->setStyleSheet("color: white; font-size: 14px;");
    arrowUp->setAlignment(Qt::AlignCenter);
    arrowUp->setFixedWidth(sliderWidth);

    QLabel *arrowDown = new QLabel("▼", parent);
    arrowDown->setStyleSheet("color: white; font-size: 14px;");
    arrowDown->setAlignment(Qt::AlignCenter);
    arrowDown->setFixedWidth(sliderWidth);

    QSlider *slider = new QSlider(Qt::Vertical, parent);
    slider->setRange(0, 100);
    slider->setValue(50);
    slider->setInvertedAppearance(true);
    slider->setFixedWidth(sliderWidth);
    slider->setStyleSheet(R"(
        QSlider {
            background: #000000;
            padding: 20px 0;
        }
        QSlider::groove:vertical {
            background: #3a3a3a;
            width: 4px;
            border-radius: 2px;
            margin: 20px 0;
        }
        QSlider::handle:vertical {
            background: #ffffff;
            border-radius: 4px;
            height: 20px;
            width: 12px;
            margin: -10px -4px;
        }
        QSlider::add-page:vertical {
            background: transparent;
        }
        QSlider::sub-page:vertical {
            background: transparent;
        }
    )");

    layout->addWidget(arrowUp);
    layout->addWidget(slider);
    layout->addWidget(arrowDown);

    outSlider = slider; // return the slider to caller

    return layout;
}


ManualSegTibiaProc::ManualSegTibiaProc(QWidget *parent) : QWidget(parent)
{
    m_objaxialView = new SegClassAxialView();
    m_objcoronalView = new SegClassCoronalView();
    m_objsagittalView = new SegClassSagittalView();
    m_objthreeD = new SegClassThreeD();

    connect(m_objaxialView ,&SegClassAxialView::paintedorremoved,this, &ManualSegTibiaProc::updateviews);
    connect(m_objcoronalView ,&SegClassCoronalView::paintedorremoved,this, &ManualSegTibiaProc::updateviews);
    connect(m_objsagittalView ,&SegClassSagittalView::paintedorremoved,this, &ManualSegTibiaProc::updateviews);

    // --- Left Panel: 2x2 Viewer Grid ---
//    /*QGridLayout**/ viewerGrid = new QGridLayout;
//    viewerGrid->addWidget(m_objaxialView->m_VTKWidgetAxial, 0, 0);
//    viewerGrid->addWidget(m_objcoronalView->m_VTKWidgetCoronal, 0, 1);
//    viewerGrid->addWidget(m_objsagittalView->m_VTKWidgetSagittal, 1, 0);
//    viewerGrid->addWidget(m_objthreeD->m_VTK3DWidget, 1, 1);

//    this->setLayout(viewerGrid);


    // Create sliders with arrow labels
    QVBoxLayout *axialSliderLayout = createTibiaVerticalSliderWithArrows(axialSlider, this);
    QVBoxLayout *coronalSliderLayout = createTibiaVerticalSliderWithArrows(coronalSlider, this);
    QVBoxLayout *sagittalSliderLayout = createTibiaVerticalSliderWithArrows(sagittalSlider, this);

    // --- Left Panel: 2x4 Grid (view + slider for each) ---
    viewerGrid = new QGridLayout;

    // First row: axial view + axial slider + coronal view + coronal slider
    viewerGrid->addWidget(m_objaxialView->m_VTKWidgetAxial, 0, 0);
    viewerGrid->addLayout(axialSliderLayout, 0, 1);
    viewerGrid->addWidget(m_objcoronalView->m_VTKWidgetCoronal, 0, 2);
    viewerGrid->addLayout(coronalSliderLayout, 0, 3);

    // Second row: sagittal view + sagittal slider + 3D view + 3D slider
    viewerGrid->addWidget(m_objsagittalView->m_VTKWidgetSagittal, 1, 0);
    viewerGrid->addLayout(sagittalSliderLayout, 1, 1);
    viewerGrid->addWidget(m_objthreeD->m_VTK3DWidget, 1, 2);

    this->setLayout(viewerGrid);




//    connect(axialSlider, &QSlider::valueChanged, this, &ManualSegTibiaProc::sliderMoveAxial);
//    connect(coronalSlider, &QSlider::valueChanged, this, &ManualSegTibiaProc::sliderMoveCor);
//    connect(sagittalSlider, &QSlider::valueChanged, this, &ManualSegTibiaProc::sliderMoveSag);


}

//void ManualSegTibiaProc::sliderMoveAxial(int value)
//{
//    if (!m_objaxialView || !m_objaxialView->m_ResliceImageViewerAxial)
//        return;

//    vtkImageData* image = m_objaxialView->m_ResliceImageViewerAxial->GetInput();
//    if (!image) return;

//    int dims[3];
//    double spacing[3], origin[3];
//    image->GetDimensions(dims);
//    image->GetSpacing(spacing);
//    image->GetOrigin(origin);

//    if (dims[2] <= 1) return;

//    int zSlice = static_cast<int>((value / 100.0) * (dims[2] - 1));
//    double zPos = origin[2] + zSlice * spacing[2];

//    double center[3];
//    m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor()->GetCenter(center);
//    center[2] = zPos;

//    m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor()->SetCenter(center);

////    if (!cbkTibia) return;
////    for (int i = 0; i < 3; ++i)
////    {
////        if (!cbkTibia->RCW[i]) continue;
////        cbkTibia->RCW[i]->Render();
////    }

//    qDebug() << "axialSlider zSlice:" << zSlice << " zPos:" << zPos;
//}






//void ManualSegTibiaProc::sliderMoveCor(int value)
//{
//    int ySlice = static_cast<int>((value / 100.0) * (dims[1] - 1));
//    double yPos = origin[1] + ySlice * spacing[1];

//    double center[3];
//    m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursor()->GetCenter(center);
//    center[1] = yPos;

//    m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursor()->SetCenter(center);

////    for (int i = 0; i < 3; ++i)
////        cbkTibia->RCW[i]->Render();

//    qDebug() << "coronalSlider ypos:" << yPos;
//}

//void ManualSegTibiaProc::sliderMoveSag(int value)
//{
//    int xSlice = static_cast<int>((value / 100.0) * (dims[0] - 1));
//    double xPos = origin[0] + xSlice * spacing[0];

//    double center[3];
//    m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursor()->GetCenter(center);
//    center[0] = xPos;

//    m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursor()->SetCenter(center);

////    for (int i = 0; i < 3; ++i)
////        cbkTibia->RCW[i]->Render();

//    qDebug() << "sagittalSlider xpos:" << xPos;
//}


void ManualSegTibiaProc::sliceChangeByaxial(double *centre)
{
    qDebug()<<"SliceSlot";
}

void ManualSegTibiaProc::onSegmentTibiaClicked()
{
    qDebug() << "onSegmentTibiaClicked";

    QString basePath = QDir::currentPath();

    auto inputRGB = m_objaxialView->m_ReaderAxial->GetOutput();

    // Extract R, G, B channels
    vtkNew<vtkImageExtractComponents> extractR;
    extractR->SetInputData(inputRGB);
    extractR->SetComponents(0);
    extractR->Update();

    vtkNew<vtkImageExtractComponents> extractG;
    extractG->SetInputData(inputRGB);
    extractG->SetComponents(1);
    extractG->Update();

    vtkNew<vtkImageExtractComponents> extractB;
    extractB->SetInputData(inputRGB);
    extractB->SetComponents(2);
    extractB->Update();

    // Subtract G from R -> redMinusGreen = R - G
    vtkNew<vtkImageMathematics> redMinusGreen;
    redMinusGreen->SetOperationToSubtract();
    redMinusGreen->SetInputConnection(0, extractR->GetOutputPort());
    redMinusGreen->SetInputConnection(1, extractG->GetOutputPort());
    redMinusGreen->Update();

    // Subtract B from R -> redMinusBlue = R - B
    vtkNew<vtkImageMathematics> redMinusBlue;
    redMinusBlue->SetOperationToSubtract();
    redMinusBlue->SetInputConnection(0, extractR->GetOutputPort());
    redMinusBlue->SetInputConnection(1, extractB->GetOutputPort());
    redMinusBlue->Update();

    // Threshold: redMinusGreen > 50
    vtkNew<vtkImageThreshold> thresholdR_G;
    thresholdR_G->SetInputConnection(redMinusGreen->GetOutputPort());
    thresholdR_G->ThresholdByUpper(50);  // Adjust threshold as needed
    thresholdR_G->SetInValue(1);
    thresholdR_G->SetOutValue(0);
    thresholdR_G->SetOutputScalarTypeToUnsignedChar();
    thresholdR_G->Update();

    vtkNew<vtkImageThreshold> thresholdR_B;
    thresholdR_B->SetInputConnection(redMinusBlue->GetOutputPort());
    thresholdR_B->ThresholdByUpper(50);
    thresholdR_B->SetInValue(1);
    thresholdR_B->SetOutValue(0);
    thresholdR_B->SetOutputScalarTypeToUnsignedChar();
    thresholdR_B->Update();

    vtkNew<vtkImageLogic> finalMask;
    finalMask->SetOperationToAnd();
    finalMask->SetInputConnection(0, thresholdR_G->GetOutputPort());
    finalMask->SetInputConnection(1, thresholdR_B->GetOutputPort());
    finalMask->Update();


    vtkImageData* mask3D = finalMask->GetOutput();
    QString qstrTibiaMask;

    try {
        qstrTibiaMask = saveSegmentedOut(mask3D, "Tibia");
        qDebug() << "qstrTibiaMask:" << qstrTibiaMask;

        if (!qstrTibiaMask.isEmpty()) {
            QMessageBox::information(nullptr, "Save Successful", "DICOM saved successfully at:\n" + qstrTibiaMask);
        } else {
            QMessageBox::warning(nullptr, "Save Failed", "DICOM save path is empty.");
        }

    } catch (const std::exception& ex) {
        QMessageBox::critical(nullptr, "Error", QString("An error occurred while saving DICOM:\n%1").arg(ex.what()));
    } catch (...) {
        QMessageBox::critical(nullptr, "Error", "An unknown error occurred while saving DICOM.");
    }

    // setTibpath(segMaskFolder);
     emit signalSegmentedTibia(qstrTibiaMask);
}

QString ManualSegTibiaProc::saveSegmentedOut(vtkImageData* imgData, QString bonename)
{
    qDebug() << "Save button clicked";

    vtkImageData* mask3D = imgData;
    if (!mask3D)
    {
        qDebug() << "Segmentation mask is empty!";
        //return;
    }

    QString AI_MASK_FOLDER;
    QString outputDicomFolder ;
    QString qstrBone = bonename;
    if (qstrBone.compare("Femur", Qt::CaseInsensitive) == 0)
    {
        AI_MASK_FOLDER = m_qstrAiFemur;
        outputDicomFolder = QDir::currentPath()/*.toStdString()*/ + "/ManualSegmentation/Femur_Mask/";
    }
    else if (qstrBone.compare("Tibia", Qt::CaseInsensitive) == 0)
    {
        AI_MASK_FOLDER = m_qstrAiTibia;
        outputDicomFolder = QDir::currentPath()/*.toStdString()*/ + "/ManualSegmentation/Tibia_Mask/";
    }
    else
    {
        qDebug() << "Unknown bone name: " << qstrBone;
        return "";
    }

    QDir(outputDicomFolder).mkpath(".");
    qDebug() << "Save "<<AI_MASK_FOLDER<<outputDicomFolder;



    // Step 1: Convert to binary mask (threshold)
    vtkSmartPointer<vtkImageThreshold> thresholdMask = vtkSmartPointer<vtkImageThreshold>::New();
    thresholdMask->SetInputData(mask3D);
    thresholdMask->ThresholdByLower(1);  // Everything = 1 is foreground
    thresholdMask->SetInValue(0);
    thresholdMask->SetOutValue(1);
    thresholdMask->SetOutputScalarTypeToUnsignedChar();
    thresholdMask->Update();

    // Step 2: Cast to unsigned char (if not already)
    vtkSmartPointer<vtkImageShiftScale> castMask = vtkSmartPointer<vtkImageShiftScale>::New();
    castMask->SetInputConnection(thresholdMask->GetOutputPort());
    castMask->SetOutputScalarTypeToUnsignedChar();
    castMask->ClampOverflowOn();
    castMask->Update();

    // Step 3: VTK to ITK
    using PixelType = unsigned char;
    constexpr unsigned int Dimension = 3;
    using ImageType = itk::Image<PixelType, Dimension>;
    using VTKToITKFilterType = itk::VTKImageToImageFilter<ImageType>;
    VTKToITKFilterType::Pointer vtkToItk = VTKToITKFilterType::New();
    vtkToItk->SetInput(castMask->GetOutput());
    vtkToItk->Update();
    ImageType::Pointer itkMask = vtkToItk->GetOutput();

    // Step 4: Flip image to fix VTK-ITK mismatch
    using FlipFilterType = itk::FlipImageFilter<ImageType>;
    FlipFilterType::Pointer flipFilter = FlipFilterType::New();
    FlipFilterType::FlipAxesArrayType flipAxes;
    flipAxes[0] = false;
    flipAxes[1] = true;
    flipAxes[2] = false;
    flipFilter->SetFlipAxes(flipAxes);
    flipFilter->SetInput(itkMask);
    flipFilter->Update();

    ImageType::Pointer flippedMask = flipFilter->GetOutput(); // << IMPORTANT

    // Step 5: Read DICOM metadata
    using ReaderType = itk::ImageSeriesReader<itk::Image<short, Dimension>>;
    ReaderType::Pointer reader = ReaderType::New();
    itk::GDCMImageIO::Pointer gdcmIO = itk::GDCMImageIO::New();
    reader->SetImageIO(gdcmIO);

    itk::GDCMSeriesFileNames::Pointer nameGenerator = itk::GDCMSeriesFileNames::New();
    nameGenerator->SetUseSeriesDetails(true);
    nameGenerator->AddSeriesRestriction("0008|0021"); // Series Date
    nameGenerator->SetDirectory(AI_MASK_FOLDER.toStdString());

    std::string seriesID = nameGenerator->GetSeriesUIDs().front();
    std::vector<std::string> aiFileNames = nameGenerator->GetFileNames(seriesID);
    reader->SetFileNames(aiFileNames);
    reader->Update();

    // Step 6: Copy metadata dictionaries
    auto metadataArray = reader->GetMetaDataDictionaryArray();
    std::vector<itk::MetaDataDictionary*>* dictCopy = new std::vector<itk::MetaDataDictionary*>();
    for (auto& dict : *metadataArray)
    {
        dictCopy->push_back(new itk::MetaDataDictionary(*dict));
    }

    // Step 7: Output file names (based on flipped mask size)
    unsigned int numSlices = flippedMask->GetLargestPossibleRegion().GetSize()[2];  // << FIXED
    itk::NumericSeriesFileNames::Pointer outputNames = itk::NumericSeriesFileNames::New();
    outputNames->SetSeriesFormat(outputDicomFolder.toStdString() + "/mask%03d.dcm");
    outputNames->SetStartIndex(0);
    outputNames->SetEndIndex(numSlices - 1);
    outputNames->SetIncrementIndex(1);

    // Debug info before spacing/origin fix
    auto spacing = reader->GetOutput()->GetSpacing();
    auto origin = reader->GetOutput()->GetOrigin();
    qDebug() << "Input AI mask spacing:" << spacing[0] << spacing[1] << spacing[2];
    qDebug() << "Input AI mask origin:" << origin[0] << origin[1] << origin[2];

    auto segSpacing = flippedMask->GetSpacing();
    auto segOrigin = flippedMask->GetOrigin();
    qDebug() << "Flipped segmentation spacing (before fix):" << segSpacing[0] << segSpacing[1] << segSpacing[2];
    qDebug() << "Flipped segmentation origin (before fix):" << segOrigin[0] << segOrigin[1] << segOrigin[2];

    // Step 8: Set correct geometry to the flipped mask
    flippedMask->SetSpacing(spacing);
    flippedMask->SetOrigin(origin);
    flippedMask->SetDirection(reader->GetOutput()->GetDirection());

    auto fixedSpacing = flippedMask->GetSpacing();
    auto fixedOrigin = flippedMask->GetOrigin();
    qDebug() << "Segmentation mask spacing (after fix):" << fixedSpacing[0] << fixedSpacing[1] << fixedSpacing[2];
    qDebug() << "Segmentation mask origin (after fix):" << fixedOrigin[0] << fixedOrigin[1] << fixedOrigin[2];

    // Step 9: Write DICOM slices
    using SliceType = itk::Image<PixelType, 2>;
    using WriterType = itk::ImageSeriesWriter<ImageType, SliceType>;
    WriterType::Pointer writer = WriterType::New();
    writer->SetInput(flippedMask);  // << CORRECT final image
    writer->SetImageIO(gdcmIO);
    writer->SetFileNames(outputNames->GetFileNames());
    writer->SetMetaDataDictionaryArray(dictCopy);

    try
    {
        writer->Update();
        qDebug() << "Mask saved as DICOM in:" << outputDicomFolder;
    }
    catch (itk::ExceptionObject& error)
    {
        qDebug() << "Error writing DICOM:" << QString::fromStdString(error.GetDescription());
    }

    // Step 10: Clean up copied metadata
    for (auto dict : *dictCopy)
        delete dict;
    delete dictCopy;

    qDebug() << "Manual Seg Mask saved successfully: " << qstrBone;

    return outputDicomFolder;
}

//void ManualSegTibiaProc::updateMPRTibia()
//{
//      qDebug() << "Calling updateMPRTibia function";

//      //    // Axial's Callback
//          cbkTibia->IPW[2] = m_objthreeD->planeWidget[2];
//          m_objaxialView->m_ResliceImageViewerAxial->SetResliceCursor(m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());
//          cbkTibia->RCW[2] = m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget();
//          qDebug() << "updateMPRTibia 0";

//          cbkTibia->RIV[0] = m_objcoronalView->m_ResliceImageViewerCoronal;
//          cbkTibia->RIV[1] = m_objsagittalView->m_ResliceImageViewerSagittal;
//          cbkTibia->RIV[2] = m_objaxialView->m_ResliceImageViewerAxial;
//          qDebug() << "updateMPRTibia 1";

//          m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbkTibia);
//          m_objthreeD->planeWidget[2]->AddObserver(vtkCommand::InteractionEvent, cbkTibia);
//          m_objaxialView->m_ResliceImageViewerAxial->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbkTibia, 1.0);
//          qDebug() << "updateMPRTibia 2";


//      //    // Coronal's Callback
//          cbkTibia->IPW[0] = m_objthreeD->planeWidget[0];
//          cbkTibia->RCW[0] = m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget();
//          qDebug() << "updateMPRTibia 3";

//          m_objcoronalView->m_ResliceImageViewerCoronal->SetResliceCursor(m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());
//          m_objcoronalView->m_ResliceImageViewerCoronal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbkTibia);
//          m_objthreeD->planeWidget[0]->AddObserver(vtkCommand::InteractionEvent, cbkTibia);
//          m_objcoronalView->m_ResliceImageViewerCoronal->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbkTibia, 1.0);
//          qDebug() << "updateMPRTibia 4";

//      //    // Sagittal's Callback
//          cbkTibia->IPW[1] = m_objthreeD->planeWidget[1];
//          cbkTibia->RCW[1] = m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget();
//          qDebug() << "updateMPRTibia 5";

//          m_objsagittalView->m_ResliceImageViewerSagittal->SetResliceCursor(m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());
//          m_objsagittalView->m_ResliceImageViewerSagittal->GetResliceCursorWidget()->AddObserver(vtkResliceCursorWidget::ResliceAxesChangedEvent, cbkTibia);
//          m_objthreeD->planeWidget[1]->AddObserver(vtkCommand::InteractionEvent, cbkTibia);
//          m_objsagittalView->m_ResliceImageViewerSagittal->GetInteractor()->AddObserver(vtkCommand::LeftButtonPressEvent, cbkTibia, 1.0);
//          qDebug() << "updateMPRTibia 6";

//          m_objsagittalView->m_ResliceImageViewerSagittal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbkTibia);
//          m_objcoronalView->m_ResliceImageViewerCoronal->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbkTibia);
//          m_objaxialView->m_ResliceImageViewerAxial->AddObserver(vtkResliceImageViewer::SliceChangedEvent, cbkTibia);

//          qDebug() << "End of updateMPRTibia";


//}



void ManualSegTibiaProc::VolumeRendering(vtkDICOMImageReader* reader, const QString& label)
{
    qDebug() << "volumerendering 0:";

    m_pvtkDcmReaderT =  reader;
    m_pvtkDcmReaderT->Update();
    qDebug() << "volumerendering 00:";

    m_objaxialView->axialView(m_pvtkDcmReaderT);
    qDebug() << "volumerendering 1:";

    m_objcoronalView->coronalView(m_pvtkDcmReaderT);
    qDebug() << "volumerendering 1 1:";

    m_objsagittalView->sagittalView(m_pvtkDcmReaderT);
    qDebug() << "volumerendering 2:";

    m_objthreeD->ThreeDView(m_pvtkDcmReaderT);
    qDebug() << "volumerendering 3:";



    renderBoneModel();


    m_pvtkDcmReaderT->GetOutput()->GetDimensions(dims);
    m_pvtkDcmReaderT->GetOutput()->GetSpacing(spacing);
    m_pvtkDcmReaderT->GetOutput()->GetOrigin(origin);
    qDebug() << "obtained values"<<spacing[0]<<origin[0];


    qDebug() << "End of volumerendering:";


}


void ManualSegTibiaProc::renderBoneModel()
{
    qDebug() << "renderBoneModel in tibia proc";

    vtkImageData* inputImage = m_objaxialView->m_ReaderAxial->GetOutput(); /*m_vtkDICOMImageReaderMPR->GetOutput(); // Ensure this is RGB*/

    // Extract red, green, blue channels
    vtkNew<vtkImageExtractComponents> extractR;
    extractR->SetInputData(inputImage);
    extractR->SetComponents(0);
    extractR->Update();

    vtkNew<vtkImageExtractComponents> extractG;
    extractG->SetInputData(inputImage);
    extractG->SetComponents(1);
    extractG->Update();

    vtkNew<vtkImageExtractComponents> extractB;
    extractB->SetInputData(inputImage);
    extractB->SetComponents(2);
    extractB->Update();

    // Compute red - green
    vtkNew<vtkImageMathematics> redMinusGreen;
    redMinusGreen->SetOperationToSubtract();
    redMinusGreen->SetInputConnection(0, extractR->GetOutputPort());
    redMinusGreen->SetInputConnection(1, extractG->GetOutputPort());
    redMinusGreen->Update();

    vtkNew<vtkImageMathematics> redMinusBlue;
    redMinusBlue->SetOperationToSubtract();
    redMinusBlue->SetInputConnection(0, extractR->GetOutputPort());
    redMinusBlue->SetInputConnection(1, extractB->GetOutputPort());
    redMinusBlue->Update();

    vtkNew<vtkImageThreshold> threshRG;
    threshRG->SetInputConnection(redMinusGreen->GetOutputPort());
    threshRG->ThresholdByUpper(30);
    threshRG->SetInValue(255);
    threshRG->SetOutValue(0);
    threshRG->SetOutputScalarTypeToUnsignedChar();
    threshRG->Update();

    vtkNew<vtkImageThreshold> threshRB;
    threshRB->SetInputConnection(redMinusBlue->GetOutputPort());
    threshRB->ThresholdByUpper(30);
    threshRB->SetInValue(255);
    threshRB->SetOutValue(0);
    threshRB->SetOutputScalarTypeToUnsignedChar();
    threshRB->Update();

    vtkNew<vtkImageLogic> redMask;
    redMask->SetInputConnection(0, threshRG->GetOutputPort());
    redMask->SetInputConnection(1, threshRB->GetOutputPort());
    redMask->SetOperationToAnd();
    redMask->Update();

    double range[2];
    redMask->GetOutput()->GetScalarRange(range);
    qDebug() << "Red dominance mask range: " << range[0] << " to " << range[1];

    vtkNew<vtkMarchingCubes> mc;
    mc->SetInputConnection(redMask->GetOutputPort());
    mc->SetValue(0, 128); // Since binary mask is 0/255
    mc->ComputeNormalsOn();
    mc->ComputeScalarsOff();
    mc->Update();

    vtkNew<vtkFillHolesFilter> fillHoles;
    fillHoles->SetInputConnection(mc->GetOutputPort());
    fillHoles->SetHoleSize(1000.0);
    fillHoles->Update();

    // Smooth surface
    vtkNew<vtkSmoothPolyDataFilter> smoother;
    smoother->SetInputConnection(fillHoles->GetOutputPort());
    smoother->SetNumberOfIterations(30);
    smoother->SetRelaxationFactor(0.2);
    smoother->Update();

    // Recompute normals
    vtkNew<vtkPolyDataNormals> normals;
    normals->SetInputConnection(smoother->GetOutputPort());
    normals->ComputePointNormalsOn();
    normals->ComputeCellNormalsOn();
    normals->Update();

    // Map and render
    vtkNew<vtkPolyDataMapper> mapper;
    mapper->SetInputConnection(normals->GetOutputPort());
    mapper->ScalarVisibilityOff();

    vtkNew<vtkActor> actor;
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(1.0, 1.0, 1.0); // Red surface

    m_objthreeD->m_3DRenderer->RemoveAllViewProps();
    m_objthreeD->m_3DRenderer->AddActor(actor);
    m_objthreeD->m_3DRenderer->ResetCamera();
    m_objthreeD->m_3DRenderWindow->Render();

    qDebug() << "Red segmentation Render complete";
}

void ManualSegTibiaProc::slotShowManualSeg(QString femmask, QString tibmask, QString browsedpath, QString dummy)
{
    m_qstrAiFemur = femmask;
    m_qstrAiTibia = tibmask;
    m_qstrBrowsedPath = browsedpath;

    qDebug() << "slotShowManualSeg"<<m_qstrAiFemur<<m_qstrAiTibia<<m_qstrBrowsedPath;
}

void ManualSegTibiaProc::updateviews()
{
    m_objthreeD->m_3DRenderWindow->Render();
}

//void ManualSegTibiaProc::slotWinLevelWinWidth(int lvl, int wdt)
//{
//    //    m_winLvl = lvl;
//    //    m_winwdt = wdt;
//    qDebug() << "slotWinLevelWinWidth in manual"<<lvl<<wdt;
//    emit signalWLWW(lvl,wdt);
//}
