#include "hipcenterui_imgless.h"

HipCenterUI_imgless::HipCenterUI_imgless(QWidget *parent) : QWidget(parent)
{
    SPDLOG_INFO("HipCenterUI_imgless");
    m_hipvtkWidget = new QVTKOpenGLNativeWidget;

    vtkNew<vtkRenderWindowInteractor> dummyInteractor;
    m_openGlRenWin->SetInteractor(dummyInteractor);
    dummyInteractor->Disable();

    m_openGlRenWin->DoubleBufferOn();
    m_hipvtkWidget->SetRenderWindow(m_openGlRenWin);
    m_openGlRenWin->AddRenderer(m_hipvtkRenderer);

    // adding actors to check
    m_hipvtkRenderer->AddActor(greenCircle);
    m_hipvtkRenderer->AddActor(fillActor);

    drawHipCenterUI();



}


void HipCenterUI_imgless::drawHipCenterUI()
{
    SPDLOG_INFO("drawHipCenterUI");
    // Create the circles and store them in the circleActors list
    vtkSmartPointer<vtkRegularPolygonSource> circle2 = vtkSmartPointer<vtkRegularPolygonSource>::New();
    circle2->SetNumberOfSides(numSegments);
    circle2->SetRadius(radius-50);
    circle2->SetCenter(0.0, 0.0, 0.0);
    circle2->Update();

    vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
    transform->RotateX(90);
    //    transform->RotateY(180);
    //transform->Scale(-1, 1, 1);

    vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    transformFilter->SetInputConnection(circle2->GetOutputPort());
    transformFilter->SetTransform(transform);
    transformFilter->Update();

    vtkSmartPointer<vtkOpenGLPolyDataMapper> mapper2 = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    mapper2->SetInputConnection(transformFilter->GetOutputPort());

    greenCircle->SetMapper(mapper2);
    greenCircle->GetProperty()->SetColor(0.2,0.2,0.2);
    greenCircle->GetProperty()->SetLineWidth(3);
    greenCircle->GetProperty()->SetEdgeColor(0.0, 1.0, 1.0); // Green line
    greenCircle->GetProperty()->EdgeVisibilityOn(); // Ensure edges are visible

    int radialDivisions = 16;    // Number of radial divisions 4, 16 ok
    int angularDivisions = 16;   // Number of angular divisions 16
    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();

    vtkSmartPointer<vtkStructuredGrid> structuredGrid = vtkSmartPointer<vtkStructuredGrid>::New();
    structuredGrid->SetDimensions(radialDivisions + 1, 4, 1);

    for (int r = 0; r <= radialDivisions; ++r)
    {
        int circleRadius = radius - r * 50;
        for (int a = 0; a <= angularDivisions; ++a)
        {
            double angle = 2.0 * vtkMath::Pi() * double(a) / angularDivisions;
            double x = circleRadius * cos(angle);
            double y = circleRadius * sin(angle);
            double z = 0.0;

            points->InsertNextPoint(x, y, z);
        }
    }

    structuredGrid->SetPoints(points);

    vtkSmartPointer<vtkNamedColors> colors = vtkSmartPointer<vtkNamedColors>::New();

    auto numberOfCells =structuredGrid->GetNumberOfCells();
    cellValues->SetNumberOfTuples(structuredGrid->GetNumberOfCells());

    for (size_t i = 0; i < numberOfCells; ++i)
    {
        cellValues->SetValue(i,0);
    }

    structuredGrid->GetCellData()->SetScalars(cellValues);

    cellLocator->SetDataSet(structuredGrid);
    cellLocator->BuildLocator();  //

    lut->SetNumberOfTableValues(numberOfCells);
    lut->Build();
    lut->SetTableValue(0, 0.2, 0.2, 0.2);//set fill color Grey
    lut->SetTableValue(20, colors->GetColor4d("White").GetData());// cell with value 20 takes yellow color
    lut->SetTableValue(30, colors->GetColor4d("Cyan").GetData());// cell with value 20 takes yellow color

    // Create a geometry filter to convert the structured grid into a polydata
    vtkSmartPointer<vtkStructuredGridGeometryFilter> geometryFilter = vtkSmartPointer<vtkStructuredGridGeometryFilter>::New();
    geometryFilter->SetInputData(structuredGrid);
    geometryFilter->Update();

    vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    transformFilter2->SetInputConnection(geometryFilter->GetOutputPort());
    transformFilter2->SetTransform(transform);
    transformFilter2->Update();

    vtkSmartPointer<vtkOpenGLPolyDataMapper> floorMapper = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    floorMapper->SetInputConnection(transformFilter2->GetOutputPort());
    floorMapper->SetLookupTable(lut);
    floorMapper->SetScalarRange(0, numberOfCells - 1);

    // fill grid
    fillActor->SetMapper(floorMapper);
    fillActor->SetPosition(0,0,0);
    fillActor->GetProperty()->SetRepresentationToSurface(); // Set representation to surface
    fillActor->GetProperty()->SetEdgeColor(0.0, 0.0, 0.0);
    fillActor->GetProperty()->EdgeVisibilityOn(); // Ensure edges are visible



    vtkSmartPointer<vtkTextActor> hipCenterLabel = vtkSmartPointer<vtkTextActor>::New();
    hipCenterLabel->SetInput("Hip Center");

    vtkSmartPointer<vtkTextProperty> textProp = hipCenterLabel->GetTextProperty();
    textProp->SetColor(1.0, 1.0, 1.0);       // White text
    textProp->SetFontSize(25);              // Font size
    textProp->BoldOn();                     // Bold
    textProp->ShadowOn();                   // Drop shadow

    hipCenterLabel->SetPosition(620, 30);

    //hipCenterMLabel->SetInput("M");

    //    vtkSmartPointer<vtkTextProperty> textPropM = hipCenterMLabel->GetTextProperty();
    //    textPropM->SetColor(0.4, 0.4, 0.4);       // White text
    //    textPropM->SetFontSize(25);              // Font size
    //    textPropM->BoldOn();                     // Bold
    //    //textPropM->ShadowOn();                   // Drop shadow

    //    //hipCenterMLabel->SetPosition(50, 400);
    //    //hipCenterMLabel->SetPosition(50, 300);
    //    hipCenterLLabel->SetInput("L");

    //    vtkSmartPointer<vtkTextProperty> textPropL = hipCenterLLabel->GetTextProperty();
    //    textPropL->SetColor(0.4, 0.4, 0.4);       // White text
    //    textPropL->SetFontSize(25);              // Font size
    //    textPropL->BoldOn();                     // Bold
    //    //textPropL->ShadowOn();                   // Drop shadow

    //    //hipCenterLLabel->SetPosition(1190, 300);

    //    hipCenterALabel->SetInput("A");

    //    vtkSmartPointer<vtkTextProperty> textPropA = hipCenterALabel->GetTextProperty();
    //    textPropA->SetColor(0.4, 0.4, 0.4);
    //    textPropA->SetFontSize(25);
    //    textPropA->BoldOn();
    //    //textPropM->ShadowOn();

    //    hipCenterALabel->SetPosition(672, 600);

    //    hipCenterPLabel->SetInput("P");

    //    vtkSmartPointer<vtkTextProperty> textPropP = hipCenterPLabel->GetTextProperty();
    //    textPropP->SetColor(0.4, 0.4, 0.4);       // White text
    //    textPropP->SetFontSize(25);              // Font size
    //    textPropP->BoldOn();                     // Bold
    //    //textPropM->ShadowOn();                   // Drop shadow

    //    hipCenterPLabel->SetPosition(672 , 40);

    // Add to renderer
    //m_hipvtkRenderer->AddActor2D(hipCenterLabel);
    //    m_hipvtkRenderer->AddActor2D(hipCenterMLabel);
    //    m_hipvtkRenderer->AddActor2D(hipCenterLLabel);
    //    m_hipvtkRenderer->AddActor2D(hipCenterALabel);
    //    m_hipvtkRenderer->AddActor2D(hipCenterPLabel);



    vtkNew<vtkCornerAnnotation> cornerAnnotation;
    cornerAnnotation->SetLinearFontScaleFactor(3);
    cornerAnnotation->SetNonlinearFontScaleFactor(1);
    cornerAnnotation->SetMaximumFontSize(25);


    vtkNew<vtkCornerAnnotation> txtL;
    txtL->SetText(5, "L"); //index 0 to 7 for different positions ; 2 - left corner ; 5 - right edge center
    txtL->GetTextProperty()->SetColor(0.4, 0.4, 0.4);
    txtL->GetTextProperty()->BoldOff();

    vtkNew<vtkCornerAnnotation> txtM;
    txtM->SetText(6, "M"); //6 - left edge center
    txtM->GetTextProperty()->SetColor(0.4, 0.4, 0.4);
    txtM->GetTextProperty()->BoldOff();

    vtkNew<vtkCornerAnnotation> txtA;
    txtA->SetText(7, "A"); //7 - upper edge center
    txtA->GetTextProperty()->SetColor(0.4, 0.4, 0.4);
    txtA->GetTextProperty()->BoldOff();

    vtkNew<vtkCornerAnnotation> txtP;
    txtP->SetText(4, "P"); //7 - lower edge center
    txtP->GetTextProperty()->SetColor(0.4, 0.4, 0.4);
    txtP->GetTextProperty()->BoldOff();

    m_hipvtkRenderer->AddViewProp(cornerAnnotation);
    m_hipvtkRenderer->AddActor2D(hipCenterLabel);
    m_hipvtkRenderer->AddActor2D(txtL);
    m_hipvtkRenderer->AddActor2D(txtM);
    m_hipvtkRenderer->AddActor2D(txtA);
    m_hipvtkRenderer->AddActor2D(txtP);


    m_hipvtkRenderer->ResetCamera();
    m_hipvtkWidget->GetRenderWindow()->Render();
}




void HipCenterUI_imgless::colorHipCenterpoint(double x, double y, double z)
{
    SPDLOG_INFO("colorHipCenterpoint ,{} {} {} ", x,y,z);

    if (m_isFirstValueReceived)
    {
        double point[3] = { x, y,z };
        vtkIdType cellId = cellLocator->FindCell(point);

        // Set a value to that cell (for example, setting the value to 100.0)
        if (cellId != -1) {  // Ensure the cell is valid
            if (selectedCellsHip.contains(cellId))
            {
                int pointCount = selectedCellsHip[cellId];

                // If the cell is already in the map, increment its count
                if (pointCount<maxPtCount)
                {
                    cellValues->SetValue(cellId, 20);  //Yellow color cells if point count is below 60
                    cellValues->Modified();
                }
                else  if (pointCount>=maxPtCount)
                {
                    cellValues->SetValue(cellId, 30); //green color cells if point count is above 60
                    cellValues->Modified();
                }
                selectedCellsHip[cellId]++;
            }
            else
            {
                selectedCellsHip.insert(cellId, 1);
            }
        }
    }

    //only two inner circle
    int greenCellCount = 0;

    for (auto it = selectedCellsHip.begin(); it != selectedCellsHip.end(); ++it)
    {
        int cellId = it.key();
        int count = it.value();

        if (cellId >= 16 && cellId <= 47 && count >= maxPtCount)
        {
            greenCellCount++;
        }
    }

    //    emit signalNumHipPtsCollected(greenCellCount);

    //    if(greenCellCount==32){
    //        emit hipcenterSignalDone(1,1,"Femur",true);
    //    }
}




void HipCenterUI_imgless::slotMarkerPositionHip(const QList<double> &markerPosition)
{
    SPDLOG_INFO("slotMarkerPositionHip ");

    // Compute distance between previous and current
    double distance = 0.0;
    if (markerPosition.size() == m_prevPositionHip.size()) {
        for (int i = 0; i < markerPosition.size(); ++i) {
            double diff = markerPosition[i] - m_prevPositionHip[i];
            distance += diff * diff;
        }
        distance = std::sqrt(distance);
    } else {
        SPDLOG_WARN("slotMarkerPositionHip: markerPosition size mismatch!");
    }

    SPDLOG_INFO("slotMarkerPositionHip: Distance between points = {}", distance);

    if (distance > distanceThreshold) {
        m_collectedPts += 1;
        qDebug() << "collected pts count" << m_collectedPts <<distance;
        SPDLOG_INFO("slotMarkerPositionHip: collected pts count, {}", m_collectedPts);

        saveHipMarkerPoint(markerPosition);
        emit signalNumHipPtsCollected(m_collectedPts, false);
    }

    // Update previous position for the next iteration
    m_prevPositionHip = markerPosition;


}

void HipCenterUI_imgless::slotHipCenterDone(QList<double> hipcenter)
{

    SPDLOG_INFO("slotHipCenterDone:   {} {} {} ",hipcenter[0], hipcenter[1], hipcenter[2] );

    qDebug()<<" slot hip center location recieved :: slotHipCenterDone"<<hipcenter[0]<<hipcenter[1]<<hipcenter[2];
    hipPt[0] =  hipcenter[0];
    hipPt[1] =  hipcenter[1];
    hipPt[2] =  hipcenter[2];


    emit sendWorldCoordinates(hipPt, 1, m_regUiLandmarkName, "Femur");
}

void HipCenterUI_imgless::slotConnectionStatus(QString c)
{
    m_hipConnectStat = c;
}

void HipCenterUI_imgless::slotSelKnee(const QString qstrSelKnee)
{
    SPDLOG_INFO("slotSelKnee:   {} ",qstrSelKnee.toUtf8().constData());

    qDebug()<<" slot selected knee in hip ui imageless "<<qstrSelKnee;
    kneeSide = qstrSelKnee;


    if(kneeSide == "L"){

    }
    else {

    }
}

void HipCenterUI_imgless::slotPlotFilteredPts(Eigen::MatrixXd mat)
{

}



void HipCenterUI_imgless::clearHipCenterScene()
{
    SPDLOG_INFO("clearHipCenterScene");

    emit signalClearProgress();
    QFile file("hip_marker_points.txt"); // or use an absolute path

    if (file.exists()) {
        file.remove();
    }

    m_collectedPts = 0;
    selectedCellsHip.clear();

    int numberOfCells = cellValues->GetNumberOfTuples();
    for (int i = 0; i < numberOfCells; ++i)
        cellValues->SetValue(i, 0);
    cellValues->Modified();

    once = false;
    m_isFirstValueReceived = false;

    m_hipvtkRenderer->RemoveAllViewProps();

    m_hipvtkRenderer->AddActor(greenCircle);
    m_hipvtkRenderer->AddActor(fillActor);

    drawHipCenterUI();

    vtkSmartPointer<vtkSphereSource> resetSphere = vtkSmartPointer<vtkSphereSource>::New();
    resetSphere->SetCenter(0.0, 0.0, 0.0);  // reset position
    resetSphere->SetRadius(3.0);

    vtkSmartPointer<vtkOpenGLPolyDataMapper> resetMapper = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    resetMapper->SetInputConnection(resetSphere->GetOutputPort());

    m_hipMarkerActor2->SetMapper(resetMapper);
    m_hipMarkerActor2->GetProperty()->SetColor(1.0, 0.0, 0.0);
    m_hipMarkerActor2->SetVisibility(true);  // ensure it's visible

    m_hipvtkRenderer->AddActor(m_hipMarkerActor2);

    m_openGlRenWin->Render();
}
