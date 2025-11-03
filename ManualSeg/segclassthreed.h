#ifndef SEGCLASSTHREED_H
#define SEGCLASSTHREED_H

#include <QWidget>
#include <QDebug>
#include <vtkSTLReader.h>
#include <QVTKOpenGLWidget.h>
#include <QVTKOpenGLNativeWidget.h>
#include <QWidget>
#include <vtkPlane.h>
#include <vtkPlaneSource.h>
#include <vtkPlaneWidget.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkCamera.h>
#include <vtkCellPicker.h>
#include <vtkColorTransferFunction.h>
//#include <vtkGPUVolumeRayCastMapper.h>
#include <vtkOpenGLGPUVolumeRayCastMapper.h>
#include "vtkDICOMImageReader.h"
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkInteractorStyleTrackballActor.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include "vtkImageData.h"
#include "vtkImageReslice.h"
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
#include <vtkInteractorStyleSwitch.h>
#include <vtkPolyDataMapper.h>
#include <vtkCenterOfMass.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkTransform.h>
#include <vtkMarchingCubes.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkPolyDataNormals.h>
#include <vtkNew.h>
#include <vtkNamedColors.h>
#include <vtkImageAccumulate.h>
class SegClassThreeD : public QObject
{
    Q_OBJECT
public:
    //explicit SegClassThreeD(QWidget *parent = nullptr);


    SegClassThreeD();

    void ThreeDView(vtkDICOMImageReader *reader);

    QVTKOpenGLWidget *m_VTK3DWidget;
    vtkSmartPointer<vtkDICOMImageReader> m_ReaderThreeD = vtkSmartPointer<vtkDICOMImageReader>::New();
    vtkSmartPointer<vtkImagePlaneWidget> planeWidget[3];

    //
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_3DRenderWindow  =vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    vtkSmartPointer<vtkRenderer> m_3DRenderer = vtkSmartPointer<vtkRenderer>::New();
signals:
    //---divyav added
    void ThrDRendered(vtkSmartPointer<vtkDICOMImageReader>);

public:


    vtkSmartPointer<vtkColorTransferFunction> colorTransferFunction = vtkSmartPointer<vtkColorTransferFunction>::New();

    //    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_3DRenderWindow  =vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper> volumeMapper = vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper>::New();
    //vtkSmartPointer<vtkGPUVolumeRayCastMapper> volumeMapper = vtkSmartPointer<vtkGPUVolumeRayCastMapper>::New();

    vtkSmartPointer<vtkInteractorStyleTrackballCamera> style = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
     vtkSmartPointer<vtkInteractorStyleSwitch> style_jc = vtkSmartPointer<vtkInteractorStyleSwitch>::New();
    vtkSmartPointer<vtkPiecewiseFunction> opacityTransferFunction = vtkSmartPointer<vtkPiecewiseFunction>::New();
    vtkSmartPointer<vtkInteractorStyleTrackballActor> style_Actor = vtkSmartPointer<vtkInteractorStyleTrackballActor>::New();

    vtkSmartPointer<vtkRenderWindowInteractor> m_3DInteractor = vtkSmartPointer<vtkRenderWindowInteractor>::New();
    vtkSmartPointer<vtkVolume> volume1 = vtkSmartPointer<vtkVolume>::New();

public:
    vtkSmartPointer<vtkPlaneSource> planeSourceborder = vtkSmartPointer<vtkPlaneSource>::New();
 vtkNew<vtkPlaneWidget> planeWidgetborder;
vtkSmartPointer<vtkPlane> planeborder_A = vtkSmartPointer<vtkPlane>::New();
vtkSmartPointer<vtkPlane> planeborder_C = vtkSmartPointer<vtkPlane>::New();
vtkSmartPointer<vtkPlane> planeborder_S = vtkSmartPointer<vtkPlane>::New();
vtkSmartPointer<vtkSTLReader> stlReaderaxial = vtkSmartPointer<vtkSTLReader>::New();
vtkSmartPointer<vtkPolyDataMapper> stlMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
vtkSmartPointer <vtkActor> stlActor = vtkSmartPointer<vtkActor>::New();

vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();

vtkNew<vtkActor> boneActorfemur;
vtkSmartPointer <vtkProperty> m_pvtkBoneProperty = vtkSmartPointer <vtkProperty>::New();
vtkNew<vtkNamedColors> colors;
};

#endif // SEGCLASSTHREED_H
