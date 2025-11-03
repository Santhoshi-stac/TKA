#include "visaliseaxis.h"

VisaliseAxis::VisaliseAxis(QWidget *parent) : QWidget(parent)
{
}

vtkSmartPointer<vtkActor> VisaliseAxis::DrawLine( double point1[3],  double point2[3],  double color[3])
{
    vtkSmartPointer<vtkLineSource> lineSource = vtkSmartPointer<vtkLineSource>::New();
    lineSource->SetPoint1(point1);
    lineSource->SetPoint2(point2);
    lineSource->Update();

    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(lineSource->GetOutputPort());

    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(color);
    actor->GetProperty()->SetLineWidth(2);

    return actor;
}

vtkSmartPointer<vtkActor> VisaliseAxis::DrawPerpendicularLineToPlane(vtkSmartPointer<vtkPlaneSource> planeSource, double point[3])
{
    // Get plane origin and normal
    double planeOrigin[3];
    planeSource->GetOrigin(planeOrigin);

    double planeNormal[3];
    planeSource->GetNormal(planeNormal);

    // Calculate projection of point onto the plane
    double pointToOrigin[3] = {
        point[0] - planeOrigin[0],
        point[1] - planeOrigin[1],
        point[2] - planeOrigin[2]
    };
    double distanceToPlane = vtkMath::Dot(pointToOrigin, planeNormal); // Distance from point to plane

    double projection[3] = {
        point[0] - distanceToPlane * planeNormal[0],
        point[1] - distanceToPlane * planeNormal[1],
        point[2] - distanceToPlane * planeNormal[2]
    };

    vtkSmartPointer<vtkLineSource> lineSource = vtkSmartPointer<vtkLineSource>::New();
    lineSource->SetPoint1(point);
    lineSource->SetPoint2(projection);
    lineSource->Update();

    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    lineMapper->SetInputConnection(lineSource->GetOutputPort());

    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
    lineActor->SetMapper(lineMapper);
    lineActor->GetProperty()->SetColor(0,1,0); // Set line color

    return lineActor;
}



vtkSmartPointer<vtkActor> VisaliseAxis::DrawParallelLineToPlane(double inputPoints[3],
double mainLineP1[3], double mainLineP2[3],
vtkSmartPointer<vtkPlaneSource> plane) {

    // Get the direction of the main line
    double direction[3];
    direction[0] = mainLineP2[0] - mainLineP1[0]; // Correcting direction calculation
    direction[1] = mainLineP2[1] - mainLineP1[1];
    direction[2] = mainLineP2[2] - mainLineP1[2];

    // Find the plane's normal
    double planeNormal[3];
    plane->GetNormal(planeNormal);

    // Compute the intersection point
    double numerator = planeNormal[0] * (plane->GetOrigin()[0] - inputPoints[0]) +
            planeNormal[1] * (plane->GetOrigin()[1] - inputPoints[1]) +
            planeNormal[2] * (plane->GetOrigin()[2] - inputPoints[2]);

    double denominator = planeNormal[0] * direction[0] +
            planeNormal[1] * direction[1] +
            planeNormal[2] * direction[2];

    // Avoid division by zero (line is parallel to the plane)
    if (std::abs(denominator) < 1e-6) {
        std::cerr << "The line is parallel to the plane. No intersection." << std::endl;
        return nullptr;
    }

    double t = numerator / denominator;

    double intersection[3];
    intersection[0] = inputPoints[0] + t * direction[0];
    intersection[1] = inputPoints[1] + t * direction[1];
    intersection[2] = inputPoints[2] + t * direction[2];

    // Create a line from the input point to the intersection
    vtkSmartPointer<vtkLineSource> lineToPlane = vtkSmartPointer<vtkLineSource>::New();
    lineToPlane->SetPoint1(inputPoints);
    lineToPlane->SetPoint2(intersection);

    // Create the mapper and actor for the line
    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    lineMapper->SetInputConnection(lineToPlane->GetOutputPort());

    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
    lineActor->SetMapper(lineMapper);
    lineActor->GetProperty()->SetColor(0, 1, 0);

    return lineActor;
}


vtkSmartPointer<vtkActor> VisaliseAxis::CreatePlaneActor(double point1[3], double point2[3], double width)
{
    // Compute a perpendicular vector to the line for the plane width
    double direction[3] = {point2[0] - point1[0], point2[1] - point1[1], point2[2] - point1[2]};
    double perpendicular[3] = {-direction[1], direction[0], 0}; // A simple perpendicular vector
    double magnitude = std::sqrt(perpendicular[0] * perpendicular[0] + perpendicular[1] * perpendicular[1] + perpendicular[2] * perpendicular[2]);

    // Normalize the perpendicular vector
    perpendicular[0] /= magnitude;
    perpendicular[1] /= magnitude;
    perpendicular[2] /= magnitude;

    // Scale to half the width
    perpendicular[0] *= width / 2.0;
    perpendicular[1] *= width / 2.0;
    perpendicular[2] *= width / 2.0;

    // Define four points of the plane
    double p1[3] = {point1[0] - perpendicular[0], point1[1] - perpendicular[1], point1[2] - perpendicular[2]};
    double p2[3] = {point1[0] + perpendicular[0], point1[1] + perpendicular[1], point1[2] + perpendicular[2]};
    double p3[3] = {point2[0] + perpendicular[0], point2[1] + perpendicular[1], point2[2] + perpendicular[2]};
    double p4[3] = {point2[0] - perpendicular[0], point2[1] - perpendicular[1], point2[2] - perpendicular[2]};

    // Create points for the plane
    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
    points->InsertNextPoint(p1);
    points->InsertNextPoint(p2);
    points->InsertNextPoint(p3);
    points->InsertNextPoint(p4);

    // Create a polygon
    vtkSmartPointer<vtkPolygon> polygon = vtkSmartPointer<vtkPolygon>::New();
    polygon->GetPointIds()->SetNumberOfIds(4); // Four corners of the rectangle
    polygon->GetPointIds()->SetId(0, 0);
    polygon->GetPointIds()->SetId(1, 1);
    polygon->GetPointIds()->SetId(2, 2);
    polygon->GetPointIds()->SetId(3, 3);

    // Create a cell array to hold the polygon
    vtkSmartPointer<vtkCellArray> polygons = vtkSmartPointer<vtkCellArray>::New();
    polygons->InsertNextCell(polygon);

    // Create a polydata object
    vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();
    polyData->SetPoints(points);
    polyData->SetPolys(polygons);

    // Create a mapper
    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputData(polyData);

    // Create an actor
    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);

    return actor;
}



vtkSmartPointer<vtkPlaneSource> VisaliseAxis::drawAnteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1,
                                                                             vtkSmartPointer<vtkPlaneSource> plane2,
                                                                             double implantXlength, double implantYlength , vtkRenderer* renderer)
{

    /// testing plane with angles
    //    qDebug()<<" anterior to posterior length of implant : "<<implantYlength;

    /// find central line of plane 2
    double plane2Origin[3]; // right
    double plane2Point1[3]; // right
    double plane2Point2[3]; // left
    double plane2Point3[3]; // left

    plane2->GetOrigin(plane2Origin);
    plane2->GetPoint1(plane2Point1);
    plane2->GetPoint2(plane2Point2);

    // Calculate the point above the origin (opposite corner)
    for (int i = 0; i < 3; ++i) {
        plane2Point3[i] = plane2Origin[i] + (plane2Point2[i] - plane2Origin[i]) + (plane2Point1[i] - plane2Origin[i]);
    }

    std::array<double, 3> tst1 = CalculatePoint(plane2Origin, plane2Point1, impThick_ant-impLength_antCham);
    double medialDistalChampt[3] = {tst1[0], tst1[1], tst1[2]};
    //    vtkSmartPointer<vtkSphereSource> sp1 = vtkSmartPointer<vtkSphereSource>::New();
    //    sp1->SetCenter(medialDistalChampt);
    //    sp1->Update();
    //    plotActor(sp1->GetOutput(), renderer, green);

    std::array<double, 3> tst2 = CalculatePoint(plane2Point2, plane2Point3, impThick_ant-impLength_antCham);
    double lateralDistalChampt[3] = {tst2[0], tst2[1], tst2[2]};
    //    vtkSmartPointer<vtkSphereSource> sp2 = vtkSmartPointer<vtkSphereSource>::New();
    //    sp2->SetCenter(lateralDistalChampt);
    //    sp2->Update();
    //    plotActor(sp2->GetOutput(), renderer, green);


    // anterior plane
    double plane1Origin[3]; // top right
    double plane1Point1[3]; // top left
    double plane1Point2[3]; // bottom right
    double plane1Point3[3]; // bottom left

    plane1->GetOrigin(plane1Origin);
    plane1->GetPoint1(plane1Point1);
    plane1->GetPoint2(plane1Point2);

    // Calculate the point above the origin (opposite corner)
    for (int i = 0; i < 3; ++i) {
        plane1Point3[i] = plane1Origin[i] + (plane1Point2[i] - plane1Origin[i]) + (plane1Point1[i] - plane1Origin[i]);
    }



    //    vtkSmartPointer<vtkSphereSource> sp = vtkSmartPointer<vtkSphereSource>::New();
    //    sp->SetCenter(plane1Point3);
    //    sp->Update();
    //    plotActor(sp->GetOutput(), renderer, red);

    std::array<double, 3> tst3 = CalculatePoint(plane1Point2, plane1Origin, -impLength_ant);
    double medialAnteriorChampt[3] = {tst3[0], tst3[1], tst3[2]};
    //    vtkSmartPointer<vtkSphereSource> sp3 = vtkSmartPointer<vtkSphereSource>::New();
    //    sp3->SetCenter(medialAnteriorChampt);
    //    sp3->Update();
    //    plotActor(sp3->GetOutput(), renderer, green);

    std::array<double, 3> tst4 = CalculatePoint(plane1Point3, plane1Point1, -impLength_ant);
    double lateralAnteriorChampt[3] = {tst4[0], tst4[1], tst4[2]};
    //    vtkSmartPointer<vtkSphereSource> sp4 = vtkSmartPointer<vtkSphereSource>::New();
    //    sp4->SetCenter(lateralAnteriorChampt);
    //    sp4->Update();
    //    plotActor(sp4->GetOutput(), renderer, green);

    vtkSmartPointer<vtkPlaneSource> chamferplane = vtkSmartPointer<vtkPlaneSource>::New();
    chamferplane->SetOrigin(medialDistalChampt);
    chamferplane->SetPoint1(lateralDistalChampt);
    chamferplane->SetPoint2(lateralAnteriorChampt);
    chamferplane->Update();


    return chamferplane;


}



vtkSmartPointer<vtkPlaneSource> VisaliseAxis::drawPosteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1, vtkSmartPointer<vtkPlaneSource> plane2)
{
    /// find central line of plane 1
    double plane1Origin[3]; // top right
    double plane1Point1[3]; // top left
    double plane1Point2[3]; // bottom right
    double plane1Point3[3]; // bottom left

    plane1->GetOrigin(plane1Origin);
    plane1->GetPoint1(plane1Point1);
    plane1->GetPoint2(plane1Point2);

    // Calculate the point above the origin (opposite corner)
    for (int i = 0; i < 3; ++i) {
        plane1Point3[i] = plane1Origin[i] + (plane1Point2[i] - plane1Origin[i]) + (plane1Point1[i] - plane1Origin[i]);
    }

    // Calculate the midpoint of the line
    double plane1MidpointO2[3];
    for (int i = 0; i < 3; ++i) {
        plane1MidpointO2[i] = (plane1Origin[i] + plane1Point2[i]) / 2.0; // post - left
    }
    double plane1Midpoint13[3];
    for (int i = 0; i < 3; ++i) {
        plane1Midpoint13[i] = (plane1Point1[i] + plane1Point3[i]) / 2.0; // post right
    }


    /// find central line of plane 2
    double plane2Origin[3]; // right
    double plane2Point1[3]; // right
    double plane2Point2[3]; // left
    double plane2Point3[3]; // left

    plane2->GetOrigin(plane2Origin);
    plane2->GetPoint1(plane2Point1);
    plane2->GetPoint2(plane2Point2);

    // Calculate the point above the origin (opposite corner)
    for (int i = 0; i < 3; ++i) {
        plane2Point3[i] = plane2Origin[i] + (plane2Point2[i] - plane2Origin[i]) + (plane2Point1[i] - plane2Origin[i]);
    }

    // Calculate the midpoint of the line
    double plane2MidpointO1[3];
    for (int i = 0; i < 3; ++i) {
        plane2MidpointO1[i] = (plane2Origin[i] + plane2Point1[i]) / 2.0;
    }
    double plane2Midpoint23[3];
    for (int i = 0; i < 3; ++i) {
        plane2Midpoint23[i] = (plane2Point2[i] + plane2Point3[i]) / 2.0;
    }


    // Create a vtkLineSource
    vtkSmartPointer<vtkPlaneSource> chamferplane = vtkSmartPointer<vtkPlaneSource>::New();
    chamferplane->SetOrigin(plane1MidpointO2);
    chamferplane->SetPoint1(plane1Midpoint13);
    chamferplane->SetPoint2(plane2MidpointO1);
    chamferplane->Update();

    return chamferplane;

}

void VisaliseAxis::plotActor(vtkPolyData *data, vtkRenderer *ren, int color[3])
{
    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    lineMapper->SetInputData(data);
    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
    lineActor->SetMapper(lineMapper);
    lineActor->GetProperty()->SetColor(color[0], color[1], color[2]); // Set line color to red
    lineActor->GetProperty()->SetLineWidth(2.0);       // Set line width

    qDebug()<<"length of actor "<<lineActor->GetLength();
    ren->AddActor(lineActor);
}

std::array<double, 3> VisaliseAxis::CalculatePoint(double point1[3], double point2[3], double distance)
{

    // Step 1: Compute the direction vector
    double direction[3] = {point2[0] - point1[0],
                           point2[1] - point1[1],
                           point2[2] - point1[2]};

    // Step 2: Compute the magnitude of the direction vector
    double magnitude = std::sqrt(direction[0] * direction[0] +
            direction[1] * direction[1] +
            direction[2] * direction[2]);

    // Step 3: Normalize the direction vector
    double unitDirection[3] = {direction[0] / magnitude,
                               direction[1] / magnitude,
                               direction[2] / magnitude};

    // Step 4: Scale the direction vector to the desired distance
    double scaledDirection[3] = {unitDirection[0] * distance,
                                 unitDirection[1] * distance,
                                 unitDirection[2] * distance};

    std::array<double, 3> newPoint = {point1[0] - scaledDirection[0],   // opposite direction -- so negative
                                      point1[1] - scaledDirection[1],
                                      point1[2] - scaledDirection[2]};

    return newPoint;
}

double VisaliseAxis::calulateRotAngle(double p1[3], double p2[3])
{
    // Compute the direction vector
    double direction[3];
    direction[0] = p2[0] - p1[0];
    direction[1] = p2[1] - p1[1];
    direction[2] = p2[2] - p1[2];

    // Normalize the direction vector
    vtkMath::Normalize(direction);

    // Compute the rotation axis and angle
    double zAxis[3] = {0, 0, 1}; // Default Z-axis
    double rotationAxis[3];
    vtkMath::Cross(zAxis, direction, rotationAxis); // Find rotation axis
    double angle = vtkMath::DegreesFromRadians(acos(vtkMath::Dot(zAxis, direction)));

    return angle ;
}
