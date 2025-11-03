#include "computehuvalue.h"

ComputeHUValue::ComputeHUValue(QObject *parent) : QObject(parent)
{

}


bool ComputeHUValue::loadDicomSeries(const QString& qstrDcmPath)
{
    m_dicomDirPath = qstrDcmPath;
      qDebug() << "m_dicomDirPath in loadDicomSeries"<<m_dicomDirPath;

    vtkSmartPointer<vtkDICOMImageReader> reader = vtkSmartPointer<vtkDICOMImageReader>::New();
    reader->SetDirectoryName(m_dicomDirPath.toStdString().c_str());
    reader->Update();

    m_imageData = reader->GetOutput();
    if (!m_imageData)
    {
        qWarning() << "Failed to load DICOM series.";
        return false;
    }

    m_dims[0] = m_imageData->GetDimensions()[0];
    m_dims[1] = m_imageData->GetDimensions()[1];
    m_dims[2] = m_imageData->GetDimensions()[2];

    qDebug() << "Loaded DICOM series with dimensions:"
             << m_dims[0] << m_dims[1] << m_dims[2];

    QDir dir(m_dicomDirPath);
    QStringList files = dir.entryList(QDir::Files);
    if (files.empty())
    {
        qWarning() << "No DICOM files found in directory.";
        return false;
    }

    m_dicomFilePath = m_dicomDirPath + "/" + files[0]; // First file path
    if (!readDicomTags())
    {
        qWarning() << "Failed to read DICOM tags.";
        return false;
    }

    return true;
}

bool ComputeHUValue::readDicomTags()
{
    typedef itk::ImageIOBase ImageIOType;
    itk::GDCMImageIO::Pointer gdcmIO = itk::GDCMImageIO::New();

    if (!gdcmIO->CanReadFile(m_dicomFilePath.toStdString().c_str()))
    {
        qWarning() << "ITK cannot read DICOM file.";
        return false;
    }

    gdcmIO->SetFileName(m_dicomFilePath.toStdString().c_str());
    gdcmIO->ReadImageInformation();

    std::string slopeStr;
    if (gdcmIO->GetValueFromTag("0028|1053", slopeStr))
    {
        m_rescaleSlope = std::stod(slopeStr);
        qDebug() << "Rescale Slope:" << m_rescaleSlope;
    }
    else
    {
        qWarning() << "Failed to read Rescale Slope. Defaulting to 1.0";
        m_rescaleSlope = 1.0;
    }

    std::string interceptStr;
    if (gdcmIO->GetValueFromTag("0028|1052", interceptStr))
    {
        m_rescaleIntercept = std::stod(interceptStr);
        qDebug() << "Rescale Intercept:" << m_rescaleIntercept;
    }
    else
    {
        qWarning() << "Failed to read Rescale Intercept. Defaulting to 0.0";
        m_rescaleIntercept = 0.0;
    }

    return true;
}

void ComputeHUValue::computeHUValues()
{
    if (!m_imageData)
    {
        qWarning() << "No image data available.";
        return;
    }

    int width = m_dims[0];
    int height = m_dims[1];
    int depth = m_dims[2];

    m_HUValues3D.resize(width * height * depth);

    for (int z = 0; z < depth; ++z)
    {
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                short* pixel = static_cast<short*>(m_imageData->GetScalarPointer(x, y, z));
                double huValue = (m_rescaleSlope * (*pixel)) + m_rescaleIntercept;

                int idx = z * width * height + y * width + x;
                m_HUValues3D[idx] = huValue;
            }
        }
    }

    qDebug() << "Computed HU values for entire DICOM series.";

    renderBoneSurface(200, 3000);            // Bone HU range (700 - 3000)
}

void ComputeHUValue::renderBoneSurface(double lowerBound, double upperBound)
{
    if (!m_imageData)
    {
        qWarning() << "No image data available.";
        return;
    }

    if (m_HUValues3D.empty())
    {
        qWarning() << "HU values array is empty. Please compute HU values first.";
        return;
    }

    // Calculate average HU in range
    double sum = 0.0;
    int count = 0;
    double maxHU = std::numeric_limits<double>::lowest(); // Initialize to smallest possible value
    double minHU = std::numeric_limits<double>::max();    // Initialize to largest possible value

    for (double huValue : m_HUValues3D)
    {
        if (huValue >= lowerBound && huValue <= upperBound)
        {
            sum += huValue;
            ++count;

            if (huValue > maxHU)
            {
                maxHU = huValue;
            }
            if (huValue < minHU)
            {
                 minHU = huValue;
            }

        }

    }

    qDebug() << "Maximum HU in range:" << maxHU;
    qDebug() << "Minimum HU in range:" << minHU;
    //qDebug() << "Sum and count:" << sum<<count;

    if (count == 0)
    {
        qDebug() << "No HU values found in the range" << lowerBound << "to" << upperBound << ".";
        return;
    }

    double averageHU = sum / count;
    qDebug() << "average HU :" << averageHU;


    //store to a public variavble
    m_iContourValue = averageHU;
    m_iContourNo = 0; //temp value

    emit signalHUValueFromTags(m_iContourNo,m_iContourValue);


    // Create Marching Cubes to extract the surface at averageHU
//    vtkSmartPointer<vtkMarchingCubes> marchingCubes = vtkSmartPointer<vtkMarchingCubes>::New();
//    marchingCubes->SetInputData(m_imageData);
//    marchingCubes->ComputeNormalsOn();
//    marchingCubes->SetValue(0, averageHU);
//   // marchingCubes->SetValue(0, 300);
//    marchingCubes->Update();

//    // Create mapper
//    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper->SetInputConnection(marchingCubes->GetOutputPort());
//    mapper->ScalarVisibilityOff();

//    // Create actor
//    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
//    actor->SetMapper(mapper);
//    actor->GetProperty()->SetColor(1.0, 0.85, 0.8); // Light bone-like color

//    // Create renderer and render window
//    vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
//    renderer->AddActor(actor);
//    renderer->SetBackground(0.1, 0.1, 0.1); // Dark background

//    vtkSmartPointer<vtkRenderWindow> renderWindow = vtkSmartPointer<vtkRenderWindow>::New();
//    renderWindow->AddRenderer(renderer);
//    renderWindow->SetSize(800, 600);

//    // Interactor
//    vtkSmartPointer<vtkRenderWindowInteractor> interactor = vtkSmartPointer<vtkRenderWindowInteractor>::New();
//    interactor->SetRenderWindow(renderWindow);

    // Start rendering
//    renderWindow->Render();
    //    interactor->Start();
}

double ComputeHUValue::setHUValueFromTags()
{
    qDebug() << "getHUValueFromTags:" << m_iContourValue;
    return m_iContourValue;
}
