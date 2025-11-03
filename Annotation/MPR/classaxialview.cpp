#include "classaxialview.h"
#include <QVBoxLayout>
#include <QDebug>

ClassAxialView::ClassAxialView(QWidget *parent) : QWidget(parent)
{
    //Axial
    m_ResliceImageViewerAxial->SetRenderWindow(m_RenderWindowAxial);
    m_ResliceImageViewerAxial->SetupInteractor(m_InteractionAxial);

    m_QVTKOpenGLWidgetAxial= new QVTKOpenGLWidget;
    m_QVTKOpenGLWidgetAxial->SetRenderWindow(m_RenderWindowAxial);
    m_RenderWindowAxial->SetInteractor(m_InteractionAxial);
    m_ResliceImageViewerAxial->SetupInteractor(m_RenderWindowAxial->GetInteractor());

    setCornerAnnotinAx(); //function to add corner annotations









    QVBoxLayout *LayAxial= new QVBoxLayout;
    LayAxial->addWidget(m_QVTKOpenGLWidgetAxial);


    this->setLayout(LayAxial);
}

//this is not used ; instead QT mouse event(left mouse double click) is used for callback
void ClassAxialView::ExecuteAxial(vtkObject* caller, unsigned long eventId, void* callData)
{
    // to handle point selection event
    qDebug()<<" right button pressed in axial ";

    int axialpickedpt[2];
    m_RenderWindowAxial->GetInteractor()->GetEventPosition(axialpickedpt);

    vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
    picker->Pick(axialpickedpt[0], axialpickedpt[1], 0, m_RenderWindowAxial->GetRenderers()->GetFirstRenderer());

    double pickedPosition[3];
    picker->GetPickPosition(pickedPosition);
    std::array<double, 3> point = {pickedPosition[0], pickedPosition[1], pickedPosition[2]};

    qDebug()<< "Picked position: ("
              << pickedPosition[0] << ", "
              << pickedPosition[1] << ", "
              << pickedPosition[2] << ")" ;

    //emit signalPickedPtAxial(point);
    //qDebug()<<"***********************testing callback in axial";

}

void ClassAxialView::axialView(vtkDICOMImageReader *reader, QString selKnee)
{


    if (selKnee == "Right Knee")
    {
        txtL->SetText(6, "L");
        txtM->SetText(5, "M");
    }
    else if(selKnee == "Left Knee")
    {
        txtL->SetText(5, "L");
        txtM->SetText(6, "M");
    }

    vtkNew<vtkImageMedian3D> medianfilter;
    medianfilter->SetInputData(reader->GetOutput());
    medianfilter->SetKernelSize(3, 3, 3) ;
    medianfilter->Update();

    m_ResliceImageViewerAxial->SetInputData(medianfilter->GetOutput());
    rep = vtkResliceCursorLineRepresentation::SafeDownCast(
                m_ResliceImageViewerAxial->GetResliceCursorWidget()->GetRepresentation());
    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(2);


    //    rep->GetResliceCursorActor()->VisibilityOff();

    //added
  //  m_ResliceImageViewerAxial->SetResliceCursor(m_ResliceImageViewerAxial->GetResliceCursor());

   // m_ResliceImageViewerAxial->GetResliceCursor()->SetHoleWidthInPixels(10000); // changed from 20 to 500 rupika
   m_ResliceImageViewerAxial->SetSliceOrientationToXY();
   // m_ResliceImageViewerAxial->SetResliceModeToOblique();
    //m_ResliceImageViewerAxial->SetResliceModeToAxisAligned();
    m_ResliceImageViewerAxial->GetResliceCursorWidget()->SetEnabled(1);
    m_ResliceImageViewerAxial->SetResliceMode(1);


    // Now get the ResliceCursor
    vtkResliceCursor* resliceCursor = rep->GetResliceCursor();

    // Now you can get the center (returns a double[3])
    double center[3];
    resliceCursor->GetCenter(center);


    vtkResliceCursorWidget * wg =m_ResliceImageViewerAxial->GetResliceCursorWidget();

    vtkResliceCursorRepresentation * rep = 0;
    if ( wg )
    {
        rep = wg->GetResliceCursorRepresentation();
    }
    vtkImageReslice * reslice = 0;
    if ( rep )
    {
        reslice = dynamic_cast<vtkImageReslice*>( rep->GetReslice() );
    }
    if ( reslice )
    {
        std::cout << "Old mode: " << reslice->GetInterpolationModeAsString() << std::endl;
        reslice->SetInterpolationModeToCubic();
        std::cout << "New mode: " << reslice->GetInterpolationModeAsString() << std::endl;
    }




    //set value from tags
    m_ResliceImageViewerAxial->SetColorWindow(m_winWidth);
    m_ResliceImageViewerAxial->SetColorLevel(m_winLevel);
    qDebug()<<"Received WW WL value in Axial"<<m_winWidth<<m_winLevel;




    // Render the reslice image viewer
                        //m_ResliceImageViewerAxial->Render();

    m_ResliceImageViewerAxial->GetRenderer()->ResetCamera();

//    //------------ setting zoom ------------------//
    vtkImageData* image = m_ResliceImageViewerAxial->GetInput();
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
    int* windowSize = m_ResliceImageViewerAxial->GetRenderWindow()->GetSize();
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
    m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->SetParallelScale(parallelScale);

    m_parallelScale = parallelScale;
    qDebug() << "Parallel scale in classaxial set to:" << m_parallelScale;

    //-------------------------------------------


    double *position   = m_ResliceImageViewerAxial->GetResliceCursorWidget()->GetResliceCursorRepresentation()->GetResliceCursor()->GetCenter();

      toolVisualizer.circleAssembly->SetPosition(position);


        toolVisualizer.addToRenderer( m_ResliceImageViewerAxial->GetRenderer());
        toolVisualizer.externDot->SetPickable(true);

        style_custom->SetDefaultRenderer(m_ResliceImageViewerAxial->GetRenderer());
        style_custom->SetSphere(toolVisualizer.externDot);
        style_custom->SetCircle(toolVisualizer.circleAssembly);



    m_InteractionAxial->SetInteractorStyle(style_custom); //dhanyasree

    m_RenderWindowAxial->Render();

    m_InteractionAxial->Initialize();



}

void ClassAxialView::axialView(vtkImageData* imagedata, QString selKnee)
{
    if (selKnee == "Right Knee")
    {
        txtL->SetText(6, "L");
        txtM->SetText(5, "M");
    }
    else if(selKnee == "Left Knee")
    {
        txtL->SetText(5, "L");
        txtM->SetText(6, "M");
    }


    vtkNew<vtkImageMedian3D> medianfilter;
    medianfilter->SetInputData(imagedata);
    medianfilter->SetKernelSize(3, 3, 3) ;
    medianfilter->Update();

    m_ResliceImageViewerAxial->SetInputData(medianfilter->GetOutput());

    rep = vtkResliceCursorLineRepresentation::SafeDownCast(
                m_ResliceImageViewerAxial->GetResliceCursorWidget()->GetRepresentation());
    rep->GetResliceCursorActor()->GetCursorAlgorithm()->SetReslicePlaneNormal(2);
//    rep->GetResliceCursorActor()->VisibilityOff();

    //added
  //  m_ResliceImageViewerAxial->SetResliceCursor(m_ResliceImageViewerAxial->GetResliceCursor());
   // m_ResliceImageViewerAxial->GetResliceCursor()->SetHoleWidthInPixels(10000); // changed from 20 to 500 rupika
    m_ResliceImageViewerAxial->SetSliceOrientationToXY();
   // m_ResliceImageViewerAxial->SetResliceModeToOblique();
     m_ResliceImageViewerAxial->SetResliceModeToAxisAligned();
    m_ResliceImageViewerAxial->GetResliceCursorWidget()->SetEnabled(1);

    // Render the reslice image viewer
    //m_ResliceImageViewerAxial->Render();


    vtkResliceCursorWidget * wg =m_ResliceImageViewerAxial->GetResliceCursorWidget();

    vtkResliceCursorRepresentation * rep = 0;
    if ( wg )
    {
        rep = wg->GetResliceCursorRepresentation();
    }
    vtkImageReslice * reslice = 0;
    if ( rep )
    {
        reslice = dynamic_cast<vtkImageReslice*>( rep->GetReslice() );
    }
    if ( reslice )
    {
        std::cout << "Old mode: " << reslice->GetInterpolationModeAsString() << std::endl;
        reslice->SetInterpolationModeToCubic();
        std::cout << "New mode: " << reslice->GetInterpolationModeAsString() << std::endl;
    }
rep->SetManipulationMode(1);

    //set value from tags
    m_ResliceImageViewerAxial->SetColorWindow(m_winWidth);
    m_ResliceImageViewerAxial->SetColorLevel(m_winLevel);
    qDebug()<<"Received WW WL value in Axial"<<m_winWidth<<m_winLevel;

    m_ResliceImageViewerAxial->GetRenderer()->ResetCamera();

    //------------ setting zoom ------------------//
    vtkImageData* image = m_ResliceImageViewerAxial->GetInput();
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
    int* windowSize = m_ResliceImageViewerAxial->GetRenderWindow()->GetSize();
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
    m_ResliceImageViewerAxial->GetRenderer()->GetActiveCamera()->SetParallelScale(parallelScale);
    m_parallelScale = parallelScale;
    qDebug() << "Parallel scale in classaxial set to:" << m_parallelScale;

    //-------------------------------------------

    //d
    m_InteractionAxial->SetInteractorStyle(style_custom);
    m_RenderWindowAxial->Render();
    m_InteractionAxial->Initialize();



    double *position   = m_ResliceImageViewerAxial->GetResliceCursorWidget()->GetResliceCursorRepresentation()->GetResliceCursor()->GetCenter();
      toolVisualizer.toolAssembly->SetPosition(position);
      toolVisualizer.toolAssemblyvertical->SetPosition(position);
      toolVisualizer.circleAssembly->SetPosition(position);
      toolVisualizer.lineAssembly->SetPosition(position);
       for (auto& actor : toolVisualizer.neededactors) {
        actor->SetPosition(position);
       }

        toolVisualizer.addToRenderer( m_ResliceImageViewerAxial->GetRenderer());
        toolVisualizer.externDot->SetPickable(true);

        style_custom->SetDefaultRenderer(m_ResliceImageViewerAxial->GetRenderer());
        style_custom->SetSphere(toolVisualizer.externDot);
        style_custom->SetCircle(toolVisualizer.circleAssembly);


}

void ClassAxialView::setCornerAnnotinAx()
{
    //Parvathy
    //adding the corner annotation
    vtkNew<vtkCornerAnnotation> cornerAnnotation;
    cornerAnnotation->SetLinearFontScaleFactor(3);
    cornerAnnotation->SetNonlinearFontScaleFactor(1);
    cornerAnnotation->SetMaximumFontSize(20);
    cornerAnnotation->SetText(2, "Transverse"); //index 0 to 7 for different positions ; 2 - left corner ; 6 - left edge center, etc
    cornerAnnotation->GetTextProperty()->SetColor(1.0, 1.0, 1.0);
    cornerAnnotation->GetTextProperty()->BoldOn();

    //anagha
    //vtkNew<vtkCornerAnnotation> txtL;
    //txtL->SetText(5, "L"); //index 0 to 7 for different positions ; 2 - left corner ; 5 - right edge center
    txtL->GetTextProperty()->SetColor(1.0, 1.0, 1.0);
    txtL->GetTextProperty()->BoldOff();

    //vtkNew<vtkCornerAnnotation> txtM;
    //txtM->SetText(6, "M"); //6 - left edge center
    txtM->GetTextProperty()->SetColor(1.0, 1.0, 1.0);
    txtM->GetTextProperty()->BoldOff();

    vtkNew<vtkCornerAnnotation> txtA;
    txtA->SetText(7, "A"); //7 - upper edge center
    txtA->GetTextProperty()->SetColor(1.0, 1.0, 1.0);
    txtA->GetTextProperty()->BoldOff();

    vtkNew<vtkCornerAnnotation> txtP;
    txtP->SetText(4, "P"); //7 - lower edge center
    txtP->GetTextProperty()->SetColor(1.0, 1.0, 1.0);
    txtP->GetTextProperty()->BoldOff();

    m_ResliceImageViewerAxial->GetRenderer()->AddViewProp(cornerAnnotation);//parvathy

    m_ResliceImageViewerAxial->GetRenderer()->AddActor(txtL);
    m_ResliceImageViewerAxial->GetRenderer()->AddActor(txtM);
    m_ResliceImageViewerAxial->GetRenderer()->AddActor(txtA);
    m_ResliceImageViewerAxial->GetRenderer()->AddActor(txtP);
}
