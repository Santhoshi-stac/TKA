#include "bonetracking.h"
#include "vtkPlaneSource.h"
#include "vtkPlane.h"
#include <vtkAppendPolyData.h>
#include <vtkRenderWindow.h>


BoneTracking::BoneTracking(QWidget *parent) : QWidget(parent)
{
    qDebug()<<" bonetracking widget class ";
    qDebug() << "BoneTracking thread ID:" << QThread::currentThreadId();
    SPDLOG_INFO("BoneTracking class, thread ID: {}", QThread::currentThreadId());

    m_objCalculationsWorker = new CalculationsWorker ();

    m_qvtkRendererWin = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    m_qvtkRenderer = vtkSmartPointer<vtkRenderer>::New();

    m_qvtkRendererWin->AddRenderer(m_qvtkRenderer);

    startRenderingTimer = new QTimer(this);
    connect(startRenderingTimer, &QTimer::timeout, this, &BoneTracking::updateRender);
    startRenderingTimer->setInterval(5); // 5 ms

    ptRegmatrixF.Identity();
    ptRegmatrixT.Identity();

    connect(this->m_objCalculationsWorker->m_objCalculations, &Calculations::signalIntersection,
            this, &BoneTracking::slotIntersection);

    connect(m_objCalculationsWorker->m_objCalculations, &Calculations::signalFemPlaneNormal,
            this, &BoneTracking::slotFemPlaneNormal);

    connect(m_objCalculationsWorker->m_objCalculations, &Calculations::signalLines,
            this, &BoneTracking::slotLines);

    qDebug()<<" adding line actor for laxity ";
    m_qvtkRenderer->AddActor(medialLineActor);
    m_qvtkRenderer->AddActor(lateralLineActor);
}


QVector<Point3D> applyTransformationToPoints(const QVector<Point3D> &femurPoints, const Eigen::Matrix4d& transformMatrix) {
    SPDLOG_INFO("applyTransformationToPoints");
    QVector<Point3D> transformedPoints;
    transformedPoints.reserve(femurPoints.size());

    for (const Point3D &pt : femurPoints) {
        Eigen::Vector4d homogeneousPt(pt.x, pt.y, pt.z, 1.0);  // Convert to homogeneous
        Eigen::Vector4d result = transformMatrix * homogeneousPt;

        Point3D newPt;
        newPt.x = result(0);
        newPt.y = result(1);
        newPt.z = result(2);

        transformedPoints.append(newPt);
    }

    return transformedPoints;
}

void BoneTracking::plotPoints(const QVector<Point3D>& points, double r, double g, double b)
{
    SPDLOG_INFO("plotPoints");
    vtkSmartPointer<vtkPoints> vtkpoints = vtkSmartPointer<vtkPoints>::New();
    for (const Point3D& pt : points) {
        vtkpoints->InsertNextPoint(pt.x, pt.y, pt.z);
    }

    vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();
    polyData->SetPoints(vtkpoints);

    vtkSmartPointer<vtkVertexGlyphFilter> glyphFilter = vtkSmartPointer<vtkVertexGlyphFilter>::New();
    glyphFilter->SetInputData(polyData);
    glyphFilter->Update();

    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(glyphFilter->GetOutputPort());

    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(r, g, b);
    actor->GetProperty()->SetPointSize(10);

    m_qvtkRenderer->AddActor(actor);
}


void BoneTracking::slotImagelessSTLpathFemur(QString a)
{
    SPDLOG_INFO("slotImagelessSTLpathFemur");
    m_direc_femur = a;
}

void BoneTracking::slotImagelessSTLpathTibia(QString a)
{
    SPDLOG_INFO("slotImagelessSTLpathTibia");
    m_direc_tibia = a;

}

void BoneTracking::slotLoadResectedBone()
{
    SPDLOG_INFO("slotLoadResectedBone");
    qDebug() << "ENTER INSIDE SLOTLOADRESECTEDBONE 0";

    if(femurheadClipper->GetOutput()->GetNumberOfPoints()>0){
        qDebug() << "ENTER INSIDE SLOTLOADRESECTEDBONE";

        m_surfaceGlyphActorT->SetVisibility(false);
        m_surfaceGlyphActorF->SetVisibility(false);
        m_qvtkRenderer->RemoveActor(m_vtkfemurActor);
        m_qvtkRenderer->RemoveActor(m_vtktibiaActor);
        actorTplane->SetVisibility(false);


        vtkSmartPointer<vtkPolyData> clippedFemur = clippingFemur(femurheadClipper->GetOutput(),
                                                                  distalPlane, posteriorPlane, antfemurPlane, disChamPlane, posChamPlane, m_wfMode);

        qDebug() << "Clipped femur - Points:" << clippedFemur->GetNumberOfPoints();

        emit signalFemurPolydata(clippedFemur);

        vtkSmartPointer<vtkFillHolesFilter> femurRemaining = vtkSmartPointer<vtkFillHolesFilter>::New();
        femurRemaining->SetInputConnection(femurRemainingClipper->GetOutputPort());
        femurRemaining->SetHoleSize(1000.0); // Adjust this if needed
        femurRemaining->Update();

        vtkSmartPointer<vtkAppendPolyData> femurFull = vtkSmartPointer<vtkAppendPolyData>::New();
        femurFull->AddInputData(clippedFemur);
        femurFull->AddInputData(femurRemaining->GetOutput());
        femurFull->Update();

        vtkSmartPointer<vtkPolyDataMapper> clippedFemurMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        clippedFemurMapper->SetInputData(femurFull->GetOutput());
        clippedFemurMapper->Update();

        m_vtkfemurActor->SetMapper(clippedFemurMapper);
        m_qvtkRenderer->AddActor(m_vtkfemurActor);

        vtkSmartPointer<vtkPolyDataMapper> finalPlane = vtkSmartPointer<vtkPolyDataMapper>::New();
        finalPlane->SetInputData(tibiaPlaneR->GetOutput());

        vtkSmartPointer<vtkPolyData> clippedTibia = clipTibiaPLane(tibiaPlaneR);

        qDebug() << "Clipped tibia - Points:" << clippedTibia->GetNumberOfPoints();

        vtkSmartPointer<vtkPolyDataMapper> clippedTibiaMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        clippedTibiaMapper->SetInputData(clippedTibia);
        clippedTibiaMapper->Update();

        qDebug() << "Clipped tibia - Points:" << clippedTibia->GetNumberOfPoints();

        m_vtktibiaActor->SetMapper(clippedTibiaMapper);
        m_qvtkRenderer->AddActor(m_vtktibiaActor);

        qDebug() << "Clipped tibia - Points:" << clippedTibia->GetNumberOfPoints();
    }

}



vtkSmartPointer<vtkPolyData> BoneTracking::clipTibiaPLane(vtkSmartPointer<vtkPlaneSource> tibiaPlane)
{
    SPDLOG_INFO("clipTibiaPLane");
    vtkSmartPointer<vtkPolyData> input = m_vtksmoothFilterTibia->GetOutput();

    // --- Clipping ---
    auto clipper = vtkSmartPointer<vtkClipPolyData>::New();
    clipper->SetInputData(input);

    auto plane = vtkSmartPointer<vtkPlane>::New();
    plane->SetOrigin(tibiaPlane->GetOrigin());
    double normal[3];
    tibiaPlane->GetNormal(normal);
    plane->SetNormal(normal);

    clipper->SetClipFunction(plane);
    clipper->InsideOutOn();            // Keep inside region
    clipper->GenerateClippedOutputOn();  // Enables access to outer shell
    clipper->Update();

    vtkSmartPointer<vtkPolyData> clippedOutput = clipper->GetOutput();

    // --- Fill Holes if present ---
    auto featureEdges = vtkSmartPointer<vtkFeatureEdges>::New();
    featureEdges->SetInputData(clippedOutput);
    featureEdges->BoundaryEdgesOn();
    featureEdges->FeatureEdgesOff();
    featureEdges->ManifoldEdgesOff();
    featureEdges->NonManifoldEdgesOff();
    featureEdges->Update();

    if (featureEdges->GetOutput()->GetNumberOfCells() == 0)
    {
        return clippedOutput; // Already closed mesh
    }

    auto stripper = vtkSmartPointer<vtkStripper>::New();
    stripper->SetInputData(featureEdges->GetOutput());
    stripper->Update();

    auto triangulator = vtkSmartPointer<vtkContourTriangulator>::New();
    triangulator->SetInputData(stripper->GetOutput());
    triangulator->Update();

    auto append = vtkSmartPointer<vtkAppendPolyData>::New();
    append->AddInputData(clippedOutput);
    append->AddInputData(triangulator->GetOutput());
    append->Update();

    auto cleaner = vtkSmartPointer<vtkCleanPolyData>::New();
    cleaner->SetInputData(append->GetOutput());
    cleaner->Update();

    auto normals = vtkSmartPointer<vtkPolyDataNormals>::New();
    normals->SetInputData(cleaner->GetOutput());
    normals->ConsistencyOn();
    normals->SplittingOff();
    normals->Update();

    return normals->GetOutput();
}




//added by anu
vtkSmartPointer<vtkPolyData> BoneTracking::clippingTibia(vtkSmartPointer<vtkPolyData> tibiaPolyData,
                                                         vtkSmartPointer<vtkPlaneSource> planeSource_tibial)
{
    SPDLOG_INFO("clippingTibia");
    // Compute bounding box
    double bounds[6];
    tibiaPolyData->GetBounds(bounds);

    // Create initial plane to cut off femur head (example: cutting at Z = bounds[5] - 20)
    double cutoffZ = bounds[5] - 100.0;
    vtkSmartPointer<vtkPlane> headCutPlane = vtkSmartPointer<vtkPlane>::New();
    headCutPlane->SetOrigin(0.0, 0.0, cutoffZ);
    headCutPlane->SetNormal(0.0, 0.0, 1.0); // Cutting femur into half

    // Clip to extract femur head
    vtkSmartPointer<vtkClipPolyData> headClipper = vtkSmartPointer<vtkClipPolyData>::New();
    headClipper->SetInputData(tibiaPolyData);
    headClipper->SetClipFunction(headCutPlane);
    headClipper->InsideOutOff();
    headClipper->Update();
    vtkSmartPointer<vtkPolyData> tibiaHead = headClipper->GetOutput();

    // Extract remaining femur
    vtkSmartPointer<vtkClipPolyData> baseClipper = vtkSmartPointer<vtkClipPolyData>::New();
    baseClipper->SetInputData(tibiaPolyData);
    baseClipper->SetClipFunction(headCutPlane);
    baseClipper->InsideOutOn();
    baseClipper->Update();
    vtkSmartPointer<vtkPolyData> tibiaBase = baseClipper->GetOutput();

    vtkSmartPointer<vtkPlane> clipPlaneDistal = vtkSmartPointer<vtkPlane>::New();
    double* origin1 = planeSource_tibial->GetOrigin();
    clipPlaneDistal->SetOrigin(origin1);
    double* normal1 = planeSource_tibial->GetNormal();
    clipPlaneDistal->SetNormal(normal1);

    vtkSmartPointer<vtkClipPolyData> distalClip = vtkSmartPointer<vtkClipPolyData>::New();
    distalClip->SetInputData(tibiaBase);
    distalClip->SetClipFunction(clipPlaneDistal);
    distalClip->InsideOutOn();
    distalClip->Update();

    vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter1 = vtkSmartPointer<vtkFillHolesFilter>::New();
    fillHolesFilter1->SetInputConnection(distalClip->GetOutputPort());
    fillHolesFilter1->SetHoleSize(1000.0); // Adjust this if needed
    fillHolesFilter1->Update();

    vtkSmartPointer<vtkPolyData> clippedTibiaHead = fillHolesFilter1->GetOutput();

    // === Append the remaining femur with clipped head ===
    vtkSmartPointer<vtkAppendPolyData> TibiaFinal = vtkSmartPointer<vtkAppendPolyData>::New();
    TibiaFinal->AddInputData(tibiaHead);
    TibiaFinal->AddInputData(clippedTibiaHead);
    TibiaFinal->Update();

    // === Fill holes in the combined femur geometry ===
    vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter = vtkSmartPointer<vtkFillHolesFilter>::New();
    fillHolesFilter->SetInputConnection(TibiaFinal->GetOutputPort());
    fillHolesFilter->SetHoleSize(1000.0);
    fillHolesFilter->Update();

    // === Display final femur with filled holes ===

    vtkSmartPointer<vtkPolyData> finalTibiaPolyData = fillHolesFilter->GetOutput();
    return finalTibiaPolyData;
}


vtkSmartPointer<vtkPolyData> BoneTracking::clippingFemur(vtkSmartPointer<vtkPolyData> femurPolyData,
                                                         vtkSmartPointer<vtkPlaneSource> planeSource_Distal,
                                                         vtkSmartPointer<vtkPlaneSource> planeSource_Post,
                                                         vtkSmartPointer<vtkPlaneSource> planeSource_Ant,
                                                         vtkSmartPointer<vtkPlaneSource> planeSource_AntDistChamfer,
                                                         vtkSmartPointer<vtkPlaneSource> planeSource_AntPostChamfer, QString wfmode)
{
    SPDLOG_INFO("clippingFemur");
    if(wfmode == "0")
    {
        // Compute bounding box
        double bounds[6];
        femurPolyData->GetBounds(bounds);

        // Create initial plane to cut off femur head (example: cutting at Z = bounds[5] - 20)
        double cutoffZ = bounds[5] - 100.0;
        vtkSmartPointer<vtkPlane> headCutPlane = vtkSmartPointer<vtkPlane>::New();
        headCutPlane->SetOrigin(0.0, 0.0, cutoffZ);
        headCutPlane->SetNormal(0.0, 0.0, 1.0); // Cutting femur into half

        // Clip to extract femur head
        vtkSmartPointer<vtkClipPolyData> headClipper = vtkSmartPointer<vtkClipPolyData>::New();
        headClipper->SetInputData(femurPolyData);
        headClipper->SetClipFunction(headCutPlane);
        headClipper->InsideOutOff();
        headClipper->Update();
        vtkSmartPointer<vtkPolyData> femurHead = headClipper->GetOutput();

        // Extract remaining femur
        vtkSmartPointer<vtkClipPolyData> baseClipper = vtkSmartPointer<vtkClipPolyData>::New();
        baseClipper->SetInputData(femurPolyData);
        baseClipper->SetClipFunction(headCutPlane);
        baseClipper->InsideOutOn();
        baseClipper->Update();
        vtkSmartPointer<vtkPolyData> femurBase = baseClipper->GetOutput();

        // === Clip femur head using the resection planes ===
        vtkSmartPointer<vtkPlane> clipPlaneDistal = vtkSmartPointer<vtkPlane>::New();
        double* origin1 = planeSource_Distal->GetOrigin();
        clipPlaneDistal->SetOrigin(origin1);
        double* normal1 = planeSource_Distal->GetNormal();
        clipPlaneDistal->SetNormal(normal1);

        vtkSmartPointer<vtkPlane> clipPlanePosterior = vtkSmartPointer<vtkPlane>::New();
        double* origin2 = planeSource_Post->GetOrigin();
        clipPlanePosterior->SetOrigin(origin2);
        double* normal2 = planeSource_Post->GetNormal();
        clipPlanePosterior->SetNormal(normal2);

        vtkSmartPointer<vtkPlane> clipPlaneAnterior = vtkSmartPointer<vtkPlane>::New();
        double* origin3 = planeSource_Ant->GetOrigin();
        clipPlaneAnterior->SetOrigin(origin3);
        double* normal3 = planeSource_Ant->GetNormal();
        clipPlaneAnterior->SetNormal(normal3);

        vtkSmartPointer<vtkPlane> clipPlaneAntDistalChamfer = vtkSmartPointer<vtkPlane>::New();
        double* origin4 = planeSource_AntDistChamfer->GetOrigin();
        clipPlaneAntDistalChamfer->SetOrigin(origin4);
        double* normal4 = planeSource_AntDistChamfer->GetNormal();
        clipPlaneAntDistalChamfer->SetNormal(normal4);

        vtkSmartPointer<vtkPlane> clipPlaneAntPostChamfer = vtkSmartPointer<vtkPlane>::New();
        double* origin5 = planeSource_AntPostChamfer->GetOrigin();
        clipPlaneAntPostChamfer->SetOrigin(origin5);
        double* normal5 = planeSource_AntPostChamfer->GetNormal();
        clipPlaneAntPostChamfer->SetNormal(normal5);

        // First clip with distal
        vtkSmartPointer<vtkClipPolyData> distalClip = vtkSmartPointer<vtkClipPolyData>::New();
        distalClip->SetInputData(femurHead);
        distalClip->SetClipFunction(clipPlaneDistal);
        distalClip->InsideOutOff();
        distalClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter1 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter1->SetInputConnection(distalClip->GetOutputPort());
        fillHolesFilter1->SetHoleSize(1000.0); // Adjust this if needed
        fillHolesFilter1->Update();

        // Then with posterior
        vtkSmartPointer<vtkClipPolyData> posteriorClip = vtkSmartPointer<vtkClipPolyData>::New();

        posteriorClip->SetInputConnection(fillHolesFilter1->GetOutputPort());
        posteriorClip->SetClipFunction(clipPlanePosterior);
        posteriorClip->InsideOutOff();
        posteriorClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter2 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter2->SetInputConnection(posteriorClip->GetOutputPort());
        fillHolesFilter2->SetHoleSize(1000.0);
        fillHolesFilter2->Update();

        // Then with anterior
        vtkSmartPointer<vtkClipPolyData> anteriorClip = vtkSmartPointer<vtkClipPolyData>::New();

        anteriorClip->SetInputConnection(fillHolesFilter2->GetOutputPort());
        anteriorClip->SetClipFunction(clipPlaneAnterior);
        anteriorClip->InsideOutOn();
        anteriorClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter3 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter3->SetInputConnection(anteriorClip->GetOutputPort());
        fillHolesFilter3->SetHoleSize(1000.0);
        fillHolesFilter3->Update();
        // Then with AntDistalChamfer
        vtkSmartPointer<vtkClipPolyData> AntDistalChamferClip = vtkSmartPointer<vtkClipPolyData>::New();

        AntDistalChamferClip->SetInputConnection(fillHolesFilter3->GetOutputPort());
        AntDistalChamferClip->SetClipFunction(clipPlaneAntDistalChamfer);
        AntDistalChamferClip->InsideOutOn();
        AntDistalChamferClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter4 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter4->SetInputConnection(AntDistalChamferClip->GetOutputPort());
        fillHolesFilter4->SetHoleSize(1000.0);
        fillHolesFilter4->Update();
        // Then with anteriorpostchamf
        vtkSmartPointer<vtkClipPolyData> AntPostChamferClip = vtkSmartPointer<vtkClipPolyData>::New();

        AntPostChamferClip->SetInputConnection(fillHolesFilter4->GetOutputPort());
        AntPostChamferClip->SetClipFunction(clipPlaneAntPostChamfer);
        AntPostChamferClip->InsideOutOff();
        AntPostChamferClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter5 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter5->SetInputConnection(AntPostChamferClip->GetOutputPort());
        fillHolesFilter5->SetHoleSize(1000.0);

        fillHolesFilter5->Update();

        // Final clipped femur head
        vtkSmartPointer<vtkPolyData> clippedFemurHead = fillHolesFilter5->GetOutput();

        // === Append the remaining femur with clipped head ===
        vtkSmartPointer<vtkAppendPolyData> femurFinal = vtkSmartPointer<vtkAppendPolyData>::New();
        femurFinal->AddInputData(femurBase);
        femurFinal->AddInputData(clippedFemurHead);
        femurFinal->Update();

        // === Fill holes in the combined femur geometry ===
        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter->SetInputConnection(femurFinal->GetOutputPort());
        fillHolesFilter->SetHoleSize(1000.0);
        fillHolesFilter->Update();

        // === Display final femur with filled holes ===
        vtkSmartPointer<vtkPolyData> finalFemurPolyData = fillHolesFilter->GetOutput();
        return finalFemurPolyData;
    }
    else if (wfmode == "1")
    {
        // Compute bounding box
        double bounds[6];
        femurPolyData->GetBounds(bounds);

        // Create initial plane to cut off femur head (example: cutting at Z = bounds[5] - 20)
        double cutoffZ = bounds[5] - 100.0;
        vtkSmartPointer<vtkPlane> headCutPlane = vtkSmartPointer<vtkPlane>::New();
        headCutPlane->SetOrigin(0.0, 0.0, cutoffZ);
        headCutPlane->SetNormal(0.0, 0.0, 1.0); // Cutting femur into half

        // Clip to extract femur head
        vtkSmartPointer<vtkClipPolyData> headClipper = vtkSmartPointer<vtkClipPolyData>::New();
        headClipper->SetInputData(femurPolyData);
        headClipper->SetClipFunction(headCutPlane);
        headClipper->InsideOutOff();
        headClipper->Update();
        vtkSmartPointer<vtkPolyData> femurHead = headClipper->GetOutput();

        // Extract remaining femur
        vtkSmartPointer<vtkClipPolyData> baseClipper = vtkSmartPointer<vtkClipPolyData>::New();
        baseClipper->SetInputData(femurPolyData);
        baseClipper->SetClipFunction(headCutPlane);
        baseClipper->InsideOutOn();
        baseClipper->Update();
        vtkSmartPointer<vtkPolyData> femurBase = baseClipper->GetOutput();

        // === Clip femur head using the resection planes ===
        vtkSmartPointer<vtkPlane> clipPlaneDistal = vtkSmartPointer<vtkPlane>::New();
        double* origin1 = planeSource_Distal->GetOrigin();
        clipPlaneDistal->SetOrigin(origin1);
        double* normal1 = planeSource_Distal->GetNormal();
        clipPlaneDistal->SetNormal(normal1);

        vtkSmartPointer<vtkPlane> clipPlanePosterior = vtkSmartPointer<vtkPlane>::New();
        double* origin2 = planeSource_Post->GetOrigin();
        clipPlanePosterior->SetOrigin(origin2);
        double* normal2 = planeSource_Post->GetNormal();
        clipPlanePosterior->SetNormal(normal2);

        vtkSmartPointer<vtkPlane> clipPlaneAnterior = vtkSmartPointer<vtkPlane>::New();
        double* origin3 = planeSource_Ant->GetOrigin();
        clipPlaneAnterior->SetOrigin(origin3);
        double* normal3 = planeSource_Ant->GetNormal();
        clipPlaneAnterior->SetNormal(normal3);

        vtkSmartPointer<vtkPlane> clipPlaneAntDistalChamfer = vtkSmartPointer<vtkPlane>::New();
        double* origin4 = planeSource_AntDistChamfer->GetOrigin();
        clipPlaneAntDistalChamfer->SetOrigin(origin4);
        double* normal4 = planeSource_AntDistChamfer->GetNormal();
        clipPlaneAntDistalChamfer->SetNormal(normal4);

        vtkSmartPointer<vtkPlane> clipPlaneAntPostChamfer = vtkSmartPointer<vtkPlane>::New();
        double* origin5 = planeSource_AntPostChamfer->GetOrigin();
        clipPlaneAntPostChamfer->SetOrigin(origin5);
        double* normal5 = planeSource_AntPostChamfer->GetNormal();
        clipPlaneAntPostChamfer->SetNormal(normal5);

        // First clip with distal
        vtkSmartPointer<vtkClipPolyData> distalClip = vtkSmartPointer<vtkClipPolyData>::New();
        distalClip->SetInputData(femurHead);
        distalClip->SetClipFunction(clipPlaneDistal);
        distalClip->InsideOutOn();
        distalClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter1 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter1->SetInputConnection(distalClip->GetOutputPort());
        fillHolesFilter1->SetHoleSize(1000.0); // Adjust this if needed
        fillHolesFilter1->Update();

        // Then with posterior
        vtkSmartPointer<vtkClipPolyData> posteriorClip = vtkSmartPointer<vtkClipPolyData>::New();

        posteriorClip->SetInputConnection(fillHolesFilter1->GetOutputPort());
        posteriorClip->SetClipFunction(clipPlanePosterior);
        posteriorClip->InsideOutOn();
        posteriorClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter2 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter2->SetInputConnection(posteriorClip->GetOutputPort());
        fillHolesFilter2->SetHoleSize(1000.0);
        fillHolesFilter2->Update();

        // Then with anterior
        vtkSmartPointer<vtkClipPolyData> anteriorClip = vtkSmartPointer<vtkClipPolyData>::New();

        anteriorClip->SetInputConnection(fillHolesFilter2->GetOutputPort());
        anteriorClip->SetClipFunction(clipPlaneAnterior);
        anteriorClip->InsideOutOff();
        anteriorClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter3 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter3->SetInputConnection(anteriorClip->GetOutputPort());
        fillHolesFilter3->SetHoleSize(1000.0);
        fillHolesFilter3->Update();
        // Then with AntDistalChamfer
        vtkSmartPointer<vtkClipPolyData> AntDistalChamferClip = vtkSmartPointer<vtkClipPolyData>::New();

        AntDistalChamferClip->SetInputConnection(fillHolesFilter3->GetOutputPort());
        AntDistalChamferClip->SetClipFunction(clipPlaneAntDistalChamfer);
        AntDistalChamferClip->InsideOutOn();
        AntDistalChamferClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter4 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter4->SetInputConnection(AntDistalChamferClip->GetOutputPort());
        fillHolesFilter4->SetHoleSize(1000.0);
        fillHolesFilter4->Update();

        // Then with anteriorpostchamf
        vtkSmartPointer<vtkClipPolyData> PostChamferClip = vtkSmartPointer<vtkClipPolyData>::New();
        PostChamferClip->SetInputConnection(fillHolesFilter4->GetOutputPort());
        PostChamferClip->SetClipFunction(clipPlaneAntPostChamfer);
        PostChamferClip->InsideOutOn();
        PostChamferClip->Update();

        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter5 = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter5->SetInputConnection(PostChamferClip->GetOutputPort());
        fillHolesFilter5->SetHoleSize(1000.0);

        fillHolesFilter5->Update();

        // Final clipped femur head
        vtkSmartPointer<vtkPolyData> clippedFemurHead = fillHolesFilter5->GetOutput();

        // === Append the remaining femur with clipped head ===
        vtkSmartPointer<vtkAppendPolyData> femurFinal = vtkSmartPointer<vtkAppendPolyData>::New();
        femurFinal->AddInputData(femurBase);
        femurFinal->AddInputData(clippedFemurHead);
        femurFinal->Update();

        // === Fill holes in the combined femur geometry ===
        vtkSmartPointer<vtkFillHolesFilter> fillHolesFilter = vtkSmartPointer<vtkFillHolesFilter>::New();
        fillHolesFilter->SetInputConnection(femurFinal->GetOutputPort());
        fillHolesFilter->SetHoleSize(1000.0);
        fillHolesFilter->Update();

        // === Display final femur with filled holes ===
        vtkSmartPointer<vtkPolyData> finalFemurPolyData = fillHolesFilter->GetOutput();
        return finalFemurPolyData;
    }
}






void BoneTracking::slotgeneratePlanes(const Eigen::Vector3d &distalFemurOrigin, const Eigen::Vector3d &distalFemurPoint1, const Eigen::Vector3d &distalFemurPoint2, const Eigen::Vector3d &proximalTibiaOrigin, const Eigen::Vector3d &proximalTibiaPoint1, const Eigen::Vector3d &proximalTibiaPoint2, const Eigen::Vector3d &posteriorFemurOrigin, const Eigen::Vector3d &posteriorFemurPoint1, const Eigen::Vector3d &posteriorFemurPoint2)
{
    SPDLOG_INFO("slotgeneratePlanes");

    //    double ret_distalOrigin[3],  ret_distalPoint1[3],  ret_distalPoint2[3];
    //    double  ret_posteriorOrigin[3],  ret_posteriorPoint1[3],  ret_posteriorPoint2[3];

    //    double  ret_TibiaOrigin[3],  ret_TibiaPoint1[3],  ret_TibiaPoint2[3];

    //    // Retrieve the plane data from CommonStorage
    //    CommonStorage::instance().get_plane_data(ret_distalOrigin ,ret_distalPoint1 , ret_distalPoint2 ,ret_posteriorOrigin, ret_posteriorPoint1 , ret_posteriorPoint2 ,ret_TibiaOrigin , ret_TibiaPoint1 , ret_TibiaPoint2 ,
    //                                             ret_antOrigin ,ret_antPoint1 , ret_antPoint2 ,
    //                                             ret_disChamferOrigin,ret_disChamferPoint1,ret_disChamferPoint2,
    //                                             ret_posChamferOrigin,ret_posChamferPoint1,ret_posChamferPoint2);
    //    qDebug()<<" slot generating planes ";

    //    double dfo[3] = { distalFemurOrigin.x(), distalFemurOrigin.y(), distalFemurOrigin.z() };
    //    double dfp1[3] = { distalFemurPoint1.x(), distalFemurPoint1.y(), distalFemurPoint1.z() };
    //    double dfp2[3] = { distalFemurPoint2.x(), distalFemurPoint2.y(), distalFemurPoint2.z() };

    //    double pto[3] = { proximalTibiaOrigin.x(), proximalTibiaOrigin.y(), proximalTibiaOrigin.z() };
    //    double ptp1[3] = { proximalTibiaPoint1.x(), proximalTibiaPoint1.y(), proximalTibiaPoint1.z() };
    //    double ptp2[3] = { proximalTibiaPoint2.x(), proximalTibiaPoint2.y(), proximalTibiaPoint2.z() };

    //    double pfo[3] = { posteriorFemurOrigin.x(), posteriorFemurOrigin.y(), posteriorFemurOrigin.z() };
    //    double pfp1[3] = { posteriorFemurPoint1.x(), posteriorFemurPoint1.y(), posteriorFemurPoint1.z() };
    //    double pfp2[3] = { posteriorFemurPoint2.x(), posteriorFemurPoint2.y(), posteriorFemurPoint2.z() };

    //    double dcfo[3] = { ret_disChamferOrigin[0], ret_disChamferOrigin[1], ret_disChamferOrigin[2] };
    //    double dcfp1[3] = { ret_disChamferPoint1[0],ret_disChamferPoint1[1], ret_disChamferPoint1[2]};
    //    double dcfp2[3] = { ret_disChamferPoint2[0],ret_disChamferPoint2[1], ret_disChamferPoint2[2]};

    //    double pcfo[3] = { ret_posChamferOrigin[0], ret_posChamferOrigin[1], ret_posChamferOrigin[2] };
    //    double pcfp1[3] = {  ret_posChamferPoint1[0], ret_posChamferPoint1[1], ret_posChamferPoint1[2] };
    //    double pcfp2[3] = { ret_posChamferPoint2[0], ret_posChamferPoint2[1], ret_posChamferPoint2[2] };

    //    double afo[3] = { ret_antOrigin[0], ret_antOrigin[1], ret_antOrigin[2] };
    //    double afp1[3] = { ret_antPoint1[0], ret_antPoint1[1], ret_antPoint1[2]};
    //    double afp2[3] = { ret_antPoint2[0], ret_antPoint2[1], ret_antPoint2[2]};


    //    vtkSmartPointer<vtkMatrix4x4> newVtkMatrixt = vtkSmartPointer<vtkMatrix4x4>::New();
    //    for (int i = 0; i < 4; ++i)
    //    {
    //        for (int j = 0; j < 4; ++j)
    //        {
    //            newVtkMatrixt->SetElement(i, j, ptRegmatrixF.inverse()(i, j));
    //        }
    //    }

    //    vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
    //    t2->Identity();
    //    t2->SetMatrix(newVtkMatrixt);

    //    // Create vtkPlaneSources
    //    auto createPlaneSource = [](double origin[3], double pt1[3], double pt2[3], vtkRenderer* m_qvtkRenderer, vtkTransform* t2) {
    //        auto plane = vtkSmartPointer<vtkPlaneSource>::New();
    //        plane->SetOrigin(origin);
    //        plane->SetPoint1(pt1);
    //        plane->SetPoint2(pt2);
    //        plane->Update();
    //        vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    //        tf2->SetInputConnection(plane->GetOutputPort());
    //        tf2->SetTransform(t2);
    //        tf2->Update();
    //        auto planeM = vtkSmartPointer<vtkPolyDataMapper>::New();
    //        planeM->SetInputData(tf2->GetOutput());
    //        auto planeA = vtkSmartPointer<vtkActor>::New();
    //        planeA->SetMapper(planeM);


    //        //        m_qvtkRenderer->AddActor(planeA);

    //        return plane;
    //    };

    //    distalPlane = createPlaneSource(dfo, dfp1, dfp2, m_qvtkRenderer, t2);
    //    posteriorPlane = createPlaneSource(pfo, pfp1, pfp2, m_qvtkRenderer, t2);
    //    tibiaPlaneR = createPlaneSource(pto, ptp1, ptp2, m_qvtkRenderer, t2);
    //    disChamPlane = createPlaneSource(dcfo, dcfp1, dcfp2, m_qvtkRenderer, t2);
    //    antfemurPlane = createPlaneSource(afo, afp1, afp2, m_qvtkRenderer, t2);
    //    posChamPlane = createPlaneSource(pcfo, pcfp1, pcfp2, m_qvtkRenderer, t2);


}

void BoneTracking::slotIntersection(double medial_start[3], double medial_point[3], double lateral_start[3], double lateral_point[3])
{
    SPDLOG_INFO("slotIntersection");
    //    qDebug()<< "slot draw line";

    //    sphereSource1->SetCenter(medial_start);
    //    sphereSource1->SetRadius(3.0);
    //    sphereSource1->SetThetaResolution(20);
    //    sphereSource1->SetPhiResolution(20);
    //    sphereSource1->Update();
    //    mapper1->SetInputConnection(sphereSource1->GetOutputPort());
    //    actor1->SetMapper(mapper1);
    //    actor1->GetProperty()->SetColor(1, 0, 0); // RGB


    //    sphereSource2->SetCenter(medial_point);
    //    sphereSource2->SetRadius(3.0);
    //    sphereSource2->SetThetaResolution(20);
    //    sphereSource2->SetPhiResolution(20);
    //    sphereSource2->Update();
    //    mapper2->SetInputConnection(sphereSource2->GetOutputPort());
    //    actor2->SetMapper(mapper2);
    //    actor2->GetProperty()->SetColor(1, 0, 0); // RGB


    //    sphereSource3->SetCenter(lateral_start);
    //    sphereSource3->SetRadius(3.0);
    //    sphereSource3->SetThetaResolution(20);
    //    sphereSource3->SetPhiResolution(20);
    //    sphereSource3->Update();
    //    mapper3->SetInputConnection(sphereSource3->GetOutputPort());
    //    actor3->SetMapper(mapper3);
    //    actor3->GetProperty()->SetColor(1, 0, 0); // RGB


    //    sphereSource4->SetCenter(lateral_point);
    //    sphereSource4->SetRadius(3.0);
    //    sphereSource4->SetThetaResolution(20);
    //    sphereSource4->SetPhiResolution(20);
    //    sphereSource4->Update();
    //    mapper4->SetInputConnection(sphereSource4->GetOutputPort());
    //    actor4->SetMapper(mapper4);
    //    actor4->GetProperty()->SetColor(1, 0, 0); // RGB



    //    if(!m_qvtkRenderer->HasViewProp(actor21))
    //    {
    //        m_qvtkRenderer->AddActor(actor1);
    //        m_qvtkRenderer->AddActor(actor2);
    //        m_qvtkRenderer->AddActor(actor3);
    //        m_qvtkRenderer->AddActor(actor4);
    //    }
}
void BoneTracking::slotpatientChkboxSelected(QString modesel){
    SPDLOG_INFO("slotpatientChkboxSelected");
    m_qstratientselected= modesel;
}

void BoneTracking::slotPlanesforBoneCut( double ant_origin[3],double ant_point1[3],double ant_point2[3],
double antC_origin[3],double antC_point1[3],double antC_point2[3],
double postC_origin[3],double postC_point1[3],double postC_point2[3],
double dist_origin[3],double dist_point1[3],double dist_point2[3],
double post_origin[3], double post_point1[3],double post_point2[3],
double tib_origin[3],double tib_point1[3],double tib_point2[3] )
{

    SPDLOG_INFO("slotPlanesforBoneCut");


    isGapBalDone = true;
    qDebug() << "Inside cutting function";
    qDebug()<<" slotPlanesforBoneCut obtained ";

    double dfo[3] = { dist_origin[0],dist_origin[1], dist_origin[2] };
    double dfp1[3] = {dist_point1[0],dist_point1[1], dist_point1[2]  };
    double dfp2[3] = { dist_point2[0],dist_point2[1], dist_point2[2]  };

    double pto[3] = { tib_origin[0],tib_origin[1], tib_origin[2]  };
    double ptp1[3] = { tib_point1[0],tib_point1[1], tib_point1[2]  };
    double ptp2[3] = { tib_point2[0],tib_point2[1], tib_point2[2]  };

    double pfo[3] = { post_origin[0],post_origin[1], post_origin[2]  };
    double pfp1[3] = { post_point1[0],post_point1[1], post_point1[2]  };
    double pfp2[3] = { post_point2[0],post_point2[1], post_point2[2]  };

    double dcfo[3] = { antC_origin[0], antC_origin[1], antC_origin[2] };
    double dcfp1[3] = { antC_point1[0],antC_point1[1], antC_point1[2]};
    double dcfp2[3] = { antC_point2[0],antC_point2[1], antC_point2[2]};

    double pcfo[3] = { postC_origin[0], postC_origin[1], postC_origin[2] };
    double pcfp1[3] = { postC_point1[0], postC_point1[1], postC_point1[2] };
    double pcfp2[3] = { postC_point2[0], postC_point2[1], postC_point2[2] };

    double afo[3] = { ant_origin[0], ant_origin[1], ant_origin[2] };
    double afp1[3] = { ant_point1[0], ant_point1[1], ant_point1[2]};
    double afp2[3] = { ant_point2[0], ant_point2[1], ant_point2[2]};

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrixt = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrixt->SetElement(i, j, ptRegmatrixF.inverse()(i, j));
        }
    }

    vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
    t2->Identity();
    t2->SetMatrix(newVtkMatrixt);

    // Create vtkPlaneSources
    auto createPlaneSource = [](double origin[3], double pt1[3], double pt2[3], vtkRenderer* m_qvtkRenderer, vtkTransform* t2) {
        auto plane = vtkSmartPointer<vtkPlaneSource>::New();
        plane->SetOrigin(origin);
        plane->SetPoint1(pt1);
        plane->SetPoint2(pt2);
        plane->Update();
        vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        tf2->SetInputConnection(plane->GetOutputPort());
        tf2->SetTransform(t2);
        tf2->Update();
        auto planeM = vtkSmartPointer<vtkPolyDataMapper>::New();
        planeM->SetInputData(tf2->GetOutput());
        auto planeA = vtkSmartPointer<vtkActor>::New();
        planeA->SetMapper(planeM);
        return plane;
    };

    distalPlane = createPlaneSource(dfo, dfp1, dfp2, m_qvtkRenderer, t2);
    posteriorPlane = createPlaneSource(pfo, pfp1, pfp2, m_qvtkRenderer, t2);
    tibiaPlaneR = createPlaneSource(pto, ptp1, ptp2, m_qvtkRenderer, t2);
    disChamPlane = createPlaneSource(dcfo, dcfp1, dcfp2, m_qvtkRenderer, t2);
    antfemurPlane = createPlaneSource(afo, afp1, afp2, m_qvtkRenderer, t2);
    posChamPlane = createPlaneSource(pcfo, pcfp1, pcfp2, m_qvtkRenderer, t2);

    tibiaPlaneR->Update();

    //    vtkSmartPointer<vtkPolyDataMapper> newtibiba_mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    newtibiba_mapper->SetInputConnection(tibiaPlaneR->GetOutputPort());

    //    vtkSmartPointer<vtkActor> actorTplane = vtkSmartPointer<vtkActor>::New();
    //    actorTplane->SetMapper(mapper);
    //    actorTplane->GetProperty()->SetColor(1, 0, 0);

    //    actorTplane->GetProperty()->SetColor(0,0,1);
    //    m_qvtkRenderer->AddActor(actorTplane);

}

void BoneTracking::slotforplaneload()
{
    SPDLOG_INFO("slotforplaneload");
    isPlaneLoaded = false;
    qDebug() << "Slot invoked plane load is " << isPlaneLoaded;

}

void BoneTracking::slotPatchPolydata(QString A, vtkPolyData *P)
{
    qDebug()<<" obtained patch in gap assessment "<<P->GetNumberOfPoints();
    if(A == "Femur"){
        patchPolydataFemur->Initialize();
        patchPolydataFemur->DeepCopy(P);
    }
    else if(A == "Tibia"){
        patchPolydataTibia->Initialize();
        patchPolydataTibia->DeepCopy(P);
    }
}

void BoneTracking::slotLines(vtkLineSource *a, vtkLineSource *b)
{

//    medialLineMapper->SetInputConnection(a->GetOutputPort());
//    medialLineActor->SetMapper(medialLineMapper);
//    medialLineActor->GetProperty()->SetColor(0.2, 0.7, 0.2); // Greenish line
//    medialLineActor->GetProperty()->SetLineWidth(3);

//    lateralLineMapper->SetInputConnection(b->GetOutputPort());
//    lateralLineActor->SetMapper(lateralLineMapper);
//    lateralLineActor->GetProperty()->SetColor(0.7, 0.2, 0.2); // Reddish line
//    lateralLineActor->GetProperty()->SetLineWidth(3);

}

void BoneTracking::initialise()
{
    SPDLOG_INFO("initialise - {}", m_wfMode.toUtf8().constData());
    qDebug()<<" initialise " << m_wfMode;

    actorTplane->SetVisibility(true);

    if( m_wfMode == "1" /*&& !isGapBalDone*/)
    {
        readRegValues(m_worldlandmarkPointsFemur, m_worldlandmarkPointsTibia);

        LoadFemurSTL();
        LoadTibiaSTL();

    }
    else if(m_wfMode == "0" /*&& !isGapBalDone*/)
    {
        readRegValues(m_worldlandmarkPointsFemur, m_worldlandmarkPointsTibia);

        LoadFemurSTL();
        LoadTibiaSTL();

        LoadTibiaPlanes(t_kneecenter, t_anklecenter, t_medPlat, t_latPlat);
    }

    m_surfaceGlyphActorT->SetVisibility(true);
    m_surfaceGlyphActorF->SetVisibility(true);
    emit signalStartWorker();

}

void BoneTracking::setCamera(double angle)
{

    SPDLOG_INFO("setCamera");


    vtkSmartPointer<vtkCamera> camera = m_qvtkRenderer->GetActiveCamera();
    m_qvtkRenderer->ResetCamera();

    double focalPoint[3] = {f_kneecenter[0] ,f_kneecenter[1] ,f_kneecenter[2]};


    double epicondyleAxis[3] = {
        (f_latEpicondyle[0]) - (f_medEpicondyle[0]),
        (f_latEpicondyle[1]) - (f_medEpicondyle[1]),
        (f_latEpicondyle[2]) - (f_medEpicondyle[2])
    };


    double norm = sqrt(epicondyleAxis[0] * epicondyleAxis[0] +
            epicondyleAxis[1] * epicondyleAxis[1] +
            epicondyleAxis[2] * epicondyleAxis[2]);

    epicondyleAxis[0] /= norm;
    epicondyleAxis[1] /= norm;
    epicondyleAxis[2] /= norm;


    double viewUp[3] = { 0, 1, 0 };

    double anteriorDirection[3] = {
        -(viewUp[1] * epicondyleAxis[2] - viewUp[2] * epicondyleAxis[1]),
        -(viewUp[2] * epicondyleAxis[0] - viewUp[0] * epicondyleAxis[2]),
        -(viewUp[0] * epicondyleAxis[1] - viewUp[1] * epicondyleAxis[0])
    };


    norm = sqrt(anteriorDirection[0] * anteriorDirection[0] +
            anteriorDirection[1] * anteriorDirection[1] +
            anteriorDirection[2] * anteriorDirection[2]);

    anteriorDirection[0] /= norm;
    anteriorDirection[1] /= norm;
    anteriorDirection[2] /= norm;


    double cameraDistance = 200.0;
    double cameraPosition[3] = {
        focalPoint[0] + cameraDistance * anteriorDirection[0],
        focalPoint[1] + cameraDistance * anteriorDirection[1],
        focalPoint[2] + cameraDistance * anteriorDirection[2]
    };


    double posteriorCondyleMidPoint[3] = {
        ((f_latPos[0]) + (f_medPos[0])) / 2.0,
        ((f_latPos[1]) + (f_medPos[1])) / 2.0,
        ((f_latPos[2]) + (f_medPos[2])) / 2.0
    };


    double viewUpVector[3] = {
        posteriorCondyleMidPoint[0] - focalPoint[0],
        posteriorCondyleMidPoint[1] - focalPoint[1],
        posteriorCondyleMidPoint[2] - focalPoint[2]
    };


    norm = sqrt(viewUpVector[0] * viewUpVector[0] +
            viewUpVector[1] * viewUpVector[1] +
            viewUpVector[2] * viewUpVector[2]);

    viewUpVector[0] /= norm;
    viewUpVector[1] /= norm;
    viewUpVector[2] /= norm;

    camera->SetViewUp(-viewUpVector[0], -viewUpVector[1], -viewUpVector[2]);

    camera->SetPosition(cameraPosition);
    camera->SetFocalPoint(focalPoint);
    camera->SetViewAngle(70);
    camera->SetClippingRange(0.1, 2000.0);

    if (angle < 70) {


        double elevationOffset = 250.0;

        double cameraPosition[3];
        camera->GetPosition(cameraPosition);


        double viewUpVector[3];
        camera->GetViewUp(viewUpVector);


        double norm = sqrt(viewUpVector[0] * viewUpVector[0] +
                viewUpVector[1] * viewUpVector[1] +
                viewUpVector[2] * viewUpVector[2]);

        viewUpVector[0] /= norm;
        viewUpVector[1] /= norm;
        viewUpVector[2] /= norm;


        cameraPosition[0] += elevationOffset * viewUpVector[0];
        cameraPosition[1] += elevationOffset * viewUpVector[1];
        cameraPosition[2] += elevationOffset * viewUpVector[2];

        camera->SetPosition(cameraPosition);
        camera->SetFocalPoint(focalPoint);

        double zoomViewAngle = 60.0;
        camera->SetViewAngle(zoomViewAngle);

        camera->OrthogonalizeViewUp();

        m_qvtkRenderer->ResetCameraClippingRange();
    }

    m_qvtkRenderer->ResetCameraClippingRange();

}

void BoneTracking::LoadTibiaPlanes(std::array<double, 3> tibialKneeCenter,std::array<double, 3> ankleCenter,
                                   std::array<double, 3> medPlateau,std::array<double, 3> latPlateau)
{
    SPDLOG_INFO("LoadTibiaPlanes");
    qDebug() << "tibia plane is created in gap assessment";

    qDebug() << "plane load is : "<< isPlaneLoaded;
    // Create tibia coordinate sy stem (same for both first and later calls)
    double MLVector[3] = {
        latPlateau[0] - medPlateau[0],
        latPlateau[1] - medPlateau[1],
        latPlateau[2] - medPlateau[2]
    };
    if (vtkMath::Norm(MLVector) < 1e-6) {
        qWarning() << "Invalid ML vector (zero length).";
        return;
    }
    vtkMath::Normalize(MLVector);

    double zAxis[3] = {
        ankleCenter[0] - tibialKneeCenter[0],
        ankleCenter[1] - tibialKneeCenter[1],
        ankleCenter[2] - tibialKneeCenter[2]
    };
    if (vtkMath::Norm(zAxis) < 1e-6) {
        qWarning() << "Invalid Z vector (zero length).";
        return;
    }
    vtkMath::Normalize(zAxis);

    double yAxis[3];
    vtkMath::Cross(zAxis, MLVector, yAxis);
    vtkMath::Normalize(yAxis);

    double xAxis[3];
    vtkMath::Cross(yAxis, zAxis, xAxis);
    vtkMath::Normalize(xAxis);

    double plateauCenter[3] = {
        (medPlateau[0] + latPlateau[0]) / 2.0,
        (medPlateau[1] + latPlateau[1]) / 2.0,
        (medPlateau[2] + latPlateau[2]) / 2.0
    };

    vtkSmartPointer<vtkMatrix4x4> matrix = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 3; ++i) {
        matrix->SetElement(i, 0, xAxis[i]);
        matrix->SetElement(i, 1, yAxis[i]);
        matrix->SetElement(i, 2, zAxis[i]);
        matrix->SetElement(i, 3, plateauCenter[i]);
    }
    matrix->SetElement(3, 3, 1.0);

    // Optional flip
    vtkSmartPointer<vtkTransform> tibTransform = vtkSmartPointer<vtkTransform>::New();
    tibTransform->SetMatrix(matrix);
    tibTransform->RotateY(180);

    // --------- First time plane creation ---------
    if (!isPlaneLoaded) {

        double half_ML = t_implantML / 2.0;
        double half_AP = t_implantAP / 2.0;

        vtkSmartPointer<vtkPlaneSource> tibial_plane = vtkSmartPointer<vtkPlaneSource>::New();
        tibial_plane->SetOrigin(-half_ML, -half_AP, 0.0);
        tibial_plane->SetPoint1(half_ML, -half_AP, 0.0);
        tibial_plane->SetPoint2(-half_ML, half_AP, 0.0);
        tibial_plane->SetResolution(1, 1);
        tibial_plane->Update();

        vtkSmartPointer<vtkTransform> tib_plane_trans = vtkSmartPointer<vtkTransform>::New();
        tib_plane_trans->SetMatrix(matrix);
        tib_plane_trans->RotateY(180);

        vtkSmartPointer<vtkTransformPolyDataFilter> initTransform = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        initTransform->SetTransform(tib_plane_trans);
        initTransform->SetInputData(tibial_plane->GetOutput());

        vtkSmartPointer<vtkPolyDataMapper> tib_plane_mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        tib_plane_mapper->SetInputConnection(initTransform->GetOutputPort());

        actorTplane->SetMapper(tib_plane_mapper);
        actorTplane->GetProperty()->SetColor(1, 0, 0);

        if (!m_qvtkRenderer->HasViewProp(actorTplane)) {
            m_qvtkRenderer->AddActor(actorTplane);
        }

        isPlaneLoaded = true;
    }


    else {
        actorTplane->SetMapper(newtibiba_mapper);
        actorTplane->GetProperty()->SetColor(1, 0, 0);

    }
}


void BoneTracking::slotplanningplanes(vtkPoints *edgesfem , vtkTransform *transformdataFem,vtkPoints *edgestib , vtkTransform *transformdataTib, double implthick_post, double implthick_ant)
{
    SPDLOG_INFO("slotplanningplanes");
    //    qDebug()<<"slotplanningplanes in gap assesment";

    //    Tibia_plane_bb->Reset();

    //    vtkIdType numPoints = edgestib->GetNumberOfPoints();

    //    for (vtkIdType i = 0; i < numPoints; i++)
    //    {
    //        double point[3], transformedPoint[3];
    //        edgestib->GetPoint(i, point);

    //        transformdataTib->TransformPoint(point, transformedPoint);

    //        // Store transformed point
    //        Tibia_plane_bb->InsertNextPoint(transformedPoint);
    //    }

    //    for (vtkIdType i = 0; i < Tibia_plane_bb->GetNumberOfPoints(); i++)
    //    {
    //        double pointT[3];
    //        Tibia_plane_bb->GetPoint(i, pointT);

    //        if (i == 1)
    //        {
    //            tibiaPlane->SetPoint1(pointT[0], pointT[1], pointT[2] + t_implantTopThick);
    //        }
    //        else if (i == 2)
    //        {
    //            tibiaPlane->SetOrigin(pointT[0], pointT[1], pointT[2] + t_implantTopThick);
    //        }
    //        else if (i == 6)
    //        {
    //            tibiaPlane->SetPoint2(pointT[0], pointT[1], pointT[2] + t_implantTopThick);
    //        }
    //    }

    //    tibiaPlane->Update();

    //    double distPlaneCenter[3];
    //    tibiaPlane->GetCenter(distPlaneCenter);

    //    qDebug()<< "plane normal Orignal = " << tibiaPlane->GetNormal()[0]
    //            << tibiaPlane->GetNormal()[1]<< tibiaPlane->GetNormal()[2];
    //    qDebug()<< "plane origin Orignal = " << tibiaPlane->GetOrigin()[0]
    //            << tibiaPlane->GetOrigin()[1]<<tibiaPlane->GetOrigin()[2];

    //    vtkSmartPointer<vtkMatrix4x4> newVtkMatrixt = vtkSmartPointer<vtkMatrix4x4>::New();
    //    for (int i = 0; i < 4; ++i)
    //    {
    //        for (int j = 0; j < 4; ++j)
    //        {
    //            newVtkMatrixt->SetElement(i, j, ptRegmatrixT.inverse()(i, j));
    //        }
    //    }

    //    vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
    //    t2->Identity();
    //    t2->SetMatrix(newVtkMatrixt);

    //    vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    //    tf2->SetInputConnection(tibiaPlane->GetOutputPort());
    //    tf2->SetTransform(t2);
    //    tf2->Update();

    //    // Mapper
    //    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    mapper->SetInputConnection(tf2->GetOutputPort());

    //    // Actor
    //    actorTplane->SetMapper(mapper);
    //    actorTplane->GetProperty()->SetColor(1, 0, 0); // Optional color

    //    if(!m_qvtkRenderer->HasViewProp(actorTplane))
    //    {
    //        m_qvtkRenderer->AddActor(actorTplane);
    //    }

    //    isPlaneLoaded = true;

    qDebug() << "slotplanningplanes in gap assessment";

    Tibia_plane_bb->Reset();

    vtkIdType numPoints = edgestib->GetNumberOfPoints();

    for (vtkIdType i = 0; i < numPoints; i++)
    {
        double point[3], transformedPoint[3];
        edgestib->GetPoint(i, point);
        transformdataTib->TransformPoint(point, transformedPoint);
        Tibia_plane_bb->InsertNextPoint(transformedPoint);
    }

    for (vtkIdType i = 0; i < Tibia_plane_bb->GetNumberOfPoints(); i++)
    {
        double pointT[3];
        Tibia_plane_bb->GetPoint(i, pointT);

        if (i == 1)
        {
            tibiaPlane->SetPoint1(pointT[0], pointT[1], pointT[2] + t_implantTopThick);
        }
        else if (i == 2)
        {
            tibiaPlane->SetOrigin(pointT[0], pointT[1], pointT[2] + t_implantTopThick);
        }
        else if (i == 6)
        {
            tibiaPlane->SetPoint2(pointT[0], pointT[1], pointT[2] + t_implantTopThick);
        }
    }

    tibiaPlane->Update();

    double distPlaneCenter[3];
    tibiaPlane->GetCenter(distPlaneCenter);

    qDebug() << "plane normal Orignal = " << tibiaPlane->GetNormal()[0]
             << tibiaPlane->GetNormal()[1] << tibiaPlane->GetNormal()[2];
    qDebug() << "plane origin Orignal = " << tibiaPlane->GetOrigin()[0]
             << tibiaPlane->GetOrigin()[1] << tibiaPlane->GetOrigin()[2];

    // Transformation matrix
    vtkSmartPointer<vtkMatrix4x4> newVtkMatrixt = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrixt->SetElement(i, j, ptRegmatrixT.inverse()(i, j));
        }
    }

    vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
    t2->Identity();
    t2->SetMatrix(newVtkMatrixt);

    if (!isPlaneLoaded)
    {
        vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        tf2->SetInputConnection(tibiaPlane->GetOutputPort());
        tf2->SetTransform(t2);
        tf2->Update();

        vtkSmartPointer<vtkPolyDataMapper> firstMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        firstMapper->SetInputConnection(tf2->GetOutputPort());

        actorTplane->SetMapper(firstMapper);
        actorTplane->GetProperty()->SetColor(1, 0, 0);

        if (!m_qvtkRenderer->HasViewProp(actorTplane))
        {
            m_qvtkRenderer->AddActor(actorTplane);
        }

        isPlaneLoaded = true;
    }
    else
    {
        actorTplane->SetMapper(newtibiba_mapper);
        actorTplane->GetProperty()->SetColor(1, 0, 0);
    }
}


void BoneTracking::slotFemPlaneNormal(QVector3D planeNormal)
{

    SPDLOG_INFO("slotFemPlaneNormal");
//    qDebug()<<" slot recieved normal ";

//    QVector3D center;
//    center[0] = f_kneecenter.data()[0];
//    center[1] = f_kneecenter.data()[1];
//    center[2] = f_kneecenter.data()[2]; // or mid-point of femurKnee and hip

//    QVector3D epicondylarVec;
//    for (int i = 0; i < 3; ++i) {
//        epicondylarVec[i] = (f_medEpicondyle[i] - f_latEpicondyle[i]);
//    }
//    QVector3D epicondylarUnit = epicondylarVec.normalized();

//    QVector3D normal = planeNormal ;

//    QVector3D axis1 = epicondylarUnit;
//    QVector3D axis2 = QVector3D::crossProduct(normal, axis1).normalized();

//    int halfSize = 500;
//    QVector3D p1 = center + axis1 * halfSize + axis2 * halfSize;
//    QVector3D p2 = center - axis1 * halfSize + axis2 * halfSize;
//    QVector3D p3 = center - axis1 * halfSize - axis2 * halfSize;
//    QVector3D p4 = center + axis1 * halfSize - axis2 * halfSize;

//    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
//    points->InsertNextPoint(p1.x(), p1.y(), p1.z());
//    points->InsertNextPoint(p2.x(), p2.y(), p2.z());
//    points->InsertNextPoint(p3.x(), p3.y(), p3.z());
//    points->InsertNextPoint(p4.x(), p4.y(), p4.z());

//    vtkSmartPointer<vtkPolygon> polygon = vtkSmartPointer<vtkPolygon>::New();
//    polygon->GetPointIds()->SetNumberOfIds(4);
//    for (int i = 0; i < 4; ++i)
//        polygon->GetPointIds()->SetId(i, i);

//    vtkSmartPointer<vtkCellArray> polygons = vtkSmartPointer<vtkCellArray>::New();
//    polygons->InsertNextCell(polygon);

//    vtkSmartPointer<vtkPolyData> coronalPlane = vtkSmartPointer<vtkPolyData>::New();
//    coronalPlane->SetPoints(points);
//    coronalPlane->SetPolys(polygons);

//    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper->SetInputData(coronalPlane);

//    actorDummy->SetMapper(mapper);
//    actorDummy->GetProperty()->SetColor(0.0, 0.0, 1); // Soft blue
//    actorDummy->GetProperty()->SetOpacity(0.3);

//    if(!m_qvtkRenderer->HasViewProp(actorDummy))
//    {
//        m_qvtkRenderer->AddActor(actorDummy);
//    }

//    // other planes
//    QVector3D axisZ = planeNormal;
//    QVector3D axisX = epicondylarUnit;
//    QVector3D axisY = QVector3D::crossProduct(axisZ, axisX).normalized();

//    // Create square corners around the origin
//    QVector3D p21 = center + axisX * halfSize + axisZ * halfSize;
//    QVector3D p22 = center - axisX * halfSize + axisZ * halfSize;
//    QVector3D p23 = center - axisX * halfSize - axisZ * halfSize;
//    QVector3D p24 = center + axisX * halfSize - axisZ * halfSize;

//    vtkSmartPointer<vtkPoints> points2 = vtkSmartPointer<vtkPoints>::New();
//    points2->InsertNextPoint(p21.x(), p21.y(), p21.z());
//    points2->InsertNextPoint(p22.x(), p22.y(), p22.z());
//    points2->InsertNextPoint(p23.x(), p23.y(), p23.z());
//    points2->InsertNextPoint(p24.x(), p24.y(), p24.z());

//    vtkSmartPointer<vtkPolygon> polygon2 = vtkSmartPointer<vtkPolygon>::New();
//    polygon2->GetPointIds()->SetNumberOfIds(4);
//    for (int i = 0; i < 4; ++i)
//        polygon2->GetPointIds()->SetId(i, i);

//    vtkSmartPointer<vtkCellArray> polygons2 = vtkSmartPointer<vtkCellArray>::New();
//    polygons2->InsertNextCell(polygon2);

//    vtkSmartPointer<vtkPolyData> axialPlane = vtkSmartPointer<vtkPolyData>::New();
//    axialPlane->SetPoints(points2);
//    axialPlane->SetPolys(polygons2);

//    vtkSmartPointer<vtkPolyDataMapper> mapper2 = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper2->SetInputData(axialPlane);

//    actorDummy2->SetMapper(mapper2);
//    actorDummy2->GetProperty()->SetColor(0.0, 1, 0.0); // Soft blue
//    actorDummy2->GetProperty()->SetOpacity(0.3);

//    if(!m_qvtkRenderer->HasViewProp(actorDummy2))
//    {
//        m_qvtkRenderer->AddActor(actorDummy2);
//    }

//    QVector3D p31 = center + axisY * halfSize + axisZ * halfSize;
//    QVector3D p32 = center - axisY * halfSize + axisZ * halfSize;
//    QVector3D p33 = center - axisY * halfSize - axisZ * halfSize;
//    QVector3D p34 = center + axisY * halfSize - axisZ * halfSize;

//    vtkSmartPointer<vtkPoints> points3 = vtkSmartPointer<vtkPoints>::New();
//    points3->InsertNextPoint(p31.x(), p31.y(), p31.z());
//    points3->InsertNextPoint(p32.x(), p32.y(), p32.z());
//    points3->InsertNextPoint(p33.x(), p33.y(), p33.z());
//    points3->InsertNextPoint(p34.x(), p34.y(), p34.z());

//    vtkSmartPointer<vtkPolygon> polygon3 = vtkSmartPointer<vtkPolygon>::New();
//    polygon3->GetPointIds()->SetNumberOfIds(4);
//    for (int i = 0; i < 4; ++i)
//        polygon3->GetPointIds()->SetId(i, i);

//    vtkSmartPointer<vtkCellArray> polygons3 = vtkSmartPointer<vtkCellArray>::New();
//    polygons3->InsertNextCell(polygon3);

//    vtkSmartPointer<vtkPolyData> sagitalPlane = vtkSmartPointer<vtkPolyData>::New();
//    sagitalPlane->SetPoints(points3);
//    sagitalPlane->SetPolys(polygons3);

//    vtkSmartPointer<vtkPolyDataMapper> mapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper3->SetInputData(sagitalPlane);

//    actorDummy3->SetMapper(mapper3);
//    actorDummy3->GetProperty()->SetColor(1, 0.0, 0.0); // Soft blue
//    actorDummy3->GetProperty()->SetOpacity(0.3);

//    if(!m_qvtkRenderer->HasViewProp(actorDummy3))
//    {
//        m_qvtkRenderer->AddActor(actorDummy3);
//    }

//    // projecting tibia_axis to sagital plane
//    QVector3D planeOrigin = center;
//    QVector3D planeNormalSag = axisX; // since X is orthogonal to YZ

//    QVector3D pVec(tkneeCenterNew[0], tkneeCenterNew[1], tkneeCenterNew[2]);
//    QVector3D qVec(anklCenterNew[0], anklCenterNew[1], anklCenterNew[2]);

//    QVector3D pProj = pVec - QVector3D::dotProduct(pVec - planeOrigin, planeNormalSag) * planeNormalSag;
//    QVector3D qProj = qVec - QVector3D::dotProduct(qVec - planeOrigin, planeNormalSag) * planeNormalSag;

//    vtkSmartPointer<vtkLineSource> projLine = vtkSmartPointer<vtkLineSource>::New();
//    projLine->SetPoint1(pProj.x(), pProj.y(), pProj.z());
//    projLine->SetPoint2(qProj.x(), qProj.y(), qProj.z());

//    vtkSmartPointer<vtkPolyDataMapper> projMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    projMapper->SetInputConnection(projLine->GetOutputPort());

//    projActor->SetMapper(projMapper);
//    projActor->GetProperty()->SetColor(0.0, 1.0, 0.0); // Green projection
//    projActor->GetProperty()->SetLineWidth(2.0);

//    if(!m_qvtkRenderer->HasViewProp(projActor))
//    {
//        m_qvtkRenderer->AddActor(projActor);
//    }

//    // angle between tibia and projected line
//    QVector3D pqVec = qVec - pVec;           // Original line
//    QVector3D projVec = qProj - pProj;       // Projected line on YZ plane

//    float dot = QVector3D::dotProduct(pqVec.normalized(), projVec.normalized());
//    dot = std::max(-1.0f, std::min(1.0f, dot));
//    float angleRad = std::acos(dot);
//    float angleDeg = angleRad * 180.0 / M_PI;

//    qDebug()<<" slot recieved normal "<<angleDeg;

}


void BoneTracking::slotTrackTibiaBone(Eigen::Matrix4d tib_tfMat)
{
    SPDLOG_INFO("slotTrackTibiaBone");
    // if workflow mode is recieved
    if(!m_wfMode.isEmpty() && isPlaneLoaded &&  m_qvtkRenderer->HasViewProp(m_vtktibiaActor))
    {

        vtkSmartPointer<vtkMatrix4x4> newVtkMatrixe = vtkSmartPointer<vtkMatrix4x4>::New();
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                newVtkMatrixe->SetElement(i, j, tib_tfMat(i, j));
            }
        }

        vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
        transform->Identity();
        transform->SetMatrix(newVtkMatrixe);

        m_vtktibiaActor->SetUserTransform(transform);
        actorTplane->SetUserTransform(transform);
        m_surfaceGlyphActorT->SetUserTransform(transform);

        // registration points tracking
        anklCenterNew = transformPoint(t_anklecenter, tib_tfMat);
        tkneeCenterNew = transformPoint(t_kneecenter, tib_tfMat);
        t_medPlatNew = transformPoint(t_medPlat, tib_tfMat);
        t_latPlatNew = transformPoint(t_latPlat, tib_tfMat);


        // calculations
        m_objCalculationsWorker->m_objCalculations->calculateFlexionAngle(tkneeCenterNew, anklCenterNew, hipCenter, f_kneecenter);
        m_objCalculationsWorker->m_objCalculations->calculateVarusKneeAngle(hipCenter, f_kneecenter, tkneeCenterNew, anklCenterNew, f_medEpicondyle, f_latEpicondyle);
        m_objCalculationsWorker->m_objCalculations->calculateLaxity(tkneeCenterNew, anklCenterNew, t_medPlatNew, t_latPlatNew, actorTplane->GetCenter());
    }

}

void BoneTracking::slotStlPaths(const QString &qstrFemurStl, const QString &qstrTibiaStl)
{
    SPDLOG_INFO("slotStlPaths - {}, {}", qstrFemurStl.toUtf8().constData());
    m_direc_femur = qstrFemurStl;
    m_direc_tibia = qstrTibiaStl;

}

void BoneTracking::readCTValues( QVector<ImageLandmarkPoint> fem,  QVector<ImageLandmarkPoint> tib)
{
    SPDLOG_INFO("readCTValues");
    qDebug() << "readCTValues";

    for (const ImageLandmarkPoint &point : fem)
    {
        qDebug() << "Name:" << point.landmarkName;

        if (QString::compare(point.landmarkName.trimmed(), "hip centre", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched hip ";
            hipCenter[0] = point.coordinates[0];
            hipCenter[1] = point.coordinates[1];
            hipCenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Knee Centre", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched Femoral Knee Centre ";
            f_kneecenter[0] = point.coordinates[0];
            f_kneecenter[1] = point.coordinates[1];
            f_kneecenter[2] = point.coordinates[2];
        }
    }
    for (const ImageLandmarkPoint &point : tib)
    {
        if (QString::compare(point.landmarkName.trimmed(), "Tibial Knee Centre", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched t_kneecenter ";
            t_kneecenter[0] = point.coordinates[0];
            t_kneecenter[1] = point.coordinates[1];
            t_kneecenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Malleolus", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched medmall ";
            t_medMall[0] = point.coordinates[0];
            t_medMall[1] = point.coordinates[1];
            t_medMall[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Malleolus", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched t_latMall ";
            t_latMall[0] = point.coordinates[0];
            t_latMall[1] = point.coordinates[1];
            t_latMall[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Plateau", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched t_medPlat ";
            t_medPlat[0] = point.coordinates[0];
            t_medPlat[1] = point.coordinates[1];
            t_medPlat[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Plateau", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched t_latPlat ";
            t_latPlat[0] = point.coordinates[0];
            t_latPlat[1] = point.coordinates[1];
            t_latPlat[2] = point.coordinates[2];
        }

    }
    t_anklecenter = {(t_latMall[0] + t_medMall[0]) / 2.0, (t_latMall[1] + t_medMall[1]) / 2.0,
                     (t_latMall[2] + t_medMall[2]) / 2.0};

}

void BoneTracking::readRegValues( QVector<WorldLandmarkPoint> fem,  QVector<WorldLandmarkPoint> tib)
{

    SPDLOG_INFO("readRegValues");
    qDebug()<<" reg vals ";


    qDebug()<<" matched hip ";

    for (const WorldLandmarkPoint &point : fem)
    {
        qDebug() << "Name:" << point.landmarkName;

        if (QString::compare(point.landmarkName.trimmed(), "hip centre", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched hip ";
            hipCenter[0] = point.coordinates[0];
            hipCenter[1] = point.coordinates[1];
            hipCenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Knee Centre", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched Femoral Knee Centre ";
            f_kneecenter[0] = point.coordinates[0];
            f_kneecenter[1] = point.coordinates[1];
            f_kneecenter[2] =point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Epicondyle", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched Femoral Med Epicondyle ";
            f_medEpicondyle[0] = point.coordinates[0];
            f_medEpicondyle[1] = point.coordinates[1];
            f_medEpicondyle[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Epicondyle", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched Femoral Lat Epicondyle ";
            f_latEpicondyle[0] = point.coordinates[0];
            f_latEpicondyle[1] = point.coordinates[1];
            f_latEpicondyle[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Posterior Condyle", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched Femoral Medial Posterior Condyle ";
            f_medPos[0] = point.coordinates[0];
            f_medPos[1] = point.coordinates[1];
            f_medPos[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Posterior Condyle", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched Femoral Lateral Posterior Condyle ";
            f_latPos[0] = point.coordinates[0];
            f_latPos[1] = point.coordinates[1];
            f_latPos[2] = point.coordinates[2];
        }

    }
    for (const WorldLandmarkPoint &point : tib)
    {
        if (QString::compare(point.landmarkName.trimmed(), "Tibial Knee Centre", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched t_kneecenter ";
            t_kneecenter[0] = point.coordinates[0];
            t_kneecenter[1] = point.coordinates[1];
            t_kneecenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Malleolus", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched medmall ";
            t_medMall[0] = point.coordinates[0];
            t_medMall[1] = point.coordinates[1] ;
            t_medMall[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Malleolus", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched t_latMall ";
            t_latMall[0] = point.coordinates[0];
            t_latMall[1] = point.coordinates[1];
            t_latMall[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Plateau", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched t_medPlat ";
            t_medPlat[0] = point.coordinates[0];
            t_medPlat[1] =point.coordinates[1];
            t_medPlat[2] =point.coordinates[2] ;
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Plateau", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched t_latPlat ";
            t_latPlat[0] = point.coordinates[0];
            t_latPlat[1] = point.coordinates[1];
            t_latPlat[2] = point.coordinates[2];
        }

    }
    t_anklecenter = {(t_latMall[0] + t_medMall[0]) / 2.0, (t_latMall[1] + t_medMall[1]) / 2.0,
                     (t_latMall[2] + t_medMall[2]) / 2.0};

}

void BoneTracking::clearPreviousRegValues()
{
    SPDLOG_INFO("clearPreviousRegValues");
    for (std::size_t i = 0; i < 3; ++i)
    {
        hipCenter[i] = 0.0;
        f_kneecenter[i] = 0.0;
        f_medEpicondyle[i] = 0.0;
        f_latEpicondyle[i] = 0.0;
        f_medPos[i] = 0.0;
        f_latPos[i] = 0.0;
        t_kneecenter[i] = 0.0;
        t_medMall[i] = 0.0;
        t_latMall[i] = 0.0;
        t_medPlat[i] = 0.0;
        t_latPlat[i] = 0.0;
    }

    // Assuming t_anklecenter is a QVector<double> or std::vector<double> of size 3
    t_anklecenter = {0.0, 0.0, 0.0};
}

void BoneTracking::loadTibiaImplant()
{
    SPDLOG_INFO("loadTibiaImplant");
    vtkSmartPointer<vtkSTLReader> stlReader_Tibia = vtkSmartPointer<vtkSTLReader>::New();
    stlReader_Tibia->SetFileName(m_tibialimplant.toStdString().c_str());
    stlReader_Tibia->Update();
    stlReader_Tibia->GetOutput()->GetBounds(implantBounds_tibia);

    vtkSmartPointer<vtkPolyData> implantdata_tib = transformData(stlReader_Tibia->GetOutput(),
                                                                 t_kneecenter[0],t_kneecenter[1],t_kneecenter[2],"tibia");

    double mechAngle_tib = calulateRotAngle(t_kneecenter, t_anklecenter);
    qDebug()<<" mech angle tibia = "<<mechAngle_tib;

    // place axes actor at center of implant
    double implantCenter_tibia[3];
    implantCenter_tibia[0] = implantdata_tib->GetCenter()[0];
    implantCenter_tibia[1] = implantdata_tib->GetCenter()[1];
    implantCenter_tibia[2] = implantdata_tib->GetCenter()[2];

    axesActor_tib->SetTotalLength(100,100,100); // x red // y green // z blue
    axesActor_tib->SetPosition(implantCenter_tibia);

    vtkSmartPointer<vtkTransform> t_allignMech_ImplantAxis_tib =   vtkSmartPointer<vtkTransform>::New();
    t_allignMech_ImplantAxis_tib->PostMultiply();
    t_allignMech_ImplantAxis_tib->Translate(-implantCenter_tibia[0], -implantCenter_tibia[1], -implantCenter_tibia[2]);
    t_allignMech_ImplantAxis_tib->RotateY(mechAngle_tib);
    t_allignMech_ImplantAxis_tib->RotateZ(0); // same as planning
    t_allignMech_ImplantAxis_tib->Translate(implantCenter_tibia[0], implantCenter_tibia[1], implantCenter_tibia[2]); // implantCenter

    axesActor_tib->SetUserTransform(t_allignMech_ImplantAxis_tib);

    vtkSmartPointer<vtkTransformPolyDataFilter> tf1 =vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    tf1->SetTransform(t_allignMech_ImplantAxis_tib);
    tf1->SetInputData(implantdata_tib);
    tf1->Update();

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrixt = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrixt->SetElement(i, j, ptRegmatrixT.inverse()(i, j));
        }
    }

    vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
    t2->Identity();
    t2->SetMatrix(newVtkMatrixt);

    vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    tf2->SetInputConnection(tf1->GetOutputPort());
    tf2->SetTransform(t2);
    tf2->Update();

    mapper_tib_Anter->SetInputData(tf2->GetOutput());
    mapper_tib_Anter->ScalarVisibilityOn();
    mapper_tib_Anter->Update();
    actor_tib_Anter->SetMapper(mapper_tib_Anter);
    actor_tib_Anter->GetProperty()->SetColor(0.8,0.8,0.8);
    actor_tib_Anter->GetProperty()->SetOpacity(0.2);
    m_qvtkRenderer->AddActor(actor_tib_Anter);

}



void BoneTracking::LoadFemurSTL()
{
    SPDLOG_INFO("LoadFemurSTL - {}", m_direc_femur.toUtf8().constData());
    qDebug()<<" Read the STL Femur" <<m_direc_femur;
    if(!m_direc_femur.isEmpty()){
        m_vtkstlReaderFemur->SetFileName(m_direc_femur.toStdString().c_str());
        m_vtkstlReaderFemur->Update();

        vtkSmartPointer<vtkMatrix4x4> newVtkMatrixt = vtkSmartPointer<vtkMatrix4x4>::New();
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                newVtkMatrixt->SetElement(i, j, ptRegmatrixF.inverse()(i, j));
            }
        }


        vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
        t2->Identity();
        t2->SetMatrix(newVtkMatrixt);

        if (m_qstratientselected=="Patient" || m_qstratientselected=="Phantom")
        {
            vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
            tf2->SetInputConnection(m_vtkstlReaderFemur->GetOutputPort());
            tf2->SetTransform(t2);
            tf2->Update();

            m_vtksmoothFilterFemur->SetInputConnection(tf2->GetOutputPort());

            m_vtksmoothFilterFemur->Update();   // Apply the filter

            m_vtkmapperfemur->SetInputConnection(m_vtksmoothFilterFemur->GetOutputPort());
            m_vtkmapperfemur->ScalarVisibilityOff();
            m_vtkmapperfemur->Update();
            m_vtkfemurActor->SetMapper(m_vtkmapperfemur);

        }
        else
        {
            vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
            tf2->SetInputConnection(m_vtkstlReaderFemur->GetOutputPort());
            tf2->SetTransform(t2);
            tf2->Update();

            m_vtksmoothFilterFemur->SetInputConnection(tf2->GetOutputPort());

            m_vtksmoothFilterFemur->Update();   // Apply the filter

            m_vtkmapperfemur->SetInputConnection(m_vtksmoothFilterFemur->GetOutputPort());
            m_vtkmapperfemur->ScalarVisibilityOff();
            m_vtkmapperfemur->Update();
            m_vtkfemurActor->SetMapper(m_vtkmapperfemur);
        }

        m_vtkfemurActor->GetProperty()->SetOpacity(0.5);
        m_qvtkRenderer->AddActor(m_vtkfemurActor);


        //------------------ draw bb for bone -----------------//
        double bounds[6];
        m_vtksmoothFilterFemur->GetOutput()->GetBounds(bounds);

        // For X-axis split:
        double xMid = (bounds[0] + bounds[1]) / 2.0;

        // First half (bottom)
        vtkSmartPointer<vtkCubeSource> cube1 = vtkSmartPointer<vtkCubeSource>::New();
        cube1->SetBounds(xMid, bounds[1], bounds[2], bounds[3], bounds[4], bounds[5]);

        double cubeBounds[6];
        cube1->GetBounds(cubeBounds);

        double xMid2 = (cubeBounds[0] + cubeBounds[1]) / 2.0;

        // Sub-cube A (bottom half of cube1)
        vtkSmartPointer<vtkCubeSource> subCubeA = vtkSmartPointer<vtkCubeSource>::New();
        subCubeA->SetBounds(xMid2, cubeBounds[1], cubeBounds[2], cubeBounds[3], cubeBounds[4], cubeBounds[5]);

        double subcubeBounds[6];
        subCubeA->GetBounds(subcubeBounds);

        //Create a vtkBox with those bounds
        vtkSmartPointer<vtkBox> box = vtkSmartPointer<vtkBox>::New();
        box->SetBounds(subcubeBounds);

        //Use vtkClipPolyData with vtkBox as the implicit function
        femurheadClipper->SetInputData(m_vtksmoothFilterFemur->GetOutput());
        femurheadClipper->SetClipFunction(box);
        femurheadClipper->InsideOutOn();  // Keep the inside (i.e., inside the box)
        femurheadClipper->Update();

        femurRemainingClipper->SetInputData(m_vtksmoothFilterFemur->GetOutput());
        femurRemainingClipper->SetClipFunction(box);
        femurRemainingClipper->InsideOutOff();  // Keep the inside (i.e., inside the box)
        femurRemainingClipper->Update();


        // showing collected points
        vtkSmartPointer<vtkTransformPolyDataFilter> tfPatch = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        tfPatch->SetInputData(patchPolydataFemur);
        tfPatch->SetTransform(t2);
        tfPatch->Update();

        vtkSmartPointer<vtkSphereSource> m_sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        m_sphereSource->SetRadius(0.5);
        m_sphereSource->SetThetaResolution(12);
        m_sphereSource->SetPhiResolution(12);
        m_sphereSource->Update();

        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper->SetInputData(tfPatch->GetOutput());
        m_surfaceGlyphMapper->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper->ScalarVisibilityOff();

        m_surfaceGlyphActorF->SetMapper(m_surfaceGlyphMapper);
        m_surfaceGlyphActorF->GetProperty()->SetColor(1.0, 1, 0.0);
        m_qvtkRenderer->AddActor(m_surfaceGlyphActorF);

        if(m_wfMode == "1"){
            emit signalFemurPolydata(femurheadClipper->GetOutput());
        }
        else {
            qDebug()<<" here ................. ";
            if(patchPolydataFemur->GetNumberOfPoints() > 200){

                qDebug()<<" fem head poly "<<tfPatch->GetOutput()->GetNumberOfPoints();
                emit signalFemurPolydata(tfPatch->GetOutput());
            }
            else {

                qDebug()<<" BoneTracking::LoadFemurSTL-> insufficient points in polydata ";
                emit signalFemurPolydata(femurheadClipper->GetOutput());
            }
        }
    }
}


void BoneTracking::LoadTibiaSTL()
{
    SPDLOG_INFO("LoadTibiaSTL - {}", m_direc_tibia.toUtf8().constData());
    qDebug()<<" Read the STL Tibia"<<m_direc_tibia;

    if(!m_direc_tibia.isEmpty()){
        qDebug()<<" Read the STL Tibia .... 0" <<m_qstratientselected;

        m_vtkstlReaderTibia->SetFileName(m_direc_tibia.toStdString().c_str());
        m_vtkstlReaderTibia->Update();
        qDebug()<<" Read the STL Tibia .... 01" <<m_qstratientselected;

        vtkSmartPointer<vtkMatrix4x4> newVtkMatrixt = vtkSmartPointer<vtkMatrix4x4>::New();
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                newVtkMatrixt->SetElement(i, j, ptRegmatrixT.inverse()(i, j));
            }
        }

        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                std::cout << newVtkMatrixt->GetElement(i, j) << " ";
            }
            std::cout << std::endl;
        }

        qDebug()<<" Read the STL Tibia .... 02" <<m_qstratientselected;

        vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
        t2->Identity();
        t2->SetMatrix(newVtkMatrixt);
        qDebug()<<" Read the STL Tibia .... 03" <<m_qstratientselected;

        if(m_qstratientselected=="Patient" || m_qstratientselected=="Phantom")
        {
            qDebug()<<" Read the STL Tibia .... 1";

            vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
            tf2->SetInputConnection(m_vtkstlReaderTibia->GetOutputPort());
            tf2->SetTransform(t2);
            tf2->Update();

            m_vtksmoothFilterTibia->SetInputConnection(tf2->GetOutputPort());
            m_vtksmoothFilterTibia->Update();   // Apply the filter

            m_vtkmappertibia->SetInputConnection(m_vtksmoothFilterTibia->GetOutputPort());
            m_vtkmappertibia->ScalarVisibilityOff();
            m_vtkmappertibia->Update();

            m_vtktibiaActor->SetMapper(m_vtkmappertibia);

        }
        else {

            qDebug()<<" Read the STL Tibia .... 2";

            vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
            tf2->SetInputConnection(m_vtkstlReaderTibia->GetOutputPort());
            tf2->SetTransform(t2);
            tf2->Update();

            m_vtksmoothFilterTibia->SetInputConnection(tf2->GetOutputPort());
            m_vtksmoothFilterTibia->Update();

            m_vtkmappertibia->SetInputConnection(m_vtksmoothFilterTibia->GetOutputPort());
            m_vtkmappertibia->ScalarVisibilityOff();
            m_vtkmappertibia->Update();
            m_vtktibiaActor->SetMapper(m_vtkmappertibia);

        }
        qDebug()<<" Read the STL Tibia .... 3";

        m_vtktibiaActor->GetProperty()->SetOpacity(0.5);
        m_qvtkRenderer->AddActor(m_vtktibiaActor);

        vtkSmartPointer<vtkTransformPolyDataFilter> tfPatch = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        tfPatch->SetInputData(patchPolydataTibia);
        tfPatch->SetTransform(t2);
        tfPatch->Update();

        vtkSmartPointer<vtkSphereSource> m_sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        m_sphereSource->SetRadius(0.5);
        m_sphereSource->SetThetaResolution(12);
        m_sphereSource->SetPhiResolution(12);
        m_sphereSource->Update();

        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper->SetInputData(tfPatch->GetOutput());
        m_surfaceGlyphMapper->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper->ScalarVisibilityOff();

        m_surfaceGlyphActorT->SetMapper(m_surfaceGlyphMapper);
        m_surfaceGlyphActorT->GetProperty()->SetColor(1.0, 1, 0.0);
        m_qvtkRenderer->AddActor(m_surfaceGlyphActorT);
    }

    qDebug()<<" Read the STL Tibia done";

}

std::array<double, 3> BoneTracking::transformPoint(std::array<double, 3> input , const Eigen::Matrix4d& transformMatrix)
{
    SPDLOG_INFO("transformPoint");
    Eigen::Vector4d homogeneousPt(input[0], input[1], input[2], 1.0);  // Convert to homogeneous
    Eigen::Vector4d result = transformMatrix * homogeneousPt;

    std::array<double, 3> out;
    out[0] = result(0);
    out[1] = result(1);
    out[2] = result(2);

    return out;
}

vtkSmartPointer<vtkActor>BoneTracking:: PlotLandmarksWithSpheres(std::array<double, 3> d)
{
    SPDLOG_INFO("PlotLandmarksWithSpheres");
    double x = d[0];
    double y = d[1];
    double z = d[2];

    vtkSmartPointer<vtkSphereSource> sphere = vtkSmartPointer<vtkSphereSource>::New();
    sphere->SetCenter(x, y, z);
    sphere->SetRadius(10.0);
    sphere->SetThetaResolution(16);
    sphere->SetPhiResolution(16);

    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(sphere->GetOutputPort());

    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(1,0,0);

    return actor;
}



void BoneTracking::readWorldLandmarkFile(QVector<Point3D> &femurPoints, QVector<Point3D> &tibiaPoints, QString string) {
    SPDLOG_INFO("readWorldLandmarkFile");
    QFile file(string);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file for reading";
        SPDLOG_INFO("Cannot open file for reading in readWorldLandmarkFile");
        return;
    }

    QTextStream in(&file);
    QString line;
    bool readingFemur = false, readingTibia = false;

    while (!in.atEnd()) {
        line = in.readLine().trimmed();
        if (line.contains("Femur Points")) {
            readingFemur = true;
            readingTibia = false;
            continue;
        } else if (line.contains("Tibia Points")) {
            readingFemur = false;
            readingTibia = true;
            continue;
        }

        if (line.startsWith("Thumbnail ID:")) {
            QStringList parts = line.split("Coordinates:");
            if (parts.size() < 2) continue;

            QString coordPart = parts[1].trimmed();
            QStringList coords = coordPart.split(",");
            if (coords.size() != 3) continue;

            Point3D pt;
            pt.x = coords[0].toDouble();
            pt.y = coords[1].toDouble();
            pt.z = coords[2].toDouble();

            if (readingFemur)
                femurPoints.append(pt);
            else if (readingTibia)
                tibiaPoints.append(pt);
        }
    }
}





void BoneTracking::slotclipsliceno(int femslice, int tibslice, int femhip, int tibankle)
{
    SPDLOG_INFO("slotclipsliceno");
    femsliceno = femslice;
    tibsliceno = tibslice;
    femurhipno = femhip;
    tibankleno= tibankle;

    qDebug()<<"Initial Gap"<<femsliceno<<tibsliceno<<femurhipno<<tibankleno;
}

vtkSmartPointer<vtkPolyData> BoneTracking::clipFemurWithPlanes( vtkSmartPointer<vtkPlaneSource> planeSource_Distal,
                                                                vtkSmartPointer<vtkPlaneSource> planeSource_Post,
                                                                vtkSmartPointer<vtkPlaneSource> planeSource_Ant,
                                                                vtkSmartPointer<vtkPlaneSource> planeSource_AntDistChamfer,
                                                                vtkSmartPointer<vtkPlaneSource> planeSource_AntPostChamfer)
{
    SPDLOG_INFO("clipFemurWithPlanes");
    vtkSmartPointer<vtkPolyData> input = m_vtksmoothFilterFemur->GetOutput();



    double bounds[6];
    input->GetBounds(bounds);

    // double yHeight = bounds[3] - bounds[2]; // ymax - ymin
    // double ySplit = bounds[2] + yHeight * 0.8; // 80% along y-axis

    // double zHeight = bounds[5] - bounds[4]; // zmax - zmin
    // double zSplit = bounds[4] + zHeight * 0.85; // bottom 20% in Z

    double xHeight = bounds[1] - bounds[0]; // xmax - xmin
    double xSplit = bounds[0] + xHeight * 0.8; // bottom 20% in X


    //VisualizeFemurSplitWithBoxes(bounds, xSplit);

    auto segmentationPlane = vtkSmartPointer<vtkPlane>::New();
    // segmentationPlane->SetOrigin(0, 0, ySplit);
    // segmentationPlane->SetNormal(0, 0, -1); // downward to keep bottom 1/4

    // segmentationPlane->SetOrigin(0, ySplit, 0); // Y-split
    // segmentationPlane->SetNormal(0, -1, 0);     // pointing downwards in Y

    // segmentationPlane->SetOrigin(0, 0, zSplit); // horizontal cut in Z
    // segmentationPlane->SetNormal(0, 0, 1);      // keep below (distal part)

    segmentationPlane->SetOrigin(xSplit, 0, 0); // X-split
    segmentationPlane->SetNormal(1, 0, 0);      // keep region with x <= xSplit

    auto makePlane = [](vtkPlaneSource* src, bool flip = false) -> vtkSmartPointer<vtkPlane> {
        double o[3], p1[3], p2[3];
        src->GetOrigin(o); src->GetPoint1(p1); src->GetPoint2(p2);
        double v1[3], v2[3], normal[3];
        for (int i = 0; i < 3; ++i) {
            v1[i] = p1[i] - o[i];
            v2[i] = p2[i] - o[i];
        }
        vtkMath::Cross(v1, v2, normal);
        //vtkMath::Cross(v2, v1, normal); // try this if clipping is inverted
        vtkMath::Normalize(normal);
        qDebug() << "Plane normal:" << normal[0] << normal[1] << normal[2];
        if (flip) for (int i = 0; i < 3; ++i) normal[i] *= -1;


        auto plane = vtkSmartPointer<vtkPlane>::New();
        plane->SetOrigin(o);
        plane->SetNormal(normal);
        return plane;
    };

    auto distalPlane    = makePlane(planeSource_Distal, true);
    auto anteriorPlane  = makePlane(planeSource_Ant);
    auto posteriorPlane = makePlane(planeSource_Post);
    auto chamfer1Plane  = makePlane(planeSource_AntDistChamfer);
    auto chamfer2Plane  = makePlane(planeSource_AntPostChamfer);


    auto bottomClip = vtkSmartPointer<vtkClipPolyData>::New();
    bottomClip->SetInputData(input);
    bottomClip->SetClipFunction(segmentationPlane);
    bottomClip->SetInsideOut(false);  // Keep below plane (bottom 1/4)
    bottomClip->Update();
    auto bottomSegment = bottomClip->GetOutput();


    auto topClip = vtkSmartPointer<vtkClipPolyData>::New();
    topClip->SetInputData(input);
    topClip->SetClipFunction(segmentationPlane);
    topClip->SetInsideOut(true);  // keep above plane (top 3/4)
    topClip->Update();
    auto topSegment = topClip->GetOutput();

    // Helper: clip + fill holes if any
    // auto clipAndFill = [](vtkPolyData* input, vtkPlane* plane, bool insideOut) -> vtkSmartPointer<vtkPolyData> {
    //     auto clipper = vtkSmartPointer<vtkClipPolyData>::New();
    //     clipper->SetInputData(input);
    //     clipper->SetClipFunction(plane);
    //     clipper->SetInsideOut(insideOut);
    //     clipper->Update();

    //     auto clipped = clipper->GetOutput();

    //     auto featureEdges = vtkSmartPointer<vtkFeatureEdges>::New();
    //     //featureEdges->SetInputData(clipped);
    //     featureEdges->SetInputData(clipper->GetClippedOutput());
    //     featureEdges->BoundaryEdgesOn();
    //     featureEdges->FeatureEdgesOff();
    //     featureEdges->Update();

    //     if (featureEdges->GetOutput()->GetNumberOfPoints() == 0)
    //         return clipped;

    //     auto clean = vtkSmartPointer<vtkCleanPolyData>::New();
    //     clean->SetInputData(featureEdges->GetOutput());
    //     clean->Update();

    //     auto triangulator = vtkSmartPointer<vtkContourTriangulator>::New();
    //     triangulator->SetInputData(clean->GetOutput());
    //     triangulator->Update();

    //     auto append = vtkSmartPointer<vtkAppendPolyData>::New();
    //     append->AddInputData(clipped);
    //     append->AddInputData(triangulator->GetOutput());
    //     append->Update();

    //     auto finalClean = vtkSmartPointer<vtkCleanPolyData>::New();
    //     finalClean->SetInputData(append->GetOutput());
    //     finalClean->Update();

    //     return finalClean->GetOutput();
    // };

    auto clipAndFill = [](vtkPolyData* input, vtkPlane* plane, bool insideOut) -> vtkSmartPointer<vtkPolyData> {
        // Step 1: Clip
        auto clipper = vtkSmartPointer<vtkClipPolyData>::New();
        clipper->SetInputData(input);
        clipper->SetClipFunction(plane);
        clipper->SetInsideOut(insideOut);
        clipper->GenerateClippedOutputOn();  // we need this for feature edges
        clipper->Update();

        auto clipped = clipper->GetOutput();
        auto clippedBoundary = clipper->GetClippedOutput();  // actual open boundary region

        // Step 2: Extract Boundary Edges
        auto featureEdges = vtkSmartPointer<vtkFeatureEdges>::New();
        featureEdges->SetInputData(clippedBoundary); // use clipped boundary output
        featureEdges->BoundaryEdgesOn();
        featureEdges->FeatureEdgesOff();
        featureEdges->NonManifoldEdgesOff();
        featureEdges->ManifoldEdgesOff();
        featureEdges->Update();

        if (featureEdges->GetOutput()->GetNumberOfCells() == 0) {
            return clipped;  // No boundary detected, return as-is
        }

        // Step 3: Order Edges into Loops
        auto stripper = vtkSmartPointer<vtkStripper>::New();
        stripper->SetInputData(featureEdges->GetOutput());
        stripper->Update();

        // Step 4: Triangulate Loop
        auto triangulator = vtkSmartPointer<vtkContourTriangulator>::New();
        triangulator->SetInputData(stripper->GetOutput());
        triangulator->Update();

        // Step 5: Combine clipped mesh with filled cap
        auto append = vtkSmartPointer<vtkAppendPolyData>::New();
        append->AddInputData(clipped);
        append->AddInputData(triangulator->GetOutput());
        append->Update();

        // Step 6: Clean final mesh
        auto finalClean = vtkSmartPointer<vtkCleanPolyData>::New();
        finalClean->SetInputData(append->GetOutput());
        finalClean->Update();

        // Step 7 (optional): Fix normals for rendering
        auto normals = vtkSmartPointer<vtkPolyDataNormals>::New();
        normals->SetInputData(finalClean->GetOutput());
        normals->ConsistencyOn();
        normals->SplittingOff();
        normals->Update();

        return normals->GetOutput();
    };


    // Sequentially clip bottom 1/4 with the planes
    std::vector<std::pair<vtkSmartPointer<vtkPlane>, bool>> planeClipSequence = {
        {distalPlane, false},
        {anteriorPlane, true},
        {posteriorPlane, false},
        {chamfer1Plane, true},
        {chamfer2Plane, true}
    };

    vtkSmartPointer<vtkPolyData> clipped = bottomSegment;

    for (const auto& pair : planeClipSequence) {
        clipped = clipAndFill(clipped, pair.first, pair.second);
        if (!clipped || clipped->GetNumberOfPoints() == 0) {
            qWarning() << "Empty geometry after clipping.";
            SPDLOG_INFO("Empty geometry after clipping in clipFemurWithPlanes");
            return nullptr;
        }
    }

    auto append = vtkSmartPointer<vtkAppendPolyData>::New();
    append->AddInputData(clipped);
    append->AddInputData(topSegment);
    append->Update();


    auto cleanFinal = vtkSmartPointer<vtkCleanPolyData>::New();
    cleanFinal->SetInputData(append->GetOutput());
    cleanFinal->Update();


    // Return actor
    auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputData(cleanFinal->GetOutput());


    // Return final polydata
    return cleanFinal->GetOutput();
}
