#ifndef SEGCLASSSAGITTALVIEW_H
#define SEGCLASSSAGITTALVIEW_H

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
#include <stack>

struct VoxelChangesagittal {
    int x, y, z;
    std::vector<unsigned char> previousValue;
};


class SegClassSagittalView : public QWidget
{
    Q_OBJECT
public:
    explicit SegClassSagittalView(QWidget *parent = nullptr);

    void updateSlicePosition(double position, int axis);
    //ClassSagittalView *m_objsagittalView;
    vtkSmartPointer<vtkResliceImageViewer> m_ResliceImageViewerSagittal= vtkSmartPointer<vtkResliceImageViewer>::New();

    vtkSmartPointer<vtkDICOMImageReader> m_ReaderSagittal = vtkSmartPointer<vtkDICOMImageReader>::New();
    vtkSmartPointer<vtkInteractorStyleTrackballActor> actorstyle = vtkSmartPointer<vtkInteractorStyleTrackballActor>::New();
    vtkSmartPointer<vtkRenderWindowInteractor> m_InteractionSagittal = vtkSmartPointer<vtkRenderWindowInteractor> ::New();
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_RenderWindowSagittal = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
//    vtkResliceImageViewer* getViewer() const { return this->resliceViewer; }
//    vtkImageData* getInputImage() const { return this->inputImage; }
//    vtkImageData* inputImage = nullptr;
    vtkSmartPointer<vtkResliceCursor> m_ResliceCursor;
//    vtkSmartPointer<vtkImageData> paintedImage;
    vtkSmartPointer<vtkResliceImageViewer> resliceViewer;
//    vtkSmartPointer<vtkDICOMImageReader> segReader = vtkSmartPointer<vtkDICOMImageReader>::New();

    void sagittalView(vtkDICOMImageReader *reader);
//    void sagittalView(vtkImageData* image);
//    void ApplySegmentationMask(vtkImageData* mask);
    QVTKOpenGLNativeWidget *m_VTKWidgetSagittal = new QVTKOpenGLNativeWidget();

    SegClassAxialView *m_objaxialView;

    bool m_IsDrawing = false;
    bool m_IsErasing = false;

    bool eventFilter(QObject* obj, QEvent* event) override;

    void HandleDrawAt(int x, int y);
    void PaintOnImageAtPosition(double worldCoords[3]);

    void HandleEraseAt(int x, int y);
    void EraseOnImageAtPosition(double worldCoords[3]);
    void setsagittalbrushsize(/*const*/ double r);
    int R;
    void UndoLastStroke();

private:
    std::stack<std::vector<VoxelChangesagittal>> m_UndoStacksagittal;

signals:
void paintedorremoved();
};

#endif // SEGCLASSSAGITTALVIEW_H
