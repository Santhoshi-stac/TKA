#ifndef SEGCLASSCORONALVIEW_H
#define SEGCLASSCORONALVIEW_H

#include <QWidget>
#include "segclassaxialview.h"

#include <QVTKOpenGLWidget.h>
#include <QVTKOpenGLNativeWidget.h>
#include <QWidget>

#include <vtkCamera.h>
#include <vtkCellPicker.h>
#include <vtkColorTransferFunction.h>
//#include <vtkGPUVolumeRayCastMapper.h>
#include "vtkDICOMImageReader.h"
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkInteractorStyleTrackballActor.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include "vtkImageData.h"
#include <vtkImagePlaneWidget.h>
#include <vtkPiecewiseFunction.h>
#include <vtkPlane.h>
#include <vtkPlaneSource.h>
#include <vtkPlaneWidget.h>
#include <vtkProperty.h>
#include <vtkRenderer.h>
#include <vtkRendererCollection.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkResliceCursor.h>
#include "vtkResliceCursorActor.h"
#include "vtkResliceCursorLineRepresentation.h"
#include "vtkResliceCursorPolyDataAlgorithm.h"
#include "vtkResliceCursorRepresentation.h"
#include "vtkResliceCursorWidget.h"
#include "vtkResliceImageViewer.h"
#include "vtkSmartPointer.h"
#include "vtkVolumeProperty.h"
#include "vtkVolume.h"
#include  <stack>

struct VoxelChangecoronal {
    int x, y, z;
    std::vector<unsigned char> previousValue;
};


class SegClassCoronalView : public QWidget
{
    Q_OBJECT
public:
    explicit SegClassCoronalView(QWidget *parent = nullptr);

    void updateSlicePosition(double position, int axis);

    //ClassCoronalView *m_objcoronalView;
    vtkSmartPointer<vtkResliceImageViewer>m_ResliceImageViewerCoronal = vtkSmartPointer<vtkResliceImageViewer>::New();
    vtkSmartPointer<vtkDICOMImageReader> m_ReaderCoronal = vtkSmartPointer<vtkDICOMImageReader>::New();
    vtkSmartPointer<vtkInteractorStyleTrackballActor> m_ActorStyleCoronal = vtkSmartPointer<vtkInteractorStyleTrackballActor>::New();
    vtkSmartPointer<vtkRenderWindowInteractor> m_InteractionCoronal = vtkSmartPointer<vtkRenderWindowInteractor> ::New();
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_RenderWindowCoronal = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
//    vtkResliceImageViewer* getViewer() const { return this->resliceViewer; }
//    vtkImageData* getInputImage() const { return this->inputImage; }
//    vtkImageData* inputImage = nullptr;
    vtkSmartPointer<vtkResliceCursor> m_ResliceCursor;
    vtkSmartPointer<vtkImageData> paintedImage;
    vtkSmartPointer<vtkResliceImageViewer> resliceViewer;
//    vtkSmartPointer<vtkDICOMImageReader> segReader = vtkSmartPointer<vtkDICOMImageReader>::New();

    void coronalView(vtkDICOMImageReader *reader);
    void coronalView(vtkImageData* image);

    QVTKOpenGLNativeWidget *m_VTKWidgetCoronal = new QVTKOpenGLNativeWidget();

    SegClassAxialView *m_objaxialView;
    // Drawing state flags
    bool m_IsDrawing = false;
    bool m_IsErasing = false;

    // Event filter for mouse interaction
    bool eventFilter(QObject *obj, QEvent *event) override;

    // Drawing and erasing helpers
    void HandleDrawAt(int x, int y);
    void PaintOnImageAtPosition(double worldCoords[3]);

    void HandleEraseAt(int x, int y);
    void EraseOnImageAtPosition(double worldCoords[3]);
//    void ApplySegmentationMask(vtkImageData* mask);
    void setcoronalbrushsize(/*const*/ double r);
    int R;
    void UndoLastStroke();

private:
     std::stack<std::vector<VoxelChangecoronal>> m_UndoStackCoronal;


signals:
    void paintedorremoved();
};
#endif // SEGCLASSCORONALVIEW_H

