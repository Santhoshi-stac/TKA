#include "imageselectioninterface.h"

ImageSelectionInterface::ImageSelectionInterface(QObject *parent)
    : QObject(parent)
{
    m_objImageSelectionProcess = new ImageSelectionProcess;
    m_objImageSelection = new imageselection;
    m_objManualSeg = new ManualInterfaceClass;



    m_objManualSeg->setWindowFlags(Qt::Dialog | Qt::WindowMaximizeButtonHint);// | Qt::CustomizeWindowHint);
    m_objManualSeg->setWindowTitle("Manual Segmentation");
    //m_objManualSeg->setFixedSize(600,300);
    //m_objManualSeg->m_objManualUI->manualOutput->setEnabled(false);


    connect(m_objImageSelection,&imageselection::signalOnWorkFinished,
            m_objImageSelectionProcess,&ImageSelectionProcess::onWorkFinished);

    connect(m_objImageSelectionProcess,&ImageSelectionProcess::signalLoadedDicom,
            m_objManualSeg->m_objSegFemur,&ManualSegFemurProc::slotShowManualSeg);

    connect(m_objImageSelectionProcess,&ImageSelectionProcess::signalLoadedDicom,
            m_objManualSeg->m_objSegTibia,&ManualSegTibiaProc::slotShowManualSeg);

//        connect(m_objImageSelectionProcess,&ImageSelectionProcess::signalLoadedDicom,
//                m_objManualSeg->m_objManualProc,&ManualSegProc::slotShowManualSeg);

    //actual connect
//        connect(m_objImageSelectionProcess,&ImageSelectionProcess::signalShowManualSeg,
//                m_objManualSeg,&ManualInterfaceClass::getBlendedDcmPath);

    //testing only
    connect(m_objImageSelection,&imageselection::signalShowManualSeg,
            m_objManualSeg,&ManualInterfaceClass::getBlendedDcmPath); //


    //delete later // not used
    //    connect(m_objImageSelection->m_objaiSegment, &aiSegment::signalSaksDone,
    //            this,&ImageSelectionInterface::startManual);

    //    connect(m_objManualSeg,&mainpage::signalclosebar,
    //            this,&ImageSelectionInterface::showsegui);


    connect(m_objManualSeg,&ManualInterfaceClass::signalLoadMPRDone,
            this,&ImageSelectionInterface::showsegui);

    //manual seg path
    connect(m_objManualSeg->m_objSegFemur,&ManualSegFemurProc::signalSegmentedFemur,
             this,&ImageSelectionInterface::getSegFemur);
     connect(m_objManualSeg->m_objSegTibia,&ManualSegTibiaProc::signalSegmentedTibia,
             this,&ImageSelectionInterface::getSegTibia);

    //ai segment path
    connect(m_objImageSelectionProcess,&ImageSelectionProcess::signalLoadedDicom,
            this,&ImageSelectionInterface::setSegmentedPath);

    //commented
    connect(this,&ImageSelectionInterface::signaltest,
            this,&ImageSelectionInterface::slottest);

    //pass browsed path to multmask writing function
    connect(m_objImageSelection, &imageselection::signalKneeDcmDir,
            this, &ImageSelectionInterface::slotdcmDir);


        connect(m_objImageSelection->m_qpbManual, &QPushButton::clicked, this ,&ImageSelectionInterface::showManualUI);

        connect(this,&ImageSelectionInterface::signalFemurSeg,
                this,&ImageSelectionInterface::slotFemurSeg);

        connect(this,&ImageSelectionInterface::signalTibiaSeg,
                this,&ImageSelectionInterface::slotTibiaSeg);





    //use AI/Manual output
    connect(m_objManualSeg->m_objManualUI->manualOutput,&QPushButton::clicked,
            this,&ImageSelectionInterface::useManualOut); //

    connect(m_objManualSeg->m_objManualUI->aiOutput,&QPushButton::clicked,
            this,&ImageSelectionInterface::useAIOut); //



    //copy files to series data folder for stitching- Parvathy
    connect(this,&ImageSelectionInterface::signaldataforstitch,
            this,&ImageSelectionInterface::slotcopyfilesdcm);




}

void ImageSelectionInterface::slotdcmDir(QString st){

    qDebug()<<" SIGNAL RECIEVED :: Dicom path"<<st;

    m_qstrBrowsedPath = st;




    // emit signaltest(); //temp //remove later



    //testing only
    emit signalAI(true);



}

void ImageSelectionInterface::useManualOut()
{
    qDebug() << "useManualOut";

    if(/*blfem && bltib*/m_blManualout)
      {
          m_blManualout = false;


    QMessageBox::information(nullptr, "Dicom Data", "Proceeding with Manual output" );

    m_objManualSeg->close();


    emit signalManual(true);


    // Create and show non-blocking init dialog
    m_loadDialog = new QDialog();
    m_loadDialog->setWindowTitle("Initializing ..");
    m_loadDialog->setModal(true);
    m_loadDialog->setWindowFlags(m_loadDialog->windowFlags() & ~Qt::WindowContextHelpButtonHint);

    m_loadDialog->setStyleSheet(R"(
                                QDialog {
                                background-color: black;
                                color: white;
                                }
                                QLabel {
                                color: white;
                                }
                                )");


    QVBoxLayout *layout = new QVBoxLayout(m_loadDialog);
    QLabel *label = new QLabel("Please wait....................");
    layout->addWidget(label);
    m_loadDialog->setLayout(layout);
    m_loadDialog->show();

    qDebug() << "usemanual m_qstrDcmFemManual_Mult"<<m_qstrDcmFemManual_Mult<<"m_qstrDcmTibManual_Mult"<<m_qstrDcmTibManual_Mult;

    emit signaldataforstitch(m_qstrDcmFemManual,m_qstrDcmTibManual, m_qstrDcmFemManual_Mult, m_qstrDcmTibManual_Mult);


    emit signalLoadedSeg(m_qstrFull,m_qstrDcmFemManual, m_qstrDcmTibManual,m_qstrSelknee  );
    emit signalLoadedMultmask(m_qstrFull,m_qstrDcmFemManual_Mult, m_qstrDcmTibManual_Mult, m_qstrSelknee);

    }
    else {
        QMessageBox::warning(nullptr,
                             "Warning",
                             "Please segment Femur and Tibia.",
                             QMessageBox::Ok);
    }

}

void ImageSelectionInterface::useAIOut()
{
    qDebug() << "useAIOut";

    m_qstrDcmFemAI = QDir::currentPath() + "/MLSegmentation_v4/output/Femur_Mask";
    m_qstrDcmTibAI = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Mask";
    m_qstrDcmFemAI_Mult = QDir::currentPath() + "/MLSegmentation_v4/output/Femur";
    m_qstrDcmTibAI_Mult = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia";

    QMessageBox::information(nullptr, "Dicom Data", "Proceeding with AI output" );

    m_objManualSeg->close();


    emit signalAI(true);

    // Create and show non-blocking init dialog
    m_loadDialog = new QDialog();
    m_loadDialog->setWindowTitle("Initializing ..");
    m_loadDialog->setModal(true);
    m_loadDialog->setWindowFlags(m_loadDialog->windowFlags() & ~Qt::WindowContextHelpButtonHint);

    m_loadDialog->setStyleSheet(R"(
                                QDialog {
                                background-color: black;
                                color: white;
                                }
                                QLabel {
                                color: white;
                                }
                                )");

    QVBoxLayout *layout = new QVBoxLayout(m_loadDialog);
    QLabel *label = new QLabel("Please wait..................");
    layout->addWidget(label);
    m_loadDialog->setLayout(layout);
    m_loadDialog->show();

    emit signaldataforstitch(m_qstrDcmFemAI,m_qstrDcmTibAI, m_qstrDcmFemAI_Mult, m_qstrDcmTibAI_Mult);


    emit signalLoadedSeg(m_qstrFull,m_qstrDcmFemAI, m_qstrDcmTibAI,m_qstrSelknee  );
    emit signalLoadedMultmask(m_qstrFull,m_qstrDcmFemAI_Mult,m_qstrDcmTibAI_Mult, m_qstrSelknee);

}

void ImageSelectionInterface::showManualUI()
{
    qDebug() << "showManualUI";
    m_objManualSeg->show();
}

void ImageSelectionInterface::slotFemurSeg()
{
    qDebug() << "slotFemurSeg"<<m_qstrSegFemur;

    m_qstrDcmFemManual = QDir::currentPath() + "/ManualSegmentation/Femur_Mask";
    m_qstrDcmTibManual = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia_Mask";

    QString qstrfemMult = writeDcmMultMask(m_qstrDcmFemManual,"Femur");
    //QString qstrtibMult = writeDcmMultMask(m_qstrDcmTibManual, "Tibia");
    qDebug() << "qstrMultMaskFemur"<<qstrfemMult;//<<"qstrMultMaskTibia"<<qstrtibMult;

    m_qstrDcmFemManual_Mult = qstrfemMult;
    //m_qstrDcmTibManual_Mult = qstrtibMult;
    m_qstrDcmTibManual_Mult = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia";
    qDebug() << "m_qstrDcmFemManual_Mult"<<m_qstrDcmFemManual_Mult<<"m_qstrDcmTibManual_Mult"<<m_qstrDcmTibManual_Mult;

}

void ImageSelectionInterface::slotTibiaSeg()
{
    qDebug() << "slotTibiaSeg";

    m_qstrDcmFemManual = QDir::currentPath() + "/MLSegmentation_v4/output/Femur_Mask";
    m_qstrDcmTibManual = QDir::currentPath() + "/ManualSegmentation/Tibia_Mask";

    //QString qstrfemMult = writeDcmMultMask(m_qstrDcmFemManual,"Femur");
    QString qstrtibMult = writeDcmMultMask(m_qstrDcmTibManual, "Tibia");
    qDebug() /*<< "qstrMultMaskFemur"<<qstrfemMult*/<<"qstrMultMaskTibia"<<qstrtibMult;

    m_qstrDcmFemManual_Mult = /*qstrfemMult;*/ QDir::currentPath() + "/MLSegmentation_v4/output/Femur";
    m_qstrDcmTibManual_Mult = qstrtibMult;
    qDebug() << "m_qstrDcmFemManual_Mult"<<m_qstrDcmFemManual_Mult<<"m_qstrDcmTibManual_Mult"<<m_qstrDcmTibManual_Mult;
}




void ImageSelectionInterface::slotcopyfilesdcm(QString m_qstrDcmFem, QString m_qstrDcmTib, QString m_qstrDcmFem_Mult, QString m_qstrDcmTib_Mult)
{

    QString dstfemMask =  QDir::currentPath() + "/SeriesData/FemurMask";
    qDebug() << "copy files slotcopyfilesdcm"<<m_qstrDcmFem<<m_qstrDcmTib;

      if (copyAndReplaceDirectory(m_qstrDcmFem, dstfemMask )){
          qDebug() << "Directory copied and replaced successfully femur Mask.";
      } else {
          qWarning() << "Directory copy failed.";
      }

      QString dsttibMask =  QDir::currentPath() + "/SeriesData/TibiaMask";

        if (copyAndReplaceDirectory(m_qstrDcmTib, dsttibMask)) {
            qDebug() << "Directory copied and replaced successfully Tibia Mask.";
        } else {
            qWarning() << "Directory copy failed.";
        }



        QString dstfem =  QDir::currentPath() + "/SeriesData/Femur";

    qDebug() << "copy files slotcopyfilesmask"<<m_qstrDcmFem_Mult<<m_qstrDcmTib_Mult;
          if (copyAndReplaceDirectory(m_qstrDcmFem_Mult, dstfem)) {
              qDebug() << "Directory copied and replaced successfully femur.";
          } else {
              qWarning() << "Directory copy failed.";
          }

          QString dsttib =  QDir::currentPath() + "/SeriesData/Tibia";


          if (copyAndReplaceDirectory(m_qstrDcmTib_Mult, dsttib)) {
              qDebug() << "Directory copied and replaced successfully .";
          } else {
              qWarning() << "Directory copy failed.";
          }
}




bool ImageSelectionInterface::copyAndReplaceDirectory(QString &sourcePath, QString &destinationPath) {
    QDir srcDir(sourcePath);
    if (!srcDir.exists()) {
        qWarning() << "Source path does not exist:" << sourcePath;
        return false;
    }

    QDir dstDir(destinationPath);

    // Create destination if it doesn't exist
    if (!dstDir.exists()) {
        if (!dstDir.mkpath(".")) {
            qWarning() << "Failed to create destination directory:" << destinationPath;
            return false;
        }
    }

    // Clear destination directory
    QFileInfoList existingFiles = dstDir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries);
    for (const QFileInfo &info : existingFiles) {
        if (info.isDir()) {
            QDir(info.absoluteFilePath()).removeRecursively();
        } else {
            QFile::remove(info.absoluteFilePath());
        }
    }

    // Copy all contents from source to destination
    QFileInfoList items = srcDir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries);
    for (const QFileInfo &item : items) {
        QString srcItemPath = item.absoluteFilePath();
        QString dstItemPath = destinationPath + QDir::separator() + item.fileName();

        if (item.isDir()) {
            if (!copyAndReplaceDirectory(srcItemPath, dstItemPath)) {
                return false;
            }
        } else {
            if (!QFile::copy(srcItemPath, dstItemPath)) {
                qWarning() << "Failed to copy file:" << srcItemPath << "->" << dstItemPath;
                return false;
            }
        }
    }

    return true;
}




//not used
//void ImageSelectionInterface::startManual()
//{
//    qDebug() << "startManual";

//    // Create and show non-blocking init dialog
//    m_initDialog = new QDialog();
//    m_initDialog->setWindowTitle("Initializing...");
//    m_initDialog->setModal(true);
//    m_initDialog->setWindowFlags(m_initDialog->windowFlags() & ~Qt::WindowContextHelpButtonHint);

//    QVBoxLayout *layout = new QVBoxLayout(m_initDialog);
//    QLabel *label = new QLabel("Please wait, initializing manual segmentation UI...");
//    layout->addWidget(label);
//    m_initDialog->setLayout(layout);
//    m_initDialog->show();
//}

template<typename TPixel>
void ConvertAndWriteITK(vtkImageData* vtkImage, vtkDICOMImageReader* reader2, const std::string& outputPath)
{
    constexpr unsigned int Dimension = 3;
    using ITKImageType = itk::Image<TPixel, Dimension>;
    using VTKToITKFilterType = itk::VTKImageToImageFilter<ITKImageType>;
    typename VTKToITKFilterType::Pointer vtkToItkFilter = VTKToITKFilterType::New();
    vtkToItkFilter->SetInput(vtkImage);
    vtkToItkFilter->Update();
    typename ITKImageType::Pointer itkImage = vtkToItkFilter->GetOutput();
    using ReaderType = itk::ImageSeriesReader<ITKImageType>;
    typename ReaderType::Pointer reader = ReaderType::New();
    itk::GDCMImageIO::Pointer gdcmIO = itk::GDCMImageIO::New();
    reader->SetImageIO(gdcmIO);
    itk::GDCMSeriesFileNames::Pointer nameGenerator = itk::GDCMSeriesFileNames::New();
    nameGenerator->SetUseSeriesDetails(true);
    nameGenerator->AddSeriesRestriction("0008|0021");
    nameGenerator->SetDirectory(reader2->GetDirectoryName());
    std::string seriesIdentifier = nameGenerator->GetSeriesUIDs().front();
    reader->SetFileNames(nameGenerator->GetFileNames(seriesIdentifier));
    reader->Update();
    // Flip YZ orientation
    using FlipFilterType = itk::FlipImageFilter<ITKImageType>;
    typename FlipFilterType::Pointer flipFilter = FlipFilterType::New();
    typename FlipFilterType::FlipAxesArrayType flipAxes;
    flipAxes[0] = false; flipAxes[1] = true; flipAxes[2] = true;
    flipFilter->SetFlipAxes(flipAxes);
    flipFilter->SetInput(itkImage);
    flipFilter->Update();
    // Write as DICOM
    using WriterType = itk::ImageSeriesWriter<ITKImageType, itk::Image<TPixel, 2>>;
    typename WriterType::Pointer writer = WriterType::New();
    writer->SetInput(flipFilter->GetOutput());
    writer->SetImageIO(gdcmIO);
    itk::NumericSeriesFileNames::Pointer outputNames = itk::NumericSeriesFileNames::New();
    outputNames->SetSeriesFormat(outputPath + "image%03d.dcm");
    outputNames->SetStartIndex(0);
    outputNames->SetEndIndex(itkImage->GetLargestPossibleRegion().GetSize()[2] - 1);
    outputNames->SetIncrementIndex(1);
    writer->SetFileNames(outputNames->GetFileNames());
    auto metaArray = new std::vector<itk::MetaDataDictionary*>();
    for (unsigned int i = 0; i < itkImage->GetLargestPossibleRegion().GetSize()[2]; ++i) {
        auto* dict = new itk::MetaDataDictionary(*(reader->GetMetaDataDictionaryArray()->at(i)));
        metaArray->push_back(dict);
    }
    writer->SetMetaDataDictionaryArray(metaArray);
    writer->Update();
}


bool DispatchITKWriterByScalarType(vtkImageData* image, vtkDICOMImageReader* ctReader, const std::string& outputPath)
{
    int scalarType = image->GetScalarType();
    switch (scalarType)
    {
    case VTK_CHAR: ConvertAndWriteITK<char>(image, ctReader, outputPath); return true;
    case VTK_UNSIGNED_CHAR: ConvertAndWriteITK<unsigned char>(image, ctReader, outputPath); return true;
    case VTK_SHORT: ConvertAndWriteITK<short>(image, ctReader, outputPath); return true;
    case VTK_UNSIGNED_SHORT: ConvertAndWriteITK<unsigned short>(image, ctReader, outputPath); return true;
    case VTK_INT: ConvertAndWriteITK<int>(image, ctReader, outputPath); return true;
    case VTK_UNSIGNED_INT: ConvertAndWriteITK<unsigned int>(image, ctReader, outputPath); return true;
    case VTK_LONG: ConvertAndWriteITK<long>(image, ctReader, outputPath); return true;
    case VTK_UNSIGNED_LONG: ConvertAndWriteITK<unsigned long>(image, ctReader, outputPath); return true;
    case VTK_FLOAT: ConvertAndWriteITK<float>(image, ctReader, outputPath); return true;
    case VTK_DOUBLE: ConvertAndWriteITK<double>(image, ctReader, outputPath); return true;
    default:
        qDebug() << "Unsupported scalar type for ITK export:" << scalarType;
        return false;
    }
}
QString ImageSelectionInterface::writeDcmMultMask(const QString &qstrDcmMask, const QString& bonename)
{
    qDebug() << "writeDcmMultMask: input mask path" << qstrDcmMask << "Bone:" << bonename;
    QString qstrBone = bonename;
    QString m_qstrDcmOriginal = m_qstrBrowsedPath; // CT path
    QString m_qstrDcmMask = qstrDcmMask; // mask path
    // Read Mask
    auto dcmMaskReader = vtkSmartPointer<vtkDICOMImageReader>::New();
    dcmMaskReader->SetDirectoryName(m_qstrDcmMask.toUtf8().constData());
    dcmMaskReader->Update();
    // Read CT
    auto reader2 = vtkSmartPointer<vtkDICOMImageReader>::New();
    reader2->SetDirectoryName(m_qstrDcmOriginal.toUtf8().constData());
    reader2->Update();
    int scalarType = reader2->GetOutput()->GetScalarType();
    qDebug() << "CT scalar type:" << reader2->GetOutput()->GetScalarTypeAsString();
    // Threshold mask to binary (keep only highest intensity as bone)
    double maskRange[2];
    dcmMaskReader->GetOutput()->GetScalarRange(maskRange);
    auto thresholdMask = vtkSmartPointer<vtkImageThreshold>::New();
    thresholdMask->SetInputConnection(dcmMaskReader->GetOutputPort());
    thresholdMask->ThresholdBetween(maskRange[1], maskRange[1]);
    thresholdMask->SetInValue(1);
    thresholdMask->SetOutValue(0);
    thresholdMask->SetOutputScalarTypeToShort();
    thresholdMask->Update();
    // Multiply CT × Mask to isolate bone region
    auto maskedCT = vtkSmartPointer<vtkImageMathematics>::New();
    maskedCT->SetOperationToMultiply();
    maskedCT->SetInput1Data(reader2->GetOutput());
    maskedCT->SetInput2Data(thresholdMask->GetOutput());
    maskedCT->Update();
    // Set background (non-bone areas) to -1024
    double ctRange[2];
    reader2->GetOutput()->GetScalarRange(ctRange);
    double minCT = ctRange[0]; // usually -1024
    auto setBackground = vtkSmartPointer<vtkImageThreshold>::New();
    setBackground->SetInputConnection(maskedCT->GetOutputPort());
    setBackground->ThresholdBetween(0, 0); // Background only
    setBackground->SetInValue(minCT);
    setBackground->SetOutValue(0);
    setBackground->SetOutputScalarTypeToShort();
    setBackground->Update();
    // Add bone and background back
    auto finalImage = vtkSmartPointer<vtkImageMathematics>::New();
    finalImage->SetOperationToAdd();
    finalImage->SetInput1Data(maskedCT->GetOutput());
    finalImage->SetInput2Data(setBackground->GetOutput());
    finalImage->Update();
    // Determine output path
    std::string outputPath;
    if (qstrBone.compare("Femur", Qt::CaseInsensitive) == 0) {
        outputPath = QDir::currentPath().toStdString() + "/ManualSegmentation/Femur_Mult/";
    } else if (qstrBone.compare("Tibia", Qt::CaseInsensitive) == 0) {
        outputPath = QDir::currentPath().toStdString() + "/ManualSegmentation/Tibia_Mult/";
    } else {
        qDebug() << "Unknown bone name: " << qstrBone;
        return "";
    }
    // Ensure output directory exists
    QDir outDir(QString::fromStdString(outputPath));
    if (!outDir.exists()) outDir.mkpath(".");
    // Dynamically dispatch to templated ITK writer
    if (!DispatchITKWriterByScalarType(finalImage->GetOutput(), reader2, outputPath)) {
        qDebug() << "Failed to write due to unsupported scalar type!";
        return "";
    }
    QString m_qstrDcmMultMask = QString::fromStdString(outputPath);
    qDebug() << "Mask Multiplied written to" << m_qstrDcmMultMask;
    return m_qstrDcmMultMask;
}


void ImageSelectionInterface::showsegui()
{
    qDebug() << "showsegui";

            //m_objManualSeg->m_objManualUI->manualOutput->setEnabled(false);
    // Close and delete the dialog if it exists
//    if (m_initDialog) {
//        m_initDialog->close();
//        m_initDialog->deleteLater();
//        m_initDialog = nullptr;
//    }
    m_objManualSeg->show();

    m_objImageSelection->m_qpbManual->setEnabled(true);
    m_objImageSelection->m_qpbManual->setCheckable(true);
    m_objImageSelection->m_qpbManual->setVisible(true);

}

void ImageSelectionInterface::setSegmentedPath(const QString &qstrDcmFull, const QString &qstrDcmFemur, const QString qstrDcmTibia, const QString m_qsselknee)
{
    m_qstrFull =    qstrDcmFull;
    m_qstrSelknee = m_qsselknee;
    qDebug() << "setSegmentedPath"<<m_qstrFull<<m_qstrSelknee;
}

void ImageSelectionInterface::getSegFemur(QString qstrSegFemur)
{
    m_qstrSegFemur = qstrSegFemur;
    qDebug() << "getSegFemur"<<m_qstrSegFemur;
    blfem = true;
    checkBoolStatus();
}

void ImageSelectionInterface::getSegTibia(QString qstrSegTibia)
{
    m_qstrSegTibia = qstrSegTibia;
    qDebug() << "getSegTibia"<<m_qstrSegTibia;
    bltib = true;

    checkBoolStatus();
}

//void ImageSelectionInterface::checkBoolStatus()
//{
//    qDebug() << "checkBoolStatus";

//    if(blfem == true && bltib == true)
//    {
//        qDebug()<<"checkBoolStatus both true";
//        blfem = false; bltib = false;

//               // m_objManualSeg->m_objManualUI->manualOutput->setEnabled(true);
//        // m_objManualSeg->close();

//        emit signaltest();
//    }
//    else
//    {
//        qDebug()<<"checkBoolStatus condition not met";
//    }
//}



void ImageSelectionInterface::checkBoolStatus()
{
    qDebug() << "checkBoolStatus";

    //previous
    if(blfem == true && bltib == true)
    {
        qDebug()<<"checkBoolStatus both true";
        blfem = false; bltib = false;

        m_blManualout = true;
               // m_objManualSeg->m_objManualUI->manualOutput->setEnabled(true);
        // m_objManualSeg->close();

        //m_objManualSeg->m_objManualUI->manualOutput->setEnabled(true);

        emit signaltest();
    }
    else
    {
        qDebug()<<"checkBoolStatus condition not met";
    }

//    if (blfem && bltib)
//    {
//        qDebug() << "Both femur and tibia segmented.";
//        blfem = false; bltib = false;
//               // m_objManualSeg->m_objManualUI->manualOutput->setEnabled(true);
//        // m_objManualSeg->close();
//        emit signaltest();
//    }
//    else if (blfem)
//    {
//        qDebug() << "Only femur segmented.";
//        emit signalFemurSeg();
//    }
//    else if (bltib)
//    {
//        qDebug() << "Only tibia segmented.";
//        emit signalTibiaSeg();
//    }
//    else
//    {
//        qDebug() << "Neither segmented.";
//    }
}



void ImageSelectionInterface::slottest()
{
    qDebug() << "slottest"<<m_qstrSegFemur<<m_qstrSegTibia;

    m_qstrDcmFemManual = QDir::currentPath() + "/ManualSegmentation/Femur_Mask";
    m_qstrDcmTibManual = QDir::currentPath() + "/ManualSegmentation/Tibia_Mask";

    QString qstrfemMult = writeDcmMultMask(m_qstrDcmFemManual,"Femur");
    QString qstrtibMult = writeDcmMultMask(m_qstrDcmTibManual, "Tibia");
    qDebug() << "qstrMultMaskFemur"<<qstrfemMult<<"qstrMultMaskTibia"<<qstrtibMult;

    m_qstrDcmFemManual_Mult = qstrfemMult;
    m_qstrDcmTibManual_Mult = qstrtibMult;
    qDebug() << "m_qstrDcmFemManual_Mult"<<m_qstrDcmFemManual_Mult<<"m_qstrDcmTibManual_Mult"<<m_qstrDcmTibManual_Mult;

}

void ImageSelectionInterface::slotclose()
{
    qDebug() << "slotclose";

    // Close and delete the dialog if it exists
    if (m_loadDialog) {
        m_loadDialog->close();
        m_loadDialog->deleteLater();
        m_loadDialog = nullptr;
    }
}
