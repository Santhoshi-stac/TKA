#include "segclassaxialview.h"
#include "vtkAlgorithmOutput.h"
#include "vtkImageReslice.h"
#include "vtkMatrix4x4.h"


#include <vtkLookupTable.h>
#include <vtkImageMapToColors.h>
#include <vtkImageMapToWindowLevelColors.h>
#include <vtkImageAppendComponents.h>
#include <vtkImageBlend.h>
#include <vtkImageActor.h>
#include <vtkImageMapper3D.h>
#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QEvent>
#include <QMouseEvent>
#include <vtkImageExtractComponents.h>
#include <vtkImageThreshold.h>
#include <vtkImageLogic.h>

SegClassAxialView::SegClassAxialView(QWidget *parent) : QWidget(parent)
{
    m_ResliceImageViewerAxial->SetRenderWindow(m_RenderWindowAxial);
    this->m_VTKWidgetAxial->GetRenderWindow()->SetInteractor(m_InteractionAxial);

    //Axial
    this->m_VTKWidgetAxial->SetRenderWindow(m_ResliceImageViewerAxial->GetRenderWindow());
    m_ResliceImageViewerAxial->SetupInteractor(this->m_VTKWidgetAxial->GetRenderWindow()->GetInteractor());
}

void SegClassAxialView::updateSlicePosition(double position, int axis)
{
    qDebug() << "updateSlicePosition called: position=" << position << " axis=" << axis;
    
    if (!m_ResliceImageViewerAxial) return;

    // Get the image and its properties
    vtkImageData* image = m_ResliceImageViewerAxial->GetInput();
    if (!image) return;
    double spacing[3], origin[3];
    image->GetSpacing(spacing);
    image->GetOrigin(origin);
    int extent[6];
    image->GetExtent(extent);

    // Calculate the slice index for the given axis
    int sliceIndex = 0;
    if (axis == 0) // X (sagittal)
    {
        sliceIndex = static_cast<int>((position - origin[0]) / spacing[0] + 0.5);
        sliceIndex = std::max(extent[0], std::min(extent[1], sliceIndex));     // Clamp to valid range
         qDebug() << "sliceIndex 0";
    }
    else if (axis == 1) // Y (coronal)
    {
        sliceIndex = static_cast<int>((position - origin[1]) / spacing[1] + 0.5);
        sliceIndex = std::max(extent[2], std::min(extent[3], sliceIndex));
        qDebug() << "sliceIndex 1";

    }
    else if (axis == 2) // Z (axial)
    {

        sliceIndex = static_cast<int>((position - origin[2]) / spacing[2] + 0.5);
        sliceIndex = std::max(extent[4], std::min(extent[5], sliceIndex));
        qDebug() << "sliceIndex 2";

    }



    // Set the slice using the viewer's API
    //m_ResliceImageViewerAxial->SetSlice(sliceIndex);

    //---------------- testing
    double center[3];
    center[0] = origin[0] + sliceIndex * spacing[0];
    center[1] = origin[1] + sliceIndex * spacing[1];
    center[2] = origin[2] + sliceIndex * spacing[2];
    m_ResliceImageViewerAxial->GetResliceCursor()->SetCenter(center);



    m_ResliceImageViewerAxial->Render();

   // m_InteractionAxial->Initialize();

}

//void SegClassAxialView::axialView(vtkDICOMImageReader *reader)
//{


//    qDebug()<<" axial 1";
//    m_ReaderAxial = vtkSmartPointer<vtkDICOMImageReader>::New();
//    m_ReaderAxial = reader;
//    m_ReaderAxial->Update();
//    qDebug()<<" axial 2";
//    //m_ResliceImageViewerAxial->SetInputData(nullptr);
//    //m_ResliceImageViewerAxial->Render();

//    m_ResliceImageViewerAxial->GetResliceCursorWidget()->SetEnabled(0);

//    vtkImageData* image = reader->GetOutput();
//    int* dims = image->GetDimensions();
//    qDebug()<<dims[0]<<dims[1]<<dims[2];
//    m_ResliceImageViewerAxial->SetInputData(reader->GetOutput());


//    qDebug()<<" axial 3";
//    vtkResliceCursorLineRepresentation* rep = vtkResliceCursorLineRepresentation::SafeDownCast(
//                m_ResliceImageViewerAxial->GetResliceCursorWidget()->GetRepresentation());

//    m_ResliceImageViewerAxial->SetResliceCursor(m_ResliceImageViewerAxial->GetResliceCursor());

//    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(2); // 2 = Z axis

//    m_ResliceImageViewerAxial->SetSliceOrientationToXY();
//    m_ResliceImageViewerAxial->SetResliceModeToOblique();

//    m_ResliceImageViewerAxial->SetSlice(250);

//    m_ResliceImageViewerAxial->SetColorWindow(255);   // Contrast
//    m_ResliceImageViewerAxial->SetColorLevel(127.5);  // Brightness
//    m_ResliceImageViewerAxial->SetLookupTable(nullptr); // Default grayscale

//    m_ResliceImageViewerAxial->GetResliceCursorWidget()->SetEnabled(1);
//    m_ResliceImageViewerAxial->GetResliceCursor()->SetHoleWidthInPixels(100000);


//    m_ResliceImageViewerAxial->Render();

//    m_VTKWidgetAxial->installEventFilter(this);

//    m_ResliceImageViewerAxial->GetRenderer()->ResetCamera();
//    m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->Zoom(1.2);
//    m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->ParallelProjectionOn();

//    m_InteractionAxial->Initialize();
//    qDebug()<<"out axial";
//}

void SegClassAxialView::axialView(vtkDICOMImageReader *reader)
{
//QString qstrReader = reader->

    qDebug()<<" axial 1";
    m_ReaderAxial = vtkSmartPointer<vtkDICOMImageReader>::New();
    m_ReaderAxial = reader;
    m_ReaderAxial->Update();
    qDebug()<<" axial 2";
    //m_ResliceImageViewerAxial->SetInputData(nullptr);
    //m_ResliceImageViewerAxial->Render();

    m_ResliceImageViewerAxial->GetResliceCursorWidget()->SetEnabled(0);

    vtkImageData* image = reader->GetOutput();
    int* dims = image->GetDimensions();
    qDebug()<<dims[0]<<dims[1]<<dims[2];
    m_ResliceImageViewerAxial->SetInputData(reader->GetOutput());


    qDebug()<<" axial 3";
    vtkResliceCursorLineRepresentation* rep = vtkResliceCursorLineRepresentation::SafeDownCast(
                m_ResliceImageViewerAxial->GetResliceCursorWidget()->GetRepresentation());

    m_ResliceImageViewerAxial->SetResliceCursor(m_ResliceImageViewerAxial->GetResliceCursor());
    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(2); // 2 = Z axis
    m_ResliceImageViewerAxial->SetSliceOrientationToXY();
    m_ResliceImageViewerAxial->SetResliceModeToOblique();

    m_ResliceImageViewerAxial->SetSlice(250);
    m_ResliceImageViewerAxial->SetColorWindow(255);   // Contrast
    m_ResliceImageViewerAxial->SetColorLevel(127.5);  // Brightness
    m_ResliceImageViewerAxial->SetLookupTable(nullptr); // Default grayscale

    m_ResliceImageViewerAxial->GetResliceCursorWidget()->SetEnabled(1);
    m_ResliceImageViewerAxial->GetResliceCursor()->SetHoleWidthInPixels(100000);


    m_ResliceImageViewerAxial->Render();

    m_VTKWidgetAxial->installEventFilter(this);

    m_ResliceImageViewerAxial->GetRenderer()->ResetCamera();
//    m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->Zoom(1.2);
//    m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->ParallelProjectionOn();


    //    //------------ setting zoom ------------------//
        vtkImageData* image2 = m_ResliceImageViewerAxial->GetInput();
        if (!image2) {
            qDebug() << "No image data!";
            return;
        }

        int extent[6];
        image2->GetExtent(extent);
        double spacing[3];
        image2->GetSpacing(spacing);
        qDebug() << "Image extent:" << extent[0] << extent[1] << extent[2] << extent[3] << extent[4] << extent[5];

        // Calculate the size of the anatomy/image in physical units
        double imageSizeX = (extent[1] - extent[0] + 1) * spacing[0]; // Width of the image
        double imageSizeY = (extent[3] - extent[2] + 1) * spacing[1]; // Height of the image

        // Get the size of the viewport (physical size)
        int* windowSize = m_ResliceImageViewerAxial->GetRenderWindow()->GetSize();
        double viewportSizeX = windowSize[0]; // Width of the viewport
        double viewportSizeY = windowSize[1]; // Height of the viewport

        // Compute the aspect ratios
        double imageAspectRatio = imageSizeX / imageSizeY;
        double viewportAspectRatio = viewportSizeX / viewportSizeY;

        // Define the zoom ratio (80%)
        double zoomFactor = 0.8;


        // Calculate the target parallel scale for consistent zooming
        double parallelScale = 0.0;
        if (imageAspectRatio > viewportAspectRatio) {
            // Image is wider than the viewport, scale based on width
            parallelScale = (imageSizeX / 2.0) / viewportAspectRatio;
        } else {
            // Image is taller than the viewport, scale based on height
            parallelScale = imageSizeY / 2.0;
        }

        // Apply the zoom factor
        parallelScale *= zoomFactor;

        // Set the parallel scale to the camera
        m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->SetParallelScale(parallelScale);

        m_ResliceImageViewerAxial->Render();

    m_InteractionAxial->Initialize();
    qDebug()<<"out axial";
}

vtkImageData* SegClassAxialView::getPaintedImage() const
{
    return m_ResliceImageViewerAxial->GetInput();
}

bool SegClassAxialView::eventFilter(QObject* obj, QEvent* event)
{
    if (obj != m_VTKWidgetAxial)
        return QWidget::eventFilter(obj, event);

    QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
    int flipY = m_VTKWidgetAxial->height() - mouseEvent->pos().y();
    int x = mouseEvent->pos().x();
    int y = flipY;

    switch (event->type())
    {
    case QEvent::MouseButtonPress:
        if (mouseEvent->button() == Qt::LeftButton)
        {
            m_IsDrawing = true;
            HandleDrawAt(x, y);
            return true;
        }
        else if (mouseEvent->button() == Qt::RightButton)
        {
            m_IsErasing = true;
            HandleEraseAt(x, y);
            return true;
        }
        break;

    case QEvent::MouseMove:
        if (m_IsDrawing && (mouseEvent->buttons() & Qt::LeftButton))
        {
            HandleDrawAt(x, y);
            //emit imageReady();
            return true;
        }
        else if (m_IsErasing && (mouseEvent->buttons() & Qt::RightButton))
        {
            HandleEraseAt(x, y);
            return true;
        }
        m_ResliceImageViewerAxial->GetRenderWindow()->Render();
        break;

    case QEvent::MouseButtonRelease:
        if (mouseEvent->button() == Qt::LeftButton)
        {
            emit paintedorremoved();
            //emit imageReady();
            m_IsDrawing = false;
            return true;

        }
        else if (mouseEvent->button() == Qt::RightButton)
        {
            emit paintedorremoved();
            m_IsErasing = false;
            // emit imageReady();
            return true;

        }
        break;

    case QEvent::MouseButtonDblClick:
        if (mouseEvent->button() == Qt::LeftButton)
        {

            qDebug() << "Double-click detected at:" << x << y;
            return true;
        }
        break;

    default:
        break;
    }

    return QWidget::eventFilter(obj, event);
}

void SegClassAxialView::HandleDrawAt(int x, int y)
{
    qDebug() << "HandleDrawAt at" << x << y;

    auto* renderer = m_ResliceImageViewerAxial->GetRenderer();
    auto* image = m_ResliceImageViewerAxial->GetInput();
    if (!image) return;


    image->GetSpacing(spacing);
    image->GetOrigin(origin);

    // Use vtkCellPicker to get world coords under mouse
    vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
    picker->SetTolerance(0.005);
    picker->Pick(x, y, 0, renderer);

    double pickedWorld[3];
    picker->GetPickPosition(pickedWorld);

    double worldCoords[3] = {
        pickedWorld[0],
        pickedWorld[1],
        pickedWorld[2]
    };

    qDebug() << "[DEBUG] Picked world:" << worldCoords[0] << worldCoords[1] << worldCoords[2];
    PaintOnImageAtPosition(worldCoords);
}

void SegClassAxialView::PaintOnImageAtPosition(double worldCoords[3])
{
    //image1 = vtkSmartPointer<vtkImageData>::New();
    auto* image1 = m_ResliceImageViewerAxial->GetInput();
    if (!image1) return;

    //    double spacing[3], origin[3];
    //    image1->GetSpacing(spacing);
    //    image1->GetOrigin(origin);
    int extent[6];
    image1->GetExtent(extent);

    int displayedSlice = static_cast<int>((worldCoords[2] - origin[2]) / spacing[2] + 0.5);

    int viewerSlice = m_ResliceImageViewerAxial->GetSlice();
    qDebug() << "Viewer axial slice:" << viewerSlice << "Paint target slice:" << displayedSlice;

    double slicePositionWorld[3];
    m_ResliceImageViewerAxial->GetResliceCursor()->GetCenter(slicePositionWorld);
    qDebug() <<"centre"<<slicePositionWorld[0]<<slicePositionWorld[1]<<slicePositionWorld[2];

    //    qDebug()<<"viewerSlice"<<viewerSlice;
    int iY = static_cast<int>((worldCoords[1] - origin[1]) / spacing[1] + 0.5);
    int iX = static_cast<int>((worldCoords[0] - origin[0]) / spacing[0] + 0.5);
    int iZ= static_cast<int>((slicePositionWorld[2] - origin[2]) / spacing[2] + 0.5);//displayedSlice;

    iX = std::max(extent[0], std::min(extent[1], iX));
    iY = std::max(extent[2], std::min(extent[3], iY));
    iZ = std::max(extent[4], std::min(extent[5], iZ));

    qDebug() << "[DEBUG] Picked world:" << worldCoords[0] << worldCoords[1] << worldCoords[2];
    qDebug() << "[DEBUG] Voxel (iX, iY):" << iX << iY;

    int comps = image1->GetNumberOfScalarComponents();
    //  const int R = 2;
    qDebug() << "const int R-----------------------------------------" <<R;
    std::vector<VoxelChangeAxial> stroke;

    for (int dy = -R; dy <= R; ++dy)
    {
        for (int dx = -R; dx <= R; ++dx)
        {
            if (dx * dx + dy * dy > R * R) continue;

            int x = iX + dx;
            int y = iY + dy;

            if (x < extent[0] || x > extent[1] || y < extent[2] || y > extent[3]) continue;

            unsigned char* pixel = static_cast<unsigned char*>(image1->GetScalarPointer(x, y, iZ));
            if (!pixel) continue;
            VoxelChangeAxial vc;
            vc.x = x; vc.y = y; vc.z = iZ;
            vc.previousValue.assign(pixel, pixel + comps);
            stroke.push_back(vc);


            pixel[0] = 255; // R
            if (comps > 1) pixel[1] = 0;   // G
            if (comps > 2) pixel[2] = 0;   // B
        }
    }
    if (!stroke.empty())
        m_UndoStackAxial.push(stroke);

    image1->Modified();
    m_ResliceImageViewerAxial->GetRenderWindow()->Render();

    qDebug() << "[DEBUG] Paint voxel Z:" << iZ;
    qDebug() << "[PAINT] at voxel:" << iX << iY << iZ;
}

void SegClassAxialView::HandleEraseAt(int x, int y)
{
    auto* renderer = m_ResliceImageViewerAxial->GetRenderer();
    auto* image = m_ResliceImageViewerAxial->GetInput();
    if (!image) return;

    //    double spacing[3], origin[3];
    //    image->GetSpacing(spacing);
    //    image->GetOrigin(origin);

    vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
    picker->SetTolerance(0.005);
    picker->Pick(x, y, 0, renderer);

    double pickedWorld[3];
    picker->GetPickPosition(pickedWorld);

    double worldCoords[3] = {
        pickedWorld[0],
        pickedWorld[1],
        pickedWorld[2]
    };

    qDebug() << "[ERASE] Picked world:" << worldCoords[0] << worldCoords[1] << worldCoords[2];
    EraseOnImageAtPosition(worldCoords);
}


void SegClassAxialView::EraseOnImageAtPosition(double worldCoords[3])
{
    vtkImageData* image = m_ResliceImageViewerAxial->GetInput();
    if (!image) return;

    double spacing[3], origin[3];
    int extent[6];
    image->GetSpacing(spacing);
    image->GetOrigin(origin);
    image->GetExtent(extent);

    // Convert world coordinates (X, Y) to voxel indices
    int iX = static_cast<int>((worldCoords[0] - origin[0]) / spacing[0] + 0.5);
    int iY = static_cast<int>((worldCoords[1] - origin[1]) / spacing[1] + 0.5);

    // Get the Z position of the current axial slice
    double slicePositionWorld[3];
    m_ResliceImageViewerAxial->GetResliceCursor()->GetCenter(slicePositionWorld);
    int iZ = static_cast<int>((slicePositionWorld[2] - origin[2]) / spacing[2] + 0.5);

    // Clamp to image extent
    iX = std::max(extent[0], std::min(extent[1], iX));
    iY = std::max(extent[2], std::min(extent[3], iY));
    iZ = std::max(extent[4], std::min(extent[5], iZ));

    const int comps = image->GetNumberOfScalarComponents();
    std::vector<VoxelChangeAxial> stroke;




    int totalZSlices = extent[3] - extent[2] + 1;
    int rangeZ = totalZSlices / 2; // or adjust factor as needed (e.g. /4)

    const int tolerance = 20; // Color match tolerance

    // Step 0: Get reference color from the clicked slice
    bool hasReferenceColor = false;
    std::vector<unsigned char> referenceColor(comps, 0);

    for (int dy = -R; dy <= R && !hasReferenceColor; ++dy) {
        for (int dx = -R; dx <= R && !hasReferenceColor; ++dx) {
            if (dx * dx + dy * dy > R * R) continue;

            int x = iX + dx;
            int y = iY + dy;
            if (x < extent[0] || x > extent[1] || y < extent[2] || y > extent[3]) continue;

            unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(x, y, iZ));
            if (pixel && pixel[0] != 0) {
                referenceColor.assign(pixel, pixel + comps);
                hasReferenceColor = true;
            }
        }
    }

    if (!hasReferenceColor) return;

    // Loop over Z slices in range
    for (int dz = -rangeZ; dz <= rangeZ; ++dz)
    {
        int z = iZ + dz;
        if (z < extent[4] || z > extent[5]) continue;

        bool similarRegion = false;
        for (int dy = -R; dy <= R && !similarRegion; ++dy)
        {
            for (int dx = -R; dx <= R && !similarRegion; ++dx)
            {
                if (dx * dx + dy * dy > R * R) continue;

                int x = iX + dx;
                int y = iY + dy;
                if (x < extent[0] || x > extent[1] || y < extent[2] || y > extent[3]) continue;

                unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(x, y, z));
                if (!pixel) continue;

                bool match = true;
                for (int c = 0; c < comps; ++c)
                {
                    if (std::abs(pixel[c] - referenceColor[c]) > tolerance)
                    {
                        match = false;
                        break;
                    }
                }

                if (match)
                    similarRegion = true;
            }
        }

        if (!similarRegion) continue;

        // Erase region — only matching pixels
        for (int dy = -R; dy <= R; ++dy)
        {
            for (int dx = -R; dx <= R; ++dx)
            {
                if (dx * dx + dy * dy > R * R) continue;

                int x = iX + dx;
                int y = iY + dy;
                if (x < extent[0] || x > extent[1] || y < extent[2] || y > extent[3]) continue;

                unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(x, y, z));
                if (!pixel) continue;

                // Only erase if pixel matches reference color
                bool eraseThisPixel = true;
                for (int c = 0; c < comps; ++c)
                {
                    if (std::abs(pixel[c] - referenceColor[c]) > tolerance)
                    {
                        eraseThisPixel = false;
                        break;
                    }
                }

                if (eraseThisPixel)
                {
                    VoxelChangeAxial vc;
                    vc.x = x; vc.y = y; vc.z = z;
                    vc.previousValue.assign(pixel, pixel + comps);
                    stroke.push_back(vc);




                    for (int c = 0; c < comps; ++c)
                        pixel[c] = 0;
                }
            }
        }
    }

    if (!stroke.empty())
        m_UndoStackAxial.push(stroke);




    image->Modified();
    m_ResliceImageViewerAxial->GetRenderWindow()->Render();
}

void SegClassAxialView::setaxialbrushsize(/*const*/ double r)
{
    R= r;
    qDebug() << "Brush size in axial"<<r;
}

void SegClassAxialView::onSave()
{
    qDebug() << "Save button clicked";

    //    vtkImageData* mask3D = m_segmentedMask;
    //    if (!mask3D)
    //    {
    //        qDebug() << "Segmentation mask is empty!";
    //        return;
    //    }
    QString basePath = QDir::currentPath();

    QString segMaskFolder = basePath+"/seg_mask_output";
    QDir outputDir(segMaskFolder);
    if (!outputDir.exists())
    {
        qDebug() << "Creating output directory:" << segMaskFolder;
        outputDir.mkpath(".");
    }

    QString fullVolumeFile = segMaskFolder + "/segmentation_volume.vti";
    qDebug() << "Saving 3D mask volume to:" << fullVolumeFile;

    vtkNew<vtkXMLImageDataWriter> writer;
    writer->SetFileName(fullVolumeFile.toStdString().c_str());
    writer->SetInputData(m_ReaderAxial->GetOutput());
    writer->Write();

    qDebug() << "Segmentation mask volume saved as a .vti file";

    // --- Run .bat file with dynamic paths ---
    QString batFile = basePath+"/run_seg_export.bat";
    QString originalDicomFolder = basePath+"/roi_147/ScalarVolume_147";
    QString pythonScript = basePath +"/savedicom.py";

    QStringList arguments;
    arguments << "/c"
              << batFile
              << fullVolumeFile
              << originalDicomFolder
              << pythonScript;

    qDebug() << "Launching external process to convert segmentation to DICOM:";
    qDebug() << "  Batch file: " << batFile;
    qDebug() << "  VTI file: " << fullVolumeFile;
    qDebug() << "  Original DICOM folder: " << originalDicomFolder;
    qDebug() << "  Python script: " << pythonScript;

    QProcess process;
    QString workingDirectory = QDir::currentPath();;
    process.setWorkingDirectory(workingDirectory);

    process.start("cmd.exe", arguments);
    if (!process.waitForStarted())
    {
        qDebug() << "Failed to start batch process!";
        return;
    }

    qDebug() << "Batch process started... waiting for it to finish.";

    if (!process.waitForFinished(-1))
    {
        qDebug() << "Batch process did not finish properly!";
        return;
    }

    QString output = process.readAllStandardOutput();
    QString errors = process.readAllStandardError();
    qDebug() << "Output:" << output;
    qDebug() << "Errors:" << errors;

    qDebug() << "Batch process finished.";
    qDebug() << "Segmentation conversion script launched successfully.";

}
void SegClassAxialView::UndoLastStroke()
{
    if (m_UndoStackAxial.empty()) return;

    auto* image = m_ResliceImageViewerAxial->GetInput();
    if (!image) return;

    const auto& lastStroke = m_UndoStackAxial.top();
    int comps = image->GetNumberOfScalarComponents();

    for (const auto& voxel : lastStroke)
    {
        unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(voxel.x, voxel.y, voxel.z));
        if (!pixel) continue;
        for (int i = 0; i < comps && i < voxel.previousValue.size(); ++i)
            pixel[i] = voxel.previousValue[i];
    }

    m_UndoStackAxial.pop();
    image->Modified();
    m_ResliceImageViewerAxial->GetRenderWindow()->Render();
}


