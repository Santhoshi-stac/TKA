#include "boneresection.h"

BoneResection::BoneResection()
{

}


std::vector<vtkVector3d> BoneResection::GetCentersOfPlanesInAssembly(vtkAssembly* assembly) {
    std::vector<vtkVector3d> centers;

    if (!assembly) return centers;

    vtkProp3DCollection* parts = assembly->GetParts();
    parts->InitTraversal();

    vtkProp3D* prop;
    while ((prop = parts->GetNextProp3D())) {
        vtkActor* actor = vtkActor::SafeDownCast(prop);
        if (!actor) continue;

        vtkPolyData* poly = vtkPolyData::SafeDownCast(actor->GetMapper()->GetInput());
        if (!poly || poly->GetNumberOfPoints() == 0) continue;

        // Compute center in local space
        double bounds[6];
        poly->GetBounds(bounds);
        double centerLocal[4] = {
            (bounds[0] + bounds[1]) / 2.0,
            (bounds[2] + bounds[3]) / 2.0,
            (bounds[4] + bounds[5]) / 2.0,
            1.0
        };

        // Transform to world space
        double centerWorld[4];
        actor->GetMatrix()->MultiplyPoint(centerLocal, centerWorld);

        // Normalize homogeneous coordinate
        if (centerWorld[3] != 0.0) {
            centers.emplace_back(
                centerWorld[0] / centerWorld[3],
                centerWorld[1] / centerWorld[3],
                centerWorld[2] / centerWorld[3]
            );
        }
    }

    return centers;
}


//Santhoshi
//vtkSmartPointer<vtkActor> BoneResection::clipBoneWithPlane(
//    vtkSmartPointer<vtkPolyDataAlgorithm> reader,
//    const QVector3D& planeCenter,
//    const QVector3D& planeNormal
//) {
//    // Create clipping plane
//    vtkSmartPointer<vtkPlane> plane = vtkSmartPointer<vtkPlane>::New();
//    plane->SetOrigin(planeCenter.x(), planeCenter.y(), planeCenter.z());
//    plane->SetNormal(planeNormal.x(), planeNormal.y(), planeNormal.z());

//    // Put it into a plane collection
//    vtkSmartPointer<vtkPlaneCollection> planeCollection = vtkSmartPointer<vtkPlaneCollection>::New();
//    planeCollection->AddItem(plane);

//    // Create clipper
//    vtkSmartPointer<vtkClipClosedSurface> clipper = vtkSmartPointer<vtkClipClosedSurface>::New();
//    clipper->SetInputConnection(reader->GetOutputPort());
//    clipper->SetClippingPlanes(planeCollection);
//    clipper->Update();

//    // Create mapper
//    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper->SetInputConnection(clipper->GetOutputPort());

//    // Create actor
//    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
//    actor->SetMapper(mapper);

//    return actor;
//}

//Parvathy
vtkSmartPointer<vtkActor> BoneResection::clipBoneWithPlane(
    vtkSmartPointer<vtkPolyDataAlgorithm> reader,
    const QVector3D& planeCenter,
    const QVector3D& planeNormal
) {
    // Create clipping plane
    vtkSmartPointer<vtkPlane> plane = vtkSmartPointer<vtkPlane>::New();
    plane->SetOrigin(planeCenter.x(), planeCenter.y(), planeCenter.z());
    plane->SetNormal(planeNormal.x(), planeNormal.y(), planeNormal.z());

    // Put it into a plane collection
    vtkSmartPointer<vtkPlaneCollection> planeCollection = vtkSmartPointer<vtkPlaneCollection>::New();
    planeCollection->AddItem(plane);

    // Create clipper
    vtkSmartPointer<vtkClipClosedSurface> clipper = vtkSmartPointer<vtkClipClosedSurface>::New();
    clipper->SetInputConnection(reader->GetOutputPort());
    clipper->SetClippingPlanes(planeCollection);
    clipper->Update();

    // Create mapper
    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(clipper->GetOutputPort());

    // Create actor
    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);

    return actor;
}


vtkSmartPointer<vtkPlanes> GetBoundingBoxPlanes(vtkAssembly* assembly)
{
    double bounds[6];
    assembly->GetBounds(bounds); // xmin, xmax, ymin, ymax, zmin, zmax

    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
    vtkSmartPointer<vtkDoubleArray> normals = vtkSmartPointer<vtkDoubleArray>::New();
    normals->SetNumberOfComponents(3);
    normals->SetNumberOfTuples(6);

    // 6 planes: -X, +X, -Y, +Y, -Z, +Z
    double origins[6][3] = {
        {bounds[0], 0, 0},
        {bounds[1], 0, 0},
        {0, bounds[2], 0},
        {0, bounds[3], 0},
        {0, 0, bounds[4]},
        {0, 0, bounds[5]}
    };
    double dirs[6][3] = {
        {-1, 0, 0},
        {1, 0, 0},
        {0, -1, 0},
        {0, 1, 0},
        {0, 0, -1},
        {0, 0, 1}
    };

    for (int i = 0; i < 6; ++i)
    {
        points->InsertNextPoint(origins[i]);
        normals->SetTuple(i, dirs[i]);
    }

    vtkSmartPointer<vtkPlanes> planes = vtkSmartPointer<vtkPlanes>::New();
    planes->SetPoints(points);
    planes->SetNormals(normals);
    return planes;
}

vtkSmartPointer<vtkActor> BoneResection::clipFemurWithPlanes(const std::vector<vtkSmartPointer<vtkPlaneSource>>& planeSources ,vtkPolyData* femurpolydata)
{
    if (planeSources.size() < 5) {
        qWarning() << "Expected 5 femur planes!";
        return nullptr;
    }

  /*  reader1->Update();
    auto femurPolyData = reader1->GetOutput()*/;
     vtkSmartPointer<vtkPolyData> femurPolyData = vtkSmartPointer<vtkPolyData>::New();
     femurPolyData  = femurpolydata;

    auto createExtrudedImplicitFunction = [](vtkPlaneSource* planeSource, double thickness, bool flipNormal = false) {
        double origin[3], p1[3], p2[3];
        planeSource->GetOrigin(origin);
        planeSource->GetPoint1(p1);
        planeSource->GetPoint2(p2);

        double v1[3], v2[3], normal[3];
        for (int i = 0; i < 3; ++i) {
            v1[i] = p1[i] - origin[i];
            v2[i] = p2[i] - origin[i];
        }
        vtkMath::Cross(v1, v2, normal);
        vtkMath::Normalize(normal);

        if (flipNormal) {
            for (int i = 0; i < 3; ++i)
                normal[i] *= -1;
        }

        auto extrude = vtkSmartPointer<vtkLinearExtrusionFilter>::New();
        extrude->SetInputConnection(planeSource->GetOutputPort());
        extrude->SetVector(normal);
        extrude->SetExtrusionTypeToVectorExtrusion();
        extrude->SetScaleFactor(thickness);
        extrude->Update();

        auto polyToImplicit = vtkSmartPointer<vtkImplicitPolyDataDistance>::New();
        polyToImplicit->SetInput(extrude->GetOutput());
        return polyToImplicit;
    };

    double thickness = 1.0;

    auto globalClip1 = vtkSmartPointer<vtkImplicitBoolean>::New();
    globalClip1->SetOperationTypeToUnion();

    auto globalClip = vtkSmartPointer<vtkImplicitBoolean>::New();
    globalClip->SetOperationTypeToUnion();

    // Posterior Cut
    auto posteriorImplicit = createExtrudedImplicitFunction(planeSources[0], thickness, false);
    globalClip->AddFunction(posteriorImplicit);

    // Anterior Cut
    auto anteriorImplicit = createExtrudedImplicitFunction(planeSources[1], 0, false);
    globalClip1->AddFunction(anteriorImplicit);

    // Distal & Chamfer Cuts
    for (int i = 2; i < 5; ++i) {
        double origin[3], p1[3], p2[3];
        planeSources[i]->GetOrigin(origin);
        planeSources[i]->GetPoint1(p1);
        planeSources[i]->GetPoint2(p2);

        double v1[3], v2[3], normal[3];
        for (int j = 0; j < 3; ++j) {
            v1[j] = p1[j] - origin[j];
            v2[j] = p2[j] - origin[j];
        }

        vtkMath::Cross(v1, v2, normal);
        vtkMath::Normalize(normal);
        for (int j = 0; j < 3; ++j)
            normal[j] *= -1;

        auto plane = vtkSmartPointer<vtkPlane>::New();
        plane->SetOrigin(origin);
        plane->SetNormal(normal);
        globalClip->AddFunction(plane);
    }

    // First clipping
    auto clipper1 = vtkSmartPointer<vtkClipPolyData>::New();
    clipper1->SetInputData(femurPolyData);
    clipper1->SetClipFunction(globalClip);
    clipper1->InsideOutOff();
    clipper1->Update();

    auto clean1 = vtkSmartPointer<vtkCleanPolyData>::New();
    clean1->SetInputConnection(clipper1->GetOutputPort());
    clean1->Update();

    auto fillHoles = vtkSmartPointer<vtkFillHolesFilter>::New();
    fillHoles->SetInputConnection(clean1->GetOutputPort());
    fillHoles->SetHoleSize(100000000.0);  // Adjust as needed for your femur size
    fillHoles->Update();

    auto smoother1 = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    smoother1->SetInputConnection(fillHoles->GetOutputPort());
    smoother1->SetNumberOfIterations(60);  // Tune this
    smoother1->SetRelaxationFactor(0.1);
    smoother1->FeatureEdgeSmoothingOff();
    smoother1->BoundarySmoothingOn();
    smoother1->Update();

    // Second clipping (no cap)
    auto clipper2 = vtkSmartPointer<vtkClipPolyData>::New();
    clipper2->SetInputConnection(clean1->GetOutputPort());
    clipper2->SetClipFunction(globalClip1);
    clipper2->InsideOutOn();  // Subtract
    clipper2->Update();

    auto clean2 = vtkSmartPointer<vtkCleanPolyData>::New();
    clean2->SetInputConnection(clipper2->GetOutputPort());
    clean2->Update();

    // Use FillHolesFilter to cap open surfaces
    auto fillHoles1 = vtkSmartPointer<vtkFillHolesFilter>::New();
    fillHoles1->SetInputConnection(clean2->GetOutputPort());
    fillHoles1->SetHoleSize(1000000.0);  // Adjust as needed for your femur size
    fillHoles1->Update();


    // Mapper and Actor
    auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(fillHoles1->GetOutputPort());

    auto actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(0.9, 0.9, 0.9);

    return actor;

}
