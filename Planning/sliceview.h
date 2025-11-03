#ifndef SLICEVIEW_H
#define SLICEVIEW_H

#include <QObject>
#include <vtkSmartPointer.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkDICOMImageReader.h>
#include <vtkOpenGLGPUVolumeRayCastMapper.h>
#include <vtkColorTransferFunction.h>
#include <vtkPiecewiseFunction.h>
#include <vtkImageData.h>
#include <vtkVolumeProperty.h>
#include <vtkCamera.h>
#include <qdebug.h>
#include <vtkImagePlaneWidget.h>
#include <vtkProperty.h>
#include <vtkExtractVOI.h>
#include <vtkMatrix4x4.h>
#include <vtkImageReslice.h>
#include <vtkLookupTable.h>
#include <vtkPlaneSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkTexture.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkImageGaussianSmooth.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkMarchingCubes.h>
#include <vtkBox.h>
#include <vtkClipPolyData.h>
#include <vtkFillHolesFilter.h>
#include <vtkTriangleFilter.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkImageShrink3D.h>
#include <vtkRendererCollection.h>
#include <vtkCutter.h>
#include <vtkPlaneWidget.h>
#include <vtkPlane.h>
#include <vtkDelaunay2D.h>

#include <QDir>


#include "vtkImageMathematics.h"
//#include <AppCommon/itkincludes.h>
#include <vtkImageThreshold.h>
#include <itkVTKImageToImageFilter.h>
#include <itkImageSeriesWriter.h>
#include <itkNumericSeriesFileNames.h>
#include <itkImageSeriesReader.h>
#include <itkGDCMImageIO.h>
#include <itkGDCMSeriesFileNames.h>
#include <itkFlipImageFilter.h>
#include "vtkImageShiftScale.h"

class SliceView : public QObject
{
    Q_OBJECT
public:
    explicit SliceView(QObject *parent = nullptr);

    bool boolLoadImplant = false;
    vtkSmartPointer<vtkPolyData>m_implantPolydataFC = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData>m_implantPolydataTC = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData>m_implantPolydataFA = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData>m_implantPolydataTA = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData>m_implantPolydataFS = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData>m_implantPolydataTS = vtkSmartPointer<vtkPolyData>::New();



    // femur 1
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_renderWindow[6];
    vtkSmartPointer<vtkRenderer> m_renderer[6];


    vtkSmartPointer<vtkVolume> VolumeRenderFemur(vtkDICOMImageReader* volreader);
    vtkSmartPointer<vtkVolume> VolumeRenderTibia(vtkDICOMImageReader* volreader);

    int numberOfSlicesAxial;
    int numberOfSlicesCoronal;
    int numberOfSlicesSagital;

    vtkSmartPointer<vtkVolume>m_volFemurCor = vtkSmartPointer<vtkVolume>::New();
    vtkSmartPointer<vtkVolume>m_volFemurAx = vtkSmartPointer<vtkVolume>::New();
    vtkSmartPointer<vtkVolume>m_volFemurSag = vtkSmartPointer<vtkVolume>::New();
    vtkSmartPointer<vtkVolume>m_volTibiaCor = vtkSmartPointer<vtkVolume>::New();
    vtkSmartPointer<vtkVolume>m_volTibiaAx = vtkSmartPointer<vtkVolume>::New();
    vtkSmartPointer<vtkVolume>m_volTibiaSag = vtkSmartPointer<vtkVolume>::New();

    vtkSmartPointer<vtkPolyData> m_femurPolydata = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPolyData> m_tibiaPolydata = vtkSmartPointer<vtkPolyData>::New();

    double spacingFemur[3];
    double spacingTibia[3];
    double m_femurSlices;
    double m_tibiaSlices;

    vtkSmartPointer<vtkActor> sliceImplant(vtkPolyData *poly, int windowID, vtkActor *act);
    vtkSmartPointer<vtkActor> m_corSlicedImplantF = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_corSlicedImplantT = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_axSlicedImplantF = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_axSlicedImplantT = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_sagSlicedImplantF = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_sagSlicedImplantT = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkActor>m_corActorF =  vtkSmartPointer<vtkActor>::New() ;
    vtkSmartPointer<vtkActor>m_corActorT =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor>m_axActorF =  vtkSmartPointer<vtkActor>::New() ;
    vtkSmartPointer<vtkActor>m_axActorT =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor>m_SagActorF =  vtkSmartPointer<vtkActor>::New() ;
    vtkSmartPointer<vtkActor>m_SagActorT =  vtkSmartPointer<vtkActor>::New();
    void RemoveActors(bool m_boolRemoveActors);
    void ReadDicomPlanningFunc(QString folderNameDICOMF, QString folderNameDICOMT);
    QString browseddcmPath;



signals:


public slots:

    void onRenderersUpdated(vtkSmartPointer<vtkRenderer> renderer[6]);
    void onRendererWindowsUpdated(vtkSmartPointer<vtkGenericOpenGLRenderWindow> rendererWindow[6]);

    void slotFemurDimensions(double dim[3]);
    void slotTibiaDimensions(double dim[3]);

    void slotSliceViewClicked();

    //! change slice index
    /*!
     * \brief change slice index in Tibia coronal slices in viewer 1 in planning module.
     */
    void sliceCoronalT1(int value);
    //! change slice index
    /*!
     * \brief change slice index in Femur coronal slices in viewer 1 in planning module.
     */
    void sliceCoronalF1(int value);
    //! change slice index
    /*!
     * \brief change slice index in Femur Axial slices in viewer 2 in planning module.
     */
    void sliceAxialF2(int value);
    //! change slice index
    /*!
     * \brief change slice index in Tibia Axial slices in viewer 2 in planning module.
     */
    void sliceAxialT2(int value);
    //! change slice index
    /*!
     * \brief change slice index in Femur Sagital slices in viewer 3 in planning module.
     */
    void sliceSagitalF3(int value);
    //! change slice index
    /*!
     * \brief change slice index in Tibia Sagital slices in viewer 3 in planning module.
     */
    void sliceSagitalT3(int value);

    void slotReadDicomPlanning(QString m_qstrDcmFull, QString multFem, QString multTib,QString m_qsSelectedKnee);

private:

    bool m_boolRemoveActors;

    vtkSmartPointer<vtkDICOMImageReader> dcmReaderF = vtkSmartPointer<vtkDICOMImageReader>::New();
    vtkSmartPointer<vtkDICOMImageReader> dcmReaderT = vtkSmartPointer<vtkDICOMImageReader>::New();

    vtkNew<vtkImageData> VolumeDataf;
    vtkNew<vtkOpenGLGPUVolumeRayCastMapper> m_pvtkVolumeMapperf;
    vtkSmartPointer<vtkVolume> m_pvtkVolumef = vtkSmartPointer<vtkVolume>::New();
    vtkNew<vtkVolumeProperty> m_pvtkVolumePropertyf;
    vtkNew<vtkColorTransferFunction> m_pvtkColorTransferFunctionf;
    vtkNew<vtkPiecewiseFunction> m_pvtkOpacityTransferFunctionf;
    vtkNew<vtkPiecewiseFunction> m_pvtkVolumeScalarOpacityf;
    vtkNew<vtkPiecewiseFunction> m_pvtkVolumeGradientOpacityf;

    vtkNew<vtkImageData> VolumeDatat;
    vtkNew<vtkOpenGLGPUVolumeRayCastMapper> m_pvtkVolumeMappert;
    vtkNew<vtkVolume> m_pvtkVolumet;
    vtkNew<vtkVolumeProperty> m_pvtkVolumePropertyt;
    vtkNew<vtkColorTransferFunction> m_pvtkColorTransferFunctiont;
    vtkNew<vtkPiecewiseFunction> m_pvtkOpacityTransferFunctiont;
    vtkNew<vtkPiecewiseFunction> m_pvtkVolumeScalarOpacityt;
    vtkNew<vtkPiecewiseFunction> m_pvtkVolumeGradientOpacityt;

    vtkSmartPointer<vtkActor> threeDboneResectionCoronal(vtkImagePlaneWidget *planeWidget, vtkGenericOpenGLRenderWindow *volumeOpenglRenWin,
                                                         vtkRenderer* volRenderer, vtkImageData* VolumeDataCoronal, int extend[6], double spacing[3],  vtkVolume* volumeCoronal,
    vtkPolyData* polydata);
    vtkSmartPointer<vtkActor> threeDboneResectionAxial(vtkImagePlaneWidget *planeWidget, vtkGenericOpenGLRenderWindow *volumeOpenglRenWin,
                                                       vtkRenderer* volRenderer, vtkImageData* VolumeDataAxial, int extent[6], double spacing[3], vtkVolume* volumeAxial, int dir);
    vtkSmartPointer<vtkActor> threeDboneResectionSagital(vtkImagePlaneWidget *planeWidget, vtkGenericOpenGLRenderWindow *volumeOpenglRenWin,
                                                         vtkRenderer* volRenderer, vtkImageData* VolumeDataCoronal, int extent[6], double spacing[3], vtkVolume* volumeCoronal);

    vtkSmartPointer<vtkImagePlaneWidget>  planeWidgetCoronalF;
    vtkSmartPointer<vtkImagePlaneWidget>  planeWidgetCoronalT;
    vtkSmartPointer<vtkImagePlaneWidget>  planeWidgetSagitalF;
    vtkSmartPointer<vtkImagePlaneWidget>  planeWidgetSagitalT;
    vtkSmartPointer<vtkImagePlaneWidget>  planeWidgetAxialF;
    vtkSmartPointer<vtkImagePlaneWidget>  planeWidgetAxialT;



    int extentFemur[6];
    int extentTibia[6];





    // Fetch color level and window from the viewer
    //    double colorLevel = -500; //  ideal -700, 1500
    //    double colorWindow = 1000;

    double lowerBound = -1000; // colorLevel - (colorWindow / 2.0); // -1000
    double upperBound = -500; // colorLevel + (colorWindow / 2.0); // -500

    vtkSmartPointer<vtkLookupTable> lookupTable = vtkSmartPointer<vtkLookupTable>::New();

    vtkSmartPointer<vtkVolume> volumeAxialF = vtkSmartPointer<vtkVolume>::New();
    vtkSmartPointer<vtkVolume> volumeAxialT = vtkSmartPointer<vtkVolume>::New();

    vtkSmartPointer<vtkVolume> volumeCoronalF = vtkSmartPointer<vtkVolume>::New();
    vtkSmartPointer<vtkVolume> volumeCoronalT = vtkSmartPointer<vtkVolume>::New();

    vtkSmartPointer<vtkVolume> volumeSagtalF = vtkSmartPointer<vtkVolume>::New();
    vtkSmartPointer<vtkVolume> volumeSagtalT = vtkSmartPointer<vtkVolume>::New();

    bool firsttimeCor = true;
    bool firsttimeSag = true;
    bool firsttimeAx = true;

    //    vtkSmartPointer<vtkActor>m_corActorF =  vtkSmartPointer<vtkActor>::New() ;
    //    vtkSmartPointer<vtkActor>m_corActorT =  vtkSmartPointer<vtkActor>::New();
    //    vtkSmartPointer<vtkActor>m_axActorF =  vtkSmartPointer<vtkActor>::New() ;
    //    vtkSmartPointer<vtkActor>m_axActorT =  vtkSmartPointer<vtkActor>::New();
    //    vtkSmartPointer<vtkActor>m_SagActorF =  vtkSmartPointer<vtkActor>::New() ;
    //    vtkSmartPointer<vtkActor>m_SagActorT =  vtkSmartPointer<vtkActor>::New();

};

#endif // SLICEVIEW_H
