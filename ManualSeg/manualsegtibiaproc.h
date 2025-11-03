#ifndef MANUALSEGTIBIAPROC_H
#define MANUALSEGTIBIAPROC_H

#include <QWidget>
#include <QObject>

#include "segclassaxialview.h"
#include "segclasscoronalview.h"
#include "segclasssagittalview.h"
#include "segclassthreed.h"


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




class ManualSegTibiaProc : public QWidget
{
    Q_OBJECT
public:
    explicit ManualSegTibiaProc(QWidget *parent = nullptr);

    SegClassAxialView *m_objaxialView;
    SegClassCoronalView *m_objcoronalView;
    SegClassSagittalView *m_objsagittalView;
    SegClassThreeD *m_objthreeD;

    QString m_qstrAiFemur;// = "D:\\QTProjects\\RTKA_Merged_Checkout_15_04_2025\\TKA\\build\\MLSegmentation_v4\\output\\Femur_Mask";
    QString m_qstrAiTibia;// = "D:\\QTProjects\\RTKA_Merged_Checkout_15_04_2025\\TKA\\build\\MLSegmentation_v4\\output\\Tibia_Mask";
    QString m_qstrBrowsedPath;// = "D:\\Load\\SE2dcm";


    //        QString segPathFEMUR = "D:\\QTProjects\\RTKA_Merged_Checkout_15_04_2025\\TKA\\build\\MLSegmentation_v4\\output\\Femur_Mask";
    //        QString segPath = "D:\\QTProjects\\RTKA_Merged_Checkout_15_04_2025\\TKA\\build\\MLSegmentation_v4\\output\\Tibia_Mask";
    //        QString ctPath = "D:\\Load\\SE2dcm";
    //        QString segPathFEMUR = "D:\\MPR_ManualSeg\\buildseg\\MLSegmentation_v4\\output\\Femur_Mask";
    //        QString segPath = "D:\\MPR_ManualSeg\\buildseg\\MLSegmentation_v4\\output\\Tibia_Mask";
    //        QString ctPath = "D:\\CDAC_Dataset\\SE2dcm";



    void sliceChangeByaxial(double*  centre);

    void setupUI();
    //void setFempath(QString fempath);
    //void setTibpath(QString tibpath);
    QString m_qstrFem;
    QString m_qstrTib;

    //vtkSmartPointer<vtkResliceCursorCallbackTibia> cbkTibia = vtkSmartPointer<vtkResliceCursorCallbackTibia>::New();
    vtkSmartPointer<vtkDICOMImageReader> m_pvtkDcmReaderT = vtkSmartPointer<vtkDICOMImageReader>::New();

    void VolumeRendering(vtkDICOMImageReader* reader, const QString& label);
    void RemoveObservers();
    QGridLayout* viewerGrid = nullptr;

    bool drawingMode = false;
    bool erasingMode = false;
    QPushButton* m_drawButton;
    QPushButton* m_eraseButton;
    QPushButton* m_segmentButton;

    vtkSmartPointer<vtkImageData> paintedImage;
    vtkSmartPointer<vtkResliceImageViewer> resliceViewer;
    QTabWidget* m_qtbwAnnotation;
    QWidget* m_qwTibiaAnnot;
    QWidget* m_qwFemurAnnot;

    vtkSmartPointer<vtkDICOMImageReader> m_readerFemur ;
    vtkSmartPointer<vtkDICOMImageReader> m_readerTibia;

    QString tibiaPath;
    QString femurPath;
    QString tibiaPath3d;
    QString femurPath3d;

    QString outputFemDir;
    QString outputTibDir;

    QString saveSegmentedOut(vtkImageData* imgData, QString bonename);

    //void updateMPRTibia();


    QSlider *axialSlider;
    QSlider *coronalSlider;
    QSlider *sagittalSlider;

     int dims[3];    double spacing[3], origin[3];

public slots:
    void onSegmentTibiaClicked();
    void renderBoneModel();
    void slotShowManualSeg(QString femmask, QString tibmask, QString browsedpath, QString dummy);
    void updateviews();

//    void sliderMoveAxial(int value);
//    void sliderMoveCor(int value);
//    void sliderMoveSag(int value);

signals:
    void signalSegmentedFemur(QString qstrSegFemur);
    void signalSegmentedTibia(QString qstrSegTibia);
    void signalclosebar();
    void signalBlendingDone();


};


#endif // MANUALSEGTIBIAPROC_H
