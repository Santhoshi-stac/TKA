#include "sliceview.h"

SliceView::SliceView(QObject *parent) : QObject(parent)
{
    //    for( int i=0;i<6;i++)
    //    {
    //        m_renderWindow[i]=  vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    //        m_renderer[i]=vtkSmartPointer<vtkRenderer>::New();
    //    }



    planeWidgetCoronalF = vtkSmartPointer<vtkImagePlaneWidget>::New();
    planeWidgetCoronalT = vtkSmartPointer<vtkImagePlaneWidget>::New();
    planeWidgetSagitalF = vtkSmartPointer<vtkImagePlaneWidget>::New();
    planeWidgetSagitalT = vtkSmartPointer<vtkImagePlaneWidget>::New();
    planeWidgetAxialF = vtkSmartPointer<vtkImagePlaneWidget>::New();
    planeWidgetAxialT = vtkSmartPointer<vtkImagePlaneWidget>::New();

    lookupTable->SetTableRange(lowerBound, upperBound); // Set the dynamic range
    lookupTable->SetValueRange(0,1);              // Intensity range (adjust as needed)
    lookupTable->SetSaturationRange(0.0, 0.0);         // Grayscale
    lookupTable->SetRampToSCurve();                    // Linear mapping
    //    lookupTable->SetRampToLinear();
    lookupTable->SetAlphaRange(0,1);
    lookupTable->Build();

}

void  SliceView::ReadDicomPlanningFunc(QString folderNameDICOMF, QString folderNameDICOMT)
{
    qDebug()<<"input dcm in sliceview :: "<<folderNameDICOMF<<folderNameDICOMT;

    dcmReaderF->SetDirectoryName(folderNameDICOMF.toUtf8().constData());
    dcmReaderF->Update();

    dcmReaderT->SetDirectoryName(folderNameDICOMT.toUtf8().constData());
    dcmReaderT->Update();

    int extent[6];
    dcmReaderF->GetOutput()->GetExtent(extent);
    numberOfSlicesAxial = extent[5] - extent[4] + 1; // Calculate the number of slices
    numberOfSlicesCoronal = extent[1]+1;
    numberOfSlicesSagital = extent[3]+1;

    m_volFemurCor = VolumeRenderFemur(dcmReaderF);
    m_volFemurAx = VolumeRenderFemur(dcmReaderF);
    m_volFemurSag = VolumeRenderFemur(dcmReaderF);
    m_volTibiaCor = VolumeRenderTibia(dcmReaderT);
    m_volTibiaAx = VolumeRenderTibia(dcmReaderT);
    m_volTibiaSag = VolumeRenderTibia(dcmReaderT);
}

void SliceView::slotReadDicomPlanning(QString m_qstrDcmFull, QString multFem, QString multTib,QString m_qsSelectedKnee)
{
    //      QString folderNameDICOMF = QDir::currentPath() + "/MLSegmentation_v4/output/Femur";
    //      QString folderNameDICOMT = QDir::currentPath() + "/MLSegmentation_v4/output/Tibia";

    ReadDicomPlanningFunc(multFem,multTib);
}

vtkSmartPointer<vtkVolume> SliceView::VolumeRenderFemur(vtkDICOMImageReader* volreader)
{

    vtkSmartPointer<vtkImageGaussianSmooth> gaussianSmooth = vtkSmartPointer<vtkImageGaussianSmooth>::New();
    gaussianSmooth->SetInputConnection(volreader->GetOutputPort());
    gaussianSmooth->SetStandardDeviations(.5,.5,.5);
    gaussianSmooth->SetRadiusFactors(2,2,2);
    gaussianSmooth->Update();
    VolumeDataf->DeepCopy(gaussianSmooth->GetOutput());

    /// vr for visualisation purpose
    //    VolumeDataf->DeepCopy(volreader->GetOutput());
    m_pvtkVolumeMapperf->SetInputData(VolumeDataf);

    VolumeDataf->GetExtent(extentFemur);
    VolumeDataf->GetSpacing(spacingFemur);

    m_pvtkVolumef->SetMapper(m_pvtkVolumeMapperf);
    m_pvtkVolumef->SetProperty(m_pvtkVolumePropertyf);

    m_pvtkColorTransferFunctionf->RemoveAllPoints();  // Clear existing points
    m_pvtkColorTransferFunctionf->AddRGBPoint(-1000, 0.0, 0.0, 0.0);    // air
    m_pvtkColorTransferFunctionf->AddRGBPoint(-800, 1, 1, 1);     // background
    m_pvtkColorTransferFunctionf->AddRGBPoint(-600, 1, 1, 1);     // soft tissue
    m_pvtkColorTransferFunctionf->AddRGBPoint(-400, 1, 1, 1);     // bone start
    m_pvtkColorTransferFunctionf->AddRGBPoint(-200, 1.0, 1.0, 1.0);     // bone
    m_pvtkColorTransferFunctionf->AddRGBPoint(0, 1.0, 1.0, 1.0);        // bone

    // Modified gradient opacity function
    m_pvtkVolumeGradientOpacityf->RemoveAllPoints();
    m_pvtkVolumeGradientOpacityf->AddPoint(-1000, 0.0);
    m_pvtkVolumeGradientOpacityf->AddPoint(-800, 1);
    m_pvtkVolumeGradientOpacityf->AddPoint(-600, 1);
    m_pvtkVolumeGradientOpacityf->AddPoint(-400, 1);
    m_pvtkVolumeGradientOpacityf->AddPoint(-200, 1);
    m_pvtkVolumeGradientOpacityf->AddPoint(0, 1.0);

    // Modified scalar opacity function
    m_pvtkVolumeScalarOpacityf->RemoveAllPoints();
    m_pvtkVolumeScalarOpacityf->AddPoint(-1000, 0.0);
    m_pvtkVolumeScalarOpacityf->AddPoint(-800, 1);
    m_pvtkVolumeScalarOpacityf->AddPoint(-600, 1);
    m_pvtkVolumeScalarOpacityf->AddPoint(-400, 1);
    m_pvtkVolumeScalarOpacityf->AddPoint(-200, 1);
    m_pvtkVolumeScalarOpacityf->AddPoint(0, 1.0);

    // Modify these properties for better visualization
    m_pvtkVolumePropertyf->SetAmbient(0.8);    // Increased ambient
    m_pvtkVolumePropertyf->SetDiffuse(0.4);    // Increased diffuse
    m_pvtkVolumePropertyf->SetSpecular(0.0);   // Reduced specular

    m_pvtkVolumePropertyf->SetColor(m_pvtkColorTransferFunctionf);
    m_pvtkVolumePropertyf->SetGradientOpacity(m_pvtkVolumeGradientOpacityf);
    m_pvtkVolumePropertyf->SetScalarOpacity(m_pvtkVolumeScalarOpacityf);
    m_pvtkVolumePropertyf->ShadeOn();
    m_pvtkVolumePropertyf->SetInterpolationTypeToLinear();
    m_pvtkVolumeMapperf->SetBlendModeToComposite();

    return m_pvtkVolumef;
}



vtkSmartPointer<vtkVolume> SliceView::VolumeRenderTibia(vtkDICOMImageReader* volreader)
{

    /// vr for visualisation purpose

    vtkSmartPointer<vtkImageGaussianSmooth> gaussianSmooth = vtkSmartPointer<vtkImageGaussianSmooth>::New();
    gaussianSmooth->SetInputConnection(volreader->GetOutputPort());
    gaussianSmooth->SetStandardDeviations(.5,.5,.5);
    gaussianSmooth->SetRadiusFactors(2,2,2);
    gaussianSmooth->Update();
    VolumeDatat->DeepCopy(gaussianSmooth->GetOutput());


    //    VolumeDatat->DeepCopy(volreader->GetOutput());
    m_pvtkVolumeMappert->SetInputData(VolumeDatat);

    VolumeDatat->GetExtent(extentTibia);
    VolumeDatat->GetSpacing(spacingTibia);

    m_pvtkVolumet->SetMapper(m_pvtkVolumeMappert);
    m_pvtkVolumet->SetProperty(m_pvtkVolumePropertyt);

    m_pvtkColorTransferFunctiont->RemoveAllPoints();  // Clear existing points
    m_pvtkColorTransferFunctiont->AddRGBPoint(-1000, 0.0, 0.0, 0.0);    // air
    m_pvtkColorTransferFunctiont->AddRGBPoint(-800, 1, 1, 1);     // background
    m_pvtkColorTransferFunctiont->AddRGBPoint(-600, 1, 1, 1);     // soft tissue
    m_pvtkColorTransferFunctiont->AddRGBPoint(-400, 1, 1, 1);     // bone start
    m_pvtkColorTransferFunctiont->AddRGBPoint(-200, 1.0, 1.0, 1.0);     // bone
    m_pvtkColorTransferFunctiont->AddRGBPoint(0, 1.0, 1.0, 1.0);        // bone

    // Modified gradient opacity function
    m_pvtkVolumeGradientOpacityt->RemoveAllPoints();
    m_pvtkVolumeGradientOpacityt->AddPoint(-1000, 0.0);
    m_pvtkVolumeGradientOpacityt->AddPoint(-800, 1);
    m_pvtkVolumeGradientOpacityt->AddPoint(-500, 1);
    m_pvtkVolumeGradientOpacityt->AddPoint(-600, 1);
    m_pvtkVolumeGradientOpacityt->AddPoint(-400, 1);
    m_pvtkVolumeGradientOpacityt->AddPoint(0, 1.0);

    // Modified scalar opacity function
    m_pvtkVolumeScalarOpacityt->RemoveAllPoints();
    m_pvtkVolumeScalarOpacityt->AddPoint(-1000, 0.0);
    m_pvtkVolumeScalarOpacityt->AddPoint(-800, 1);
    m_pvtkVolumeScalarOpacityt->AddPoint(-500, 1);
    m_pvtkVolumeScalarOpacityt->AddPoint(-600, 1);
    m_pvtkVolumeScalarOpacityt->AddPoint(-400, 1);
    m_pvtkVolumeScalarOpacityt->AddPoint(-200, 1);
    m_pvtkVolumeScalarOpacityt->AddPoint(0, 1.0);

    // Modify these properties for better visualization
    m_pvtkVolumePropertyt->SetAmbient(0.8);    // Increased ambient
    m_pvtkVolumePropertyt->SetDiffuse(0.4);    // Increased diffuse
    m_pvtkVolumePropertyt->SetSpecular(0.0);   // Reduced specular

    m_pvtkVolumePropertyt->SetColor(m_pvtkColorTransferFunctiont);
    m_pvtkVolumePropertyt->SetGradientOpacity(m_pvtkVolumeGradientOpacityt);
    m_pvtkVolumePropertyt->SetScalarOpacity(m_pvtkVolumeScalarOpacityt);
    m_pvtkVolumePropertyt->ShadeOn();
    m_pvtkVolumePropertyt->SetInterpolationTypeToLinear();
    m_pvtkVolumeMappert->SetBlendModeToComposite();

    return m_pvtkVolumet;
}
void SliceView::sliceCoronalT1(int value)
{
    m_renderer[3]->RemoveVolume(m_volTibiaCor);

    planeWidgetCoronalT->SetSliceIndex(value);
    planeWidgetCoronalT->UpdatePlacement();

    if (boolLoadImplant){
        m_corSlicedImplantT = sliceImplant(m_implantPolydataTC,3, m_corSlicedImplantT);
    }
//    else {
//        qDebug()<<" removing implant ******************  ";
//        m_renderer[3]->RemoveActor(m_corSlicedImplantT);
//    }

    if (!m_renderer[3]->HasViewProp(m_corSlicedImplantT)){
        m_renderer[3]->AddActor(m_corSlicedImplantT);
    }

    // remove previous slice image from renderer
    m_renderer[3]->RemoveActor(m_corActorT);

    m_corActorT = threeDboneResectionCoronal(planeWidgetCoronalT, m_renderWindow[3], m_renderer[3], VolumeDatat, extentTibia,
            spacingTibia, volumeCoronalT, m_tibiaPolydata);


    if (!m_renderer[3]->HasViewProp(m_corActorT)) {
        m_renderer[3]->AddViewProp(m_corActorT);
    }

    m_renderer[3]->Render();
    m_renderWindow[3]->Render();

}
void SliceView::sliceCoronalF1(int value)
{

    m_renderer[0]->RemoveVolume(m_volFemurCor);
    // update plane widget slice
    planeWidgetCoronalF->SetSliceIndex(value);
    planeWidgetCoronalF->UpdatePlacement();

    if (boolLoadImplant){
        m_corSlicedImplantF = sliceImplant(m_implantPolydataFC,0, m_corSlicedImplantF);
    }

    if (!m_renderer[0]->HasViewProp(m_corSlicedImplantF)){
        m_renderer[0]->AddActor(m_corSlicedImplantF);
    }


    // remove previous slice image from renderer
    m_renderer[0]->RemoveActor(m_corActorF);

    // create slice image and cropped volume
    m_corActorF = threeDboneResectionCoronal(planeWidgetCoronalF, m_renderWindow[0], m_renderer[0], VolumeDataf, extentFemur,
            spacingFemur, volumeCoronalF, m_femurPolydata);


    // add actor to renderer if it was not present
    if (!m_renderer[0]->HasViewProp(m_corActorF)) {
        m_renderer[0]->AddViewProp(m_corActorF);
    }

    // render
    m_renderer[0]->Render();
    m_renderWindow[0]->Render();

}



void SliceView::sliceAxialF2(int value)
{

    m_renderer[1]->RemoveVolume(m_volFemurAx);

    double maxVal = std::max(m_femurSlices, m_tibiaSlices);
    double minVal = std::min(m_femurSlices, m_tibiaSlices);
    double diffslices = (maxVal - minVal);

    qDebug()<<" vals "<<maxVal<<minVal<<diffslices;
    qDebug()<<" fem - tib slices "<<value<<numberOfSlicesAxial - value;


    if (m_femurSlices > m_tibiaSlices)
    {
        planeWidgetAxialF->SetSliceIndex(value);
        planeWidgetAxialT->SetSliceIndex(numberOfSlicesAxial- value /*+ static_cast<int>(diffslices)*/);
    }
    else {
        planeWidgetAxialF->SetSliceIndex(value);
        planeWidgetAxialT->SetSliceIndex(numberOfSlicesAxial- value);
    }

    planeWidgetAxialF->UpdatePlacement();
    planeWidgetAxialT->UpdatePlacement();


    if (boolLoadImplant){
        m_axSlicedImplantF = sliceImplant(m_implantPolydataFA,1, m_axSlicedImplantF);
        //    m_axSlicedImplantT = sliceImplant(m_implantPolydataTA,4, m_axSlicedImplantT);
    }

    if (!m_renderer[1]->HasViewProp(m_axSlicedImplantF)){
        m_renderer[1]->AddActor(m_axSlicedImplantF);
    }

    //    if (!m_renderer[4]->HasViewProp(m_axSlicedImplantT)){
    //        m_renderer[4]->AddActor(m_axSlicedImplantT);
    //    }





    // remove previous slice image from renderer
    m_renderer[1]->RemoveActor(m_axActorF);
    //  m_renderer[4]->RemoveActor(m_axActorT);


    vtkSmartPointer<vtkExtractVOI> extractVOIfem = vtkSmartPointer<vtkExtractVOI>::New();
    // vtkSmartPointer<vtkExtractVOI> extractVOItib = vtkSmartPointer<vtkExtractVOI>::New();

    extractVOIfem->SetInputData(VolumeDataf);
    //  extractVOItib->SetInputData(VolumeDatat);

    m_axActorF = threeDboneResectionAxial(planeWidgetAxialF, m_renderWindow[1], m_renderer[1],VolumeDataf, extentFemur, spacingFemur, volumeAxialF, 0);
    //  m_axActorT = threeDboneResectionAxial(planeWidgetAxialT, m_renderWindow[4], m_renderer[4], VolumeDatat, extentTibia, spacingTibia, volumeAxialT, 1);


    // add actor to renderer if it was not present
    if (!m_renderer[1]->HasViewProp(m_axActorF)) {
        m_renderer[1]->AddViewProp(m_axActorF);
    }

    //    if (!m_renderer[4]->HasViewProp(m_axActorT)) {
    //        m_renderer[4]->AddViewProp(m_axActorT);
    //    }

    // render
    m_renderer[1]->Render();
    m_renderWindow[1]->Render();
    //    m_renderer[4]->Render();
    //    m_renderWindow[4]->Render();

    firsttimeAx = false;

}

void SliceView::sliceAxialT2(int value)
{
    m_renderer[4]->RemoveVolume(m_volTibiaAx);
    //  m_renderer[1]->RemoveVolume(m_volFemurAx);





    double maxVal = std::max(m_femurSlices, m_tibiaSlices);
    double minVal = std::min(m_femurSlices, m_tibiaSlices);
    double diffslices = (maxVal - minVal);

    qDebug()<<" vals "<<maxVal<<minVal<<diffslices;
    qDebug()<<" fem - tib slices "<<value<<numberOfSlicesAxial - value;


    if (m_femurSlices > m_tibiaSlices)
    {
        planeWidgetAxialF->SetSliceIndex(value);
        planeWidgetAxialT->SetSliceIndex(numberOfSlicesAxial- value /*+ static_cast<int>(diffslices)*/);
    }
    else {
        planeWidgetAxialF->SetSliceIndex(value);
        planeWidgetAxialT->SetSliceIndex(numberOfSlicesAxial- value);
    }

    planeWidgetAxialF->UpdatePlacement();
    planeWidgetAxialT->UpdatePlacement();


    if (boolLoadImplant){
        //     m_axSlicedImplantF = sliceImplant(m_implantPolydataFA,1, m_axSlicedImplantF);
        m_axSlicedImplantT = sliceImplant(m_implantPolydataTA,4, m_axSlicedImplantT);
    }

    //    if (!m_renderer[1]->HasViewProp(m_axSlicedImplantF)){
    //        m_renderer[1]->AddActor(m_axSlicedImplantF);
    //    }

    if (!m_renderer[4]->HasViewProp(m_axSlicedImplantT)){
        m_renderer[4]->AddActor(m_axSlicedImplantT);
    }





    // remove previous slice image from renderer
    // m_renderer[1]->RemoveActor(m_axActorF);
    m_renderer[4]->RemoveActor(m_axActorT);


    //  vtkSmartPointer<vtkExtractVOI> extractVOIfem = vtkSmartPointer<vtkExtractVOI>::New();
    vtkSmartPointer<vtkExtractVOI> extractVOItib = vtkSmartPointer<vtkExtractVOI>::New();

    // extractVOIfem->SetInputData(VolumeDataf);
    extractVOItib->SetInputData(VolumeDatat);

    //  m_axActorF = threeDboneResectionAxial(planeWidgetAxialF, m_renderWindow[1], m_renderer[1],VolumeDataf, extentFemur, spacingFemur, volumeAxialF, 0);
    m_axActorT = threeDboneResectionAxial(planeWidgetAxialT, m_renderWindow[4], m_renderer[4], VolumeDatat, extentTibia, spacingTibia, volumeAxialT, 1);


    // add actor to renderer if it was not present
    //    if (!m_renderer[1]->HasViewProp(m_axActorF)) {
    //        m_renderer[1]->AddViewProp(m_axActorF);
    //    }

    if (!m_renderer[4]->HasViewProp(m_axActorT)) {
        m_renderer[4]->AddViewProp(m_axActorT);
    }

    // render
    //    m_renderer[1]->Render();
    //    m_renderWindow[1]->Render();
    m_renderer[4]->Render();
    m_renderWindow[4]->Render();

    firsttimeAx = false;

}



void SliceView::sliceSagitalF3(int value)
{

    //  m_renderer[5]->RemoveVolume(m_volTibiaSag);
    m_renderer[2]->RemoveVolume(m_volFemurSag);




    planeWidgetSagitalF->SetSliceIndex(value);
    planeWidgetSagitalF->UpdatePlacement();
    //    planeWidgetSagitalT->SetSliceIndex(value);
    //    planeWidgetSagitalT->UpdatePlacement();

    if (boolLoadImplant){
        m_sagSlicedImplantF = sliceImplant(m_implantPolydataFS,2, m_sagSlicedImplantF);
        //  m_sagSlicedImplantT = sliceImplant(m_implantPolydataTS,5, m_sagSlicedImplantT);
    }

    if (!m_renderer[2]->HasViewProp(m_sagSlicedImplantF)){
        m_renderer[2]->AddActor(m_sagSlicedImplantF);
    }

    //    if (!m_renderer[5]->HasViewProp(m_sagSlicedImplantT)){
    //        m_renderer[5]->AddActor(m_sagSlicedImplantT);

    //    }




    // remove previous slice image from renderer
    m_renderer[2]->RemoveActor(m_SagActorF);
    //  m_renderer[5]->RemoveActor(m_SagActorT);


    m_SagActorF = threeDboneResectionSagital(planeWidgetSagitalF, m_renderWindow[2], m_renderer[2],VolumeDataf, extentFemur, spacingFemur, volumeSagtalF);
    //  m_SagActorT = threeDboneResectionSagital(planeWidgetSagitalT, m_renderWindow[5], m_renderer[5], VolumeDatat, extentTibia, spacingTibia, volumeSagtalT);

    // add actor to renderer if it was not present
    if (!m_renderer[2]->HasViewProp(m_SagActorF)) {
        m_renderer[2]->AddViewProp(m_SagActorF);
    }

    //    if (!m_renderer[5]->HasViewProp(m_SagActorT)) {
    //        m_renderer[5]->AddViewProp(m_SagActorT);
    //    }

    // render
    m_renderer[2]->Render();
    m_renderWindow[2]->Render();
    //    m_renderer[5]->Render();
    //    m_renderWindow[5]->Render();

}
void SliceView::sliceSagitalT3(int value)
{

    m_renderer[5]->RemoveVolume(m_volTibiaSag);
    //m_renderer[2]->RemoveVolume(m_volFemurSag);




    //  planeWidgetSagitalF->SetSliceIndex(value);
    //   planeWidgetSagitalF->UpdatePlacement();
    planeWidgetSagitalT->SetSliceIndex(value);
    planeWidgetSagitalT->UpdatePlacement();

    if (boolLoadImplant){
        // m_sagSlicedImplantF = sliceImplant(m_implantPolydataFS,2, m_sagSlicedImplantF);
        m_sagSlicedImplantT = sliceImplant(m_implantPolydataTS,5, m_sagSlicedImplantT);
    }

    //    if (!m_renderer[2]->HasViewProp(m_sagSlicedImplantF)){
    //        m_renderer[2]->AddActor(m_sagSlicedImplantF);
    //    }

    if (!m_renderer[5]->HasViewProp(m_sagSlicedImplantT)){
        m_renderer[5]->AddActor(m_sagSlicedImplantT);

    }




    // remove previous slice image from renderer
    //  m_renderer[2]->RemoveActor(m_SagActorF);
    m_renderer[5]->RemoveActor(m_SagActorT);


    //  m_SagActorF = threeDboneResectionSagital(planeWidgetSagitalF, m_renderWindow[2], m_renderer[2],VolumeDataf, extentFemur, spacingFemur, volumeSagtalF);
    m_SagActorT = threeDboneResectionSagital(planeWidgetSagitalT, m_renderWindow[5], m_renderer[5], VolumeDatat, extentTibia, spacingTibia, volumeSagtalT);

    // add actor to renderer if it was not present
    //    if (!m_renderer[2]->HasViewProp(m_SagActorF)) {
    //        m_renderer[2]->AddViewProp(m_SagActorF);
    //    }

    if (!m_renderer[5]->HasViewProp(m_SagActorT)) {
        m_renderer[5]->AddViewProp(m_SagActorT);
    }

    // render
    //    m_renderer[2]->Render();
    //    m_renderWindow[2]->Render();
    m_renderer[5]->Render();
    m_renderWindow[5]->Render();

}




void SliceView::onRenderersUpdated(vtkSmartPointer<vtkRenderer> renderer_tka[6])
{
    qDebug()<<" updating renderers for 2d view ";
    for (int i = 0; i < 6; ++i) {
        if (renderer_tka[i]) {
            m_renderer[i] = renderer_tka[i];
        }
    }
}


void SliceView::onRendererWindowsUpdated(vtkSmartPointer<vtkGenericOpenGLRenderWindow> rendererWindow[6])
{
    qDebug()<<" updating render windows for 2d view ";

    for (int i = 0; i < 6; ++i) {
        if (rendererWindow[i]) {
            m_renderWindow[i] = rendererWindow[i];
        }
    }
}


vtkSmartPointer<vtkActor> SliceView::threeDboneResectionAxial(vtkImagePlaneWidget *planeWidget, vtkGenericOpenGLRenderWindow *volumeOpenglRenWin,
                                                                   vtkRenderer* volRenderer, vtkImageData* VolumeDataAxial, int extent[6], double spacing[3], vtkVolume* volumeAxial, int dir)
{

    double axialElements[16] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };
    vtkSmartPointer<vtkMatrix4x4> reslicematrixax = vtkSmartPointer<vtkMatrix4x4>::New();
    reslicematrixax->DeepCopy(axialElements);

    double plane_origin[3];
    planeWidget->GetOrigin(plane_origin);
    double plane_p1[3];
    planeWidget->GetPoint1(plane_p1);
    double plane_p2[3];
    planeWidget->GetPoint2(plane_p2);
    double plane_center[3];
    planeWidget->GetCenter(plane_center);


    // Create the extract VOI filter with proper bounds checking
    vtkSmartPointer<vtkExtractVOI> extractVOI = vtkSmartPointer<vtkExtractVOI>::New();
    extractVOI->SetInputData(VolumeDataAxial);
    int zMin = std::max(extent[4], static_cast<int>(plane_p2[2] / spacing[2]));
    int zMax = std::min(extent[5], numberOfSlicesAxial - 1);
    if (dir == 0){
        extractVOI->SetVOI(extent[0], extent[1], extent[2], extent[3], 0, zMin);
    }
    else {
        extractVOI->SetVOI(extent[0], extent[1], extent[2], extent[3], zMin, zMax);
    }
    extractVOI->Modified();

    vtkImageData* extractedData = extractVOI->GetOutput();

    vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper> volumeMapper = vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper>::New();
    volumeMapper->SetInputData(extractedData);

    volumeAxial->SetMapper(volumeMapper);
    volumeAxial->SetProperty(m_pvtkVolumePropertyt);

    if (!volRenderer->HasViewProp(volumeAxial)) {
        qDebug()<<" axial volume added once ";
        volRenderer->AddVolume(volumeAxial);
    }


    vtkSmartPointer<vtkImageReslice> resliceax = vtkSmartPointer<vtkImageReslice>::New();
    resliceax->SetInputConnection(extractVOI->GetOutputPort());
    resliceax->SetOutputDimensionality(2);
    resliceax->SetResliceAxes(reslicematrixax);
    resliceax->SetResliceAxesOrigin(plane_center);
    resliceax->Modified();

    vtkSmartPointer<vtkExtractVOI> extractaxpos = vtkSmartPointer<vtkExtractVOI>::New();
    extractaxpos->RemoveAllInputs();
    extractaxpos->SetInputConnection(resliceax->GetOutputPort());
    extractaxpos->SetVOI(extent[0], extent[1], extent[2], extent[3], 0, 0); // axial

    vtkSmartPointer<vtkPlaneSource> planesourceax = vtkSmartPointer<vtkPlaneSource>::New();
    planesourceax->SetXResolution(1);
    planesourceax->SetYResolution(1);
    planesourceax->SetOrigin(plane_origin);
    planesourceax->SetPoint1(plane_p1);
    planesourceax->SetPoint2(plane_p2);
    planesourceax->Modified();

    vtkSmartPointer<vtkOpenGLPolyDataMapper> mapax = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    mapax->SetInputConnection(planesourceax->GetOutputPort());
    mapax->UpdateWholeExtent();

    vtkSmartPointer<vtkTexture> textureax = vtkSmartPointer<vtkTexture>::New();
    textureax->SetInputConnection(extractaxpos->GetOutputPort());
    textureax->InterpolateOn();
    textureax->SetLookupTable(lookupTable);
    textureax->UpdateWholeExtent();

    vtkSmartPointer<vtkActor> actorAx = vtkSmartPointer<vtkActor>::New();
    actorAx->SetMapper(mapax);
    actorAx->GetMapper()->SetResolveCoincidentTopologyToPolygonOffset();
    actorAx->GetMapper()->SetResolveCoincidentTopologyPolygonOffsetParameters(0.1, -1.0);
    actorAx->SetTexture(textureax);
    actorAx->GetProperty()->SetOpacity(1);
    actorAx->SetPosition(plane_origin[0]/spacing[0],plane_origin[1]/spacing[1],0);
    actorAx->SetOrientation(0.0, 0.0, 0.0);

    return actorAx;
}



vtkSmartPointer<vtkActor> SliceView::threeDboneResectionCoronal(vtkImagePlaneWidget *planeWidget, vtkGenericOpenGLRenderWindow *volumeOpenglRenWin,
                                                                     vtkRenderer* volRenderer, vtkImageData* VolumeDataCoronal, int extent[6], double spacing[3], vtkVolume* volumeCoronal, vtkPolyData* polydataBone)
{

    double coronalElements[16] = {
        0, 1, 0, 0,
        0, 0, 1, 0,
        1, 0, 0, 0,
        0, 0, 0, 1
    };
    vtkSmartPointer<vtkMatrix4x4> reslicematrixcor = vtkSmartPointer<vtkMatrix4x4>::New();
    reslicematrixcor->DeepCopy(coronalElements);

    double plane_origin[3];
    planeWidget->GetOrigin(plane_origin);
    double plane_p1[3];
    planeWidget->GetPoint1(plane_p1);
    double plane_p2[3];
    planeWidget->GetPoint2(plane_p2);
    double plane_center[3];
    planeWidget->GetCenter(plane_center);


    vtkSmartPointer<vtkExtractVOI> extractVOI = vtkSmartPointer<vtkExtractVOI>::New();
    extractVOI->SetInputData(VolumeDataCoronal);
    int yMin = std::max(extent[2], static_cast<int>(plane_p1[1] / spacing[1]));

    //----------Add for testing added on 28-01-25--------------

    int zMin = std::max(extent[4], static_cast<int>(plane_origin[2] / spacing[2]));
    int zMax = std::min(extent[5], static_cast<int>(plane_p1[2] / spacing[2]));
    extractVOI->SetVOI(extent[0], extent[1], 0, yMin, zMin, zMax);
    extractVOI->Modified();


    //------commented for testing----------------
//    int zMax = std::min(extent[5], numberOfSlicesCoronal - 1);

//    extractVOI->SetVOI(extent[0], extent[1], 0, yMin, extent[4], zMax);
//    extractVOI->Modified();
  //---------------------------------
    vtkImageData* extractedData = extractVOI->GetOutput();

    vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper> volumeMapper = vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper>::New();
    volumeMapper->SetInputData(extractedData);

    volumeCoronal->SetMapper(volumeMapper);
    volumeCoronal->SetProperty(m_pvtkVolumePropertyt);

    if (!volRenderer->HasViewProp(volumeCoronal)) {
        qDebug()<<" volumeCoronal  added once ";
        volRenderer->AddVolume(volumeCoronal);
    }



    //                                            // Apply Box Clipping to the Surface Data
    //                                            vtkSmartPointer<vtkBox> m_clipAxialSTL = vtkSmartPointer<vtkBox>::New();
    //                                               vtkSmartPointer<vtkClipPolyData> m_clipAxialSTLclipper = vtkSmartPointer<vtkClipPolyData>::New();
    //                                               vtkSmartPointer<vtkPolyDataMapper> m_clipAxialSTLmapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    //                                               vtkSmartPointer<vtkActor> m_clipAxialSTLactor = vtkSmartPointer<vtkActor>::New();
    //                                               vtkSmartPointer<vtkActor> m_clipAxialSTLactorfilled = vtkSmartPointer<vtkActor>::New();

    //                                               double bounds[6];
    //                                               bounds[0] = extent[0] * spacing[0];
    //                                                       bounds[1] = extent[1] * spacing[0];
    //                                                       bounds[2] = 0;
    //                                                       bounds[3] = yMin * spacing[1];
    //                                                       bounds[4] = extent[4] * spacing[2];
    //                                                       bounds[5] = zMax * spacing[2];

    //                                               m_clipAxialSTL->SetBounds(bounds);

    //                                                   m_clipAxialSTLclipper->SetInputData(polydataBone);
    //                                                   m_clipAxialSTLclipper->SetClipFunction(m_clipAxialSTL);
    //                                                   m_clipAxialSTLclipper->InsideOutOff();
    //                                                   m_clipAxialSTLclipper->Update();

    //                                               m_clipAxialSTLmapper->SetInputConnection(m_clipAxialSTLclipper->GetOutputPort());

    //                                               m_clipAxialSTLactor->SetMapper(m_clipAxialSTLmapper);
    //                                               m_clipAxialSTLactor->GetProperty()->SetColor(1.0, 1.0, 1.0);  // White surface
    //                                               m_clipAxialSTLactor->GetProperty()->SetOpacity(1.0);

    //                                               // Add the Actor to the Renderer
    //                                               volRenderer->AddActor(m_clipAxialSTLactor);

    //                                               vtkSmartPointer<vtkFillHolesFilter> fillHolesBone = vtkSmartPointer<vtkFillHolesFilter>::New();
    //                                                  vtkSmartPointer<vtkTriangleFilter> triangleFilterBone = vtkSmartPointer<vtkTriangleFilter>::New();
    //                                                  vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFilterBone = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    //                                                  vtkSmartPointer<vtkPolyDataMapper> m_clipAxialSTLmapperfilled = vtkSmartPointer<vtkPolyDataMapper>::New();

    //                                               fillHolesBone->SetInputConnection(m_clipAxialSTLclipper->GetOutputPort());
    //                                                   fillHolesBone->SetHoleSize(1000.0);  // Adjust hole size as needed
    //                                                   fillHolesBone->Update();

    //                                                   triangleFilterBone->SetInputConnection(fillHolesBone->GetOutputPort());
    //                                                   triangleFilterBone->Update();

    //                                                   // Smooth the Filled Surface
    //                                                   smoothFilterBone->SetInputConnection(triangleFilterBone->GetOutputPort());
    //                                                   smoothFilterBone->SetNumberOfIterations(50);   // More iterations for smoother surface
    //                                                   smoothFilterBone->SetRelaxationFactor(0.1);    // Controls smoothing intensity
    //                                                   smoothFilterBone->FeatureEdgeSmoothingOff();   // Prevents sharp edge rounding
    //                                                   smoothFilterBone->BoundarySmoothingOn();       // Smooths along the boundary
    //                                                   smoothFilterBone->Update();

    //                                                   // Mapper and Actor for the Clipped Surface
    //                                                   m_clipAxialSTLmapperfilled->SetInputConnection(smoothFilterBone->GetOutputPort());

    //                                                   m_clipAxialSTLactorfilled->SetMapper(m_clipAxialSTLmapperfilled);
    //                                                   m_clipAxialSTLactorfilled->GetProperty()->SetColor(0,0,0);  // White surface
    //                                                   m_clipAxialSTLactorfilled->GetProperty()->SetOpacity(1.0);

    //                                                   // Add the Actor to the Renderer
    //                                                   volRenderer->AddActor(m_clipAxialSTLactorfilled);


    vtkSmartPointer<vtkImageReslice> reslicecor = vtkSmartPointer<vtkImageReslice>::New();
    reslicecor->SetInputConnection(extractVOI->GetOutputPort());
    reslicecor->SetOutputDimensionality(2);
    reslicecor->SetResliceAxes(reslicematrixcor);
    reslicecor->SetResliceAxesOrigin(plane_center);
    reslicecor->Modified();



    vtkSmartPointer<vtkExtractVOI> extractCorpos = vtkSmartPointer<vtkExtractVOI>::New();
    extractCorpos->RemoveAllInputs();
    extractCorpos->SetInputConnection(reslicecor->GetOutputPort());
    extractCorpos->SetVOI(extent[4], extent[5], extent[0], extent[1], 0, 0);
    int ext[6];
    extractCorpos->GetVOI(ext);
    qDebug() << "Extracted VOI: " << ext[0] << ", " << ext[1] << ", " << ext[2] << ", " << ext[3] << ", " << ext[4] << ", " << ext[5];

    vtkSmartPointer<vtkPlaneSource> planesourceCor = vtkSmartPointer<vtkPlaneSource>::New();
    planesourceCor->SetXResolution(1);
    planesourceCor->SetYResolution(1);
    planesourceCor->SetOrigin(plane_origin);
    planesourceCor->SetPoint1(plane_p1);
    planesourceCor->SetPoint2(plane_p2);
    planesourceCor->Modified();

    qDebug() << "Plane Origin: " << plane_origin[0] << ", " << plane_origin[1] << ", " << plane_origin[2];
    qDebug() << "Plane P1: " << plane_p1[0] << ", " << plane_p1[1] << ", " << plane_p1[2];
    qDebug() << "Plane P2: " << plane_p2[0] << ", " << plane_p2[1] << ", " << plane_p2[2];



    vtkSmartPointer<vtkOpenGLPolyDataMapper> mapCor = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    mapCor->SetInputConnection(planesourceCor->GetOutputPort());
    mapCor->UpdateWholeExtent();

    vtkSmartPointer<vtkTexture> textureCor = vtkSmartPointer<vtkTexture>::New();
    textureCor->SetInputConnection(extractCorpos->GetOutputPort());
    textureCor->InterpolateOn();
    textureCor->SetLookupTable(lookupTable);
    textureCor->RepeatOff();
    textureCor->UpdateWholeExtent();

    vtkSmartPointer<vtkActor> actorCor = vtkSmartPointer<vtkActor>::New();
    actorCor->SetMapper(mapCor);
    actorCor->GetMapper()->SetResolveCoincidentTopologyToPolygonOffset();
    actorCor->GetMapper()->SetResolveCoincidentTopologyPolygonOffsetParameters(0.1, -1.0);
    actorCor->SetTexture(textureCor);
    actorCor->GetProperty()->SetOpacity(1);
    actorCor->SetOrientation(0.0, 0.0, 0.0);
    actorCor->SetPosition(0,0,0);
    actorCor->GetProperty()->LightingOff();

    return actorCor;
}

vtkSmartPointer<vtkActor> SliceView::threeDboneResectionSagital(vtkImagePlaneWidget *planeWidget, vtkGenericOpenGLRenderWindow *volumeOpenglRenWin,
                                                                     vtkRenderer* volRenderer, vtkImageData* VolumeDataSagital, int extent[6], double spacing[3], vtkVolume* volumeSagital)
{
    //    qDebug()<<" threeDboneResectionSagital ";

    double sagittalElements[16] = {
        0,  0,  1, 0,
        1,  0,  0, 0,
        0,  1,  0, 0,
        0,  0,  0, 1
    };
    vtkSmartPointer<vtkMatrix4x4> reslicematrixSag = vtkSmartPointer<vtkMatrix4x4>::New();
    reslicematrixSag->DeepCopy(sagittalElements);

    double plane_origin[3];
    planeWidget->GetOrigin(plane_origin);

    double plane_p1[3];
    planeWidget->GetPoint1(plane_p1);
    double plane_p2[3];
    planeWidget->GetPoint2(plane_p2);
    double plane_center[3];
    planeWidget->GetCenter(plane_center);


    vtkSmartPointer<vtkExtractVOI> extractVOI = vtkSmartPointer<vtkExtractVOI>::New();
    extractVOI->SetInputData(VolumeDataSagital);

//    int xMin = std::max(extent[0], static_cast<int>(plane_origin[0] / spacing[0]));
//    int zMax = std::min(extent[5], numberOfSlicesSagital - 1);
//    extractVOI->SetVOI(0, xMin, extent[2], extent[3], extent[4], zMax);
//    extractVOI->Update();

    //--------------for testing added on 28-01-25----------------------------
    int xMin = std::max(extent[0], static_cast<int>(plane_origin[0] / spacing[0]));
    extractVOI->SetVOI(0, xMin, extent[2], extent[3], extent[4], extent[5]);
    extractVOI->Modified();
    //------------------------------------------
    vtkImageData* extractedData = extractVOI->GetOutput();

    vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper> volumeMapper = vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper>::New();
    volumeMapper->SetInputData(extractedData);

    volumeSagital->SetMapper(volumeMapper);
    volumeSagital->SetProperty(m_pvtkVolumePropertyt);

    if (!volRenderer->HasViewProp(volumeSagital)) {
        qDebug()<<" volumeSagital  added once ";
        volRenderer->AddVolume(volumeSagital);
    }


    vtkSmartPointer<vtkImageReslice> resliceSag = vtkSmartPointer<vtkImageReslice>::New();
    resliceSag->SetInputConnection(extractVOI->GetOutputPort());
    resliceSag->SetOutputDimensionality(2);
    resliceSag->SetResliceAxes(reslicematrixSag);
    resliceSag->SetResliceAxesOrigin(plane_center); // or 156
    resliceSag->Update();

    vtkSmartPointer<vtkExtractVOI> extractSagpos = vtkSmartPointer<vtkExtractVOI>::New();
    extractSagpos->RemoveAllInputs();
    extractSagpos->SetInputConnection(resliceSag->GetOutputPort());
    extractSagpos->SetVOI(extent[2], extent[3], extent[4], extent[5], 0, 0); // sagital

    vtkSmartPointer<vtkPlaneSource> planesourceSag = vtkSmartPointer<vtkPlaneSource>::New();
    planesourceSag->SetXResolution(1);
    planesourceSag->SetYResolution(1);
    planesourceSag->SetOrigin(plane_origin);
    planesourceSag->SetPoint1(plane_p1);
    planesourceSag->SetPoint2(plane_p2);
    planesourceSag->Update();


    vtkSmartPointer<vtkPolyDataMapper> mapSag = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapSag->SetInputConnection(planesourceSag->GetOutputPort());
    mapSag->UpdateWholeExtent();

    vtkSmartPointer<vtkTexture> textureSag = vtkSmartPointer<vtkTexture>::New();
    textureSag->SetInputConnection(extractSagpos->GetOutputPort());
    textureSag->InterpolateOn();
    textureSag->SetLookupTable(lookupTable);
    textureSag->UpdateWholeExtent();

    vtkSmartPointer<vtkActor> actorSag = vtkSmartPointer<vtkActor>::New();
    actorSag->SetMapper(mapSag);
    actorSag->GetMapper()->SetResolveCoincidentTopologyToPolygonOffset();
    actorSag->GetMapper()->SetResolveCoincidentTopologyPolygonOffsetParameters(0.1, -1.0);
    actorSag->SetTexture(textureSag);
    actorSag->SetOrientation(0.0, 0.0, 0.0);
    actorSag->SetPosition(0,0,0);
    actorSag->GetProperty()->SetOpacity(1);

    return actorSag;
}


void SliceView::slotFemurDimensions(double dim[3])
{
    //qDebug()<<" recieved dimensions of femur "<<dim[0]<<dim[1]<<dim[2];
    m_femurSlices = dim[2] / spacingFemur[2];
    //qDebug()<<" femur slices "<<m_femurSlices;
}

void SliceView::slotTibiaDimensions(double dim[3])
{
    //qDebug()<<" recieved dimensions of tibia "<<dim[0]<<dim[1]<<dim[2];
    m_tibiaSlices = dim[2] / spacingFemur[2];
    //qDebug()<<" tibia slices "<<m_tibiaSlices;

}

void SliceView::slotSliceViewClicked()
{



    planeWidgetCoronalF->SetInteractor(m_renderWindow[0]->GetInteractor()); // ---
    planeWidgetCoronalF->SetInputConnection(dcmReaderF->GetOutputPort()); // ---
    planeWidgetCoronalF->RestrictPlaneToVolumeOn();
    planeWidgetCoronalF->GetTexturePlaneProperty()->SetOpacity(1);
    planeWidgetCoronalF->SetResliceInterpolateToLinear();
    planeWidgetCoronalF->SetPlaneOrientation(1);
    planeWidgetCoronalF->SetSliceIndex(1);
    planeWidgetCoronalF->SetDefaultRenderer(m_renderer[0]); // ---

    planeWidgetCoronalT->SetInteractor(m_renderWindow[3]->GetInteractor()); // ---
    planeWidgetCoronalT->SetInputConnection(dcmReaderT->GetOutputPort()); // ---
    planeWidgetCoronalT->RestrictPlaneToVolumeOn();
    planeWidgetCoronalT->GetTexturePlaneProperty()->SetOpacity(1);
    planeWidgetCoronalT->SetResliceInterpolateToLinear();
    planeWidgetCoronalT->SetPlaneOrientation(1);
    planeWidgetCoronalT->SetSliceIndex(1);
    planeWidgetCoronalT->SetDefaultRenderer(m_renderer[3]); // ---

    planeWidgetSagitalF->SetInteractor(m_renderWindow[2]->GetInteractor()); // ---
    planeWidgetSagitalF->SetInputConnection(dcmReaderF->GetOutputPort()); // ---
    planeWidgetSagitalF->RestrictPlaneToVolumeOn();
    planeWidgetSagitalF->GetTexturePlaneProperty()->SetOpacity(1);
    planeWidgetSagitalF->SetResliceInterpolateToLinear();
    planeWidgetSagitalF->SetPlaneOrientation(0);
    planeWidgetSagitalF->SetSliceIndex(1);
    planeWidgetSagitalF->SetDefaultRenderer(m_renderer[2]); // ---

    planeWidgetSagitalT->SetInteractor(m_renderWindow[5]->GetInteractor()); // ---
    planeWidgetSagitalT->SetInputConnection(dcmReaderT->GetOutputPort()); // ---
    planeWidgetSagitalT->RestrictPlaneToVolumeOn();
    planeWidgetSagitalT->GetTexturePlaneProperty()->SetOpacity(1);
    planeWidgetSagitalT->SetResliceInterpolateToLinear();
    planeWidgetSagitalT->SetPlaneOrientation(0);
    planeWidgetSagitalT->SetSliceIndex(1);
    planeWidgetSagitalT->SetDefaultRenderer(m_renderer[5]); // ---

    planeWidgetAxialF->SetInteractor(m_renderWindow[1]->GetInteractor()); // ---
    planeWidgetAxialF->SetInputConnection(dcmReaderF->GetOutputPort());  // ---
    planeWidgetAxialF->RestrictPlaneToVolumeOn();
    planeWidgetAxialF->GetTexturePlaneProperty()->SetOpacity(1);
    planeWidgetAxialF->SetResliceInterpolateToLinear();
    planeWidgetAxialF->SetPlaneOrientation(2); // 2 axial // 1 coronal
    planeWidgetAxialF->SetSliceIndex(1);
    planeWidgetAxialF->SetDefaultRenderer(m_renderer[1]);  // ---

    planeWidgetAxialT->SetInteractor(m_renderWindow[4]->GetInteractor());  // ---
    planeWidgetAxialT->SetInputConnection(dcmReaderT->GetOutputPort());  // ---
    planeWidgetAxialT->RestrictPlaneToVolumeOn();
    planeWidgetAxialT->GetTexturePlaneProperty()->SetOpacity(1);
    planeWidgetAxialT->SetResliceInterpolateToLinear();
    planeWidgetAxialT->SetPlaneOrientation(2); // 2 axial // 1 coronal
    planeWidgetAxialT->SetSliceIndex(1);
    planeWidgetAxialT->SetDefaultRenderer(m_renderer[4]);  // ---
}


void SliceView::RemoveActors(bool clicked)
{
    qDebug()<<" slot for removing actors ";
    if (clicked){

        m_corActorT->SetVisibility(false);
        m_corActorF->SetVisibility(false);
        m_SagActorF->SetVisibility(false);
        m_SagActorT->SetVisibility(false);
        m_axActorF->SetVisibility(false);
        m_axActorT->SetVisibility(false);

        volumeCoronalT->SetVisibility(false);
        volumeCoronalF->SetVisibility(false);
        volumeAxialF->SetVisibility(false);
        volumeAxialT->SetVisibility(false);
        volumeSagtalF->SetVisibility(false);
        volumeSagtalT->SetVisibility(false);

        m_corSlicedImplantF->SetVisibility(false);
        m_corSlicedImplantT->SetVisibility(false);
        m_sagSlicedImplantF->SetVisibility(false);
        m_sagSlicedImplantT->SetVisibility(false);
        m_axSlicedImplantF->SetVisibility(false);
        m_axSlicedImplantT->SetVisibility(false);


    }
    else {
        m_corActorT->SetVisibility(true);
        m_corActorF->SetVisibility(true);
        m_SagActorF->SetVisibility(true);
        m_SagActorT->SetVisibility(true);
        m_axActorF->SetVisibility(true);
        m_axActorT->SetVisibility(true);

        volumeCoronalT->SetVisibility(true);
        volumeCoronalF->SetVisibility(true);
        volumeAxialF->SetVisibility(true);
        volumeAxialT->SetVisibility(true);
        volumeSagtalF->SetVisibility(true);
        volumeSagtalT->SetVisibility(true);

        m_corSlicedImplantF->SetVisibility(true);
        m_corSlicedImplantT->SetVisibility(true);
        m_sagSlicedImplantF->SetVisibility(true);
        m_sagSlicedImplantT->SetVisibility(true);
        m_axSlicedImplantF->SetVisibility(true);
        m_axSlicedImplantT->SetVisibility(true);
    }
}


vtkSmartPointer<vtkActor> SliceView::sliceImplant(vtkPolyData *poly, int windowID, vtkActor* contourActor)
{
    //qDebug()<<" slicing implant ";
    //qDebug()<<" number of cells "<<poly->GetNumberOfCells();

    vtkSmartPointer<vtkImagePlaneWidget> planeWidgetSlicing = vtkSmartPointer<vtkImagePlaneWidget>::New();

    if (windowID == 0){ planeWidgetSlicing = planeWidgetCoronalF; }
    else if (windowID == 1) { planeWidgetSlicing = planeWidgetAxialF; }
    else if (windowID == 2) { planeWidgetSlicing = planeWidgetSagitalF; }
    else if (windowID == 3) { planeWidgetSlicing = planeWidgetCoronalT; }
    else if (windowID == 4) { planeWidgetSlicing = planeWidgetAxialT; }
    else if (windowID == 5) { planeWidgetSlicing = planeWidgetSagitalT; }
    planeWidgetSlicing->UpdatePlacement();

    qDebug()<<" slicing implant 1";


    vtkSmartPointer<vtkPlane> plane = vtkSmartPointer<vtkPlane>::New();
    plane->SetOrigin(planeWidgetSlicing->GetOrigin());
    plane->SetNormal(planeWidgetSlicing->GetNormal());

    // Use vtkCutter to slice the data
    vtkSmartPointer<vtkCutter> cutter = vtkSmartPointer<vtkCutter>::New();
    cutter->SetInputData(poly);
    cutter->SetCutFunction(plane);
    cutter->Update();

    qDebug()<<" slicing implant 2";

    // Mapper and actor for the intersection contour
    vtkSmartPointer<vtkPolyDataMapper> contourMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    contourMapper->SetInputConnection(cutter->GetOutputPort());

    contourActor->SetMapper(contourMapper);
    contourActor->GetProperty()->SetColor(1.0, 0.0, 0.0);  // Red contour
    contourActor->GetProperty()->SetLineWidth(5);

    qDebug()<<" slicing implant 3";

    return contourActor;
}
