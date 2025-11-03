#include "hipcenterui.h"

HipCenterUI::HipCenterUI(QWidget *parent) : QWidget(parent)
{
    m_hipvtkWidget = new QVTKOpenGLNativeWidget;
    m_objHipCenterApi = new hipcenterapi;

    vtkNew<vtkRenderWindowInteractor> dummyInteractor;
    m_openGlRenWin->SetInteractor(dummyInteractor);
    dummyInteractor->Disable();

    m_openGlRenWin->DoubleBufferOn();
    m_hipvtkWidget->SetRenderWindow(m_openGlRenWin);
    m_openGlRenWin->AddRenderer(m_hipvtkRenderer);

    timerHip = new QTimer(this);
    connect(timerHip, &QTimer::timeout, this, &HipCenterUI::executeHipCollection);

    // adding actors to check
    m_hipvtkRenderer->AddActor(greenCircle);
    m_hipvtkRenderer->AddActor(fillActor);
    m_hipvtkRenderer->AddActor(m_hipMarkerActor2);

    connect(m_objHipCenterApi, &hipcenterapi::signalConnectionStatus, this, &HipCenterUI::slotConnectionStatus);

    drawHipCenterUI();
}

void HipCenterUI::drawHipCenterUI()
{
    // Create the circles and store them in the circleActors list
    vtkSmartPointer<vtkRegularPolygonSource> circle2 = vtkSmartPointer<vtkRegularPolygonSource>::New();
    circle2->SetNumberOfSides(numSegments);
    circle2->SetRadius(radius-100);
    circle2->SetCenter(0.0, 0.0, 0.0);
    circle2->Update();

    vtkSmartPointer<vtkOpenGLPolyDataMapper> mapper2 = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    mapper2->SetInputConnection(circle2->GetOutputPort());

    greenCircle->SetMapper(mapper2);
    greenCircle->GetProperty()->SetColor(0.2,0.2,0.2);
    greenCircle->GetProperty()->SetLineWidth(3);
    greenCircle->GetProperty()->SetEdgeColor(0.0, 1.0, 1.0); // Green line
    greenCircle->GetProperty()->EdgeVisibilityOn(); // Ensure edges are visible

    int radialDivisions = 16;    // Number of radial divisions 4, 16 ok
    int angularDivisions = 16;   // Number of angular divisions 16
    double maxRadius = 250.0;     // Maximum radius of the grid
    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();

    vtkSmartPointer<vtkStructuredGrid> structuredGrid = vtkSmartPointer<vtkStructuredGrid>::New();
    structuredGrid->SetDimensions(radialDivisions + 1, 5, 1);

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
    size_t nx = 2, ny = 3, nz = 2;

    //Give values to cell whose color needs to be changed according to LUT

    auto numberOfCells =structuredGrid->GetNumberOfCells();

    cellValues->SetNumberOfTuples(structuredGrid->GetNumberOfCells());

    for (size_t i = 0; i < numberOfCells; ++i)
    {
        cellValues->SetValue(i,0);
    }


    // Create a grid
    structuredGrid->GetCellData()->SetScalars(cellValues);

    // Create a cell locator to find the cell containing the point
    cellLocator->SetDataSet(structuredGrid);
    cellLocator->BuildLocator();  //

    // Use the cell data
    lut->SetNumberOfTableValues(numberOfCells);
    lut->Build();
    // Assign some specific colors in this case
    lut->SetTableValue(0, 0.2, 0.2, 0.2);//set fill color Grey
    lut->SetTableValue(20, colors->GetColor4d("Yellow").GetData());// cell with value 20 takes yellow color
    lut->SetTableValue(30, colors->GetColor4d("Green").GetData());// cell with value 20 takes yellow color


    // Create a geometry filter to convert the structured grid into a polydata
    vtkSmartPointer<vtkStructuredGridGeometryFilter> geometryFilter = vtkSmartPointer<vtkStructuredGridGeometryFilter>::New();
    geometryFilter->SetInputData(structuredGrid);
    geometryFilter->Update();

    vtkSmartPointer<vtkOpenGLPolyDataMapper> floorMapper = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    floorMapper->SetInputConnection(geometryFilter->GetOutputPort());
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

    hipCenterLabel->SetPosition(520, 10);

    // Add to renderer
    m_hipvtkRenderer->AddActor2D(hipCenterLabel);

    vtkCamera* camera = m_hipvtkRenderer->GetActiveCamera();
    double viewUp[3];
    camera->GetViewUp(viewUp);

    // Flip the view-up direction
    viewUp[1] = -viewUp[1];  // Flip Y component
    camera->SetViewUp(viewUp);

    // Render now to force draw
    m_hipvtkRenderer->ResetCamera();
    m_hipvtkRenderer->GetRenderWindow()->Render();
    m_hipvtkWidget->GetRenderWindow()->Render();
}

void HipCenterUI::executeHipCollection()
{
//    QString apiUrlPoints = QString("http://%1:%2/GetCollectedPointCount")
//            .arg(serverIP)
//            .arg(serverPort);

//    if(m_hipConnectStat == "1")
//    {
//        qDebug()<<" connection stst ";
//        m_objHipCenterApi->m_objHipCenterApiPoints->getHipPointsUrl(apiUrlPoints);
//    }
}

void HipCenterUI::colorHipCenterpoint(double x, double y, double z)
{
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
                if (pointCount<60)
                {

                    cellValues->SetValue(cellId, 20);  //Yellow color cells if point count is below 60
                    cellValues->Modified();
                }
                else  if (pointCount>=60)
                {

                    cellValues->SetValue(cellId, 30); //green color cells if point count is above 60
                    cellValues->Modified();

                    //                    numberofCollectedPtsHip += 60;
                    //                    emit signalNumHipPtsCollected(numberofCollectedPtsHip);
                }
                selectedCellsHip[cellId]++;
            }
            else
            {
                // If the cell is not yet in the map, add it with an initial count of 1
                selectedCellsHip.insert(cellId, 1);
            }
        }

    }

    int greenCellCount = 0;
    for (auto it = selectedCellsHip.begin(); it != selectedCellsHip.end(); ++it)
    {
        if (it.value() >= 60)
        {
            greenCellCount++;
        }
    }

    numberofCollectedPtsHip = greenCellCount*60;

    emit signalNumHipPtsCollected(numberofCollectedPtsHip);
    //    qDebug() << "Number of green cells:" << greenCellCount;
}

void HipCenterUI::slotErrorHip(double error)
{
    //    qDebug()<<" slot recieved error value for hip "<<error;
    m_hipError = error;

    std::stringstream ss;
    ss << "Error:" << m_hipError;
    hipErrorTextActor->SetInput(ss.str().c_str());
    hipErrorTextActor->SetPosition( 0, 0);
    hipErrorTextActor->GetTextProperty()->SetFontSize(20);
    m_hipvtkRenderer->AddActor2D(hipErrorTextActor);
    //    m_pvtkRenderer->GetRenderWindow()->Render();
}

void HipCenterUI::slotMarkerPositionHip(const QList<double> &markerPosition)
{
    if (!m_isFirstValueReceived) {
        m_firstPositionHip = markerPosition;  // Save the first position
        m_isFirstValueReceived = true;     // Set the flag
        qDebug() << "First position saved:" << m_firstPositionHip;
    }

    m_hipMarkerPos[0] = m_firstPositionHip[0] - markerPosition[0];
    m_hipMarkerPos[1] = m_firstPositionHip[1] - markerPosition[1];
    m_hipMarkerPos[2] = m_firstPositionHip[2] - markerPosition[2];

    /// polar coords testing
    double x = m_hipMarkerPos[0];
    double y = m_hipMarkerPos[1];
    double z = m_hipMarkerPos[2];

    vtkSmartPointer<vtkPoints> newPoint = vtkSmartPointer<vtkPoints>::New();
    newPoint->InsertNextPoint(x, y, z);

    // Append the newPoint to the vector of vtkPoints
    markerPtsFromHipApi.push_back(newPoint);

    vtkSmartPointer<vtkSphereSource> m_hipMarkerSph2 = vtkSmartPointer<vtkSphereSource>::New();
    vtkSmartPointer<vtkOpenGLPolyDataMapper> m_hipMarkerMapper2 = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();

    m_hipMarkerSph2->SetCenter(z, -x, 0); // cartesian coords ///x,z,0
    m_hipMarkerSph2->SetRadius(3);
    m_hipMarkerMapper2->SetInputConnection(m_hipMarkerSph2->GetOutputPort());

    colorHipCenterpoint(z,-x,0);

    //vtkSmartPointer <vtkActor> m_hipMarkerActor2 =  vtkSmartPointer <vtkActor>::New();
    m_hipMarkerActor2->SetMapper(m_hipMarkerMapper2);
    m_hipMarkerActor2->GetProperty()->SetColor(1.0, 0.0, 0.0);  // Red color

    //    m_pvtkRenderer->GetRenderWindow()->Render();
}

void HipCenterUI::slotHipCenterDone(QList<double> hipcenter)
{
    qDebug()<<" slot hip center location recieved :: slotHipCenterDone"<<hipcenter[0]<<hipcenter[1]<<hipcenter[2];
    double hipPt[3] = {hipcenter[0],hipcenter[1],hipcenter[2]};

    emit sendWorldCoordinates(hipPt, 1, m_regUiLandmarkName, "Femur");
}

void HipCenterUI::slotConnectionStatus(QString c)
{
    m_hipConnectStat = c;
}

//void HipCenterUI::clearHipCenterScene()
//{
//    // 1. Reset coloring
//    selectedCellsHip.clear();
//    int numberOfCells = cellValues->GetNumberOfTuples();
//    for (int i = 0; i < numberOfCells; ++i)
//    {
//        cellValues->SetValue(i, 0);  // Reset to default (gray)
//    }
//    cellValues->Modified();

//    // 2. Clear plotted marker points
//    markerPtsFromHipApi.clear();

//    // 3. Reset first value flag
//    m_isFirstValueReceived = false;

//    // 4. Remove sphere actor
//    m_hipvtkRenderer->RemoveActor(m_hipMarkerActor2);

//    // 5. Remove text actor (optional)
//    m_hipvtkRenderer->RemoveActor2D(hipErrorTextActor);

//    // 6. Refresh rendering
//    m_openGlRenWin->Render();
//}



void HipCenterUI::clearHipCenterScene()
{

    selectedCellsHip.clear();
    int numberOfCells = cellValues->GetNumberOfTuples();
    for (int i = 0; i < numberOfCells; ++i)
        cellValues->SetValue(i, 0);
    cellValues->Modified();

    markerPtsFromHipApi.clear();
    m_isFirstValueReceived = false;
    m_hipvtkRenderer->RemoveActor(m_hipMarkerActor2);

    vtkSmartPointer<vtkSphereSource> resetSphere = vtkSmartPointer<vtkSphereSource>::New();
    resetSphere->SetCenter(0.0, 0.0, 0.0);  // reset position
    resetSphere->SetRadius(3.0);

    vtkSmartPointer<vtkOpenGLPolyDataMapper> resetMapper = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
    resetMapper->SetInputConnection(resetSphere->GetOutputPort());

    m_hipMarkerActor2->SetMapper(resetMapper);
    m_hipMarkerActor2->GetProperty()->SetColor(1.0, 0.0, 0.0);
    m_hipMarkerActor2->SetVisibility(true);  // ensure it's visible

    m_hipvtkRenderer->AddActor(m_hipMarkerActor2);
    m_hipvtkRenderer->RemoveActor2D(hipErrorTextActor);
    m_openGlRenWin->Render();
}
