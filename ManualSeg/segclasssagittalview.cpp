#include "segclasssagittalview.h"
#include "vtkAlgorithmOutput.h"
#include "vtkImageActor.h"
#include "vtkImageMapper3D.h"
#include "vtkImageReslice.h"
#include "vtkMatrix4x4.h"
//#include "classsagittalview.h"
#include <vtkImageThreshold.h>
#include <vtkLookupTable.h>
#include <vtkImageMapToColors.h>
#include <vtkImageMapToWindowLevelColors.h>
#include <vtkImageBlend.h>
#include <QSlider>
#include <QLabel>
#include <QEvent>
#include <QMouseEvent>

SegClassSagittalView::SegClassSagittalView(QWidget *parent) : QWidget(parent)
{
   m_ResliceImageViewerSagittal->SetRenderWindow(m_RenderWindowSagittal);
    this->m_VTKWidgetSagittal->GetRenderWindow()->SetInteractor(m_InteractionSagittal);

    //Sagittal
    this->m_VTKWidgetSagittal->SetRenderWindow(m_ResliceImageViewerSagittal->GetRenderWindow());
    m_ResliceImageViewerSagittal->SetupInteractor(this->m_VTKWidgetSagittal->GetRenderWindow()->GetInteractor());
}

void SegClassSagittalView::updateSlicePosition(double position, int axis)
{
    if (!m_ResliceImageViewerSagittal) return;

    // Get the image and its properties
    vtkImageData* image = m_ResliceImageViewerSagittal->GetInput();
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
    }
    else if (axis == 1) // Y (coronal)
    {
        sliceIndex = static_cast<int>((position - origin[1]) / spacing[1] + 0.5);
        sliceIndex = std::max(extent[2], std::min(extent[3], sliceIndex));
    }
    else if (axis == 2) // Z (axial)
    {

        sliceIndex = static_cast<int>((position - origin[2]) / spacing[2] + 0.5);
        sliceIndex = std::max(extent[4], std::min(extent[5], sliceIndex));
    }


    // Set the slice using the viewer's API
    //m_ResliceImageViewerSagittal->SetSlice(sliceIndex);

    //---------------- testing
    double center[3];
    center[0] = origin[0] + sliceIndex * spacing[0];
    center[1] = origin[1] + sliceIndex * spacing[1];
    center[2] = origin[2] + sliceIndex * spacing[2];
    m_ResliceImageViewerSagittal->GetResliceCursor()->SetCenter(center);



    m_ResliceImageViewerSagittal->Render();
}

// With cross hair
//void SegClassSagittalView::sagittalView(vtkDICOMImageReader *reader)
//{
//    qDebug()<<"inside sag";
//    m_ResliceImageViewerSagittal->SetInputData(reader->GetOutput());

//    m_ResliceImageViewerSagittal->SetResliceCursor(m_ResliceImageViewerSagittal->GetResliceCursor());

//    vtkResliceCursorLineRepresentation* rep = vtkResliceCursorLineRepresentation::SafeDownCast(
//        m_ResliceImageViewerSagittal->GetResliceCursorWidget()->GetRepresentation());

//    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(0); // Sagittal (X axis)

//    m_ResliceImageViewerSagittal->SetSliceOrientationToYZ();
//    m_ResliceImageViewerSagittal->SetResliceModeToOblique();

//    m_ResliceImageViewerSagittal->SetColorWindow(255);
//    m_ResliceImageViewerSagittal->SetColorLevel(127.5);
//    m_ResliceImageViewerSagittal->SetLookupTable(nullptr);

//    m_ResliceImageViewerSagittal->GetResliceCursorWidget()->SetEnabled(1);
//    m_ResliceImageViewerSagittal->GetResliceCursor()->SetHoleWidthInPixels(100000);

//    m_ResliceImageViewerSagittal->Render();

//    m_VTKWidgetSagittal->installEventFilter(this);

//    m_ResliceImageViewerSagittal->GetRenderer()->ResetCamera();
//    m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->Zoom(1.2);
//    m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->ParallelProjectionOn();

//    m_InteractionSagittal->Initialize();
//}


void SegClassSagittalView::sagittalView(vtkDICOMImageReader *reader)
{
    qDebug()<<"inside sag";
    m_ResliceImageViewerSagittal->SetInputData(reader->GetOutput());

    m_ResliceImageViewerSagittal->SetResliceCursor(m_ResliceImageViewerSagittal->GetResliceCursor());

    vtkResliceCursorLineRepresentation* rep = vtkResliceCursorLineRepresentation::SafeDownCast(
        m_ResliceImageViewerSagittal->GetResliceCursorWidget()->GetRepresentation());

    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(0); // Sagittal (X axis)

    m_ResliceImageViewerSagittal->SetSliceOrientationToYZ();
    m_ResliceImageViewerSagittal->SetResliceModeToOblique();

    m_ResliceImageViewerSagittal->SetColorWindow(255);
    m_ResliceImageViewerSagittal->SetColorLevel(127.5);
    m_ResliceImageViewerSagittal->SetLookupTable(nullptr);

    m_ResliceImageViewerSagittal->GetResliceCursorWidget()->SetEnabled(1);
    m_ResliceImageViewerSagittal->GetResliceCursor()->SetHoleWidthInPixels(100000);

    m_ResliceImageViewerSagittal->Render();

    m_VTKWidgetSagittal->installEventFilter(this);

    m_ResliceImageViewerSagittal->GetRenderer()->ResetCamera();
//    m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->Zoom(1.2);
//    m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->ParallelProjectionOn();





    //------------ setting zoom ------------------//
    vtkImageData* image = m_ResliceImageViewerSagittal->GetInput();
    if (!image) {
        qDebug() << "No image data!";
        return;
    }

    int extent[6];
    image->GetExtent(extent);
    double spacing[3];
    image->GetSpacing(spacing);
    qDebug() << "Image extent:" << extent[0] << extent[1] << extent[2] << extent[3] << extent[4] << extent[5];

    // Calculate the size of the anatomy/image in physical units
    double imageSizeX = (extent[1] - extent[0] + 1) * spacing[0]; // Width of the image
    double imageSizeY = (extent[3] - extent[2] + 1) * spacing[1]; // Height of the image

    // Get the size of the viewport (physical size)
    int* windowSize = m_ResliceImageViewerSagittal->GetRenderWindow()->GetSize();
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
    m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->SetParallelScale(parallelScale);



    m_ResliceImageViewerSagittal->Render();




    m_InteractionSagittal->Initialize();
}



bool SegClassSagittalView::eventFilter(QObject* obj, QEvent* event)
{
    if (obj != m_VTKWidgetSagittal)
        return QWidget::eventFilter(obj, event);

    QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
    int flipY = m_VTKWidgetSagittal->height() - mouseEvent->pos().y();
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
                return true;
            }
            else if (m_IsErasing && (mouseEvent->buttons() & Qt::RightButton))
            {
                HandleEraseAt(x, y);
                return true;
            }

            m_ResliceImageViewerSagittal->GetRenderWindow()->Render();


            break;

        case QEvent::MouseButtonRelease:
            if (mouseEvent->button() == Qt::LeftButton)
            {
                                emit paintedorremoved();
                m_IsDrawing = false;
                return true;
            }
            else if (mouseEvent->button() == Qt::RightButton)
            {
                                emit paintedorremoved();
                m_IsErasing = false;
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
void SegClassSagittalView::HandleDrawAt(int x, int y)
{
    auto* renderer = m_ResliceImageViewerSagittal->GetRenderer();
    auto* image = m_ResliceImageViewerSagittal->GetInput();
    if (!image) return;

    vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
    picker->SetTolerance(0.005);
    picker->Pick(x, y, 0, renderer);

    double pickedWorld[3];
    picker->GetPickPosition(pickedWorld);
    PaintOnImageAtPosition(pickedWorld);
}

void SegClassSagittalView::PaintOnImageAtPosition(double worldCoords[3])
{
    vtkImageData* image = m_ResliceImageViewerSagittal->GetInput();
    if (!image) return;

    double spacing[3], origin[3];
    image->GetSpacing(spacing);
    image->GetOrigin(origin);
    int extent[6];
    image->GetExtent(extent);

    int displayedSlice = static_cast<int>((worldCoords[0] - origin[0]) / spacing[0] + 0.5);
//    int viewerSlice = m_ResliceImageViewerSagittal->GetSlice();

//    int iY = static_cast<int>((worldCoords[1] - origin[1]) / spacing[1] + 0.5);
//    int iZ = static_cast<int>((worldCoords[2] - origin[2]) / spacing[2] + 0.5);
//    int iX = displayedSlice;

    double slicePositionWorld[3];
     m_ResliceImageViewerSagittal->GetResliceCursor()->GetCenter(slicePositionWorld);
      qDebug() <<"centre"<<slicePositionWorld[0]<<slicePositionWorld[1]<<slicePositionWorld[2];

 //    qDebug()<<"viewerSlice"<<viewerSlice;
     int iY = static_cast<int>((worldCoords[1] - origin[1]) / spacing[1] + 0.5);
     int iZ = static_cast<int>((worldCoords[2] - origin[2]) / spacing[2] + 0.5);
     int iX = static_cast<int>((slicePositionWorld[0] - origin[0]) / spacing[0] + 0.5);//displayedSlice;



    iY = std::max(extent[2], std::min(extent[3], iY));
    iZ = std::max(extent[4], std::min(extent[5], iZ));
    iX = std::max(extent[0], std::min(extent[1], iX));

    int comps = image->GetNumberOfScalarComponents();
   // /*const*/ int R = 5;
     std::vector<VoxelChangesagittal> stroke;

    for (int dy = -R; dy <= R; ++dy)
    {
        for (int dz = -R; dz <= R; ++dz)
        {
            if (dy * dy + dz * dz > R * R) continue;

            int y = iY + dy;
            int z = iZ + dz;

            if (y < extent[2] || y > extent[3] || z < extent[4] || z > extent[5]) continue;

            unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(iX, y, z));
            if (!pixel) continue;
            VoxelChangesagittal vc;
            vc.x = iX; vc.y = y; vc.z = z;
            vc.previousValue.assign(pixel, pixel + comps);
            stroke.push_back(vc);

            pixel[0] = 255; //255
            if (comps > 1) pixel[1] = 0;
            if (comps > 2) pixel[2] = 0;
        }
    }
    if (!stroke.empty())
        m_UndoStacksagittal.push(stroke);

    image->Modified();
    m_ResliceImageViewerSagittal->GetRenderWindow()->Render();
}

void SegClassSagittalView::HandleEraseAt(int x, int y)
{
    auto* renderer = m_ResliceImageViewerSagittal->GetRenderer();
    auto* image = m_ResliceImageViewerSagittal->GetInput();
    if (!image) return;

    vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
    picker->SetTolerance(0.005);
    picker->Pick(x, y, 0, renderer);

    double pickedWorld[3];
    picker->GetPickPosition(pickedWorld);
    EraseOnImageAtPosition(pickedWorld);
}


void SegClassSagittalView::EraseOnImageAtPosition(double worldCoords[3])
{
    vtkImageData* image = m_ResliceImageViewerSagittal->GetInput();
    if (!image) return;

    double spacing[3], origin[3];
    int extent[6];
    image->GetSpacing(spacing);
    image->GetOrigin(origin);
    image->GetExtent(extent);

    int iY = static_cast<int>((worldCoords[1] - origin[1]) / spacing[1] + 0.5);
    int iZ = static_cast<int>((worldCoords[2] - origin[2]) / spacing[2] + 0.5);

    double slicePositionWorld[3];
    m_ResliceImageViewerSagittal->GetResliceCursor()->GetCenter(slicePositionWorld);
    int iX = static_cast<int>((slicePositionWorld[0] - origin[0]) / spacing[0] + 0.5);

    iX = std::max(extent[0], std::min(extent[1], iX));
    iY = std::max(extent[2], std::min(extent[3], iY));
    iZ = std::max(extent[4], std::min(extent[5], iZ));

    const int comps = image->GetNumberOfScalarComponents();
    std::vector<VoxelChangesagittal> stroke;

    int totalXSlices = extent[1] - extent[0] + 1;
    int rangeX = totalXSlices / 2;

    const int tolerance = 20;

    bool hasReferenceColor = false;
    std::vector<unsigned char> referenceColor(comps, 0);

    for (int dz = -R; dz <= R && !hasReferenceColor; ++dz) {
        for (int dy = -R; dy <= R && !hasReferenceColor; ++dy) {
            if (dy * dy + dz * dz > R * R) continue;

            int y = iY + dy;
            int z = iZ + dz;
            if (y < extent[2] || y > extent[3] || z < extent[4] || z > extent[5]) continue;

            unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(iX, y, z));
            if (pixel && pixel[0] != 0) {
                referenceColor.assign(pixel, pixel + comps);
                hasReferenceColor = true;
            }
        }
    }

    if (!hasReferenceColor) return;

    for (int dx = -rangeX; dx <= rangeX; ++dx)
    {
        int x = iX + dx;
        if (x < extent[0] || x > extent[1]) continue;

        bool similarRegion = false;
        for (int dz = -R; dz <= R && !similarRegion; ++dz)
        {
            for (int dy = -R; dy <= R && !similarRegion; ++dy)
            {
                if (dy * dy + dz * dz > R * R) continue;

                int y = iY + dy;
                int z = iZ + dz;
                if (y < extent[2] || y > extent[3] || z < extent[4] || z > extent[5]) continue;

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

        for (int dz = -R; dz <= R; ++dz)
        {
            for (int dy = -R; dy <= R; ++dy)
            {
                if (dy * dy + dz * dz > R * R) continue;

                int y = iY + dy;
                int z = iZ + dz;
                if (y < extent[2] || y > extent[3] || z < extent[4] || z > extent[5]) continue;

                unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(x, y, z));
                if (!pixel) continue;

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
                    VoxelChangesagittal vc;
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
        m_UndoStacksagittal.push(stroke);


    image->Modified();
    m_ResliceImageViewerSagittal->GetRenderWindow()->Render();
}
void SegClassSagittalView::setsagittalbrushsize(/*const*/ double r)
{
    R= r;
    qDebug() << "-------------------------------------------Spin radius" <<R;
}

// Original code without Blend
//void ClassSagittalView::sagittalView(vtkDICOMImageReader *reader){


//    //m_ResliceImageViewerSagittal = vtkSmartPointer<vtkResliceImageViewer>::New();
//    m_ResliceImageViewerSagittal->SetInputData(reader->GetOutput());


//    vtkResliceCursorLineRepresentation* rep = vtkResliceCursorLineRepresentation::SafeDownCast(
//                m_ResliceImageViewerSagittal->GetResliceCursorWidget()->GetRepresentation());

////    m_ResliceImageViewerSagittal->SetResliceCursor(m_objaxialView->m_ResliceImageViewerAxial->GetResliceCursor());

//    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(0);

////    m_ReaderSagittal->SetDirectoryName("C:/Users/HTG/Desktop/DigitalDentistry/Dicom_Images_Digital_Dentistry");
////    m_ReaderSagittal->Update();

//    //m_ResliceImageViewerSagittal->SetInputData(m_ReaderSagittal->GetOutput());
//    m_ResliceImageViewerSagittal->GetResliceCursor()->SetHoleWidthInPixels(20);
////    m_ResliceImageViewerSagittal->SetSliceOrientation(0);


//    m_ResliceImageViewerSagittal->SetSliceOrientationToYZ(); // Sagittal view
////    m_ResliceImageViewerSagittal->SetResliceModeToAxisAligned();

//    m_ResliceImageViewerSagittal->SetResliceModeToOblique();
////    m_ResliceImageViewerSagittal->SetSlice(250);
//    m_ResliceImageViewerSagittal->GetResliceCursorWidget()->SetEnabled(1);
//   // m_ResliceImageViewerSagittal->GetInteractor()->SetInteractorStyle(actorstyle);



//    m_ResliceImageViewerSagittal->GetRenderer()->ResetCamera();

//    m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->Zoom(1.2);
//    m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->Roll(-180);

//    m_ResliceImageViewerSagittal->Render();

//    m_InteractionSagittal->Initialize();


//    m_VTKWidgetSagittal->show();

//}




// Without cross hair
//void ClassSagittalView::sagittalView(vtkDICOMImageReader *reader)
//{
//    // Set the CT scan data to the viewer
//    m_ResliceImageViewerSagittal->SetInputData(reader->GetOutput());

//    // Segmentation reading
//    segReader->SetDirectoryName("C:\\Users\\HTG\\Documents\\suvarna1\\suvarna\\Blend\\Femur");
//    segReader->Update();

//    // Apply threshold to segmentation
//    auto thresholdFilter = vtkSmartPointer<vtkImageThreshold>::New();
//    thresholdFilter->SetInputConnection(segReader->GetOutputPort());
//    thresholdFilter->ThresholdByUpper(0.0);
//    thresholdFilter->SetInValue(1);
//    thresholdFilter->SetOutValue(0);
//    thresholdFilter->Update();

//    // Set up color mapping
//    auto segLUT = vtkSmartPointer<vtkLookupTable>::New();
//    segLUT->SetNumberOfTableValues(2);
//    segLUT->SetRange(0, 1);
//    segLUT->SetTableValue(0, 0.0, 0.0, 0.0, 0.0); // Transparent for 0
//    segLUT->SetTableValue(1, 1.0, 0.0, 0.0, 1.0); // Red for 1
//    segLUT->Build();

//    auto segColor = vtkSmartPointer<vtkImageMapToColors>::New();
//    segColor->SetLookupTable(segLUT);
//    segColor->SetOutputFormatToRGBA();
//    segColor->SetInputConnection(thresholdFilter->GetOutputPort());
//    segColor->Update();

//    auto ctToRGBA = vtkSmartPointer<vtkImageMapToWindowLevelColors>::New();
//    ctToRGBA->SetInputConnection(reader->GetOutputPort());
//    ctToRGBA->SetOutputFormatToRGBA();
//    ctToRGBA->Update();

//    auto imageBlend = vtkSmartPointer<vtkImageBlend>::New();
//    imageBlend->AddInputConnection(ctToRGBA->GetOutputPort());
//    imageBlend->AddInputConnection(segColor->GetOutputPort());
//    imageBlend->SetOpacity(0, 1.0); // CT scan opacity
//    imageBlend->SetOpacity(1, 0.5); // Segmentation overlay opacity
//    imageBlend->Update();

//    m_ResliceImageViewerSagittal->SetInputData(imageBlend->GetOutput());
//    m_ResliceImageViewerSagittal->SetSliceOrientationToYZ();  // Sagittal (Z-Y plane)
////    m_ResliceImageViewerSagittal->SetSlice(150); // Set default slice index
//    m_ResliceImageViewerSagittal->SetColorWindow(255);
//    m_ResliceImageViewerSagittal->SetColorLevel(127.5);
//    m_ResliceImageViewerSagittal->SetLookupTable(nullptr);

//    // Optionally, update the painted image (for consistency with the other view)
//    // paintedImage = imageBlend->GetOutput();
//    // paintedImage->Modified();

//    m_ResliceImageViewerSagittal->Render();

//    m_ResliceImageViewerSagittal->GetRenderer()->ResetCamera();
//    m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->Zoom(1.2);
//    m_ResliceImageViewerSagittal->GetRenderer()->GetActiveCamera()->ParallelProjectionOn();

//    m_InteractionSagittal->Initialize();
//}
void SegClassSagittalView::UndoLastStroke()
{
    if (m_UndoStacksagittal.empty()) return;

    auto* image = m_ResliceImageViewerSagittal->GetInput();
    if (!image) return;

    const auto& lastStroke = m_UndoStacksagittal.top();
    int comps = image->GetNumberOfScalarComponents();

    for (const auto& voxel : lastStroke)
    {
        unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(voxel.x, voxel.y, voxel.z));
        if (!pixel) continue;
        for (int i = 0; i < comps && i < voxel.previousValue.size(); ++i)
            pixel[i] = voxel.previousValue[i];
    }

    m_UndoStacksagittal.pop();
    image->Modified();
    m_ResliceImageViewerSagittal->GetRenderWindow()->Render();
}

