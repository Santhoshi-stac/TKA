#include "bonesizecalculation.h"


boneSizeCalculation::boneSizeCalculation(QObject *parent) : QObject(parent)
{
    x3 = y3 = x4 = y4 = 0;
    // vtkWidget = new QVTKOpenGLWidget(this);

    //         // Initialize VTK rendering components
    //         renderer_tka = vtkSmartPointer<vtkRenderer>::New();
    //         renderWindow_tka = vtkSmartPointer<vtkRenderWindow>::New();
    //         renderWindow_tka->AddRenderer(renderer_tka);
    //         vtkWidget->SetRenderWindow(renderWindow_tka);

    //         // Set layout
    //         QVBoxLayout *layout = new QVBoxLayout(this);
    //         layout->addWidget(vtkWidget);
    //         setLayout(layout);
}
//double calculateDistance(const AnatomyData &point1, const AnatomyData &point2) {
//    return std::sqrt(std::pow(point2.x - point1.x, 2) +
//                     std::pow(point2.y - point1.y, 2) +
//                     std::pow(point2.z - point1.z, 2));
//}

void boneSizeCalculation::setFemurLandmarks(const QVector<WorldLandmarkPoint>& landmarks)
{


    qDebug()<<"inside setFemurLandmarks ";
    m_femurLandmarks = landmarks;

    for (int i = 0; i < m_femurLandmarks.size(); ++i) {
        const auto& point = m_femurLandmarks[i];
        qDebug() << i << " " << point.landmarkName << " "
                 << "(" << point.coordinates[0] << "," << point.coordinates[1] << "," << point.coordinates[2] << ")";


        if (point.landmarkName == "Femoral Lateral Epicondyle") {
                  x1 = point.coordinates[0];
                  y1 = point.coordinates[1];
                  z1 = point.coordinates[2];

                  qDebug() << "Femoral Lateral Epicondyle Coordinates:"
                           << x1 << y1 << z1;
}
    }
}

void boneSizeCalculation::setTibiaLandmarks(const QVector<WorldLandmarkPoint>& landmarks)
{

     qDebug()<<"inside setTibiaLandmarks ";
    m_tibiaLandmarks = landmarks;
    for (int i = 0; i < m_tibiaLandmarks.size(); ++i) {
        const auto& point = m_tibiaLandmarks[i];
        qDebug() << i << " " << point.landmarkName << " "
                 << "(" << point.coordinates[0] << "," << point.coordinates[1] << "," << point.coordinates[2] << ")";


        if (point.landmarkName == "Tibia Tuberosity") {
                  x11 = point.coordinates[0];
                  y11 = point.coordinates[1];
                  z11 = point.coordinates[2];

                  qDebug() <<"Tibia Tuberosity"
                           << x11 << y11 << z11;
}
    }
}

void boneSizeCalculation::landmarkDataSlotFromWorldCoordinatesFemur()
{


QString m_direc_Femur = QDir::currentPath() + "/BoneModel/FemurImageLess.stl";

    vtkSmartPointer<vtkSTLReader> m_tkaReaderFemur = vtkSmartPointer<vtkSTLReader>::New();
    m_tkaReaderFemur->SetFileName(m_direc_Femur.toStdString().c_str());
    m_tkaReaderFemur->Update();


    double bounds1[6];
    m_tkaReaderFemur->GetOutput()->GetBounds(bounds1);
    vtkSmartPointer<vtkPlane> clipPlane1 = vtkSmartPointer<vtkPlane>::New();
    clipPlane1->SetOrigin(0.0, 0.0,z1+5 );
    clipPlane1->SetNormal(0.0, 0.0, 1.0);


    vtkSmartPointer<vtkClipPolyData> clipper1 = vtkSmartPointer<vtkClipPolyData>::New();
    clipper1->SetInputConnection(m_tkaReaderFemur->GetOutputPort());
    clipper1->SetClipFunction(clipPlane1);
    clipper1->SetInsideOut(false);
    clipper1->Update();



    qDebug()<<" bb0 for femur ";


    if (/*m_tkaReaderTibia*/clipper1->GetOutput()->GetNumberOfPoints() == 0 || /*m_tkaReaderTibia*/clipper1->GetOutput()->GetNumberOfCells() == 0) {
        std::cerr << "ERROR: STL file is empty or not loaded properly!" << std::endl;
        return;
    }

 // --- Build OBB Tree ---
    vtkSmartPointer<vtkOBBTree> obbTree1 = vtkSmartPointer<vtkOBBTree>::New();
    obbTree1->SetDataSet(clipper1->GetOutput());
    obbTree1->BuildLocator();

    // Get OBB representation (root level)
    vtkNew<vtkPolyData> obbPolyData1;
    obbTree1->GenerateRepresentation(0, obbPolyData1);

    // Extract corner points
    vtkSmartPointer<vtkPoints> points1 = obbPolyData1->GetPoints();
    vtkIdType numPoints = points1->GetNumberOfPoints();

    if (numPoints < 8) {
        std::cerr << "Error: Not enough points in OBB representation." << std::endl;
        return;
    }

    // Define standard bounding box edges
    vtkIdType boxEdges[12][2] = {
        {0,1}, {1,3}, {3,2}, {2,0},  // bottom
        {4,5}, {5,7}, {7,6}, {6,4},  // top
        {0,4}, {1,5}, {2,6}, {3,7}   // verticals
    };

    vtkSmartPointer<vtkCellArray> boundingBoxEdges = vtkSmartPointer<vtkCellArray>::New();
    for (int i = 0; i < 12; ++i) {
        vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
        line->GetPointIds()->SetId(0, boxEdges[i][0]);
        line->GetPointIds()->SetId(1, boxEdges[i][1]);
        boundingBoxEdges->InsertNextCell(line);
    }

    // Create polydata for box
    vtkSmartPointer<vtkPolyData> obbLinePolyData = vtkSmartPointer<vtkPolyData>::New();
    obbLinePolyData->SetPoints(points1);
    obbLinePolyData->SetLines(boundingBoxEdges);

    // Create mapper and actor for bounding box
    vtkSmartPointer<vtkPolyDataMapper> boundingBoxMapper1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    boundingBoxMapper1->SetInputData(obbLinePolyData);

    vtkSmartPointer<vtkActor> BoxActor1 = vtkSmartPointer<vtkActor>::New();
    BoxActor1->SetMapper(boundingBoxMapper1);
    BoxActor1->GetProperty()->SetColor(0, 1, 0); // Green
    BoxActor1->GetProperty()->SetLineWidth(2.0);

    // Create mapper and actor for femur
//    vtkSmartPointer<vtkPolyDataMapper> femurMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    femurMapper->SetInputConnection(clipper1->GetOutputPort());

//    vtkSmartPointer<vtkActor> femurActor = vtkSmartPointer<vtkActor>::New();
//    femurActor->SetMapper(femurMapper);
//    femurActor->GetProperty()->SetColor(1.0, 0.8, 0.6); // Skin color
//    femurActor->GetProperty()->SetOpacity(0.6);        // Semi-transparent

    // Optionally print bounding box dimensions
    double bounds2[6];
    BoxActor1->GetBounds(bounds2);
    double length1 = bounds2[1] - bounds2[0];
    double width1  = bounds2[3] - bounds2[2];
    double height1 = bounds2[5] - bounds2[4];

    std::cout << "femoral_Length: " << length1 << std::endl;
    std::cout << "femoral_Width:  " << width1 << std::endl;
    std::cout << "femoral_Height: " << height1 << std::endl;

//    // Setup renderer and window
//    vtkSmartPointer<vtkRenderer> renderer_tka = vtkSmartPointer<vtkRenderer>::New();
//    renderer_tka->AddActor(femurActor);
//    renderer_tka->AddActor(BoxActor1);
//    renderer_tka->SetBackground(0.1, 0.1, 0.1);

//    vtkSmartPointer<vtkRenderWindow> renderWindow_tka = vtkSmartPointer<vtkRenderWindow>::New();
//    renderWindow_tka->AddRenderer(renderer_tka);
//    renderWindow_tka->SetSize(800, 600);

//    // Setup interactor
//    vtkSmartPointer<vtkRenderWindowInteractor> interactor_tka = vtkSmartPointer<vtkRenderWindowInteractor>::New();
//    interactor_tka->SetRenderWindow(renderWindow_tka);

//    vtkSmartPointer<vtkInteractorStyleTrackballCamera> style = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
//    interactor_tka->SetInteractorStyle(style);

//    // Start interaction
//    renderWindow_tka->Render();
//    interactor_tka->Initialize();
//    interactor_tka->Start();



    emit femurDimensionsCalculated(length1, width1, height1);



   }

void boneSizeCalculation::landmarkDataSlotFromWorldCoordinatesTibia()
{

        QString m_direc_tibia = QDir::currentPath() + "/BoneModel/dummytibia.stl";

        vtkSmartPointer<vtkSTLReader> m_tkaReaderTibia = vtkSmartPointer<vtkSTLReader>::New();
        m_tkaReaderTibia->SetFileName(m_direc_tibia.toStdString().c_str());
        m_tkaReaderTibia->Update();

        double bounds[6];
        m_tkaReaderTibia->GetOutput()->GetBounds(bounds);
        vtkSmartPointer<vtkPlane> clipPlane = vtkSmartPointer<vtkPlane>::New();
       //double zm=529.805;
        clipPlane->SetOrigin(0.0, 0.0, z11-15);
        clipPlane->SetNormal(0.0, 0.0, -1.0);

        vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
        clipper->SetInputConnection(m_tkaReaderTibia->GetOutputPort());
        clipper->SetClipFunction(clipPlane);
        clipper->Update();
        clipper->SetInsideOut(false);

          qDebug()<<" bb0 for tibia ";

        vtkNew<vtkNamedColors> colors_tka;


        if (/*m_tkaReaderTibia*/clipper->GetOutput()->GetNumberOfPoints() == 0 || /*m_tkaReaderTibia*/clipper->GetOutput()->GetNumberOfCells() == 0) {
            std::cerr << "ERROR: STL file is empty or not loaded properly!" << std::endl;
            return;
        }

        vtkSmartPointer<vtkOBBTree> obbTree = vtkSmartPointer<vtkOBBTree>::New();
        obbTree->SetDataSet(/*m_tkaReaderTibia*/clipper->GetOutput());
        obbTree->BuildLocator();

        vtkNew<vtkPolyData> obbPolyData;
        obbTree->GenerateRepresentation(0, obbPolyData);

        vtkSmartPointer<vtkPoints> points = obbPolyData->GetPoints();
        vtkSmartPointer<vtkCellArray> cells = obbPolyData->GetPolys();

        vtkIdType nCells = obbPolyData->GetNumberOfCells();
        std::cout << "Number of OBB Cells: " << nCells << std::endl;


        vtkIdType boxEdges[12][2] = {
            {0,1}, {1,3}, {3,2}, {2,0},  // bottom
            {4,5}, {5,7}, {7,6}, {6,4},  // top
            {0,4}, {1,5}, {2,6}, {3,7}   // verticals
        };

        vtkSmartPointer<vtkCellArray> boundingBoxEdges = vtkSmartPointer<vtkCellArray>::New();
        for (int i = 0; i < 12; ++i) {
            vtkSmartPointer<vtkLine> line = vtkSmartPointer<vtkLine>::New();
            line->GetPointIds()->SetId(0, boxEdges[i][0]);
            line->GetPointIds()->SetId(1, boxEdges[i][1]);
            boundingBoxEdges->InsertNextCell(line);
        }

        // Create polydata for box
        vtkSmartPointer<vtkPolyData> obbLinePolyData = vtkSmartPointer<vtkPolyData>::New();
        obbLinePolyData->SetPoints(points);
        obbLinePolyData->SetLines(boundingBoxEdges);

        // Create mapper and actor for bounding box
        vtkSmartPointer<vtkPolyDataMapper> boundingBoxMapper1 = vtkSmartPointer<vtkPolyDataMapper>::New();
        boundingBoxMapper1->SetInputData(obbLinePolyData);

        vtkSmartPointer<vtkActor> BoxActor1 = vtkSmartPointer<vtkActor>::New();
        BoxActor1->SetMapper(boundingBoxMapper1);
        BoxActor1->GetProperty()->SetColor(0, 1, 0); // Green
        BoxActor1->GetProperty()->SetLineWidth(2.0);

//        // Create mapper and actor for femur
//        vtkSmartPointer<vtkPolyDataMapper> femurMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//        femurMapper->SetInputConnection(clipper->GetOutputPort());

//        vtkSmartPointer<vtkActor> femurActor = vtkSmartPointer<vtkActor>::New();
//        femurActor->SetMapper(femurMapper);
//        femurActor->GetProperty()->SetColor(1.0, 0.8, 0.6); // Skin color
//        femurActor->GetProperty()->SetOpacity(0.6);        // Semi-transparent

        // Optionally print bounding box dimensions
        double bounds2[6];
        BoxActor1->GetBounds(bounds2);
        double length2 = bounds2[1] - bounds2[0];
        double width2  = bounds2[3] - bounds2[2];
        double height2 = bounds2[5] - bounds2[4];

        std::cout << "tibial_Length: " << length2 << std::endl;
        std::cout << "tibial_Width:  " << width2 << std::endl;
        std::cout << "tibial_Height: " << height2 << std::endl;

//        // Setup renderer and window
//        vtkSmartPointer<vtkRenderer> renderer_tka = vtkSmartPointer<vtkRenderer>::New();
//        renderer_tka->AddActor(femurActor);
//        renderer_tka->AddActor(BoxActor1);
//        renderer_tka->SetBackground(0.1, 0.1, 0.1);

//        vtkSmartPointer<vtkRenderWindow> renderWindow_tka = vtkSmartPointer<vtkRenderWindow>::New();
//        renderWindow_tka->AddRenderer(renderer_tka);
//        renderWindow_tka->SetSize(800, 600);

//        // Setup interactor
//        vtkSmartPointer<vtkRenderWindowInteractor> interactor_tka = vtkSmartPointer<vtkRenderWindowInteractor>::New();
//        interactor_tka->SetRenderWindow(renderWindow_tka);

//        vtkSmartPointer<vtkInteractorStyleTrackballCamera> style = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
//        interactor_tka->SetInteractorStyle(style);

//        // Start interaction
//        renderWindow_tka->Render();
//        interactor_tka->Initialize();
//        interactor_tka->Start();




        emit tibiaDimensionsCalculated(length2, width2, height2);




}
