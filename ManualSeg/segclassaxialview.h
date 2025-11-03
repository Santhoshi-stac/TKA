#ifndef SEGCLASSAXIALVIEW_H
#define SEGCLASSAXIALVIEW_H

#include <QWidget>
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
#include <vtkImageBlend.h>
#include <vtkImageCanvasSource2D.h>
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
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QObject>
#include <QWheelEvent>
#include <QDebug>
#include <QTimer>
#include <QDir>
#include <vtkXMLImageDataWriter.h>
#include <vtkImageReslice.h>
#include <vtkImageMedian3D.h>
#include <stack>
#include <QProcess>

struct VoxelChangeAxial {
    int x, y, z;
    std::vector<unsigned char> previousValue;
};
class SegClassAxialView : public QWidget
{
    Q_OBJECT
public:
    explicit SegClassAxialView(QWidget *parent = nullptr);

    vtkImageData* getPaintedImage() const;
    vtkSmartPointer<vtkResliceImageViewer>m_ResliceImageViewerAxial = vtkSmartPointer<vtkResliceImageViewer>::New();
    vtkSmartPointer<vtkDICOMImageReader> m_ReaderAxial = vtkSmartPointer<vtkDICOMImageReader>::New();
    vtkSmartPointer<vtkInteractorStyleTrackballActor> m_ActorStyleAxial = vtkSmartPointer<vtkInteractorStyleTrackballActor>::New();
    vtkSmartPointer<vtkRenderWindowInteractor> m_InteractionAxial = vtkSmartPointer<vtkRenderWindowInteractor> ::New();
    void axialView(vtkDICOMImageReader *reader);
    //    void axialView(vtkImageData* image);
    vtkSmartPointer<vtkImageData> paintedImage;
    vtkSmartPointer<vtkResliceCursor> m_ResliceCursor;
    vtkSmartPointer<vtkResliceImageViewer> resliceViewer;
    vtkSmartPointer<vtkDICOMImageReader> segReader = vtkSmartPointer<vtkDICOMImageReader>::New();
    QVTKOpenGLNativeWidget *m_VTKWidgetAxial = new QVTKOpenGLNativeWidget();
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_RenderWindowAxial = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    //    vtkResliceImageViewer* getViewer() const { return this->resliceViewer; }
    //    vtkImageData* getInputImage() const { return this->inputImage; }
    //    vtkImageData* inputImage = nullptr;
    //    vtkSmartPointer<MyCustomInteractorStyleImage> m_MouseStyleAxial = vtkSmartPointer<MyCustomInteractorStyleImage>::New();
    //    void onSegmentButtonClicked();
    bool m_IsPicking = false;
    static vtkSmartPointer<vtkImageData> GenerateRedMask(vtkImageData* paintedImage);
    bool eventFilter(QObject* obj, QEvent* event) override;
    void DrawMarkerAtPosition(double imageCoords[3]);
    void HandleDrawAt(int x, int y);
    void HandleEraseAt(int x, int y);
    void PaintOnImageAtPosition(double worldCoords[3]);
    void EraseOnImageAtPosition(double worldCoords[3]);
    //    void ApplySegmentationMask(vtkImageData* mask);


    double spacing[3], origin[3];

    int imageCoords[3];
    bool m_IsDrawing = false;
    bool m_IsErasing = false;
    //vtkSmartPointer<vtkImageData> image1 ;
    QTimer* startRenderingTimerR ;
    void setaxialbrushsize(/*const*/ double r);
    /*const*/ int R;
    void updateRender()
    {
        m_ResliceImageViewerAxial->GetRenderWindow()->Render();
    }

    void updateSlicePosition(double position, int axis);
void onSave();
 void UndoLastStroke();
private:
    vtkSmartPointer<vtkImageData> m_PaintMask; // Binary mask per slice
    vtkSmartPointer<vtkImageCanvasSource2D> m_MaskPainter;
    vtkSmartPointer<vtkImageActor> m_MaskActor;
    vtkSmartPointer<vtkImageBlend> m_ImageBlend;
    int m_CurrentSlice = 250;
    std::stack<std::vector<VoxelChangeAxial>> m_UndoStackAxial;

signals:
    void paintedorremoved();

protected:
};

#endif // SEGCLASSAXIALVIEW_H




