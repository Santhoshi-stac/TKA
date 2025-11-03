#include "segclasscoronalview.h"
#include "vtkAlgorithmOutput.h"
#include "vtkImageActor.h"
#include "vtkImageMapper3D.h"
#include "vtkImageReslice.h"
#include "vtkMatrix4x4.h"


#include <vtkImageThreshold.h>
#include <vtkLookupTable.h>
#include <vtkImageMapToColors.h>
#include <vtkImageMapToWindowLevelColors.h>
#include <vtkImageBlend.h>
#include <QSlider>
#include <QLabel>
#include <QEvent>
#include <QMouseEvent>
//ClassCoronalView::ClassCoronalView(QWidget *parent) : QWidget(parent)
//{

//    m_ResliceImageViewerCoronal->SetRenderWindow(m_RenderWindowCoronal);
//    this->m_VTKWidgetCoronal->GetRenderWindow()->SetInteractor(m_InteractionCoronal);

//    //coronal
//    this->m_VTKWidgetCoronal->SetRenderWindow(m_ResliceImageViewerCoronal->GetRenderWindow());
//    m_ResliceImageViewerCoronal->SetupInteractor(this->m_VTKWidgetCoronal->GetRenderWindow()->GetInteractor());

//}

//// With cross hair
//void ClassCoronalView::coronalView(vtkDICOMImageReader *reader)
//{
//    m_ResliceImageViewerCoronal->SetInputData(reader->GetOutput());

//    m_ResliceImageViewerCoronal->SetResliceCursor(m_ResliceImageViewerCoronal->GetResliceCursor());

//    vtkResliceCursorLineRepresentation* rep = vtkResliceCursorLineRepresentation::SafeDownCast(
//        m_ResliceImageViewerCoronal->GetResliceCursorWidget()->GetRepresentation());

//    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(1); // Coronal (Y axis)

//    m_ResliceImageViewerCoronal->SetSliceOrientationToXZ();
//    m_ResliceImageViewerCoronal->SetResliceModeToOblique();

//    m_ResliceImageViewerCoronal->SetColorWindow(255);
//    m_ResliceImageViewerCoronal->SetColorLevel(127.5);
//    m_ResliceImageViewerCoronal->SetLookupTable(nullptr);

//    m_ResliceImageViewerCoronal->GetResliceCursorWidget()->SetEnabled(1);
//    m_ResliceImageViewerCoronal->Render();

//    m_ResliceImageViewerCoronal->GetRenderer()->ResetCamera();
//    m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->Zoom(1.2);
//    m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->ParallelProjectionOn();

//    m_InteractionCoronal->Initialize();
//}

SegClassCoronalView::SegClassCoronalView(QWidget *parent) : QWidget(parent)
{
   m_ResliceImageViewerCoronal->SetRenderWindow(m_RenderWindowCoronal);
    this->m_VTKWidgetCoronal->GetRenderWindow()->SetInteractor(m_InteractionCoronal);
    this->m_VTKWidgetCoronal->SetRenderWindow(m_ResliceImageViewerCoronal->GetRenderWindow());
    m_ResliceImageViewerCoronal->SetupInteractor(this->m_VTKWidgetCoronal->GetRenderWindow()->GetInteractor());
}

void SegClassCoronalView::updateSlicePosition(double position, int axis)
{
    qDebug() << "updateSlicePosition in Coronal called: position=" << position << " axis=" << axis;

    if (!m_ResliceImageViewerCoronal) return;

    // Get the image and its properties
    vtkImageData* image = m_ResliceImageViewerCoronal->GetInput();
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
    //m_ResliceImageViewerCoronal->SetSlice(sliceIndex);


    //---------------- testing
    double center[3];
    center[0] = origin[0] + sliceIndex * spacing[0];
    center[1] = origin[1] + sliceIndex * spacing[1];
    center[2] = origin[2] + sliceIndex * spacing[2];
    m_ResliceImageViewerCoronal->GetResliceCursor()->SetCenter(center);





    m_ResliceImageViewerCoronal->Render();
}

//void SegClassCoronalView::coronalView(vtkDICOMImageReader *reader)
//{
//    m_ResliceImageViewerCoronal->SetInputData(reader->GetOutput());
//    m_ResliceImageViewerCoronal->SetResliceCursor(m_ResliceImageViewerCoronal->GetResliceCursor());

//    auto* rep = vtkResliceCursorLineRepresentation::SafeDownCast(
//        m_ResliceImageViewerCoronal->GetResliceCursorWidget()->GetRepresentation());
//    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(1); // Y-axis

//    m_ResliceImageViewerCoronal->SetSliceOrientationToXZ();
//    m_ResliceImageViewerCoronal->SetResliceModeToOblique();

//    m_ResliceImageViewerCoronal->SetColorWindow(255);
//    m_ResliceImageViewerCoronal->SetColorLevel(127.5);
//    m_ResliceImageViewerCoronal->SetLookupTable(nullptr);
//    m_ResliceImageViewerCoronal->GetResliceCursorWidget()->SetEnabled(1);
//    m_ResliceImageViewerCoronal->GetResliceCursor()->SetHoleWidthInPixels(100000);

//    m_ResliceImageViewerCoronal->Render();

//    m_VTKWidgetCoronal->installEventFilter(this);

//    m_ResliceImageViewerCoronal->GetRenderer()->ResetCamera();
//    m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->Zoom(1.2);
//    m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->ParallelProjectionOn();

//    m_InteractionCoronal->Initialize();
//}

void SegClassCoronalView::coronalView(vtkDICOMImageReader *reader)
{
    m_ResliceImageViewerCoronal->SetInputData(reader->GetOutput());
    m_ResliceImageViewerCoronal->SetResliceCursor(m_ResliceImageViewerCoronal->GetResliceCursor());

    auto* rep = vtkResliceCursorLineRepresentation::SafeDownCast(
        m_ResliceImageViewerCoronal->GetResliceCursorWidget()->GetRepresentation());
    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(1); // Y-axis

    m_ResliceImageViewerCoronal->SetSliceOrientationToXZ();
    m_ResliceImageViewerCoronal->SetResliceModeToOblique();

//    m_ResliceImageViewerCoronal->SetColorWindow(255);
//    m_ResliceImageViewerCoronal->SetColorLevel(127.5);
    m_ResliceImageViewerCoronal->SetLookupTable(nullptr);
    m_ResliceImageViewerCoronal->GetResliceCursorWidget()->SetEnabled(1);
    m_ResliceImageViewerCoronal->GetResliceCursor()->SetHoleWidthInPixels(100000);

    m_ResliceImageViewerCoronal->Render();

    m_VTKWidgetCoronal->installEventFilter(this);

    m_ResliceImageViewerCoronal->GetRenderer()->ResetCamera();



//    m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->Zoom(1.2);
//    m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->ParallelProjectionOn();



    //------------ setting zoom ------------------//
    vtkImageData* image2 = m_ResliceImageViewerCoronal->GetInput();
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
    int* windowSize = m_ResliceImageViewerCoronal->GetRenderWindow()->GetSize();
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
    m_ResliceImageViewerCoronal->GetRenderer()->GetActiveCamera()->SetParallelScale(parallelScale);


    m_ResliceImageViewerCoronal->Render();




    m_InteractionCoronal->Initialize();
}

bool SegClassCoronalView::eventFilter(QObject* obj, QEvent* event)
{
    if (obj != m_VTKWidgetCoronal)
        return QWidget::eventFilter(obj, event);

    QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
    int flipY = m_VTKWidgetCoronal->height() - mouseEvent->pos().y();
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

            m_ResliceImageViewerCoronal->GetRenderWindow()->Render();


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

void SegClassCoronalView::HandleDrawAt(int x, int y)
{
    auto* renderer = m_ResliceImageViewerCoronal->GetRenderer();
    auto* image = m_ResliceImageViewerCoronal->GetInput();
    if (!image) return;

    vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
    picker->SetTolerance(0.005);
    picker->Pick(x, y, 0, renderer);

    double worldCoords[3];
    picker->GetPickPosition(worldCoords);

    PaintOnImageAtPosition(worldCoords);
}

void SegClassCoronalView::PaintOnImageAtPosition(double worldCoords[3])
{
    vtkImageData* image = m_ResliceImageViewerCoronal->GetInput();
    if (!image) return;

    double spacing[3], origin[3];
    int extent[6];
    image->GetSpacing(spacing);
    image->GetOrigin(origin);
    image->GetExtent(extent);

    int displayedSlice = static_cast<int>((worldCoords[1] - origin[1]) / spacing[1] + 0.5); // Y-axis for coronal
//    int viewerSlice = m_ResliceImageViewerCoronal->GetSlice();
//    qDebug() << "Viewer axial slice:" << viewerSlice << "Erase target slice:" << displayedSlice;


//    int iX = static_cast<int>((worldCoords[0] - origin[0]) / spacing[0] + 0.5);
//    int iZ = static_cast<int>((worldCoords[2] - origin[2]) / spacing[2] + 0.5);
//    int iY = displayedSlice;

    double slicePositionWorld[3];
    m_ResliceImageViewerCoronal->GetResliceCursor()->GetCenter(slicePositionWorld);


    int iX = static_cast<int>((worldCoords[0] - origin[0]) / spacing[0] + 0.5);
    int iZ = static_cast<int>((worldCoords[2] - origin[2]) / spacing[2] + 0.5);
    //int iY = displayedSlice;
    int iY = static_cast<int>((slicePositionWorld[1] - origin[1]) / spacing[1] + 0.5);





    iX = std::max(extent[0], std::min(extent[1], iX));
    iY = std::max(extent[2], std::min(extent[3], iY));
    iZ = std::max(extent[4], std::min(extent[5], iZ));

    int comps = image->GetNumberOfScalarComponents();
    std::vector<VoxelChangecoronal> stroke;
   // /*const*/ int R = 5;

    for (int dz = -R; dz <= R; ++dz)
    {
        for (int dx = -R; dx <= R; ++dx)
        {
            if (dx * dx + dz * dz > R * R) continue;

            int x = iX + dx;
            int z = iZ + dz;

            if (x < extent[0] || x > extent[1] || z < extent[4] || z > extent[5]) continue;

            unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(x, iY, z));
            if (!pixel) continue;
            VoxelChangecoronal vc;
            vc.x = x; vc.y = iY; vc.z = z;
            vc.previousValue.assign(pixel, pixel + comps);
            stroke.push_back(vc);


            pixel[0] = 255;
            if (comps > 1) pixel[1] = 0;
            if (comps > 2) pixel[2] = 0;
        }
    }
    if (!stroke.empty())
        m_UndoStackCoronal.push(stroke);

    image->Modified();
    m_ResliceImageViewerCoronal->GetRenderWindow()->Render();
}

void SegClassCoronalView::HandleEraseAt(int x, int y)
{
    auto* renderer = m_ResliceImageViewerCoronal->GetRenderer();
    auto* image = m_ResliceImageViewerCoronal->GetInput();
    if (!image) return;

    vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
    picker->SetTolerance(0.005);
    picker->Pick(x, y, 0, renderer);

    double worldCoords[3];
    picker->GetPickPosition(worldCoords);

    EraseOnImageAtPosition(worldCoords);
}


void SegClassCoronalView::EraseOnImageAtPosition(double worldCoords[3])
{
    vtkImageData* image = m_ResliceImageViewerCoronal->GetInput();
    if (!image) return;

    double spacing[3], origin[3];
    int extent[6];
    image->GetSpacing(spacing);
    image->GetOrigin(origin);
    image->GetExtent(extent);

    // Convert world coordinates (X, Z) to voxel indices
    int iX = static_cast<int>((worldCoords[0] - origin[0]) / spacing[0] + 0.5);
    int iZ = static_cast<int>((worldCoords[2] - origin[2]) / spacing[2] + 0.5);

    // Get the Y position of the current coronal slice
    double slicePositionWorld[3];
    m_ResliceImageViewerCoronal->GetResliceCursor()->GetCenter(slicePositionWorld);
    int iY = static_cast<int>((slicePositionWorld[1] - origin[1]) / spacing[1] + 0.5);

    // Clamp to image extent
    iX = std::max(extent[0], std::min(extent[1], iX));
    iY = std::max(extent[2], std::min(extent[3], iY));
    iZ = std::max(extent[4], std::min(extent[5], iZ));

    const int comps = image->GetNumberOfScalarComponents();
    std::vector<VoxelChangecoronal> stroke;

//    const int R = 5;        // Brush radius
//    const int rangeY = 256; // Max Y slice distance to check

    int totalYSlices = extent[3] - extent[2] + 1;
    int rangeY = totalYSlices / 2; // or adjust factor as needed (e.g. /4)

    const int tolerance = 20; // Color match tolerance

    // Step 0: Get reference color from the clicked slice
    bool hasReferenceColor = false;
    std::vector<unsigned char> referenceColor(comps, 0);

    for (int dz = -R; dz <= R && !hasReferenceColor; ++dz) {
        for (int dx = -R; dx <= R && !hasReferenceColor; ++dx) {
            if (dx * dx + dz * dz > R * R) continue;

            int x = iX + dx;
            int z = iZ + dz;
            if (x < extent[0] || x > extent[1] || z < extent[4] || z > extent[5]) continue;

            unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(x, iY, z));
            if (pixel && pixel[0] != 0) {
                referenceColor.assign(pixel, pixel + comps);
                hasReferenceColor = true;
            }
        }
    }

    if (!hasReferenceColor) return; // No non-zero pixel found to use as reference

    // Loop over Y slices in range
    for (int dy = -rangeY; dy <= rangeY; ++dy)
    {
        int y = iY + dy;
        if (y < extent[2] || y > extent[3]) continue;

        bool similarRegion = false;
        for (int dz = -R; dz <= R && !similarRegion; ++dz)
        {
            for (int dx = -R; dx <= R && !similarRegion; ++dx)
            {
                if (dx * dx + dz * dz > R * R) continue;

                int x = iX + dx;
                int z = iZ + dz;
                if (x < extent[0] || x > extent[1] || z < extent[4] || z > extent[5]) continue;

                unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(x, y, z));
                if (!pixel) continue;

                // Compare color with reference color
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
        for (int dz = -R; dz <= R; ++dz)
        {
            for (int dx = -R; dx <= R; ++dx)
            {
                if (dx * dx + dz * dz > R * R) continue;

                int x = iX + dx;
                int z = iZ + dz;
                if (x < extent[0] || x > extent[1] || z < extent[4] || z > extent[5]) continue;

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
                    VoxelChangecoronal vc;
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
        m_UndoStackCoronal.push(stroke);


    image->Modified();
    m_ResliceImageViewerCoronal->GetRenderWindow()->Render();
}
void SegClassCoronalView::setcoronalbrushsize(/*const*/ double r)
{
    R= r;
}
void SegClassCoronalView::UndoLastStroke()
{
    if (m_UndoStackCoronal.empty()) return;

    auto* image = m_ResliceImageViewerCoronal->GetInput();
    if (!image) return;

    const auto& lastStroke = m_UndoStackCoronal.top();
    int comps = image->GetNumberOfScalarComponents();

    for (const auto& voxel : lastStroke)
    {
        unsigned char* pixel = static_cast<unsigned char*>(image->GetScalarPointer(voxel.x, voxel.y, voxel.z));
        if (!pixel) continue;
        for (int i = 0; i < comps && i < voxel.previousValue.size(); ++i)
            pixel[i] = voxel.previousValue[i];
    }

    m_UndoStackCoronal.pop();
    image->Modified();
    m_ResliceImageViewerCoronal->GetRenderWindow()->Render();
}
