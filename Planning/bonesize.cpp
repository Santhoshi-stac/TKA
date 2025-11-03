#include "bonesize.h"

boneSize::boneSize(QObject *parent) : QObject(parent)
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
double calculateDistance(const AnatomyData &point1, const AnatomyData &point2) {
    return std::sqrt(std::pow(point2.x - point1.x, 2) +
                     std::pow(point2.y - point1.y, 2) +
                     std::pow(point2.z - point1.z, 2));
}
void boneSize::landmarkDataSlot(QHash<int, AnatomyData> landmarkData)
{
    for (auto it = landmarkData.begin(); it != landmarkData.end(); ++it) {

        AnatomyData data =it.value();  // Return the AnatomyData if boneName matches
        qDebug() << "Bone Name:" << data.boneName
                 << ", Anatomy ID:" << data.anatomyId
                 << ", Anatomy:" << data.anatomy
                 << ", Coordinates:" << data.x << data.y << data.z;

    }

    QVector<QString> anatomyList;
    for (auto it = landmarkData.begin(); it != landmarkData.end(); ++it) {
        anatomyList.append(it.value().anatomy);
    }

    //double x1, y1, z1;
    //double x2, y2, z2;
    //double x6, y6, z6;
    //double x7, y7, z7;




    QString landmark1Name = "";
    QString landmark2Name = "";


    for (auto it = landmarkData.begin(); it != landmarkData.end(); ++it) {

        AnatomyData data =it.value();
        //        if (data.anatomy == "Femoral Lateral Epicondyle") {
        //            x1 = data.x;
        //            y1 = data.y;
        //            z1 = data.z;
        //            qDebug() << "Femoral Lateral Epicondyle";
        //            qDebug() << "Coordinates: " << x1 << y1 << z1;
        //        } if (data.anatomy == "Femoral Medial Epicondyle") {
        //            x2 = data.x;
        //            y2 = data.y;
        //            z2 = data.z;
        //            qDebug() << "Femoral Medial Epicondyle";
        //            qDebug() << "Coordinates: " << x2 << y2 << z2;
        //        }
        //        if (data.anatomy == "Femoral Medial Posterior Condyle") {
        //                    x3 = data.x;
        //                    y3 = data.y;
        //                    z3 = data.z;
        //                    qDebug() << "Femoral Medial Posterior Condyle";
        //                    qDebug() << "Coordinates: " << x3 << y3 << z3;
        //                }
        //        if (data.anatomy == "Femoral Lateral Posterior Condyle") {
        //                    x4 = data.x;
        //                    y4 = data.y;
        //                    z4 = data.z;
        //                    qDebug() << "Femoral Lateral Posterior Condyle";
        //                    qDebug() << "Coordinates: " << x4 << y4 << z4;
        //                }
        if (data.anatomy == "Anterior Cortex") {
            x5 = data.x;
            y5 = data.y;
            z5 = data.z;
            qDebug() << "Anterior Cortex";
            qDebug() << "Coordinates: " << x5 << y5 << z5;
        }
        //        if (data.anatomy == "Tibial Medial Plateau") {
        //            x6 = data.x;
        //            y6 = data.y;
        //            z6 = data.z;
        //            qDebug() << "Tibial Medial Plateau";
        //            qDebug() << "Coordinates: " << x6 << y6 << z6;
        //        }

        //        if (data.anatomy == "Tibial Lateral Plateau") {
        //            x7 = data.x;
        //            y7 = data.y;
        //            z7 = data.z;
        //            qDebug() << "Tibial Lateral Plateau";
        //            qDebug() << "Coordinates: " << x7 << y7 << z7;
        //        }
        //        if (data.anatomy == "Tibial Medial Malleolus") {
        //            x8 = data.x;
        //            y8 = data.y;
        //            z8 = data.z;
        //            qDebug() << "Tibial Medial Malleolus";
        //            qDebug() << "Coordinates: " << x8 << y8 << z8;
        //        }
        //        if (data.anatomy == "Tibial Lateral Malleolus") {
        //            x9 = data.x;
        //            y9 = data.y;
        //            z9 = data.z;
        //            qDebug() << "Tibial Lateral Malleolus";
        //            qDebug() << "Coordinates: " << x9 << y9 << z9;
        //        }
        //        if (data.anatomy == "Tibial Knee Centre") {
        //            x10 = data.x;
        //            y10 = data.y;
        //            z10 = data.z;
        //            qDebug() << "Tibial Knee Centre";
        //            qDebug() << "Coordinates: " << x10 << y10 << z10;
        //        }
        if (data.anatomy == "Tibia Tuberosity") {
            x11 = data.x;
            y11 = data.y;
            z11 = data.z;
            qDebug() << "Tibia Tuberosity";
            qDebug() << "Coordinates: " << x11 << y11 << z11;
        }
    }
    //    double distancePostEpicondyle = std::sqrt(std::pow(x2 - x1, 2) +
    //                                              std::pow(y2 - y1, 2) +
    //                                              std::pow(z2 - z1, 2));
    //    qDebug() << "Distance between PostEpi"  << ":" << distancePostEpicondyle;


    //      double ABx = x4 - x3;
    //       double ABy = y4 - y3;
    //       double ABz = z4 - z3;


    //       double APx = x5 - x3;
    //       double APy = y5 - y3;
    //       double APz = z5 - z3;


    //       double AB_dot_AB = ABx * ABx + ABy * ABy + ABz * ABz;
    //       double AP_dot_AB = APx * ABx + APy * ABy + APz * ABz;


    //       double t = AP_dot_AB / AB_dot_AB;


    //        xP = x3 + t * ABx;
    //        yP = y3 + t * ABy;
    //        zP = z3 + t * ABz;
    //qDebug() << "perpendicular Coordinates: " << xP << yP << zP;
    //double distCortexPostCondyle = std::sqrt(std::pow(xP - x5, 2) +
    //                                          std::pow(yP - y5, 2) +
    //                                          std::pow(zP - z5, 2));
    //qDebug() << "Distance between perpendicular"  << ":" << distCortexPostCondyle;

    //double distTibiaPlateau = std::sqrt(std::pow(x7 - x6, 2) +
    //                                          std::pow(y7 - y6, 2) +
    //                                          std::pow(z7 - z6, 2));
    //qDebug() << "Distance between  tibia Plateau"  << ":" << distTibiaPlateau;

    //double addedPlateau =distTibiaPlateau + 3.06;
    //qDebug() << "added Plateau"  << ":" << addedPlateau;


    //double ABx1 = x9 - x8;
    // double ABy1 = y9 - y8;
    // double ABz1 = z9 - z8;


    // double APx2 = x10 - x8;
    // double APy2 = y10 - y8;
    // double APz2 = z10 - z8;


    // double AB_dot_AB1 = ABx1 * ABx1 + ABy1 * ABy1 + ABz1 * ABz1;
    // double AP_dot_AB1 = APx2 * ABx1 + APy2 * ABy1 + APz2 * ABz1;


    // double t1 = AP_dot_AB1 / AB_dot_AB1;


    //  xP1 = x9 - t1 * ABx1;
    //  yP1 = y9 - t1 * ABy1;
    //  zP1 = z9 - t1 * ABz1;
    ////####

    //  double ABx3 = x10 - xP1;
    //   double ABy3 = y10 - yP1;
    //   double ABz3 = z10 - zP1;


    //   double APx4 = x11 - xP1;
    //   double APy4 = y11 - yP1;
    //   double APz4 = z11 - zP1;


    //   double AB_dot_AB2 = ABx3 * ABx3 + ABy3 * ABy3 + ABz3 * ABz3;
    //   double AP_dot_AB2 = APx4 * ABx3 + APy4 * ABy3 + APz4 * ABz3;


    //   double t2 = AP_dot_AB2 / AB_dot_AB2;


    //    xP2 = xP1 + t2 * ABx3;
    //    yP2 = yP1 + t2 * ABy3;
    //    zP2 = zP1 + t2 * ABz3;

    //    double tuberCenter = std::sqrt(std::pow(xP2 - x11, 2) +
    //                                              std::pow(yP2 - y11, 2) +
    //                                              std::pow(zP2 - z11, 2));
    //    qDebug() << "Distance between  tuberCenter"  << ":" << tuberCenter;

    //    double addedtuberCenter =tuberCenter + 1.10;
    //    qDebug() << " addedtuberCenter"  << ":" << addedtuberCenter;

    QString m_direc_tibia = QDir::currentPath() + "/BoneModel/TibiaModel.stl";

    vtkSmartPointer<vtkSTLReader> m_tkaReaderTibia = vtkSmartPointer<vtkSTLReader>::New();
    m_tkaReaderTibia->SetFileName(m_direc_tibia.toStdString().c_str());
    m_tkaReaderTibia->Update();

    double bounds[6];
    m_tkaReaderTibia->GetOutput()->GetBounds(bounds);
    vtkSmartPointer<vtkPlane> clipPlane = vtkSmartPointer<vtkPlane>::New();
    clipPlane->SetOrigin(0.0, 0.0, z11-15);
    clipPlane->SetNormal(0.0, 0.0, -1.0);

    vtkSmartPointer<vtkClipPolyData> clipper = vtkSmartPointer<vtkClipPolyData>::New();
    clipper->SetInputConnection(m_tkaReaderTibia->GetOutputPort());
    clipper->SetClipFunction(clipPlane);
    clipper->Update();

    vtkNew<vtkNamedColors> colors_tka;


    if (/*m_tkaReaderTibia*/clipper->GetOutput()->GetNumberOfPoints() == 0 || /*m_tkaReaderTibia*/clipper->GetOutput()->GetNumberOfCells() == 0) {
        std::cerr << "ERROR: STL file is empty or not loaded properly!" << std::endl;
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


    std::vector<std::vector<vtkIdType>> cellGroups;
    std::vector<vtkIdType> currentGroup;

    for (vtkIdType i = 0; i < nCells; i++) {
        vtkSmartPointer<vtkIdList> idList = vtkSmartPointer<vtkIdList>::New();
        obbPolyData->GetCellPoints(i, idList);

        double minBounds[3] = {DBL_MAX, DBL_MAX, DBL_MAX};
        double maxBounds[3] = {DBL_MIN, DBL_MIN, DBL_MIN};

        for (vtkIdType j = 0; j < idList->GetNumberOfIds(); j++) {
            double point[3];
            points->GetPoint(idList->GetId(j), point);

            // Update min and max bounds
            for (int k = 0; k < 3; k++) {
                if (point[k] < minBounds[k])
                    minBounds[k] = point[k];
                if (point[k] > maxBounds[k])
                    maxBounds[k] = point[k];
            }
        }




        currentGroup.push_back(i);


        if (currentGroup.size() == 6)
        {
            cellGroups.push_back(currentGroup);
            currentGroup.clear();
        }
    }


    if (!currentGroup.empty())
    {
        cellGroups.push_back(currentGroup);
    }



    vtkSmartPointer<vtkPolyData> boundingBoxesPolyData = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPoints> boundingBoxPoints = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkCellArray> boundingBoxCells = vtkSmartPointer<vtkCellArray>::New();

    if (!cellGroups.empty())
    {
        for (const auto& cellId : cellGroups[0])
        {
            vtkSmartPointer<vtkIdList> idList = vtkSmartPointer<vtkIdList>::New();
            obbPolyData->GetCellPoints(cellId, idList);

            // Extract and store vertices of the cell
            for (vtkIdType j = 0; j < idList->GetNumberOfIds(); j++)
            {
                double point[3];
                points->GetPoint(idList->GetId(j), point);
                boundingBoxPoints->InsertNextPoint(point);
            }
        }

    }
    vtkIdType numberOfPoints = boundingBoxPoints->GetNumberOfPoints();
    if (numberOfPoints >= 8) {

        double pointA[3], pointB[3], pointC[3], pointD[3];


        boundingBoxPoints->GetPoint(0, pointA);
        boundingBoxPoints->GetPoint(1, pointB);
        boundingBoxPoints->GetPoint(2, pointC);
        boundingBoxPoints->GetPoint(3, pointD);



        width = vtkMath::Distance2BetweenPoints(pointA, pointB);
        length = vtkMath::Distance2BetweenPoints(pointA, pointD);

        length = sqrt(length);
        width = sqrt(width);


        std::cout << "Length: " << length << std::endl;
        std::cout << "Width: " << width << std::endl;
    }




    QString m_direc_Femur = QDir::currentPath() + "/BoneModel/FemurModel.stl";

    vtkSmartPointer<vtkSTLReader> m_tkaReaderFemur = vtkSmartPointer<vtkSTLReader>::New();
    m_tkaReaderFemur->SetFileName(m_direc_Femur.toStdString().c_str());
    m_tkaReaderFemur->Update();


    double bounds1[6];
    m_tkaReaderFemur->GetOutput()->GetBounds(bounds1);
    vtkSmartPointer<vtkPlane> clipPlane1 = vtkSmartPointer<vtkPlane>::New();
    clipPlane1->SetOrigin(0.0, 0.0, (bounds1[5] *3)/4);
    clipPlane->SetNormal(0.0, 0.0, -1.0);

    vtkSmartPointer<vtkClipPolyData> clipper1 = vtkSmartPointer<vtkClipPolyData>::New();
    clipper1->SetInputConnection(m_tkaReaderFemur->GetOutputPort());
    clipper1->SetClipFunction(clipPlane1);
    clipper1->Update();

    qDebug()<<" bb0 ";


    if (/*m_tkaReaderTibia*/clipper1->GetOutput()->GetNumberOfPoints() == 0 || /*m_tkaReaderTibia*/clipper1->GetOutput()->GetNumberOfCells() == 0) {
        std::cerr << "ERROR: STL file is empty or not loaded properly!" << std::endl;
    }

    vtkSmartPointer<vtkOBBTree> obbTree1 = vtkSmartPointer<vtkOBBTree>::New();
    obbTree1->SetDataSet(/*m_tkaReaderTibia*/clipper1->GetOutput());
    obbTree1->BuildLocator();

    vtkNew<vtkPolyData> obbPolyData1;
    obbTree1->GenerateRepresentation(1, obbPolyData1);



    vtkSmartPointer<vtkPoints> points1 = obbPolyData1->GetPoints();
    vtkSmartPointer<vtkCellArray> cells1 = obbPolyData1->GetPolys();

    vtkIdType nCells1 = obbPolyData1->GetNumberOfCells();
    std::cout << "Number of OBB Cells: " << nCells1 << std::endl;


    std::vector<std::vector<vtkIdType>> cellGroups1;
    std::vector<vtkIdType> currentGroup1;

    for (vtkIdType i = 0; i < nCells; i++)
    {
        vtkSmartPointer<vtkIdList> idList1 = vtkSmartPointer<vtkIdList>::New();
        obbPolyData1->GetCellPoints(i, idList1);

        double minBounds1[3] = {DBL_MAX, DBL_MAX, DBL_MAX};
        double maxBounds1[3] = {DBL_MIN, DBL_MIN, DBL_MIN};

        for (vtkIdType j = 0; j < idList1->GetNumberOfIds(); j++) {
            double point1[3];
            points1->GetPoint(idList1->GetId(j), point1);

            // Update min and max bounds
            for (int k = 0; k < 3; k++) {
                if (point1[k] < minBounds1[k])
                    minBounds1[k] = point1[k];
                if (point1[k] > maxBounds1[k])
                    maxBounds1[k] = point1[k];
            }
        }



        currentGroup1.push_back(i);


        if (currentGroup1.size() == 6)
        {
            cellGroups1.push_back(currentGroup1);
            currentGroup1.clear();
        }
    }


    if (!currentGroup1.empty())
    {
        cellGroups1.push_back(currentGroup1);
    }

    vtkSmartPointer<vtkPolyData> boundingBoxesPolyData1 = vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkPoints> boundingBoxPoints1 = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkCellArray> boundingBoxCells1 = vtkSmartPointer<vtkCellArray>::New();

    if (!cellGroups1.empty())
    {
        for (const auto& cellId1 : cellGroups1[0])     //4 FEMUR
        {
            vtkSmartPointer<vtkIdList> idList1 = vtkSmartPointer<vtkIdList>::New();
            obbPolyData1->GetCellPoints(cellId1, idList1);

            // Extract and store vertices of the cell
            for (vtkIdType j = 0; j < idList1->GetNumberOfIds(); j++)
            {
                double point1[3];
                points1->GetPoint(idList1->GetId(j), point1);
                boundingBoxPoints1->InsertNextPoint(point1);
            }
        }

        vtkIdType numberOfPoints1 = boundingBoxPoints1->GetNumberOfPoints();

        // Check if we have enough points for a bounding box (at least 8 points)
        if (numberOfPoints1 >= 8)
        {
            // Define the twelve edges of the bounding box
            vtkIdType boundingBoxEdges1[12][2] = {
                {0, 1}, {1, 2}, {2, 3}, {3, 0}, // Bottom face
                {4, 5}, {5, 6}, {6, 7}, {7, 4}, // Top face
                {0, 4}, {1, 5}, {2, 6}, {3, 7}  // Vertical edges
            };

            // Add bounding box edges to the cells
            for (int i = 0; i < 12; i++)
            {
                vtkSmartPointer<vtkLine> line1 = vtkSmartPointer<vtkLine>::New();
                line1->GetPointIds()->SetId(0, boundingBoxEdges1[i][0]);
                line1->GetPointIds()->SetId(1, boundingBoxEdges1[i][1]);
                boundingBoxCells1->InsertNextCell(line1);
            }
            boundingBoxesPolyData1->SetLines(boundingBoxCells1);
        }
    }


    //                            vtkIdType numberOfPoints1 = boundingBoxPoints1->GetNumberOfPoints();
    //                            if (numberOfPoints1 >= 8) {

    //                                double pointA1[3], pointB1[3], pointC1[3], pointD1[3];


    //                                boundingBoxPoints1->GetPoint(0, pointA1);
    //                                boundingBoxPoints1->GetPoint(1, pointB1);
    //                                boundingBoxPoints1->GetPoint(2, pointC1);
    //                                boundingBoxPoints1->GetPoint(3, pointD1);


    //                               width2 = vtkMath::Distance2BetweenPoints(pointA1, pointB1);
    //                               length2 = vtkMath::Distance2BetweenPoints(pointA1, pointD1);


    //                                length2 = sqrt(length2);
    //                                width2 = sqrt(width2);

    //                                std::cout << "length2: " << length2 << std::endl;
    //                                std::cout << "Width2: " << width2 << std::endl;
    //                            }



    boundingBoxesPolyData1->SetPoints(boundingBoxPoints1);
    boundingBoxesPolyData1->SetLines(boundingBoxCells1);

    // Create mapper and actor for bounding boxes
    vtkSmartPointer<vtkPolyDataMapper> boundingBoxMapper1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    boundingBoxMapper1->SetInputData(boundingBoxesPolyData1);
    vtkSmartPointer<vtkActor> BoxActor1 = vtkSmartPointer<vtkActor>::New();
    BoxActor1->SetMapper(boundingBoxMapper1);
    BoxActor1->GetProperty()->SetColor(0, 1, 0); // Green color for bounding boxes
    BoxActor1->GetProperty()->SetLineWidth(2.0);

    double bounds2[6];
    BoxActor1->GetBounds(bounds2); // Get the bounds of the actor

    double length2 = bounds2[1] - bounds2[0]; // X-axis length
    double width2  = bounds2[3] - bounds2[2]; // Y-axis width
    double height2 = bounds2[5] - bounds2[4]; // Z-axis height

    std::cout << "Length: " << length2 << std::endl;
    std::cout << "Width: " << width2 << std::endl;
    std::cout << "Height: " << height2 << std::endl;




    emit bonesize(width,length,height2,width2);

}
