#ifndef TESTCALLBACK_H
#define TESTCALLBACK_H

#include <QObject>

#include <vtkCamera.h>
#include <vtkCellPicker.h>
#include <vtkColorTransferFunction.h>
#include <vtkGPUVolumeRayCastMapper.h>
#include "vtkDICOMImageReader.h"
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkInteractorStyleTrackballActor.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include "vtkImageData.h"
#include <vtkImagePlaneWidget.h>
#include <vtkMath.h>
#include <vtkPiecewiseFunction.h>
#include <vtkPlane.h>
#include <vtkPlanes.h>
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
#include <vtkMatrix4x4.h>
#include "vtkSmartPointer.h"
#include "vtkTransform.h"
#include "vtkVolumeProperty.h"
#include "vtkVolume.h"
#include <vtkSTLReader.h>
#include <vtkPolyDataMapper.h>
#include <vtkCutter.h>
#include <vtkImageOpenClose3D.h>
#include <QThread>
#include <QTimer>
#include <QTabWidget>
#include <QTabBar>

#include <QWidget>
#include <QVTKOpenGLNativeWidget.h>
#include <QSlider>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "vtkDecimatePro.h"
#include <vtkImageMathematics.h>
#include <vtkFillHolesFilter.h>
#include <qspinbox.h>

#include <QTabWidget>
//#include <vtkAutoInit.h>
//VTK_MODULE_INIT(vtkRenderingOpenGL2) // VTK was built with vtkRenderingOpenGL2
//VTK_MODULE_INIT(vtkInteractionStyle)
//VTK_MODULE_INIT(vtkRenderingVolumeOpenGL2)
//VTK_MODULE_INIT(vtkRenderingFreeType)  // VTK was built with vtkRenderingFreeType, so initialize module.

#include <vtkImageThreshold.h>
#include <vtkImageShiftScale.h>
#include <vtkImageExtractComponents.h>
#include <vtkImageLogic.h>

#include <itkVTKImageToImageFilter.h>
#include <itkImageSeriesWriter.h>
#include <itkNumericSeriesFileNames.h>
#include <itkImageSeriesReader.h>
#include <itkGDCMImageIO.h>
#include <itkGDCMSeriesFileNames.h>
#include <itkFlipImageFilter.h>


#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include <QLabel>
#include <vtkImageThreshold.h>
#include <vtkLookupTable.h>
#include <vtkImageMapToColors.h>
#include <vtkImageMapToWindowLevelColors.h>
#include <vtkImageBlend.h>
#include <vtkImageExtractComponents.h>
#include <vtkImageThreshold.h>
#include <vtkImageLogic.h>
#include <vtkImageMapToColors.h>
#include <vtkResliceImageViewer.h>
#include <vtkLookupTable.h>

class TestCallback : public QObject, public vtkCommand
{
    Q_OBJECT

public:
    static TestCallback* New() { return new TestCallback; }

    void Execute(vtkObject* caller, unsigned long ev, void* callData) override;

    void TestCallback::sliceChangeByaxial(double *centre)
    {
        qDebug()<<"SliceSlot";
        RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(sliceCenter1_coronal[0],centre[2],sliceCenter1_coronal[2]);
        RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[2],sliceCenter2_sagittal[1],sliceCenter2_sagittal[2]);
        RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[0],centre[1],centre[2]);
    }
    void TestCallback::sliceChangeBycoronal(double *centre)
    {
        RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[0],centre[1],centre[2]);
        RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[1],sliceCenter2_sagittal[1],sliceCenter2_sagittal[2]);
        RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(sliceCenter3_axial[0],sliceCenter3_axial[1],centre[1]);
    }
    void TestCallback::sliceChangeBysagital(double *centre)
    {
        RCW[0]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(sliceCenter1_coronal[0],centre[0],sliceCenter1_coronal[2]);
        RCW[1]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(centre[0],centre[1],centre[2]);
        RCW[2]->GetResliceCursorRepresentation()->GetResliceCursor()->SetCenter(sliceCenter3_axial[0],sliceCenter3_axial[1],centre[0]);
    }

    TestCallback() {}
    vtkImagePlaneWidget* IPW[3];
    vtkResliceCursorWidget *RCW[3];
    vtkResliceImageViewer* RIV[3];

    vtkResliceImageViewer* imgAxial;
    vtkResliceImageViewer* imgCoronal;
    vtkResliceImageViewer* imgSagittal;

    double * sliceCenter1_coronal;
    double *sliceCenter2_sagittal;
    double *sliceCenter3_axial;
    //  QSpinBox* m_spinBrushRadius;

signals:
    void cutteraxial();
};
#endif // TESTCALLBACK_H
