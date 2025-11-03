
#include "gapbalprocessing.h"


GapBalProcessing::GapBalProcessing(QObject *parent) : QObject(parent)
{

    SPDLOG_INFO("GapBalProcessing ");
    qDebug()<<"ctor GapBalProcessing";
    m_objImplantplanesloader = new ImplantPlanesLoader();
    m_objImplantplanesTransformer = new ImplantTransformers();
    m_objKinematics = new KinematicsGapBal();

    //    bool success= connect(m_objKinematics, &KinematicsGapBal::femurResectionPlanesReady,
    //                          this, &GapBalProcessing::onFemurResectionPlanesReady);

    //    qDebug()<<"Connection for Gap Balancing Santhoshi: "<<success;
    connect(m_objImplantplanesloader, &ImplantPlanesLoader::sigImplantCreationAndLoading,[&, this]() {
        SPDLOG_INFO("sigImplantCreationAndLoading ");
        ImplantcreationAndLoading();
        m_femurPlaneActor1->SetUserMatrix(finalMatrix);
        m_femurPlaneActor2->SetUserMatrix(finalMatrix);
        m_femurPlaneActor3->SetUserMatrix(finalMatrix);
        m_tibiaPlaneActor1->SetUserMatrix(finalMatrix1);
        m_tibiaPlaneActor2->SetUserMatrix(finalMatrix2);
        m_tibiaPlaneActor3->SetUserMatrix(finalMatrix1);
    });

}

void GapBalProcessing::StartingInitialdepth_check()
{

    SPDLOG_INFO("Going inside initital Depth Check ");

    qDebug() << "Going inside initital Depth Check";


    PlaneMovement("pushButton_FAup" , 1);
    PlaneMovement("pushButton_FAdown" , 1);

    PlaneMovement("pushButton_TAup" , 1);
    PlaneMovement("pushButton_TAdown" , 1);

    PlaneMovement("pushButton_FAup" , 2);
    PlaneMovement("pushButton_FAdown" , 2);

    PlaneMovement("pushButton_TAup" , 2);
    PlaneMovement("pushButton_TAdown" , 2);


    medialDistalResectionDepth =  m_objKinematics->Femur_medialDistalResectionDepth.toDouble();
    lateralDistalResectionDepth = m_objKinematics->Femur_lateralDistalResectionDepth.toDouble();

    medialPosteriorResectionDepth = m_objKinematics->Femur_medialPosteriorResectionDepth.toDouble();
    lateralPosteriorResectionDepth = m_objKinematics->Femur_lateralPosteriorResectionDepth.toDouble();

    medialProximalResectionDepth = m_objKinematics->Tibia_medialProximalResectionDepth.toDouble();
    lateralProximalResectionDepth = m_objKinematics->Tibia_lateralProximalResectionDepth.toDouble();


    set_resectiondepths(varus_deg, varus_deg_tibia , medial_laxity, lateral_laxity, medial_laxity_flex, lateral_laxity_flex , signedEpicondylarAngle , signedPlateauAngle );

    //


}


vtkSmartPointer<vtkActor> GapBalProcessing::CreateLineSource(double point1[3], double point2[3]) {
    SPDLOG_INFO("CreateLineSource ");
    // Create a line source
    auto lineSource = vtkSmartPointer<vtkLineSource>::New();
    lineSource->SetPoint1(point1);
    lineSource->SetPoint2(point2);
    lineSource->Update();

    // Set up the mapper
    auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(lineSource->GetOutputPort());

    // Create the actor
    auto actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(1,0,0);
    actor->GetProperty()->SetLineWidth(4.0); // Adjust thickness if needed

    return actor;
}



vtkSmartPointer<vtkActor> createSphereActor(const double pos[3], double r = 2.5, double rColor = 1.0, double gColor = 1.0, double bColor = 1.0)
{
    SPDLOG_INFO("createSphereActor ");
    auto sphere = vtkSmartPointer<vtkSphereSource>::New();
    sphere->SetCenter(pos[0],pos[1],pos[2]);
    sphere->SetRadius(r);
    sphere->SetThetaResolution(20);
    sphere->SetPhiResolution(20);

    auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(sphere->GetOutputPort());

    auto actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(rColor, gColor, bColor);  // RGB
    return actor;
}

double* toDoubleArray(const Point3D& pt, double arr[3]) {
    arr[0] = pt.x; arr[1] = pt.y; arr[2] = pt.z;
    return arr;
}

void GapBalProcessing::TransformLandmarks(const double landmarks_implant[16][3], vtkMatrix4x4* femurMatrix, vtkMatrix4x4* tibiaMatrix, double final_transformed[16][3]) {

    SPDLOG_INFO("TransformLandmarks ");
    for (int i = 0; i < 16; ++i) {
        vtkMatrix4x4* matrix = (i < 10) ? femurMatrix : tibiaMatrix;
        for (int j = 0; j < 3; ++j) {
            final_transformed[i][j] = matrix->GetElement(j, 0) * landmarks_implant[i][0] +
                    matrix->GetElement(j, 1) * landmarks_implant[i][1] +
                    matrix->GetElement(j, 2) * landmarks_implant[i][2] +
                    matrix->GetElement(j, 3);
        }


        qDebug() << "Transformed Varus/Valgus Landmark " << i + 1 << ": ("
                 << final_transformed[i][0] << ", "
                 << final_transformed[i][1] << ", "
                 << final_transformed[i][2] << ")";

    }
}

void GapBalProcessing::transformLandmarks_flexion(const double landmarks[][3], size_t size, vtkSmartPointer<vtkTransform> transform, double transformed[][3])
{
    SPDLOG_INFO("transformLandmarks_flexion ");
    for (size_t i = 0; i < size; ++i) {
        if (i < 10) { // Transform only femur landmarks
            double input[3] = { landmarks[i][0], landmarks[i][1], landmarks[i][2] };
            double output[3];
            transform->TransformPoint(input, output);
            transformed[i][0] = output[0];
            transformed[i][1] = output[1];
            transformed[i][2] = output[2];
            qDebug() << "Transformed Flexion Landmark" << i << ": (" << output[0] << ", " << output[1] << ", " << output[2] << ")";
        } else { // Copy unchanged values for tibia or other landmarks
            transformed[i][0] = landmarks[i][0];
            transformed[i][1] = landmarks[i][1];
            transformed[i][2] = landmarks[i][2];
            qDebug() << "Unchanged Landmark" << i << ": ("
                     << landmarks[i][0] << ", "
                     << landmarks[i][1] << ", "
                     << landmarks[i][2] << ")";
        }
    }
}







void GapBalProcessing::storePlaneParameters()
{

}


void GapBalProcessing::resetAllTransforms(){


    SPDLOG_INFO("reset identity matrix gabbal invoked");

    qDebug() <<"reset identity matrix gabbal invoked";
    m_MatrixTibiaEx.setIdentity();
    m_MatrixTibiaFlex.setIdentity();
    m_vtktibiaFlex->Identity();
    m_vtktibiaEx->Identity();
    m_vtkfemurEx->Identity();

    for (int i = 0; i < 14; ++i) {
        for (int j = 0; j < 3; ++j) {
            landmarks_Ex[i][j] = 0.0;
            landmarks_Flex[i][j] = 0.0;
        }
    }
    femurPoints3D.clear();
    tibiaPoints3D.clear();


    finalMatrix->Identity();
    finalMatrix1->Identity();
    finalMatrix2->Identity();


    femurAssembly_lineactorsExt->GetParts()->RemoveAllItems();
    tibiaAssembly_lineactorsExt->GetParts()->RemoveAllItems();
    femurAssembly_lineactorsFlex->GetParts()->RemoveAllItems();
    tibiaAssembly_lineactorsFlex->GetParts()->RemoveAllItems();
    femurAssembly_lineactorsExt2->GetParts()->RemoveAllItems();
    tibiaAssembly_lineactorsExt2->GetParts()->RemoveAllItems();
    m_regPtActorAssembly1->GetParts()->RemoveAllItems();
    m_regPtActorAssembly2->GetParts()->RemoveAllItems();
    m_regPtActorAssembly3->GetParts()->RemoveAllItems();



    if(renderer1->HasViewProp(m_femurPlaneActor1)){
        renderer1->RemoveActor(m_femurPlaneActor1);
        renderer1->RemoveActor(m_tibiaPlaneActor1);
        renderer2->RemoveActor(m_femurPlaneActor2);
        renderer2->RemoveActor(m_tibiaPlaneActor2);
        renderer3->RemoveActor(m_femurPlaneActor3);
        renderer3->RemoveActor(m_tibiaPlaneActor3);
    }


}



QVector<Point3D> GapBalProcessing::convertFemurWorldToPoint3D(const QVector<WorldLandmarkPoint> &landmarkPoints) {
    QVector<Point3D> points3D;
    points3D.reserve(landmarkPoints.size());
    SPDLOG_INFO("convertFemurWorldToPoint3D");

    for (const WorldLandmarkPoint &point : landmarkPoints) {
        Point3D p;
        p.x = point.coordinates[0];
        p.y = point.coordinates[1];
        p.z = point.coordinates[2];
        points3D.append(p);

        qDebug() << "Converted Femur Point3D:"
                 << "x =" << p.x
                 << ", y =" << p.y
                 << ", z =" << p.z;
    }

    return points3D;
}


QVector<Point3D> GapBalProcessing::convertTibiaWorldToPoint3D(const QVector<WorldLandmarkPoint> &landmarkPoints) {
    QVector<Point3D> points3D;
    points3D.reserve(landmarkPoints.size());
    SPDLOG_INFO("convertTibiaWorldToPoint3D");

    for (const WorldLandmarkPoint &point : landmarkPoints) {
        Point3D p;
        p.x = point.coordinates[0];
        p.y = point.coordinates[1];
        p.z = point.coordinates[2];
        points3D.append(p);

        qDebug() << "Converted Tibia Point3D:"
                 << "x =" << p.x
                 << ", y =" << p.y
                 << ", z =" << p.z;
    }

    return points3D;
}


std::vector<vtkSmartPointer<vtkPlaneSource>> GapBalProcessing ::GeneratePlaneSourcesFromStorage() {
    SPDLOG_INFO("GeneratePlaneSourcesFromStorage");
    // Step 1: Declare arrays to hold the plane data
    double distalOrigin[3], distalPoint1[3], distalPoint2[3];
    double posteriorOrigin[3], posteriorPoint1[3], posteriorPoint2[3];
    double tibiaOrigin[3], tibiaPoint1[3], tibiaPoint2[3];
    double AntOrigin[3], AntPoint1[3], AntPoint2[3];
    double AntDisChamferOrigin[3], AntDisChamferPoint1[3], AntDisChamferPoint2[3];
    double AntPosChamferOrigin[3], AntPosChamferPoint1[3], AntPosChamferPoint2[3];

    // Step 2: Get the data
    CommonStorage::instance().get_plane_data(
                distalOrigin, distalPoint1, distalPoint2,
                posteriorOrigin, posteriorPoint1, posteriorPoint2,
                tibiaOrigin, tibiaPoint1, tibiaPoint2,
                AntOrigin, AntPoint1, AntPoint2,
                AntDisChamferOrigin, AntDisChamferPoint1, AntDisChamferPoint2,
                AntPosChamferOrigin, AntPosChamferPoint1, AntPosChamferPoint2
                );

    // Step 3: Organize the points
    std::vector<std::array<double, 3>> origins = {
        {distalOrigin[0], distalOrigin[1], distalOrigin[2]},
        {posteriorOrigin[0], posteriorOrigin[1], posteriorOrigin[2]},
        {AntOrigin[0], AntOrigin[1], AntOrigin[2]},
        {AntDisChamferOrigin[0], AntDisChamferOrigin[1], AntDisChamferOrigin[2]},
        {AntPosChamferOrigin[0], AntPosChamferOrigin[1], AntPosChamferOrigin[2]},
        {tibiaOrigin[0], tibiaOrigin[1], tibiaOrigin[2]}
    };

    std::vector<std::array<double, 3>> point1s = {
        {distalPoint1[0], distalPoint1[1], distalPoint1[2]},
        {posteriorPoint1[0], posteriorPoint1[1], posteriorPoint1[2]},
        {AntPoint1[0], AntPoint1[1], AntPoint1[2]},
        {AntDisChamferPoint1[0], AntDisChamferPoint1[1], AntDisChamferPoint1[2]},
        {AntPosChamferPoint1[0], AntPosChamferPoint1[1], AntPosChamferPoint1[2]},
        {tibiaPoint1[0], tibiaPoint1[1], tibiaPoint1[2]}
    };

    std::vector<std::array<double, 3>> point2s = {
        {distalPoint2[0], distalPoint2[1], distalPoint2[2]},
        {posteriorPoint2[0], posteriorPoint2[1], posteriorPoint2[2]},
        {AntPoint2[0], AntPoint2[1], AntPoint2[2]},
        {AntDisChamferPoint2[0], AntDisChamferPoint2[1], AntDisChamferPoint2[2]},
        {AntPosChamferPoint2[0], AntPosChamferPoint2[1], AntPosChamferPoint2[2]},
        {tibiaPoint2[0], tibiaPoint2[1], tibiaPoint2[2]}
    };

    // Step 4: Create vtkPlaneSources
    std::vector<vtkSmartPointer<vtkPlaneSource>> planeSources;

    for (size_t i = 0; i < origins.size(); ++i) {
        auto ps = vtkSmartPointer<vtkPlaneSource>::New();
        ps->SetOrigin(origins[i].data());
        ps->SetPoint1(point1s[i].data());
        ps->SetPoint2(point2s[i].data());
        ps->Update();
        planeSources.push_back(ps);
    }

    // Debug: Print out each plane
    for (size_t i = 0; i < planeSources.size(); ++i) {
        double origin[3], point1[3], point2[3];
        planeSources[i]->GetOrigin(origin);
        planeSources[i]->GetPoint1(point1);
        planeSources[i]->GetPoint2(point2);
        qDebug() << QString("Plane %1 :").arg(i);
        qDebug() << "  Origin:" << origin[0] << "," << origin[1] << "," << origin[2];
        qDebug() << "  Point1:" << point1[0] << "," << point1[1] << "," << point1[2];
        qDebug() << "  Point2:" << point2[0] << "," << point2[1] << "," << point2[2];
    }

    return planeSources;
}


void GapBalProcessing::slotImagelessSTLpathFemur(QString a)
{
    SPDLOG_INFO("slotImagelessSTLpathFemur, {}" , a.toUtf8().constData());
    qDebug() <<"reset identity matrix gabbal invoked";
    m_MatrixTibiaEx.setIdentity();
    m_MatrixTibiaFlex.setIdentity();
    m_vtktibiaFlex->Identity();
    m_vtktibiaEx->Identity();
    m_vtkfemurEx->Identity();

    for (int i = 0; i < 14; ++i) {
        for (int j = 0; j < 3; ++j) {
            landmarks_Ex[i][j] = 0.0;
            landmarks_Flex[i][j] = 0.0;
        }
    }
    femurPoints3D.clear();
    tibiaPoints3D.clear();


    finalMatrix->Identity();
    finalMatrix1->Identity();
    finalMatrix2->Identity();


    femurAssembly_lineactorsExt->GetParts()->RemoveAllItems();
    tibiaAssembly_lineactorsExt->GetParts()->RemoveAllItems();
    femurAssembly_lineactorsFlex->GetParts()->RemoveAllItems();
    tibiaAssembly_lineactorsFlex->GetParts()->RemoveAllItems();
    femurAssembly_lineactorsExt2->GetParts()->RemoveAllItems();
    tibiaAssembly_lineactorsExt2->GetParts()->RemoveAllItems();
    m_regPtActorAssembly1->GetParts()->RemoveAllItems();
    m_regPtActorAssembly2->GetParts()->RemoveAllItems();
    m_regPtActorAssembly3->GetParts()->RemoveAllItems();



    if(renderer1->HasViewProp(m_femurPlaneActor1)){
        renderer1->RemoveActor(m_femurPlaneActor1);
        renderer1->RemoveActor(m_tibiaPlaneActor1);
        renderer2->RemoveActor(m_femurPlaneActor2);
        renderer2->RemoveActor(m_tibiaPlaneActor2);
        renderer3->RemoveActor(m_femurPlaneActor3);
        renderer3->RemoveActor(m_tibiaPlaneActor3);
    }



    NewRegesteration = true;

    m_tkaReaderFemur->SetFileName(""); // Optional: Reset filename
    m_tkaReaderFemur->Update();        // Flush previous data

    femur_imageless_stl = a;
    loadBones(femur_imageless_stl, 0);

}

void GapBalProcessing::slotImagelessSTLpathTibia(QString a)
{
    SPDLOG_INFO("slotImagelessSTLpathTibia, {}" , a.toUtf8().constData());
    m_MatrixTibiaEx.setIdentity();
    m_MatrixTibiaFlex.setIdentity();
    m_vtktibiaFlex->Identity();
    m_vtktibiaEx->Identity();
    m_vtkfemurEx->Identity();

    for (int i = 0; i < 14; ++i) {
        for (int j = 0; j < 3; ++j) {
            landmarks_Ex[i][j] = 0.0;
            landmarks_Flex[i][j] = 0.0;
        }
    }
    femurPoints3D.clear();
    tibiaPoints3D.clear();


    finalMatrix->Identity();
    finalMatrix1->Identity();
    finalMatrix2->Identity();


    femurAssembly_lineactorsExt->GetParts()->RemoveAllItems();
    tibiaAssembly_lineactorsExt->GetParts()->RemoveAllItems();
    femurAssembly_lineactorsFlex->GetParts()->RemoveAllItems();
    tibiaAssembly_lineactorsFlex->GetParts()->RemoveAllItems();
    femurAssembly_lineactorsExt2->GetParts()->RemoveAllItems();
    tibiaAssembly_lineactorsExt2->GetParts()->RemoveAllItems();
    m_regPtActorAssembly1->GetParts()->RemoveAllItems();
    m_regPtActorAssembly2->GetParts()->RemoveAllItems();
    m_regPtActorAssembly3->GetParts()->RemoveAllItems();


    if(renderer1->HasViewProp(m_femurPlaneActor1)){
        renderer1->RemoveActor(m_femurPlaneActor1);
        renderer1->RemoveActor(m_tibiaPlaneActor1);
        renderer2->RemoveActor(m_femurPlaneActor2);
        renderer2->RemoveActor(m_tibiaPlaneActor2);
        renderer3->RemoveActor(m_femurPlaneActor3);
        renderer3->RemoveActor(m_tibiaPlaneActor3);
    }


    NewRegesteration = true;

    m_tkaReaderTibia->SetFileName("");
    m_tkaReaderTibia->Update();

    tibia_imageless_stl = a;
    loadBones(tibia_imageless_stl, 1);

};


void GapBalProcessing::slotImageBasedSTLPath(QString fem, QString tib)
{
    SPDLOG_INFO("imagebased stl path- fem, tib, {} {}" , fem.toUtf8().constData(), tib.toUtf8().constData());
    qDebug()<<"imagebased path "<<fem<<" tiboa "<<tib;

    m_MatrixTibiaEx.setIdentity();
    m_MatrixTibiaFlex.setIdentity();
    m_vtktibiaFlex->Identity();
    m_vtktibiaEx->Identity();
    m_vtkfemurEx->Identity();

    m_tkaReaderFemur->SetFileName(""); // Optional: Reset filename
    m_tkaReaderFemur->Update();        // Flush previous data

    m_tkaReaderTibia->SetFileName("");
    m_tkaReaderTibia->Update();

    femur_imagebased_stl = fem;
    tibia_imagebased_stl = tib;

    if (m_qstratientselected == "Test")
    {
        qDebug()<<"Test phnatom";
        loadBones(femur_imagebased_stl, 0);
        loadBones(tibia_imagebased_stl, 1);
    }


}



void GapBalProcessing::loadBones(QString path, int id)
{
    SPDLOG_INFO("loadBones");
    qDebug()<<" loading .. "<<path;

    if(id == 0){


        m_tkaReaderFemur->SetFileName(path.toStdString().c_str());
        m_tkaReaderFemur->Update();

        if (m_qstratientselected =="Test")
        {
            qDebug()<<"test loadbone";
            m_femBoneMapper1->SetInputData(m_tkaReaderFemur->GetOutput());
            m_femBoneMapper2->SetInputData(m_tkaReaderFemur->GetOutput());
            m_femBoneMapper3->SetInputData(m_tkaReaderFemur->GetOutput());
        }
        else  if (m_qstratientselected =="Patient" || m_qstratientselected =="Phantom")
        {
            qDebug()<<"test  stitch";
            /*****************Femur Clipping the hip nd ankle for display ***************/

            //        m_femActor1->GetProperty()->SetOpacity(0.7);
            //        m_femActor2->GetProperty()->SetOpacity(0.7);
            //        m_femActor3->GetProperty()->SetOpacity(0.7);

            //            // Create the lower clipping plane (e.g., z=0)
            //            vtkSmartPointer<vtkPlane> lowerPlaneFemur = vtkSmartPointer<vtkPlane>::New();
            //            //   lowerPlaneFemur->SetOrigin(0, 0, 450);  // The origin of the plane (can modify as needed)
            //            lowerPlaneFemur->SetOrigin(0, 0, femsliceno);  // The origin of the plane (can modify as needed)
            //            lowerPlaneFemur->SetNormal(0, 0, 1);  // Normal pointing upwards

            //            // Create the upper clipping plane (e.g., z=10)
            //            vtkSmartPointer<vtkPlane> upperPlaneFemur = vtkSmartPointer<vtkPlane>::New();
            //            // upperPlaneFemur->SetOrigin(0, 0, 300);  // Modify z-value as needed
            //            upperPlaneFemur->SetOrigin(0, 0, femurhipno);  // Modify z-value as needed
            //            upperPlaneFemur->SetNormal(0, 0, 1);  // Normal pointing downwards

            //            // Apply the first clipping plane (lower part)
            //            vtkSmartPointer<vtkClipPolyData> clipperLowFem = vtkSmartPointer<vtkClipPolyData>::New();
            //            clipperLowFem->SetInputConnection(m_tkaReaderFemur->GetOutputPort());
            //            clipperLowFem->SetClipFunction(lowerPlaneFemur);
            //            clipperLowFem->InsideOutOn();
            //            clipperLowFem->Update();

            //            // Apply the second clipping plane (upper part)
            //            vtkSmartPointer<vtkClipPolyData> clipperUpFemur = vtkSmartPointer<vtkClipPolyData>::New();
            //            clipperUpFemur->SetInputConnection(clipperLowFem->GetOutputPort());
            //            clipperUpFemur->SetClipFunction(upperPlaneFemur);
            //            clipperUpFemur->Update();

            m_femBoneMapper1->SetInputData(m_tkaReaderFemur->GetOutput());
            m_femBoneMapper2->SetInputData(m_tkaReaderFemur->GetOutput());
            m_femBoneMapper3->SetInputData(m_tkaReaderFemur->GetOutput());

        }
        else
        {
            qDebug()<<"test loadbone imageless";
            m_femBoneMapper1->SetInputData(m_tkaReaderFemur->GetOutput());
            m_femBoneMapper2->SetInputData(m_tkaReaderFemur->GetOutput());
            m_femBoneMapper3->SetInputData(m_tkaReaderFemur->GetOutput());
        }
        //        m_femActor1->GetProperty()->SetOpacity(0.7);
        //        m_femActor2->GetProperty()->SetOpacity(0.7);
        //        m_femActor3->GetProperty()->SetOpacity(0.7);
        m_femActor1->SetMapper(m_femBoneMapper1);
        m_femActor2->SetMapper(m_femBoneMapper2);
        m_femActor3->SetMapper(m_femBoneMapper3);

        renderer1->AddActor(m_femActor1);
        renderer2->AddActor(m_femActor2);
        renderer3->AddActor(m_femActor3);

    }
    else {


        qDebug()<<" loading .. id=1"<<path;;
        m_tkaReaderTibia->SetFileName(path.toStdString().c_str());
        m_tkaReaderTibia->Update();
        qDebug()<<" loading .. "<<m_tkaReaderTibia->GetOutput()->GetNumberOfPoints();

        if (m_qstratientselected =="Test")
        {
            m_tibBoneMapper1->SetInputData(m_tkaReaderTibia->GetOutput());
            m_tibBoneMapper2->SetInputData(m_tkaReaderTibia->GetOutput());
            m_tibBoneMapper3->SetInputData(m_tkaReaderTibia->GetOutput());
        }
        else if (m_qstratientselected =="Patient" || m_qstratientselected =="Phantom")
        {


            //            /*****************Tibia Clipping the hip nd ankle for display ***************/

            //            // Create the lower clipping plane (e.g., z=0)
            //            vtkSmartPointer<vtkPlane> lowerPlaneTibia = vtkSmartPointer<vtkPlane>::New();
            //            lowerPlaneTibia->SetOrigin(0, 0, tibsliceno);  // The origin of the plane (can modify as needed)
            //            //  lowerPlaneTibia->SetOrigin(0, 0, 450);  // The origin of the plane (can modify as needed)
            //            lowerPlaneTibia->SetNormal(0, 0, 1);  // Normal pointing upwards

            //            // Create the upper clipping plane (e.g., z=10)
            //            vtkSmartPointer<vtkPlane> upperPlaneTibia = vtkSmartPointer<vtkPlane>::New();
            //            //    upperPlaneTibia->SetOrigin(0, 0, 525);  // Modify z-value as needed
            //            upperPlaneTibia->SetOrigin(0, 0, tibankleno);  // Modify z-value as needed
            //            upperPlaneTibia->SetNormal(0, 0, 1);  // Normal pointing downwards

            //            // Apply the first clipping plane (lower part)
            //            vtkSmartPointer<vtkClipPolyData> clipperLowTib = vtkSmartPointer<vtkClipPolyData>::New();
            //            clipperLowTib->SetInputConnection(m_tkaReaderTibia->GetOutputPort());
            //            clipperLowTib->SetClipFunction(lowerPlaneTibia);
            //            // clipperLowTib->InsideOutOn();
            //            clipperLowTib->Update();

            //            // Apply the second clipping plane (upper part)
            //            vtkSmartPointer<vtkClipPolyData> clipperUpTib = vtkSmartPointer<vtkClipPolyData>::New();
            //            clipperUpTib->SetInputConnection(clipperLowTib->GetOutputPort());
            //            clipperUpTib->SetClipFunction(upperPlaneTibia);
            //            clipperUpTib->InsideOutOn();
            //            clipperUpTib->Update();

            m_tibBoneMapper1->SetInputData(m_tkaReaderTibia->GetOutput());
            m_tibBoneMapper2->SetInputData(m_tkaReaderTibia->GetOutput());
            m_tibBoneMapper3->SetInputData(m_tkaReaderTibia->GetOutput());

        }
        else
        {
            qDebug()<<"test loadbone imageless";
            m_tibBoneMapper1->SetInputData(m_tkaReaderTibia->GetOutput());
            m_tibBoneMapper2->SetInputData(m_tkaReaderTibia->GetOutput());
            m_tibBoneMapper3->SetInputData(m_tkaReaderTibia->GetOutput());
        }

        //        m_tibActor1->GetProperty()->SetOpacity(0.7);
        //        m_tibActor2->GetProperty()->SetOpacity(0.7);
        //        m_tibActor3->GetProperty()->SetOpacity(0.7);
        m_tibActor1->SetMapper(m_tibBoneMapper1);
        m_tibActor2->SetMapper(m_tibBoneMapper2);
        m_tibActor3->SetMapper(m_tibBoneMapper3);

        renderer1->AddActor(m_tibActor1);
        renderer2->AddActor(m_tibActor2);
        renderer3->AddActor(m_tibActor3);
    }



    renderer1->GetRenderWindow()->Render();
    renderer2->GetRenderWindow()->Render();
    renderer3->GetRenderWindow()->Render();

}

void GapBalProcessing::slotGapBalModeSelection(int index)
{
    SPDLOG_INFO("slotGapBalModeSelection, {}", index);
    qDebug()<<"slotGapBalModeSelection in gapbalproc"<<index;

    if (m_tkaReaderFemur->GetOutput()->GetNumberOfPoints() != 0 && m_tkaReaderTibia->GetOutput()->GetNumberOfPoints() !=0 )
    {
        qDebug()<<"slotGapBalModeSelection in gapbalproc got"<<index;
        m_iselectedMode = index;


        m_MatrixTibiaEx = tibiaEx * trasnformationmatrix_point_tibia.inverse();
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m_vtktibiaEx->SetElement(i, j, m_MatrixTibiaEx(i, j));
            }
        }

        m_MatrixTibiaFlex = tibiaFlex * trasnformationmatrix_point_tibia.inverse();
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m_vtktibiaFlex->SetElement(i, j, m_MatrixTibiaFlex(i, j));
            }
        }

        // femur
        for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j)
            m_vtkfemurEx->SetElement(i, j, trasnformationmatrix_point_femur.inverse()(i, j));

        m_femActor1->SetUserMatrix(m_vtkfemurEx);
        m_femActor2->SetUserMatrix(m_vtkfemurEx);
        m_femActor3->SetUserMatrix(m_vtkfemurEx);

        m_tibActor1->SetUserMatrix(m_vtktibiaEx);
        m_tibActor2->SetUserMatrix(m_vtktibiaFlex);
        m_tibActor3->SetUserMatrix(m_vtktibiaEx);


        m_surfaceGlyphActorF1->SetUserMatrix(m_vtkfemurEx);
        m_surfaceGlyphActorF2->SetUserMatrix(m_vtkfemurEx);
        m_surfaceGlyphActorF3->SetUserMatrix(m_vtkfemurEx);

        m_surfaceGlyphActorT1->SetUserMatrix(m_vtktibiaEx);
        m_surfaceGlyphActorT2->SetUserMatrix(m_vtktibiaFlex);
        m_surfaceGlyphActorT3->SetUserMatrix(m_vtktibiaEx);

        renderer1->GetRenderWindow()->Render();
        renderer2->GetRenderWindow()->Render();
        renderer3->GetRenderWindow()->Render();

        auto tf = vtkSmartPointer<vtkTransform>::New();
        tf->SetMatrix(m_vtkfemurEx);
        tf->Update();

        // clipping femur head

        vtkSmartPointer<vtkTransformPolyDataFilter> femfull = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        femfull->SetTransform(tf); //femTransPolydata
        femfull->SetInputData(m_tkaReaderFemur->GetOutput());
        femfull->Update();

        //------------------ draw bb for bone -----------------//
        double bounds[6];
        femfull->GetOutput()->GetBounds(bounds);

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
        vtkSmartPointer<vtkClipPolyData> femurheadClipper = vtkSmartPointer<vtkClipPolyData>::New();
        femurheadClipper->SetInputData(femfull->GetOutput());
        femurheadClipper->SetClipFunction(box);
        femurheadClipper->InsideOutOn();  // Keep the inside (i.e., inside the box)
        femurheadClipper->Update();

        femheadPolydata = femurheadClipper->GetOutput();

        femurRemainingClipper->SetInputData(femfull->GetOutput());
        femurRemainingClipper->SetClipFunction(box);
        femurRemainingClipper->InsideOutOff();  // Keep the inside (i.e., inside the box)
        femurRemainingClipper->Update();
        // done


        auto tf_tib1 = vtkSmartPointer<vtkTransform>::New();
        tf_tib1->SetMatrix(m_vtktibiaEx);
        tf_tib1->Update();

        tibTransPolydata->SetTransform(tf_tib1);
        tibTransPolydata->SetInputData(m_tkaReaderTibia->GetOutput());
        tibTransPolydata->Update();

        auto tf_tib2 = vtkSmartPointer<vtkTransform>::New();
        tf_tib2->SetMatrix(m_vtktibiaFlex);
        tf_tib2->Update();

        tibTransPolydata2->SetTransform(tf_tib2);
        tibTransPolydata2->SetInputData(m_tkaReaderTibia->GetOutput());
        tibTransPolydata2->Update();
    }
}



//this function is run when you click gap balancing
void GapBalProcessing::ReadingAnnotationsAndInitializing(QString xmlname)
{
    SPDLOG_INFO("ReadingAnnotationsAndInitializing, {}", xmlname.toUtf8().constData());
    qDebug()<<" ReadingAnnotationsAndInitializing "<<varus_deg<<medial_laxity;

    varus_deg = std::round(varus_deg * 100.0) / 100.0;
    varus_deg_tibia = std::round(varus_deg_tibia * 100.0) / 100.0;
    medial_laxity = std::round(medial_laxity * 100.0) / 100.0;
    lateral_laxity = std::round(lateral_laxity * 100.0) / 100.0;
    medial_laxity_flex = std::round(medial_laxity_flex * 100.0) / 100.0;
    lateral_laxity_flex = std::round(lateral_laxity_flex * 100.0) / 100.0;

    femurPoints3D = convertFemurWorldToPoint3D(m_worldlandmarkPointsFemurSpace);
    tibiaPoints3D = convertFemurWorldToPoint3D(m_worldlandmarkPointsTibiaSpace);

    m_objKinematics->femurPoints3D_imp = femurPoints3D;
    m_objKinematics->tibiaPoints3D_imp = tibiaPoints3D;

    applyTransformationToPoints(femurPoints3D , dummy ,tibiaPoints3D , tibiaEx, 0);
    applyTransformationToPoints(femurPoints3D , dummy ,tibiaPoints3D , tibiaFlex, 1);



    qDebug() << "bool value before  " <<m_bool_changed;
    if(m_bool_changed == true){
        qDebug() << "calculating internal external again";
        CalculateExternalInternalRotation(landmarks_Ex);
    }
    qDebug() << "bool value before  " <<m_bool_changed;


    //    actor_3dtka[i] =vtkSmartPointer<vtkActor>::New();
    //    actor_3dtka[i]->SetProperty(BoneProperty);//added on 19-9-24
    //    mapper_3dtka[i] =vtkSmartPointer<vtkPolyDataMapper>::New();



    Render1CameraView();
    Render2CameraView();
    Render3CameraView();


    emit set_text_gapinterface(varus_deg, varus_deg_tibia , medial_laxity, lateral_laxity, medial_laxity_flex, lateral_laxity_flex , signedEpicondylarAngle , signedPlateauAngle ,femur_varusvalgus_Type , tibia_varusvalgus_Type , epicondylarInterpretation, plateauInterpretation);

}

void GapBalProcessing::showImplant(bool st)
{
    SPDLOG_INFO("showImplant");
    qDebug()<<" show implant "<<st;

    m_femurPlaneActor1->SetVisibility(st);
    m_tibiaPlaneActor1->SetVisibility(st);
    m_femurPlaneActor2->SetVisibility(st);
    m_tibiaPlaneActor2->SetVisibility(st);
    m_femurPlaneActor3->SetVisibility(st);
    m_tibiaPlaneActor3->SetVisibility(st);
    plane_show = st;  // Keep tracking latest sta
    renderer1->GetRenderWindow()->Render();
    renderer2->GetRenderWindow()->Render();
    renderer3->GetRenderWindow()->Render();
}

void GapBalProcessing::showAxis(bool status)
{
    SPDLOG_INFO("showAxis");
    qDebug() << "Current status : " << status;

    if(status == true){
        SPDLOG_INFO("showAxis true");

        femurAssembly_lineactorsExt->SetVisibility(true);
        tibiaAssembly_lineactorsExt->SetVisibility(true);

        femurAssembly_lineactorsExt2->SetVisibility(true);
        tibiaAssembly_lineactorsExt2->SetVisibility(true);

        femurAssembly_lineactorsFlex->SetVisibility(true);
        tibiaAssembly_lineactorsFlex->SetVisibility(true);

//        m_femActor1->GetProperty()->SetOpacity(0.7);
//        m_femActor2->GetProperty()->SetOpacity(0.7);
//        m_femActor3->GetProperty()->SetOpacity(0.7);

//        m_tibActor1->GetProperty()->SetOpacity(0.7);
//        m_tibActor2->GetProperty()->SetOpacity(0.7);
//        m_tibActor3->GetProperty()->SetOpacity(0.7);

        axis_show = status;

    }else{
        SPDLOG_INFO("showAxis false");
        qDebug() << "The status is false";

        femurAssembly_lineactorsExt->SetVisibility(false);
        tibiaAssembly_lineactorsExt->SetVisibility(false);

        femurAssembly_lineactorsExt2->SetVisibility(false);
        tibiaAssembly_lineactorsExt2->SetVisibility(false);

        femurAssembly_lineactorsFlex->SetVisibility(false);
        tibiaAssembly_lineactorsFlex->SetVisibility(false);

//        m_femActor1->GetProperty()->SetOpacity(1);
//        m_femActor2->GetProperty()->SetOpacity(1);
//        m_femActor3->GetProperty()->SetOpacity(1);

//        m_tibActor1->GetProperty()->SetOpacity(1);
//        m_tibActor2->GetProperty()->SetOpacity(1);
//        m_tibActor3->GetProperty()->SetOpacity(1);

    }

    renderer1->GetRenderWindow()->Render();
    renderer3->GetRenderWindow()->Render();
    renderer2->GetRenderWindow()->Render();

}
void GapBalProcessing::showCut(bool st)
{
    SPDLOG_INFO("showCut");
    qDebug()<<" show cut "<<st;

    //aamir updated

    cut_status = st;
    if(st == true){
        SPDLOG_INFO("showCut true");

        qDebug() << "Only femur cut actors are present";

        renderer1->AddActor(femur_cutactor1);
        renderer2->AddActor(femur_cutactor2);
        renderer3->AddActor(femur_cutactor3);

        renderer1->AddActor(tibia_cutactor1);
        renderer2->AddActor(tibia_cutactor2);
        renderer3->AddActor(tibia_cutactor3);


        m_femActor1->SetVisibility(false);
        m_femActor2->SetVisibility(false);
        m_femActor3->SetVisibility(false);

        m_tibActor1->SetVisibility(false);
        m_tibActor2->SetVisibility(false);
        m_tibActor3->SetVisibility(false);

        m_surfaceGlyphActorF1->SetVisibility(false);
        m_surfaceGlyphActorF2->SetVisibility(false);
        m_surfaceGlyphActorF3->SetVisibility(false);

        m_surfaceGlyphActorT1->SetVisibility(false);
        m_surfaceGlyphActorT2->SetVisibility(false);
        m_surfaceGlyphActorT3->SetVisibility(false);

    }else{

        SPDLOG_INFO("showCut false");

        renderer1->RemoveActor(femur_cutactor1);
        renderer2->RemoveActor(femur_cutactor2);
        renderer3->RemoveActor(femur_cutactor3);

        renderer1->RemoveActor(tibia_cutactor1);
        renderer2->RemoveActor(tibia_cutactor2);
        renderer3->RemoveActor(tibia_cutactor3);

        m_femActor1->SetVisibility(true);
        m_femActor2->SetVisibility(true);
        m_femActor3->SetVisibility(true);

        m_tibActor1->SetVisibility(true);
        m_tibActor2->SetVisibility(true);
        m_tibActor3->SetVisibility(true);

        m_surfaceGlyphActorF1->SetVisibility(true);
        m_surfaceGlyphActorF2->SetVisibility(true);
        m_surfaceGlyphActorF3->SetVisibility(true);

        m_surfaceGlyphActorT1->SetVisibility(true);
        m_surfaceGlyphActorT2->SetVisibility(true);
        m_surfaceGlyphActorT3->SetVisibility(true);


    }

    renderer1->GetRenderWindow()->Render();
    renderer2->GetRenderWindow()->Render();
    renderer3->GetRenderWindow()->Render();

}

void GapBalProcessing::showPoint(bool st)
{
    SPDLOG_INFO("showPoint");
    m_regPtActorAssembly1->SetVisibility(st);
    m_regPtActorAssembly2->SetVisibility(st);
    point_show = st;
    renderer1->GetRenderWindow()->Render();
    renderer2->GetRenderWindow()->Render();
    renderer3->GetRenderWindow()->Render();

}

vtkSmartPointer<vtkPlaneSource>GapBalProcessing:: CreatePlaneSourceFromPolyData(vtkSmartPointer<vtkPolyData> polyData)
{
    SPDLOG_INFO("CreatePlaneSourceFromPolyData");
    if (!polyData || polyData->GetNumberOfPoints() < 3) {
        SPDLOG_INFO("CreatePlaneSourceFromPolyData: Invalid polyData: not enough points to define a plane");
        qWarning() << "Invalid polyData: not enough points to define a plane";
        return nullptr;
    }

    // Extract first 3 points
    double origin[3], point1[3], point2[3];
    polyData->GetPoint(0, origin);
    polyData->GetPoint(1, point1);
    polyData->GetPoint(2, point2);

    auto planeSource = vtkSmartPointer<vtkPlaneSource>::New();
    planeSource->SetOrigin(origin);
    planeSource->SetPoint1(point1);
    planeSource->SetPoint2(point2);
    planeSource->Update();

    return planeSource;
}

void GapBalProcessing::calculateResDepthFem(vtkPolyData *pos, vtkPolyData *dis, bool isFlex)
{
    SPDLOG_INFO("calculateResDepthFem");
    qDebug()<<" res depth fem ";

    auto posPlaneSource = CreatePlaneSourceFromPolyData(pos);
    auto disPlaneSource = CreatePlaneSourceFromPolyData(dis);

    m_objKinematics->findResectionDepth_Femur(posPlaneSource, disPlaneSource, landmarks_Ex , mode);

    //storing latest depts in their labels

    medialPosteriorResectionDepth = m_objKinematics->Femur_medialPosteriorResectionDepth.toDouble();
    lateralPosteriorResectionDepth = m_objKinematics->Femur_lateralPosteriorResectionDepth.toDouble();
    medialDistalResectionDepth = m_objKinematics->Femur_medialDistalResectionDepth.toDouble();
    lateralDistalResectionDepth = m_objKinematics->Femur_lateralDistalResectionDepth.toDouble();



    qDebug() << "Saved after plane moevement";
    qDebug() << "Medial Posterior Depth: " << medialPosteriorResectionDepth;
    qDebug() << "Lateral Posterior Depth: " << lateralPosteriorResectionDepth;
    qDebug() << "Medial Distal Depth: " << medialDistalResectionDepth;
    qDebug() << "Lateral Distal Depth: " << lateralDistalResectionDepth;

    //added by athiyaman - 18/07/25
    emit signalFemResDepVal(medialPosteriorResectionDepth, lateralPosteriorResectionDepth,medialDistalResectionDepth, lateralDistalResectionDepth);

}

void GapBalProcessing::calculateResDepthTib(vtkPolyData *prox, bool isFlex)
{
    SPDLOG_INFO("calculateResDepthTib");
    qDebug()<<" res depth tib ";

    auto proxPlaneSource = CreatePlaneSourceFromPolyData(prox);

    if(isFlex){
        m_objKinematics->findResectionDepthTibia(proxPlaneSource, landmarks_Flex);

        medialProximalResectionDepth_flex = m_objKinematics->Tibia_medialProximalResectionDepth.toDouble();
        lateralProximalResectionDepth_flex = m_objKinematics->Tibia_lateralProximalResectionDepth.toDouble();

    }
    else {
        m_objKinematics->findResectionDepthTibia(proxPlaneSource, landmarks_Ex);

        medialProximalResectionDepth =  m_objKinematics->Tibia_medialProximalResectionDepth.toDouble();
        lateralProximalResectionDepth = m_objKinematics->Tibia_lateralProximalResectionDepth.toDouble();

        //added by athiyaman - 18/07/25
        emit signalTibResDepVal(medialProximalResectionDepth, lateralProximalResectionDepth);

        qDebug() << "Saved tibia resection after plane moevement";
        qDebug() << "Medial tibia Depth: " << medialProximalResectionDepth;
        qDebug() << "Lateral tibia Depth: " << lateralProximalResectionDepth;

    }
}


void GapBalProcessing::findPlaneOriginsInit()
{
    SPDLOG_INFO("findPlaneOriginsInit");
    if (m_femurPlanes1.distal->GetNumberOfPoints() >= 3)
    {
        m_femurPlanes1.distal->GetPoint(0, dist_origin);
        m_femurPlanes1.distal->GetPoint(1, dist_point1);
        m_femurPlanes1.distal->GetPoint(2, dist_point2);
    }

    if (m_femurPlanes1.posterior->GetNumberOfPoints() >= 3)
    {
        m_femurPlanes1.posterior->GetPoint(0, post_origin);
        m_femurPlanes1.posterior->GetPoint(1, post_point1);
        m_femurPlanes1.posterior->GetPoint(2, post_point2);
    }

    if (m_femurPlanes1.anterior->GetNumberOfPoints() >= 3)
    {
        m_femurPlanes1.anterior->GetPoint(0, ant_origin);
        m_femurPlanes1.anterior->GetPoint(1, ant_point1);
        m_femurPlanes1.anterior->GetPoint(2, ant_point2);
    }

    if (m_femurPlanes1.anteriorChamfer->GetNumberOfPoints() >= 3)
    {
        m_femurPlanes1.anteriorChamfer->GetPoint(0, antC_origin);
        m_femurPlanes1.anteriorChamfer->GetPoint(1, antC_point1);
        m_femurPlanes1.anteriorChamfer->GetPoint(2, antC_point2);
    }

    if (m_femurPlanes1.posteriorChamfer->GetNumberOfPoints() >= 3)
    {
        m_femurPlanes1.posteriorChamfer->GetPoint(0, postC_origin);
        m_femurPlanes1.posteriorChamfer->GetPoint(1, postC_point1);
        m_femurPlanes1.posteriorChamfer->GetPoint(2, postC_point2);
    }

    if (m_tibiaPlane1->GetNumberOfPoints() >= 3)
    {
        m_tibiaPlane1->GetPoint(0, tib_origin);
        m_tibiaPlane1->GetPoint(1, tib_point1);
        m_tibiaPlane1->GetPoint(2, tib_point2);
    }

}


void GapBalProcessing::drawPlanningPlanes()
{
    SPDLOG_INFO("drawPlanningPlanes");
    qDebug()<<" GapBalProcessing::drawPlanningPlanes ";

    if(renderer1->HasViewProp(m_femurPlaneActor1)){
        renderer1->RemoveActor(m_femurPlaneActor1);
        renderer1->RemoveActor(m_tibiaPlaneActor1);
        renderer2->RemoveActor(m_femurPlaneActor2);
        renderer2->RemoveActor(m_tibiaPlaneActor2);
        renderer3->RemoveActor(m_femurPlaneActor3);
        renderer3->RemoveActor(m_tibiaPlaneActor3);
    }

    m_MatrixTibiaEx = tibiaEx * trasnformationmatrix_point_tibia.inverse();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            m_vtktibiaEx->SetElement(i, j, m_MatrixTibiaEx(i, j));
        }
    }

    m_MatrixTibiaFlex = tibiaFlex * trasnformationmatrix_point_tibia.inverse();
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            m_vtktibiaFlex->SetElement(i, j, m_MatrixTibiaFlex(i, j));
        }
    }

    // femur
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j)
        m_vtkfemurEx->SetElement(i, j, trasnformationmatrix_point_femur.inverse()(i, j));

    m_femurPlanes1 = m_objImplantplanesloader->LoadFemurPlanningPlanes(m_vtkfemurEx);

    calculateResDepthFem(m_femurPlanes1.posterior, m_femurPlanes1.distal, false);

    m_femurPlaneActor1 = m_objImplantplanesloader->CreateFemurPlanesActor(m_femurPlanes1);

    m_tibiaPlane1 = m_objImplantplanesloader->LoadTibiaPlanningPlanes(m_vtktibiaEx);

    calculateResDepthTib(m_tibiaPlane1, false);

    mapper1t->SetInputData(m_tibiaPlane1);
    m_tibiaPlaneActor1->GetProperty()->SetColor(1,0,0);
    m_tibiaPlaneActor1->SetMapper(mapper1t);

    // window 2
    m_femurPlanes2 = m_objImplantplanesloader->LoadFemurPlanningPlanes(m_vtkfemurEx); // struct containing all transformed planes

    m_femurPlaneActor2 = m_objImplantplanesloader->CreateFemurPlanesActor(m_femurPlanes2);

    m_tibiaPlane2 = m_objImplantplanesloader->LoadTibiaPlanningPlanes(m_vtktibiaFlex);

    //        calculateResDepthTib(m_tibiaPlane2, true);

    mapper2t->SetInputData(m_tibiaPlane2);
    m_tibiaPlaneActor2->GetProperty()->SetColor(1,0,0);
    m_tibiaPlaneActor2->SetMapper(mapper2t);

    // window 3
    m_femurPlanes3 = m_objImplantplanesloader->LoadFemurPlanningPlanes(m_vtkfemurEx); // struct containing all transformed planes

    m_femurPlaneActor3 = m_objImplantplanesloader->CreateFemurPlanesActor(m_femurPlanes3);

    m_tibiaPlane3 = m_objImplantplanesloader->LoadTibiaPlanningPlanes(m_vtktibiaEx);

    mapper3t->SetInputData(m_tibiaPlane3);
    m_tibiaPlaneActor3->GetProperty()->SetColor(1,0,0);
    m_tibiaPlaneActor3->SetMapper(mapper3t);

    findPlaneOriginsInit();

    m_femurPlaneActor1->SetVisibility(false);
    m_tibiaPlaneActor1->SetVisibility(false);
    m_femurPlaneActor2->SetVisibility(false);
    m_tibiaPlaneActor2->SetVisibility(false);
    m_femurPlaneActor3->SetVisibility(false);
    m_tibiaPlaneActor3->SetVisibility(false);

    if(!renderer1->HasViewProp(m_femurPlaneActor1)){
        renderer1->AddActor(m_femurPlaneActor1);
        renderer1->AddActor(m_tibiaPlaneActor1);
        renderer2->AddActor(m_femurPlaneActor2);
        renderer2->AddActor(m_tibiaPlaneActor2);
        renderer3->AddActor(m_femurPlaneActor3);
        renderer3->AddActor(m_tibiaPlaneActor3);
    }
}



void GapBalProcessing::ImplantcreationAndLoading()
{

    SPDLOG_INFO("ImplantcreationAndLoading");
    qDebug()<<" default planes created  ImplantcreationAndLoading";
    m_objImplantplanesloader->m_bisplanningplanes = true;

    if(renderer1->HasViewProp(m_femurPlaneActor1)){
        renderer1->RemoveActor(m_femurPlaneActor1);
        renderer1->RemoveActor(m_tibiaPlaneActor1);
        renderer2->RemoveActor(m_femurPlaneActor2);
        renderer2->RemoveActor(m_tibiaPlaneActor2);
        renderer3->RemoveActor(m_femurPlaneActor3);
        renderer3->RemoveActor(m_tibiaPlaneActor3);
    }



    qDebug() << "---- landmarks_Ex ----";
    for (int i = 0; i < 14; ++i) {
        qDebug() << QString("landmarks_Ex[%1]: %2, %3, %4")
                    .arg(i)
                    .arg(landmarks_Ex[i][0])
                .arg(landmarks_Ex[i][1])
                .arg(landmarks_Ex[i][2]);
    }




    // window 1
    m_femurPlanes1 = m_objImplantplanesloader->LoadFemurPlanes(landmarks_Ex[0], landmarks_Ex[1], landmarks_Ex[4], landmarks_Ex[5],
            m_vtkfemurEx, m_femurPlanes1_initMatrix); // struct containing all transformed planes

    //    calculateResDepthFem(m_femurPlanes1.posterior, m_femurPlanes1.distal, false);

    m_femurPlaneActor1 = m_objImplantplanesloader->CreateFemurPlanesActor(m_femurPlanes1);

    m_tibiaPlane1 = m_objImplantplanesloader->LoadTibiaPlanes(landmarks_Ex[8], landmarks_Ex[9],landmarks_Ex[10],
            landmarks_Ex[11], landmarks_Ex[12], m_vtktibiaEx, m_tibiaPlane1_initMatrix);

    //    calculateResDepthTib(m_tibiaPlane1, false);

    mapper1t->SetInputData(m_tibiaPlane1);
    m_tibiaPlaneActor1->GetProperty()->SetColor(1,0,0);vtkNew<vtkLinearExtrusionFilter> extruder;
    extruder->SetInputData(m_tibiaPlane1);
    extruder->SetExtrusionTypeToNormalExtrusion();
    extruder->SetVector(0.0, 0.0, 1.0);       // Adjust direction as needed
    extruder->SetScaleFactor(1.0);            // Thickness in mm
    extruder->CappingOn();                    // Optional: adds caps
    extruder->Update();

    // Use the extruded result, not the original
    mapper1t->SetInputConnection(extruder->GetOutputPort());
    m_tibiaPlaneActor1->SetMapper(mapper1t);
    m_tibiaPlaneActor1->GetProperty()->SetColor(1, 0, 0);
    m_tibiaPlaneActor1->GetProperty()->SetOpacity(1.0);
    m_tibiaPlaneActor1->GetProperty()->SetRepresentationToSurface();

    // window 2
    m_femurPlanes2 = m_objImplantplanesloader->LoadFemurPlanes(landmarks_Flex[0], landmarks_Flex[1], landmarks_Flex[4],
            landmarks_Flex[5], m_vtkfemurEx, m_femurPlanes2_initMatrix); // struct containing all transformed planes

    m_femurPlaneActor2 = m_objImplantplanesloader->CreateFemurPlanesActor(m_femurPlanes2);


    m_tibiaPlane2 = m_objImplantplanesloader->LoadTibiaPlanes(landmarks_Flex[8], landmarks_Flex[9],landmarks_Flex[10],
            landmarks_Flex[11], landmarks_Flex[12], m_vtktibiaFlex, m_tibiaPlane2_initMatrix);

    //    calculateResDepthTib(m_tibiaPlane2, true);

    //   mapper2t->SetInputData(m_tibiaPlane2);
    //   m_tibiaPlaneActor2->GetProperty()->SetColor(1,0,0);
    //  m_tibiaPlaneActor2->SetMapper(mapper2t);
    vtkNew<vtkLinearExtrusionFilter> extruder1;
    extruder1->SetInputData(m_tibiaPlane2);
    extruder1->SetExtrusionTypeToNormalExtrusion();
    extruder1->SetVector(0.0, 0.0, 1.0);       // Adjust direction as needed
    extruder1->SetScaleFactor(1.0);            // Thickness in mm
    extruder1->CappingOn();                    // Optional: adds caps
    extruder1->Update();

    // Use the extruded result, not the original
    mapper2t->SetInputConnection(extruder1->GetOutputPort());
    m_tibiaPlaneActor2->SetMapper(mapper2t);
    m_tibiaPlaneActor2->GetProperty()->SetColor(1, 0, 0);
    m_tibiaPlaneActor2->GetProperty()->SetOpacity(1.0);
    m_tibiaPlaneActor2->GetProperty()->SetRepresentationToSurface();



    // window 3
    m_femurPlanes3 = m_objImplantplanesloader->LoadFemurPlanes(landmarks_Ex[0], landmarks_Ex[1], landmarks_Ex[4], landmarks_Ex[5],
            m_vtkfemurEx, m_femurPlanes3_initMatrix); // struct containing all transformed planes

    m_femurPlaneActor3 = m_objImplantplanesloader->CreateFemurPlanesActor(m_femurPlanes3);

    m_tibiaPlane3 = m_objImplantplanesloader->LoadTibiaPlanes(landmarks_Ex[8], landmarks_Ex[9],landmarks_Ex[10],
            landmarks_Ex[11], landmarks_Ex[12], m_vtktibiaEx, m_tibiaPlane3_initMatrix);

    // mapper3t->SetInputData(m_tibiaPlane3);
    //m_tibiaPlaneActor3->GetProperty()->SetColor(1,0,0);
    // m_tibiaPlaneActor3->SetMapper(mapper3t);
    vtkNew<vtkLinearExtrusionFilter> extruder2;
    extruder2->SetInputData(m_tibiaPlane3);
    extruder2->SetExtrusionTypeToNormalExtrusion();
    extruder2->SetVector(0.0, 0.0, 1.0);       // Adjust direction as needed
    extruder2->SetScaleFactor(1.0);            // Thickness in mm
    extruder2->CappingOn();                    // Optional: adds caps
    extruder2->Update();

    // Use the extruded result, not the original
    mapper3t->SetInputConnection(extruder2->GetOutputPort());
    m_tibiaPlaneActor3->SetMapper(mapper3t);
    m_tibiaPlaneActor3->GetProperty()->SetColor(1, 0, 0);
    m_tibiaPlaneActor3->GetProperty()->SetOpacity(1.0);
    m_tibiaPlaneActor3->GetProperty()->SetRepresentationToSurface();

    findPlaneOriginsInit();

    m_femurPlaneActor1->SetVisibility(false);
    m_tibiaPlaneActor1->SetVisibility(false);
    m_femurPlaneActor2->SetVisibility(false);
    m_tibiaPlaneActor2->SetVisibility(false);
    m_femurPlaneActor3->SetVisibility(false);
    m_tibiaPlaneActor3->SetVisibility(false);

    if(!renderer1->HasViewProp(m_femurPlaneActor1)){
        renderer1->AddActor(m_femurPlaneActor1);
        renderer1->AddActor(m_tibiaPlaneActor1);
        renderer2->AddActor(m_femurPlaneActor2);
        renderer2->AddActor(m_tibiaPlaneActor2);
        renderer3->AddActor(m_femurPlaneActor3);
        renderer3->AddActor(m_tibiaPlaneActor3);
    }

}


vtkSmartPointer<vtkPlane> GapBalProcessing::CreatePlaneFromPolyData(vtkSmartPointer<vtkPolyData> planePolyData)
{
    SPDLOG_INFO("CreatePlaneFromPolyData");
    // Get the first 3 points to define the plane
    if (planePolyData->GetNumberOfPoints() < 3) {
        SPDLOG_WARN("CreatePlaneFromPolyData: Not enough points to define a plane");
        qWarning() << "Not enough points to define a plane!";
        return nullptr;
    }

    double p0[3], p1[3], p2[3];
    planePolyData->GetPoint(0, p0);  // Origin
    planePolyData->GetPoint(1, p1);  // Point1
    planePolyData->GetPoint(2, p2);  // Point2

    // Compute two vectors on the plane
    double v1[3], v2[3], normal[3];
    for (int i = 0; i < 3; ++i) {
        v1[i] = p1[i] - p0[i];
        v2[i] = p2[i] - p0[i];
    }

    // Normal = v1 × v2
    vtkMath::Cross(v1, v2, normal);
    vtkMath::Normalize(normal);

    // Create the plane
    vtkSmartPointer<vtkPlane> clipPlane = vtkSmartPointer<vtkPlane>::New();
    clipPlane->SetOrigin(p0);
    clipPlane->SetNormal(normal);

    return clipPlane;
}

void GapBalProcessing::updateFemurCut()
{
    SPDLOG_INFO("updateFemurCut");
    renderer1->RemoveActor(femur_cutactor1);
    renderer2->RemoveActor(femur_cutactor2);
    renderer3->RemoveActor(femur_cutactor3);

    auto polyData = cutFemur(m_femurPlanes1, femheadPolydata, combinedTransform, mode);

    auto mapper1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper1->SetInputData(polyData);
    femur_cutactor1 = vtkSmartPointer<vtkActor>::New();
    femur_cutactor1->SetMapper(mapper1);

    auto mapper2 = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper2->SetInputData(polyData);
    femur_cutactor2 = vtkSmartPointer<vtkActor>::New();
    femur_cutactor2->SetMapper(mapper2);

    auto mapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper3->SetInputData(polyData);
    femur_cutactor3 = vtkSmartPointer<vtkActor>::New();
    femur_cutactor3->SetMapper(mapper3);


    if(cut_status == true){

        renderer1->RemoveActor(femur_cutactor1);
        renderer2->RemoveActor(femur_cutactor2);
        renderer3->RemoveActor(femur_cutactor3);

        renderer1->AddActor(femur_cutactor1);
        renderer2->AddActor(femur_cutactor2);
        renderer3->AddActor(femur_cutactor3);

    }

    medialDistalResectionDepth =  m_objKinematics->Femur_medialDistalResectionDepth.toDouble();
    lateralDistalResectionDepth = m_objKinematics->Femur_lateralDistalResectionDepth.toDouble();

    medialPosteriorResectionDepth = m_objKinematics->Femur_medialPosteriorResectionDepth.toDouble();
    lateralPosteriorResectionDepth = m_objKinematics->Femur_lateralPosteriorResectionDepth.toDouble();

    medialDistalResectionDepth =  m_objKinematics->Femur_medialDistalResectionDepth.toDouble();
    lateralDistalResectionDepth = m_objKinematics->Femur_lateralDistalResectionDepth.toDouble();

    medialPosteriorResectionDepth = m_objKinematics->Femur_medialPosteriorResectionDepth.toDouble();
    lateralPosteriorResectionDepth = m_objKinematics->Femur_lateralPosteriorResectionDepth.toDouble();

    renderer1->RemoveActor(tibia_cutactor1);
    renderer2->RemoveActor(tibia_cutactor2);
    renderer3->RemoveActor(tibia_cutactor3);

    auto polyData2 = cutTibia(m_tibiaPlane1, tibTransPolydata->GetOutput(), combinedTransformt1);

    qDebug()<<" cutting "<< polyData2->GetNumberOfPoints();

    auto mapper1_t = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper1_t->SetInputData(polyData2);
    tibia_cutactor1 = vtkSmartPointer<vtkActor>::New();
    tibia_cutactor1->SetMapper(mapper1_t);

    auto mapper3_t = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper3_t->SetInputData(polyData2);
    tibia_cutactor3 = vtkSmartPointer<vtkActor>::New();
    tibia_cutactor3->SetMapper(mapper3_t);

    auto polyData3 = cutTibia(m_tibiaPlane2, tibTransPolydata2->GetOutput(), combinedTransformt2);

    qDebug()<<" cutting "<< polyData3->GetNumberOfPoints();

    auto mapper2_t = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper2_t->SetInputData(polyData3);
    tibia_cutactor2 = vtkSmartPointer<vtkActor>::New();
    tibia_cutactor2->SetMapper(mapper2_t);


    if(cut_status == true){
        renderer1->RemoveActor(tibia_cutactor1);
        renderer2->RemoveActor(tibia_cutactor2);
        renderer3->RemoveActor(tibia_cutactor3);

        renderer1->AddActor(tibia_cutactor1);
        renderer2->AddActor(tibia_cutactor2);
        renderer3->AddActor(tibia_cutactor3);
    }

    medialProximalResectionDepth = m_objKinematics->Tibia_medialProximalResectionDepth.toDouble();
    lateralProximalResectionDepth = m_objKinematics->Tibia_lateralProximalResectionDepth.toDouble();

}

void GapBalProcessing::initialise()
{
    SPDLOG_INFO("initialise: femur head polydata ");
    qDebug()<<"initialise:: femur head polydata "<<femheadPolydata->GetNumberOfPoints();

    if (m_tkaReaderFemur->GetOutput()->GetNumberOfPoints() != 0 && m_tkaReaderTibia->GetOutput()->GetNumberOfPoints() !=0 )
    {
        SPDLOG_INFO("initialise: matrix changed inside femur initialze ");
        qDebug() << "matrix changed inside femur initialze";

        m_MatrixTibiaEx = tibiaEx * trasnformationmatrix_point_tibia.inverse();
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m_vtktibiaEx->SetElement(i, j, m_MatrixTibiaEx(i, j));
            }
        }

        m_MatrixTibiaFlex = tibiaFlex * trasnformationmatrix_point_tibia.inverse();
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m_vtktibiaFlex->SetElement(i, j, m_MatrixTibiaFlex(i, j));
            }
        }

        // femur
        for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j)
            m_vtkfemurEx->SetElement(i, j, trasnformationmatrix_point_femur.inverse()(i, j));

        m_femActor1->SetUserMatrix(m_vtkfemurEx);
        m_femActor2->SetUserMatrix(m_vtkfemurEx);
        m_femActor3->SetUserMatrix(m_vtkfemurEx);

        m_tibActor1->SetUserMatrix(m_vtktibiaEx);
        m_tibActor2->SetUserMatrix(m_vtktibiaFlex);
        m_tibActor3->SetUserMatrix(m_vtktibiaEx);


        m_surfaceGlyphActorF1->SetUserMatrix(m_vtkfemurEx);
        m_surfaceGlyphActorF2->SetUserMatrix(m_vtkfemurEx);
        m_surfaceGlyphActorF3->SetUserMatrix(m_vtkfemurEx);

        m_surfaceGlyphActorT1->SetUserMatrix(m_vtktibiaEx);
        m_surfaceGlyphActorT2->SetUserMatrix(m_vtktibiaFlex);
        m_surfaceGlyphActorT3->SetUserMatrix(m_vtktibiaEx);

        renderer1->GetRenderWindow()->Render();
        renderer2->GetRenderWindow()->Render();
        renderer3->GetRenderWindow()->Render();

        auto tf = vtkSmartPointer<vtkTransform>::New();
        tf->SetMatrix(m_vtkfemurEx);
        tf->Update();

        // clipping femur head

        vtkSmartPointer<vtkTransformPolyDataFilter> femfull = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        femfull->SetTransform(tf); //femTransPolydata
        femfull->SetInputData(m_tkaReaderFemur->GetOutput());
        femfull->Update();

        //------------------ draw bb for bone -----------------//
        double bounds[6];
        femfull->GetOutput()->GetBounds(bounds);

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
        vtkSmartPointer<vtkClipPolyData> femurheadClipper = vtkSmartPointer<vtkClipPolyData>::New();
        femurheadClipper->SetInputData(femfull->GetOutput());
        femurheadClipper->SetClipFunction(box);
        femurheadClipper->InsideOutOn();  // Keep the inside (i.e., inside the box)
        femurheadClipper->Update();

        femheadPolydata = femurheadClipper->GetOutput();

        femurRemainingClipper->SetInputData(femfull->GetOutput());
        femurRemainingClipper->SetClipFunction(box);
        femurRemainingClipper->InsideOutOff();  // Keep the inside (i.e., inside the box)
        femurRemainingClipper->Update();
        // done


        auto tf_tib1 = vtkSmartPointer<vtkTransform>::New();
        tf_tib1->SetMatrix(m_vtktibiaEx);
        tf_tib1->Update();

        tibTransPolydata->SetTransform(tf_tib1);
        tibTransPolydata->SetInputData(m_tkaReaderTibia->GetOutput());
        tibTransPolydata->Update();

        auto tf_tib2 = vtkSmartPointer<vtkTransform>::New();
        tf_tib2->SetMatrix(m_vtktibiaFlex);
        tf_tib2->Update();

        tibTransPolydata2->SetTransform(tf_tib2);
        tibTransPolydata2->SetInputData(m_tkaReaderTibia->GetOutput());
        tibTransPolydata2->Update();
    }


    qDebug()<<"initialise:: femur head polydata "<<femheadPolydata->GetNumberOfPoints();

    if(femheadPolydata->GetNumberOfPoints() != 0 && tibTransPolydata->GetOutput()->GetNumberOfPoints() != 0 &&
            m_femurPlanes1.distal->GetNumberOfPoints() != 0 && m_tibiaPlane2->GetNumberOfPoints() != 0  && m_objImplantplanesloader->m_bisplanningplanes){
        SPDLOG_INFO("initialise: matrix changed inside femur initialze cut ");
        qDebug() << "matrix changed inside femur initialze cut";

        if(!m_bAlreadyCut){


            auto mat = vtkSmartPointer<vtkMatrix4x4>::New();
            mat->Identity();
            dummy1->SetMatrix(mat);
            auto polyData = cutFemur(m_femurPlanes1, femheadPolydata, dummy1, mode);
            qDebug()<<" cutting  ImplantcreationAndLoading "<< polyData->GetNumberOfPoints();

            auto mapper1 = vtkSmartPointer<vtkPolyDataMapper>::New();
            mapper1->SetInputData(polyData);
            femur_cutactor1->SetMapper(mapper1);

            auto mapper2 = vtkSmartPointer<vtkPolyDataMapper>::New();
            mapper2->SetInputData(polyData);
            femur_cutactor2->SetMapper(mapper2);

            auto mapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
            mapper3->SetInputData(polyData);
            femur_cutactor3->SetMapper(mapper3);

            renderer1->AddActor(femur_cutactor1);
            renderer2->AddActor(femur_cutactor2);
            renderer3->AddActor(femur_cutactor3);

            auto polyData2 = cutTibia(m_tibiaPlane1, tibTransPolydata->GetOutput(), dummy1);

            qDebug()<<" cutting  ImplantcreationAndLoading "<< polyData2->GetNumberOfPoints();

            auto mapper1_t = vtkSmartPointer<vtkPolyDataMapper>::New();
            mapper1_t->SetInputData(polyData2);
            tibia_cutactor1->SetMapper(mapper1_t);

            auto mapper3_t = vtkSmartPointer<vtkPolyDataMapper>::New();
            mapper3_t->SetInputData(polyData2);
            tibia_cutactor3->SetMapper(mapper3_t);

            auto polyData22 = cutTibia(m_tibiaPlane2, tibTransPolydata2->GetOutput(), dummy1);

            qDebug()<<" cutting ImplantcreationAndLoading "<< polyData22->GetNumberOfPoints();

            auto mapper2_t = vtkSmartPointer<vtkPolyDataMapper>::New();
            mapper2_t->SetInputData(polyData22);
            tibia_cutactor2->SetMapper(mapper2_t);

            renderer1->AddActor(tibia_cutactor1);
            renderer2->AddActor(tibia_cutactor2);
            renderer3->AddActor(tibia_cutactor3);

            femur_cutactor1->SetVisibility(false);
            femur_cutactor2->SetVisibility(false);
            femur_cutactor3->SetVisibility(false);

            tibia_cutactor1->SetVisibility(false);
            tibia_cutactor2->SetVisibility(false);
            tibia_cutactor3->SetVisibility(false);


            // remaining femur
            femRem1->SetInputData(femurRemainingClipper->GetOutput());
            femremA1->SetMapper(femRem1);
            renderer1->AddActor(femremA1);

            femRem2->SetInputData(femurRemainingClipper->GetOutput());
            femremA2->SetMapper(femRem2);
            renderer2->AddActor(femremA2);

            femRem3->SetInputData(femurRemainingClipper->GetOutput());
            femremA3->SetMapper(femRem3);
            renderer3->AddActor(femremA3);


            qDebug() << "invoking starting depth haha";
            m_bAlreadyCut = true;
        }

    }
    //Updated by athiyaman - 14/07/25

    //Plane
    m_femurPlaneActor1->SetVisibility(plane_show);
    m_tibiaPlaneActor1->SetVisibility(plane_show);
    m_femurPlaneActor2->SetVisibility(plane_show);
    m_tibiaPlaneActor2->SetVisibility(plane_show);
    m_femurPlaneActor3->SetVisibility(plane_show);
    m_tibiaPlaneActor3->SetVisibility(plane_show);

    //axis
    //    femurAssembly_lineactorsExt->SetVisibility(axis_show);
    //    tibiaAssembly_lineactorsExt->SetVisibility(axis_show);
    //    femurAssembly_lineactorsExt2->SetVisibility(axis_show);
    //    tibiaAssembly_lineactorsExt2->SetVisibility(axis_show);
    //    femurAssembly_lineactorsFlex->SetVisibility(axis_show);
    //    tibiaAssembly_lineactorsFlex->SetVisibility(axis_show);
    m_femActor1->GetProperty()->SetOpacity(1);
    m_femActor2->GetProperty()->SetOpacity(1);
    m_femActor3->GetProperty()->SetOpacity(1);
    m_tibActor1->GetProperty()->SetOpacity(1);
    m_tibActor2->GetProperty()->SetOpacity(1);
    m_tibActor3->GetProperty()->SetOpacity(1);

    //points
    //    m_regPtActorAssembly1->SetVisibility(point_show);
    //    m_regPtActorAssembly2->SetVisibility(point_show);

    renderer1->GetRenderWindow()->Render();
    renderer3->GetRenderWindow()->Render();
    renderer2->GetRenderWindow()->Render();


}

vtkSmartPointer<vtkPolyData> GapBalProcessing::cutTibia(vtkPolyData *plane, vtkPolyData *fullbone, vtkTransform *transform)
{
    SPDLOG_INFO("cutTibia ");
    auto polyD = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    polyD->SetTransform(transform);
    polyD->SetInputData(plane);
    polyD->Update();

    if (polyD->GetOutput()->GetNumberOfPoints() >= 3)
    {
        polyD->GetOutput()->GetPoint(0, tib_origin);
        polyD->GetOutput()->GetPoint(1, tib_point1);
        polyD->GetOutput()->GetPoint(2, tib_point2);
    }

    calculateResDepthTib(polyD->GetOutput(), true);

    auto tibPlane = CreatePlaneFromPolyData(polyD->GetOutput());

    vtkNew<vtkClipPolyData> clipper_distal;
    clipper_distal->SetInputData(fullbone);
    clipper_distal->SetClipFunction(tibPlane);
    clipper_distal->SetInsideOut(true);
    clipper_distal->Update();

    vtkNew<vtkFillHolesFilter> fillHoles;
    fillHoles->SetInputConnection(clipper_distal->GetOutputPort());
    fillHoles->SetHoleSize(1000.0);
    fillHoles->Update();

    return fillHoles->GetOutput();
}

vtkSmartPointer<vtkPolyData> GapBalProcessing::cutFemur(FemurPlanes planes, vtkPolyData *fullbone, vtkTransform *transform, int id)
{
    SPDLOG_INFO("cutFemur ");
    if( id == 0){
        qDebug()<<" imageless femur cutting ";
        SPDLOG_INFO("imageless femur cutting  ");

        // -------------------------------------------------------------------distal clip
        auto polyD = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyD->SetTransform(transform);
        polyD->SetInputData(planes.distal);
        polyD->Update();

        if (polyD->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyD->GetOutput()->GetPoint(0, dist_origin);
            polyD->GetOutput()->GetPoint(1, dist_point1);
            polyD->GetOutput()->GetPoint(2, dist_point2);
        }

        auto disPlane = CreatePlaneFromPolyData(polyD->GetOutput());

        vtkNew<vtkClipPolyData> clipper_distal;
        clipper_distal->SetInputData(fullbone);
        clipper_distal->SetClipFunction(disPlane);
        clipper_distal->SetInsideOut(false);
        clipper_distal->Update();

        vtkNew<vtkFillHolesFilter> fillHolesDist;
        fillHolesDist->SetInputConnection(clipper_distal->GetOutputPort());
        fillHolesDist->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesDist->Update();

        // ---------------------------------------------------------------------posterior clip
        auto polyP = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyP->SetTransform(transform);
        polyP->SetInputData(planes.posterior);
        polyP->Update();

        if (polyP->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyP->GetOutput()->GetPoint(0, post_origin);
            polyP->GetOutput()->GetPoint(1, post_point1);
            polyP->GetOutput()->GetPoint(2, post_point2);
        }

        calculateResDepthFem(polyP->GetOutput(), polyD->GetOutput(), false);

        auto posPlane = CreatePlaneFromPolyData(polyP->GetOutput());

        vtkNew<vtkClipPolyData> clipper_posterior;
        clipper_posterior->SetInputData(fillHolesDist->GetOutput());
        clipper_posterior->SetClipFunction(posPlane);
        clipper_posterior->SetInsideOut(false);
        clipper_posterior->Update();

        vtkNew<vtkFillHolesFilter> fillHolesPost;
        fillHolesPost->SetInputConnection(clipper_posterior->GetOutputPort());
        fillHolesPost->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesPost->Update();

        // ---------------------------------------------------------------------anterior clip
        auto polyA = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyA->SetTransform(transform);
        polyA->SetInputData(planes.anterior);
        polyA->Update();

        if (polyA->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyA->GetOutput()->GetPoint(0, ant_origin);
            polyA->GetOutput()->GetPoint(1, ant_point1);
            polyA->GetOutput()->GetPoint(2, ant_point2);
        }

        auto antPlane = CreatePlaneFromPolyData(polyA->GetOutput());

        vtkNew<vtkClipPolyData> clipper_anterior;
        clipper_anterior->SetInputData(fillHolesPost->GetOutput());
        clipper_anterior->SetClipFunction(antPlane);
        clipper_anterior->SetInsideOut(true);
        clipper_anterior->Update();

        vtkNew<vtkFillHolesFilter> fillHolesAnt;
        fillHolesAnt->SetInputConnection(clipper_anterior->GetOutputPort());
        fillHolesAnt->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesAnt->Update();

        // ---------------------------------------------------------------------anterior champher clip
        auto polyAc = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyAc->SetTransform(transform);
        polyAc->SetInputData(planes.anteriorChamfer);
        polyAc->Update();

        if (polyAc->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyAc->GetOutput()->GetPoint(0, antC_origin);
            polyAc->GetOutput()->GetPoint(1, antC_point1);
            polyAc->GetOutput()->GetPoint(2, antC_point2);
        }

        auto antCPlane = CreatePlaneFromPolyData(polyAc->GetOutput());

        vtkNew<vtkClipPolyData> clipper_anteriorCham;
        clipper_anteriorCham->SetInputData(fillHolesAnt->GetOutput());
        clipper_anteriorCham->SetClipFunction(antCPlane);
        clipper_anteriorCham->SetInsideOut(true);
        clipper_anteriorCham->Update();

        vtkNew<vtkFillHolesFilter> fillHolesAntC;
        fillHolesAntC->SetInputConnection(clipper_anteriorCham->GetOutputPort());
        fillHolesAntC->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesAntC->Update();

        // ---------------------------------------------------------------------posterior champher clip
        auto polyPc = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyPc->SetTransform(transform);
        polyPc->SetInputData(planes.posteriorChamfer);
        polyPc->Update();

        if (polyPc->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyPc->GetOutput()->GetPoint(0, postC_origin);
            polyPc->GetOutput()->GetPoint(1, postC_point1);
            polyPc->GetOutput()->GetPoint(2, postC_point2);
        }

        auto postCPlane = CreatePlaneFromPolyData(polyPc->GetOutput());

        vtkNew<vtkClipPolyData> clipper_posteriorCham;
        clipper_posteriorCham->SetInputData(fillHolesAntC->GetOutput());
        clipper_posteriorCham->SetClipFunction(postCPlane);
        clipper_posteriorCham->SetInsideOut(false);
        clipper_posteriorCham->Update();

        vtkNew<vtkFillHolesFilter> fillHolesPostC;
        fillHolesPostC->SetInputConnection(clipper_posteriorCham->GetOutputPort());
        fillHolesPostC->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesPostC->Update();

        vtkSmartPointer<vtkPolyData> clipped = fillHolesPostC->GetOutput();

        qDebug()<<" clipped "<<clipped->GetNumberOfPoints();

        return clipped;
    }
    else {
        SPDLOG_INFO("imagebased femur cutting ");
        qDebug()<<" imagebased femur cutting " <<fullbone->GetNumberOfPoints();

        // -------------------------------------------------------------------distal clip
        auto polyD = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyD->SetTransform(transform);
        polyD->SetInputData(planes.distal);
        polyD->Update();

        if (polyD->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyD->GetOutput()->GetPoint(0, dist_origin);
            polyD->GetOutput()->GetPoint(1, dist_point1);
            polyD->GetOutput()->GetPoint(2, dist_point2);
        }

        auto disPlane = CreatePlaneFromPolyData(polyD->GetOutput());

        vtkNew<vtkClipPolyData> clipper_distal;
        clipper_distal->SetInputData(fullbone);
        clipper_distal->SetClipFunction(disPlane);
        clipper_distal->SetInsideOut(true); //false

        clipper_distal->Update();

        qDebug()<<" data 1 "<<clipper_distal->GetOutput()->GetNumberOfPoints();

        vtkNew<vtkFillHolesFilter> fillHolesDist;
        fillHolesDist->SetInputConnection(clipper_distal->GetOutputPort());
        fillHolesDist->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesDist->Update();

        // ---------------------------------------------------------------------posterior clip
        auto polyP = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyP->SetTransform(transform);
        polyP->SetInputData(planes.posterior);
        polyP->Update();

        if (polyP->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyP->GetOutput()->GetPoint(0, post_origin);
            polyP->GetOutput()->GetPoint(1, post_point1);
            polyP->GetOutput()->GetPoint(2, post_point2);
        }

        calculateResDepthFem(polyP->GetOutput(), polyD->GetOutput(), false);

        auto posPlane = CreatePlaneFromPolyData(polyP->GetOutput());

        vtkNew<vtkClipPolyData> clipper_posterior;
        clipper_posterior->SetInputData(fillHolesDist->GetOutput());
        clipper_posterior->SetClipFunction(posPlane);
        clipper_posterior->SetInsideOut(true);
        clipper_posterior->Update();

        qDebug()<<" data 2 "<<clipper_posterior->GetOutput()->GetNumberOfPoints();

        vtkNew<vtkFillHolesFilter> fillHolesPost;
        fillHolesPost->SetInputConnection(clipper_posterior->GetOutputPort());
        fillHolesPost->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesPost->Update();

        // ---------------------------------------------------------------------anterior clip
        auto polyA = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyA->SetTransform(transform);
        polyA->SetInputData(planes.anterior);
        polyA->Update();

        if (polyA->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyA->GetOutput()->GetPoint(0, ant_origin);
            polyA->GetOutput()->GetPoint(1, ant_point1);
            polyA->GetOutput()->GetPoint(2, ant_point2);
        }

        auto antPlane = CreatePlaneFromPolyData(polyA->GetOutput());

        vtkNew<vtkClipPolyData> clipper_anterior;
        clipper_anterior->SetInputData(fillHolesPost->GetOutput());
        clipper_anterior->SetClipFunction(antPlane);
        clipper_anterior->SetInsideOut(false);
        clipper_anterior->Update();

        qDebug()<<" data 3 "<<clipper_anterior->GetOutput()->GetNumberOfPoints();

        vtkNew<vtkFillHolesFilter> fillHolesAnt;
        fillHolesAnt->SetInputConnection(clipper_anterior->GetOutputPort());
        fillHolesAnt->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesAnt->Update();

        // ---------------------------------------------------------------------anterior champher clip
        auto polyAc = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyAc->SetTransform(transform);
        polyAc->SetInputData(planes.anteriorChamfer);
        polyAc->Update();

        if (polyAc->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyAc->GetOutput()->GetPoint(0, antC_origin);
            polyAc->GetOutput()->GetPoint(1, antC_point1);
            polyAc->GetOutput()->GetPoint(2, antC_point2);
        }

        auto antCPlane = CreatePlaneFromPolyData(polyAc->GetOutput());

        vtkNew<vtkClipPolyData> clipper_anteriorCham;
        clipper_anteriorCham->SetInputData(fillHolesAnt->GetOutput());
        clipper_anteriorCham->SetClipFunction(antCPlane);
        clipper_anteriorCham->SetInsideOut(true);
        clipper_anteriorCham->Update();

        qDebug()<<" data 4 "<<clipper_anteriorCham->GetOutput()->GetNumberOfPoints();

        vtkNew<vtkFillHolesFilter> fillHolesAntC;
        fillHolesAntC->SetInputConnection(clipper_anteriorCham->GetOutputPort());
        fillHolesAntC->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesAntC->Update();

        // ---------------------------------------------------------------------posterior champher clip
        auto polyPc = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        polyPc->SetTransform(transform);
        polyPc->SetInputData(planes.posteriorChamfer);
        polyPc->Update();

        if (polyPc->GetOutput()->GetNumberOfPoints() >= 3)
        {
            polyPc->GetOutput()->GetPoint(0, postC_origin);
            polyPc->GetOutput()->GetPoint(1, postC_point1);
            polyPc->GetOutput()->GetPoint(2, postC_point2);
        }

        auto postCPlane = CreatePlaneFromPolyData(polyPc->GetOutput());

        vtkNew<vtkClipPolyData> clipper_posteriorCham;
        clipper_posteriorCham->SetInputData(fillHolesAntC->GetOutput());
        clipper_posteriorCham->SetClipFunction(postCPlane);
        clipper_posteriorCham->SetInsideOut(true);
        clipper_posteriorCham->Update();

        qDebug()<<" data 5 "<<clipper_posteriorCham->GetOutput()->GetNumberOfPoints();

        vtkNew<vtkFillHolesFilter> fillHolesPostC;
        fillHolesPostC->SetInputConnection(clipper_posteriorCham->GetOutputPort());
        fillHolesPostC->SetHoleSize(1000.0);  // Adjust as needed
        fillHolesPostC->Update();

        vtkSmartPointer<vtkPolyData> clipped = fillHolesPostC->GetOutput();

        qDebug()<<" clipped "<<clipped->GetNumberOfPoints();

        return clipped;
    }
}


Eigen::Vector3d transformPoint(const double pt[3], const Eigen::Matrix4d& mat) {
    Eigen::Vector4d pt_h(pt[0], pt[1], pt[2], 1.0);               // convert to homogeneous
    Eigen::Vector4d transformed_h = mat * pt_h;                   // apply transform
    return transformed_h.head<3>();                               // extract back 3D
}

void GapBalProcessing::slotPatchPolydata(QString A, vtkPolyData *P)
{
    qDebug()<<" obtained patch in gap assessment "<<P->GetNumberOfPoints();
    if(A == "Femur"){
        patchPolydataFemur->Initialize();
        patchPolydataFemur->DeepCopy(P);

        vtkSmartPointer<vtkSphereSource> m_sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        m_sphereSource->SetRadius(0.5);
        m_sphereSource->SetThetaResolution(12);
        m_sphereSource->SetPhiResolution(12);
        m_sphereSource->Update();

        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper1 = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper1->SetInputData(patchPolydataFemur);
        m_surfaceGlyphMapper1->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper1->ScalarVisibilityOff();

        m_surfaceGlyphActorF1->SetMapper(m_surfaceGlyphMapper1);
        m_surfaceGlyphActorF1->GetProperty()->SetColor(1.0, 1, 0.0);
        renderer1->AddActor(m_surfaceGlyphActorF1);
// -------------------
        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper2 = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper2->SetInputData(patchPolydataFemur);
        m_surfaceGlyphMapper2->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper2->ScalarVisibilityOff();

        m_surfaceGlyphActorF2->SetMapper(m_surfaceGlyphMapper2);
        m_surfaceGlyphActorF2->GetProperty()->SetColor(1.0, 1, 0.0);
        renderer2->AddActor(m_surfaceGlyphActorF2);
// -------------------
        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper3 = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper3->SetInputData(patchPolydataFemur);
        m_surfaceGlyphMapper3->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper3->ScalarVisibilityOff();

        m_surfaceGlyphActorF3->SetMapper(m_surfaceGlyphMapper3);
        m_surfaceGlyphActorF3->GetProperty()->SetColor(1.0, 1, 0.0);
        renderer1->AddActor(m_surfaceGlyphActorF3);
    }
    else {
        patchPolydataTibia->Initialize();
        patchPolydataTibia->DeepCopy(P);

        vtkSmartPointer<vtkSphereSource> m_sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        m_sphereSource->SetRadius(0.5);
        m_sphereSource->SetThetaResolution(12);
        m_sphereSource->SetPhiResolution(12);
        m_sphereSource->Update();

        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper10 = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper10->SetInputData(patchPolydataTibia);
        m_surfaceGlyphMapper10->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper10->ScalarVisibilityOff();

        m_surfaceGlyphActorT1->SetMapper(m_surfaceGlyphMapper10);
        m_surfaceGlyphActorT1->GetProperty()->SetColor(1.0, 1, 0.0);
        renderer1->AddActor(m_surfaceGlyphActorT1);
// -------------------
        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper20 = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper20->SetInputData(patchPolydataTibia);
        m_surfaceGlyphMapper20->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper20->ScalarVisibilityOff();

        m_surfaceGlyphActorT2->SetMapper(m_surfaceGlyphMapper20);
        m_surfaceGlyphActorT2->GetProperty()->SetColor(1.0, 1, 0.0);
        renderer2->AddActor(m_surfaceGlyphActorT2);
// -------------------
        vtkSmartPointer<vtkGlyph3DMapper> m_surfaceGlyphMapper30 = vtkSmartPointer<vtkGlyph3DMapper>::New();
        m_surfaceGlyphMapper30->SetInputData(patchPolydataTibia);
        m_surfaceGlyphMapper30->SetSourceConnection(m_sphereSource->GetOutputPort());
        m_surfaceGlyphMapper30->ScalarVisibilityOff();

        m_surfaceGlyphActorT3->SetMapper(m_surfaceGlyphMapper30);
        m_surfaceGlyphActorT3->GetProperty()->SetColor(1.0, 1, 0.0);
        renderer1->AddActor(m_surfaceGlyphActorT3);
    }




    m_surfaceGlyphActorF1->SetVisibility(true);
    m_surfaceGlyphActorF2->SetVisibility(true);
    m_surfaceGlyphActorF3->SetVisibility(true);

    m_surfaceGlyphActorT1->SetVisibility(true);
    m_surfaceGlyphActorT2->SetVisibility(true);
    m_surfaceGlyphActorT3->SetVisibility(true);

}


void GapBalProcessing::sendPlanesToResection()
{

    SPDLOG_INFO("sendPlanesToResection ");
    qDebug()<<" sending parameters ";

    // Transform distal
    Eigen::Vector3d dist_origin_tf  = transformPoint(dist_origin,  trasnformationmatrix_point_femur);
    Eigen::Vector3d dist_point1_tf  = transformPoint(dist_point1,  trasnformationmatrix_point_femur);
    Eigen::Vector3d dist_point2_tf  = transformPoint(dist_point2,  trasnformationmatrix_point_femur);

    // Transform tibial  tibiaFlex

    Eigen::Vector3d tib_origin_tf   = transformPoint(tib_origin,   tibiaFlex.inverse());
    Eigen::Vector3d tib_point1_tf   = transformPoint(tib_point1,   tibiaFlex.inverse());
    Eigen::Vector3d tib_point2_tf   = transformPoint(tib_point2,   tibiaFlex.inverse());

    emit signalPlanesforBoneCut(   ant_origin, ant_point1, ant_point2,
                                   antC_origin, antC_point1, antC_point2,
                                   postC_origin, postC_point1,  postC_point2,
                                   dist_origin, dist_point1, dist_point2,
                                   post_origin,  post_point1, post_point2,
                                   tib_origin_tf.data(), tib_point1_tf.data(), tib_point2_tf.data() ); // sending tibia after removing flexion

    tib_origin_tf   = transformPoint(tib_origin_tf.data(),   trasnformationmatrix_point_tibia);
    tib_point1_tf   = transformPoint(tib_point1_tf.data(),   trasnformationmatrix_point_tibia);
    tib_point2_tf   = transformPoint(tib_point2_tf.data(),   trasnformationmatrix_point_tibia);

    // Transform posterior
    Eigen::Vector3d post_origin_tf  = transformPoint(post_origin,  trasnformationmatrix_point_femur);
    Eigen::Vector3d post_point1_tf  = transformPoint(post_point1,  trasnformationmatrix_point_femur);
    Eigen::Vector3d post_point2_tf  = transformPoint(post_point2,  trasnformationmatrix_point_femur);

    // Emit transformed points
    emit sendPlaneParameters(dist_origin_tf, dist_point1_tf, dist_point2_tf,
                             tib_origin_tf,  tib_point1_tf,  tib_point2_tf,
                             post_origin_tf, post_point1_tf, post_point2_tf);

    emit sendResectionDepths(medialDistalResectionDepth, lateralDistalResectionDepth,
                             medialProximalResectionDepth, lateralProximalResectionDepth,
                             medialPosteriorResectionDepth, lateralPosteriorResectionDepth,
                             varusValgusResection, flexionExtensionResction, internalexternalResection, pslopeResection);
}


// Utility: Move along local X, Y, or Z
void TranslateAlongLocalAxis(vtkSmartPointer<vtkTransform> transform,
                             vtkSmartPointer<vtkMatrix4x4> currentMatrix,
                             double localX, double localY, double localZ)
{
    SPDLOG_INFO("TranslateAlongLocalAxis ");
    double dirX[3] = { currentMatrix->GetElement(0, 0),
                       currentMatrix->GetElement(1, 0),
                       currentMatrix->GetElement(2, 0) }; // Local X
    double dirY[3] = { currentMatrix->GetElement(0, 1),
                       currentMatrix->GetElement(1, 1),
                       currentMatrix->GetElement(2, 1) }; // Local Y
    double dirZ[3] = { currentMatrix->GetElement(0, 2),
                       currentMatrix->GetElement(1, 2),
                       currentMatrix->GetElement(2, 2) }; // Local Z

    double move[3] = {
        localX * dirX[0] + localY * dirY[0] + localZ * dirZ[0],
        localX * dirX[1] + localY * dirY[1] + localZ * dirZ[1],
        localX * dirX[2] + localY * dirY[2] + localZ * dirZ[2]
    };

    transform->Translate(move);
}



//new added for cordinate system
vtkSmartPointer<vtkMatrix4x4> GapBalProcessing::BuildAnatomicalBasis(const QVector3D& origin,
                                                                     const QVector3D& mechanicalAxis,
                                                                     const QVector3D& epicondylarAxis)
{

    SPDLOG_INFO("BuildAnatomicalBasis ");
    QVector3D xAxis = mechanicalAxis.normalized(); // X = mech axis
    QVector3D tempY = epicondylarAxis.normalized();
    QVector3D zAxis = QVector3D::crossProduct(xAxis, tempY).normalized(); // Z = X × Y
    QVector3D yAxis = QVector3D::crossProduct(zAxis, xAxis).normalized(); // Y = Z × X

    vtkSmartPointer<vtkMatrix4x4> matrix = vtkSmartPointer<vtkMatrix4x4>::New();
    matrix->Identity();

    // Rotation columns
    matrix->SetElement(0, 0, xAxis.x());
    matrix->SetElement(1, 0, xAxis.y());
    matrix->SetElement(2, 0, xAxis.z());

    matrix->SetElement(0, 1, yAxis.x());
    matrix->SetElement(1, 1, yAxis.y());
    matrix->SetElement(2, 1, yAxis.z());

    matrix->SetElement(0, 2, zAxis.x());
    matrix->SetElement(1, 2, zAxis.y());
    matrix->SetElement(2, 2, zAxis.z());

    // Translation (origin)
    matrix->SetElement(0, 3, origin.x());
    matrix->SetElement(1, 3, origin.y());
    matrix->SetElement(2, 3, origin.z());

    return matrix;
}




void GapBalProcessing::TranslateAlongAnatomicalAxes(vtkSmartPointer<vtkTransform> transform,
                                                    vtkSmartPointer<vtkMatrix4x4> anatomicalMatrix,
                                                    double xStep, double yStep, double zStep)
{
    SPDLOG_INFO("TranslateAlongAnatomicalAxes ");
    double dirX[3] = { anatomicalMatrix->GetElement(0, 0),
                       anatomicalMatrix->GetElement(1, 0),
                       anatomicalMatrix->GetElement(2, 0) };
    double dirY[3] = { anatomicalMatrix->GetElement(0, 1),
                       anatomicalMatrix->GetElement(1, 1),
                       anatomicalMatrix->GetElement(2, 1) };
    double dirZ[3] = { anatomicalMatrix->GetElement(0, 2),
                       anatomicalMatrix->GetElement(1, 2),
                       anatomicalMatrix->GetElement(2, 2) };

    double move[3] = {
        xStep * dirX[0] + yStep * dirY[0] + zStep * dirZ[0],
        xStep * dirX[1] + yStep * dirY[1] + zStep * dirZ[1],
        xStep * dirX[2] + yStep * dirY[2] + zStep * dirZ[2]
    };

    transform->Translate(move);
}

void GapBalProcessing::PlaneMovement(QString button_name , int unique_id){


    SPDLOG_INFO("PlaneMovement ");
    if (button_name == "pushButton_FAup" ||
            button_name == "pushButton_FAdown" ||
            button_name == "pushButton_FAleftdown" ||
            button_name == "pushButton_FArightdown" ||
            button_name == "pushButton_FAright" ||
            button_name == "pushButton_FAleft" ||
            button_name == "pushButton_flexionleft"||
            button_name == "pushButton_flexionright") {

        qDebug()<<" planeMovement "<<button_name << "id 1 ------------- if ";

        double implantCenter[3];
        implantCenter[0] = m_femurPlaneActor1->GetCenter()[0];
        implantCenter[1] = m_femurPlaneActor1->GetCenter()[1];
        implantCenter[2] = m_femurPlaneActor1->GetCenter()[2];

        vtkSmartPointer<vtkTransform> incrementalTransform = vtkSmartPointer<vtkTransform>::New();

        // Get current matrix
        vtkSmartPointer<vtkMatrix4x4> currentMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
        m_femurPlaneActor1->GetMatrix(currentMatrix);



        //cordinate for femur

        QVector3D originF(implantCenter[0], implantCenter[1], implantCenter[2]);

        QVector3D KneeCenter(femurPoints3D[1].x, femurPoints3D[1].y, femurPoints3D[1].z);
        QVector3D HipCenter(femurPoints3D[0].x, femurPoints3D[0].y, femurPoints3D[0].z);
        QVector3D medialEpi(femurPoints3D[2].x, femurPoints3D[2].y, femurPoints3D[2].z);
        QVector3D lateralEpi(femurPoints3D[3].x, femurPoints3D[3].y, femurPoints3D[3].z);


        QVector3D FemurMechAxis = (HipCenter - KneeCenter).normalized();  // X
        QVector3D TransEpiaAxis = (lateralEpi - medialEpi).normalized();  // Y-axis
        vtkSmartPointer<vtkMatrix4x4> anatomicalMatrixF = BuildAnatomicalBasis(
                    originF, FemurMechAxis, TransEpiaAxis);



        QVector3D xAxisF(anatomicalMatrixF->GetElement(0, 0),
                         anatomicalMatrixF->GetElement(1, 0),
                         anatomicalMatrixF->GetElement(2, 0)); // X = MECH AXIS
        QVector3D yAxisF(anatomicalMatrixF->GetElement(0, 1),
                         anatomicalMatrixF->GetElement(1, 1),
                         anatomicalMatrixF->GetElement(2, 1)); // Y = TEA

        QVector3D zAxisF(anatomicalMatrixF->GetElement(0, 2),
                         anatomicalMatrixF->GetElement(1, 2),
                         anatomicalMatrixF->GetElement(2, 2)); // Z = Cross(X,Y)



        if (m_iselectedMode == 0) {
            qDebug()<<" extension ";
            SPDLOG_INFO("PlaneMovement extension");

            if (button_name == "pushButton_FAup") {
                SPDLOG_INFO("PlaneMovement pushButton_FAup");

                //  TranslateAlongLocalAxis(incrementalTransform, currentMatrix, -0.5, 0, 0);
                TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrixF, 0.5, 0, 0);


            }
            else if (button_name == "pushButton_FAdown") {
                SPDLOG_INFO("PlaneMovement pushButton_FAdown");
                //  TranslateAlongLocalAxis(incrementalTransform, currentMatrix, 0.5, 0, 0);
                TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrixF, -0.5, 0, 0);


            }
            else if (button_name == "pushButton_FAleftdown") {
                SPDLOG_INFO("PlaneMovement pushButton_FAleftdown");
                //  incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
                //  incrementalTransform->RotateZ(0.5);
                //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente
                incrementalTransform->Translate(originF.x(), originF.y(), originF.z());
                incrementalTransform->RotateWXYZ(-0.5, zAxisF.x(), zAxisF.y(), zAxisF.z());
                incrementalTransform->Translate(-originF.x(), -originF.y(), -originF.z());

            }
            else if (button_name == "pushButton_FArightdown") {
                SPDLOG_INFO("PlaneMovement pushButton_FArightdown");
                //  incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
                //  incrementalTransform->RotateZ(-0.5);
                //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente
                incrementalTransform->Translate(originF.x(), originF.y(), originF.z());
                incrementalTransform->RotateWXYZ(0.5, zAxisF.x(), zAxisF.y(), zAxisF.z());
                incrementalTransform->Translate(-originF.x(), -originF.y(), -originF.z());

            }
            else if (button_name == "pushButton_FAright") {
                SPDLOG_INFO("PlaneMovement pushButton_FAright");
                //  TranslateAlongLocalAxis(incrementalTransform, currentMatrix, 0, 0.5, 0);
                TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrixF, 0, 0.5, 0);


            }
            else if (button_name == "pushButton_FAleft") {
                SPDLOG_INFO("PlaneMovement pushButton_FAleft");
                //   TranslateAlongLocalAxis(incrementalTransform, currentMatrix, 0, -0.5, 0);
                TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrixF, 0, -0.5, 0);


            }
            else if (button_name == "pushButton_flexionleft") {
                SPDLOG_INFO("PlaneMovement pushButton_flexionleft");
                //    incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
                //  incrementalTransform->RotateY(-0.5);
                //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente
                incrementalTransform->Translate(originF.x(), originF.y(), originF.z());
                incrementalTransform->RotateWXYZ(-0.5, yAxisF.x(), yAxisF.y(), yAxisF.z());
                incrementalTransform->Translate(-originF.x(), -originF.y(), -originF.z());

            }
            else if (button_name == "pushButton_flexionright") {
                SPDLOG_INFO("PlaneMovement pushButton_flexionright");
                //  incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
                //   incrementalTransform->RotateY(0.5);
                //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente
                incrementalTransform->Translate(originF.x(), originF.y(), originF.z());
                incrementalTransform->RotateWXYZ(0.5, yAxisF.x(), yAxisF.y(), yAxisF.z());
                incrementalTransform->Translate(-originF.x(), -originF.y(), -originF.z());

            }
            else {
                SPDLOG_WARN("PlaneMovement Invalid condition");
                qDebug() << "Invalid condition";
            }
        }
        else {

            qDebug()<<" flexion ";
            SPDLOG_INFO("PlaneMovement flexion");
            if (button_name == "pushButton_FAup") {
                SPDLOG_INFO("PlaneMovement pushButton_FAup");
                // TranslateAlongLocalAxis(incrementalTransform, currentMatrix, -0.5, 0, 0);
                TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrixF, 0, 0, -0.5);


            }
            else if (button_name == "pushButton_FAdown") {
                SPDLOG_INFO("PlaneMovement pushButton_FAdown");
                //  TranslateAlongLocalAxis(incrementalTransform, currentMatrix, 0.5, 0, 0);
                TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrixF, 0, 0, 0.5);


            }
            else if (button_name == "pushButton_FAleftdown") {
                SPDLOG_INFO("PlaneMovement pushButton_FAleftdown");
                incrementalTransform->Translate(originF.x(), originF.y(), originF.z());
                incrementalTransform->RotateWXYZ(-0.5, xAxisF.x(), xAxisF.y(), xAxisF.z());
                incrementalTransform->Translate(-originF.x(), -originF.y(), -originF.z());
            }
            else if (button_name == "pushButton_FArightdown") {
                SPDLOG_INFO("PlaneMovement pushButton_FArightdown");
                // incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
                //  incrementalTransform->RotateX(-0.5);
                //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente
                incrementalTransform->Translate(originF.x(), originF.y(), originF.z());
                incrementalTransform->RotateWXYZ(0.5, xAxisF.x(), xAxisF.y(), xAxisF.z());
                incrementalTransform->Translate(-originF.x(), -originF.y(), -originF.z());

            }
            else if (button_name == "pushButton_FAright") {
                SPDLOG_INFO("PlaneMovement pushButton_FAright");
                //  TranslateAlongLocalAxis(incrementalTransform, currentMatrix, 0, 0.5, 0);
                TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrixF, 0, 0.5, 0);


            }
            else if (button_name == "pushButton_FAleft") {
                SPDLOG_INFO("PlaneMovement pushButton_FAleft");
                // TranslateAlongLocalAxis(incrementalTransform, currentMatrix,0, -0.5, 0);
                TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrixF, 0, -0.5, 0);


            }
            else if (button_name == "pushButton_flexionleft") {
                SPDLOG_INFO("PlaneMovement pushButton_flexionleft");
                // incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
                //   incrementalTransform->RotateY(-0.5);
                //   incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente
                incrementalTransform->Translate(originF.x(), originF.y(), originF.z());
                incrementalTransform->RotateWXYZ(-0.5, yAxisF.x(), yAxisF.y(), yAxisF.z());
                incrementalTransform->Translate(-originF.x(), -originF.y(), -originF.z());

            }
            else if (button_name == "pushButton_flexionright") {
                SPDLOG_INFO("PlaneMovement pushButton_flexionright");
                //   incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
                //    incrementalTransform->RotateY(0.5);
                //    incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente
                incrementalTransform->Translate(originF.x(), originF.y(), originF.z());
                incrementalTransform->RotateWXYZ(0.5, yAxisF.x(), yAxisF.y(), yAxisF.z());
                incrementalTransform->Translate(-originF.x(), -originF.y(), -originF.z());

            }
            else {
                SPDLOG_INFO("PlaneMovement Invalid condition");
                qDebug() << "Invalid condition";
            }
        }


        // Create a vtkTransform from current matrix
        //vtkSmartPointer<vtkTransform> combinedTransform = vtkSmartPointer<vtkTransform>::New();
        combinedTransform->SetMatrix(currentMatrix);

        // Concatenate the new transform incrementally
        combinedTransform->PostMultiply();  // Order matters: apply the new transform *after* current
        combinedTransform->Concatenate(incrementalTransform);

        // Apply to actors
        combinedTransform->GetMatrix(finalMatrix);

        m_femurPlaneActor1->SetUserMatrix(finalMatrix);
        m_femurPlaneActor2->SetUserMatrix(finalMatrix);
        m_femurPlaneActor3->SetUserMatrix(finalMatrix);


        renderer1->RemoveActor(femur_cutactor1);
        renderer2->RemoveActor(femur_cutactor2);
        renderer3->RemoveActor(femur_cutactor3);

        auto polyData = cutFemur(m_femurPlanes1, femheadPolydata, combinedTransform, mode);

        auto mapper1 = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper1->SetInputData(polyData);
        femur_cutactor1 = vtkSmartPointer<vtkActor>::New();
        femur_cutactor1->SetMapper(mapper1);

        auto mapper2 = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper2->SetInputData(polyData);
        femur_cutactor2 = vtkSmartPointer<vtkActor>::New();
        femur_cutactor2->SetMapper(mapper2);

        auto mapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper3->SetInputData(polyData);
        femur_cutactor3 = vtkSmartPointer<vtkActor>::New();
        femur_cutactor3->SetMapper(mapper3);


        if(cut_status == true){

            renderer1->RemoveActor(femur_cutactor1);
            renderer2->RemoveActor(femur_cutactor2);
            renderer3->RemoveActor(femur_cutactor3);

            renderer1->AddActor(femur_cutactor1);
            renderer2->AddActor(femur_cutactor2);
            renderer3->AddActor(femur_cutactor3);

        }

        //        femur_cutactor1->SetVisibility(false);
        //        femur_cutactor2->SetVisibility(false);
        //        femur_cutactor3->SetVisibility(false);

        medialDistalResectionDepth =  m_objKinematics->Femur_medialDistalResectionDepth.toDouble();
        lateralDistalResectionDepth = m_objKinematics->Femur_lateralDistalResectionDepth.toDouble();

        medialPosteriorResectionDepth = m_objKinematics->Femur_medialPosteriorResectionDepth.toDouble();
        lateralPosteriorResectionDepth = m_objKinematics->Femur_lateralPosteriorResectionDepth.toDouble();

        medialDistalResectionDepth =  m_objKinematics->Femur_medialDistalResectionDepth.toDouble();
        lateralDistalResectionDepth = m_objKinematics->Femur_lateralDistalResectionDepth.toDouble();

        medialPosteriorResectionDepth = m_objKinematics->Femur_medialPosteriorResectionDepth.toDouble();
        lateralPosteriorResectionDepth = m_objKinematics->Femur_lateralPosteriorResectionDepth.toDouble();

    }

    else{

        SPDLOG_INFO("PlaneMovement Tibia");
        // tibia
        qDebug()<<" planeMovement "<<button_name << "id 1 ------------- else ";

        vtkSmartPointer<vtkTransform> incrementalTransform = vtkSmartPointer<vtkTransform>::New();
        vtkSmartPointer<vtkTransform> incrementalTransform2 = vtkSmartPointer<vtkTransform>::New();

        double implantCenter[3];
        implantCenter[0] = m_tibiaPlaneActor1->GetCenter()[0];
        implantCenter[1] = m_tibiaPlaneActor1->GetCenter()[1];
        implantCenter[2] = m_tibiaPlaneActor1->GetCenter()[2];
        qDebug()<<" imp center tib win 1 "<<implantCenter[0]<<implantCenter[1]<<implantCenter[2];


        double implantCenter2[3];
        implantCenter2[0] = m_tibiaPlaneActor2->GetCenter()[0];
        implantCenter2[1] = m_tibiaPlaneActor2->GetCenter()[1];
        implantCenter2[2] = m_tibiaPlaneActor2->GetCenter()[2];
        qDebug()<<" imp center tib win 2 "<<implantCenter2[0]<<implantCenter2[1]<<implantCenter2[2];

        vtkSmartPointer<vtkMatrix4x4> currentMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
        m_tibiaPlaneActor1->GetMatrix(currentMatrix);
        vtkSmartPointer<vtkMatrix4x4> currentMatrix2 = vtkSmartPointer<vtkMatrix4x4>::New();
        m_tibiaPlaneActor2->GetMatrix(currentMatrix2);



        //new cordiante system aamir

        //ex

        QVector3D origin(implantCenter[0], implantCenter[1], implantCenter[2]);

        QVector3D tibialCenter(landmarks_Ex[8][0], landmarks_Ex[8][1], landmarks_Ex[8][2]);
        QVector3D medialMalleolus(landmarks_Ex[9][0], landmarks_Ex[9][1], landmarks_Ex[9][2]);
        QVector3D lateralMalleolus(landmarks_Ex[10][0], landmarks_Ex[10][1], landmarks_Ex[10][2]);
        QVector3D medialPlateau(landmarks_Ex[11][0], landmarks_Ex[11][1], landmarks_Ex[11][2]);
        QVector3D lateralPlateau(landmarks_Ex[12][0], landmarks_Ex[12][1], landmarks_Ex[12][2]);
        QVector3D malleolusMidpoint = (medialMalleolus + lateralMalleolus) / 2.0;


        QVector3D tibialShaftAxis = (malleolusMidpoint - tibialCenter).normalized();  // X
        QVector3D plateauAxis = (lateralPlateau - medialPlateau).normalized();  // Y-axis
        vtkSmartPointer<vtkMatrix4x4> anatomicalMatrix = BuildAnatomicalBasis(
                    origin, tibialShaftAxis, plateauAxis);


        //flex

        QVector3D origin2(implantCenter2[0], implantCenter2[1], implantCenter2[2]);


        QVector3D tibialCenter2(landmarks_Flex[8][0], landmarks_Flex[8][1], landmarks_Flex[8][2]);
        QVector3D medialMalleolus2(landmarks_Flex[9][0], landmarks_Flex[9][1], landmarks_Flex[9][2]);
        QVector3D lateralMalleolus2(landmarks_Flex[10][0], landmarks_Flex[10][1], landmarks_Flex[10][2]);
        QVector3D medialPlateau2(landmarks_Flex[11][0], landmarks_Flex[11][1], landmarks_Flex[11][2]);
        QVector3D lateralPlateau2(landmarks_Flex[12][0], landmarks_Flex[12][1], landmarks_Flex[12][2]);
        QVector3D malleolusMidpoint2 = (medialMalleolus2 + lateralMalleolus2) / 2.0;

        QVector3D tibialShaftAxis2 = (malleolusMidpoint2 - tibialCenter2).normalized();
        QVector3D plateauAxis2 = (lateralPlateau2 - medialPlateau2).normalized();
        vtkSmartPointer<vtkMatrix4x4> anatomicalMatrix2 = BuildAnatomicalBasis(
                    origin2, tibialShaftAxis2, plateauAxis2);


        //ex
        QVector3D xAxis(anatomicalMatrix->GetElement(0, 0),
                        anatomicalMatrix->GetElement(1, 0),
                        anatomicalMatrix->GetElement(2, 0)); // X = Shaft Axis

        QVector3D yAxis(anatomicalMatrix->GetElement(0, 1),
                        anatomicalMatrix->GetElement(1, 1),
                        anatomicalMatrix->GetElement(2, 1)); // Y = Plateau Axis

        QVector3D zAxis(anatomicalMatrix->GetElement(0, 2),
                        anatomicalMatrix->GetElement(1, 2),
                        anatomicalMatrix->GetElement(2, 2)); // Z = Cross(X,Y)


        //flexion
        QVector3D xAxis2(anatomicalMatrix2->GetElement(0, 0),
                         anatomicalMatrix2->GetElement(1, 0),
                         anatomicalMatrix2->GetElement(2, 0)); // X = Shaft Axis

        QVector3D yAxis2(anatomicalMatrix2->GetElement(0, 1),
                         anatomicalMatrix2->GetElement(1, 1),
                         anatomicalMatrix2->GetElement(2, 1)); // Y = Plateau Axis

        QVector3D zAxis2(anatomicalMatrix2->GetElement(0, 2),
                         anatomicalMatrix2->GetElement(1, 2),
                         anatomicalMatrix2->GetElement(2, 2)); // Z = Cross(X,Y)




        if (button_name == "pushButton_TAup")
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_TAup");
            //  TranslateAlongLocalAxis(incrementalTransform, currentMatrix, -0.5, 0, 0);
            //  TranslateAlongLocalAxis(incrementalTransform2, currentMatrix2,0, 0, 0.5);
            TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrix, -0.5, 0, 0);
            TranslateAlongAnatomicalAxes(incrementalTransform2, anatomicalMatrix2, -0.5, 0, 0);

        }
        else if (button_name == "pushButton_TAdown")
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_TAdown");
            //  TranslateAlongLocalAxis(incrementalTransform, currentMatrix, 0.5, 0, 0);
            //   TranslateAlongLocalAxis(incrementalTransform2, currentMatrix2, 0, 0, -0.5);
            TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrix, 0.5, 0, 0);
            TranslateAlongAnatomicalAxes(incrementalTransform2, anatomicalMatrix2, 0.5, 0, 0.0);

        }
        else if ( (button_name == "pushButton_TAleftdown") & (unique_id == 1))
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_TAleftdown");
            // incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
            // incrementalTransform->RotateY(-0.5);
            //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente

            // incrementalTransform2->Translate(implantCenter2[0], implantCenter2[1], implantCenter2[2]);
            // incrementalTransform2->RotateY(-0.5);
            //incrementalTransform2->Translate(-implantCenter2[0], -implantCenter2[1], -implantCenter2[2]); // implantCente
            incrementalTransform->Translate(origin.x(), origin.y(), origin.z());
            incrementalTransform->RotateWXYZ(-0.5, zAxis.x(), zAxis.y(), zAxis.z());
            incrementalTransform->Translate(-origin.x(), -origin.y(), -origin.z());

            incrementalTransform2->Translate(origin2.x(), origin2.y(), origin2.z());
            incrementalTransform2->RotateWXYZ(-0.5, xAxis.x(), xAxis.y(), xAxis.z());
            incrementalTransform2->Translate(-origin2.x(), -origin2.y(), -origin2.z());

        }
        else if (button_name == "pushButton_TArightdown" & (unique_id == 1))
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_TArightdown");
            // incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
            // incrementalTransform->RotateY(0.5);
            //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente

            // incrementalTransform2->Translate(implantCenter2[0], implantCenter2[1], implantCenter2[2]);
            // incrementalTransform2->RotateY(0.5);
            // incrementalTransform2->Translate(-implantCenter2[0], -implantCenter2[1], -implantCenter2[2]); // implantCente
            incrementalTransform->Translate(origin.x(), origin.y(), origin.z());
            incrementalTransform->RotateWXYZ(0.5, zAxis.x(), zAxis.y(), zAxis.z());
            incrementalTransform->Translate(-origin.x(), -origin.y(), -origin.z());

            incrementalTransform2->Translate(origin2.x(), origin2.y(), origin2.z());
            incrementalTransform2->RotateWXYZ(0.5, xAxis.x(), xAxis.y(), xAxis.z());
            incrementalTransform2->Translate(-origin2.x(), -origin2.y(), -origin2.z());

        }
        else if (button_name == "pushButton_TAleftdown" & (unique_id == 2))
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_TAleftdown");
            // incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
            // incrementalTransform->RotateY(0.5);
            //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente

            // incrementalTransform2->Translate(implantCenter2[0], implantCenter2[1], implantCenter2[2]);
            // incrementalTransform2->RotateY(0.5);
            // incrementalTransform2->Translate(-implantCenter2[0], -implantCenter2[1], -implantCenter2[2]); // implantCente
            incrementalTransform->Translate(origin.x(), origin.y(), origin.z());
            incrementalTransform->RotateWXYZ(0.5, xAxis.x(), xAxis.y(), xAxis.z());
            incrementalTransform->Translate(-origin.x(), -origin.y(), -origin.z());

            incrementalTransform2->Translate(origin2.x(), origin2.y(), origin2.z());
            incrementalTransform2->RotateWXYZ(-0.5, zAxis.x(), zAxis.y(), zAxis.z());
            incrementalTransform2->Translate(-origin2.x(), -origin2.y(), -origin2.z());

        }
        else if (button_name == "pushButton_TArightdown" & (unique_id == 2))
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_TArightdown");
            // incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
            // incrementalTransform->RotateY(0.5);
            //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente

            // incrementalTransform2->Translate(implantCenter2[0], implantCenter2[1], implantCenter2[2]);
            // incrementalTransform2->RotateY(0.5);
            // incrementalTransform2->Translate(-implantCenter2[0], -implantCenter2[1], -implantCenter2[2]); // implantCente
            incrementalTransform->Translate(origin.x(), origin.y(), origin.z());
            incrementalTransform->RotateWXYZ(-0.5, xAxis.x(), xAxis.y(), xAxis.z());
            incrementalTransform->Translate(-origin.x(), -origin.y(), -origin.z());

            incrementalTransform2->Translate(origin2.x(), origin2.y(), origin2.z());
            incrementalTransform2->RotateWXYZ(0.5, zAxis.x(), zAxis.y(), zAxis.z());
            incrementalTransform2->Translate(-origin2.x(), -origin2.y(), -origin2.z());

        }
        else if (button_name == "pushButton_TAright")
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_TAright");
            //            incrementalTransform->Translate(0, 0.5, 0);
            //            incrementalTransform2->Translate(0, 0.5, 0);

            //  TranslateAlongLocalAxis(incrementalTransform, currentMatrix, 0,0.5, 0);
            //   TranslateAlongLocalAxis(incrementalTransform2, currentMatrix2, 0,0.5, 0);
            TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrix, 0, 0.5, 0);
            TranslateAlongAnatomicalAxes(incrementalTransform2, anatomicalMatrix2, 0, 0.5, 0);

        }
        else if (button_name == "pushButton_TAleft")
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_TAleft");
            //            incrementalTransform->Translate(0, -0.5,0);
            //            incrementalTransform2->Translate(0, -0.5, 0);

            // TranslateAlongLocalAxis(incrementalTransform, currentMatrix, 0,-0.5, 0);
            //  TranslateAlongLocalAxis(incrementalTransform2, currentMatrix2, 0,-0.5, 0);
            TranslateAlongAnatomicalAxes(incrementalTransform, anatomicalMatrix, 0, -0.5, 0);
            TranslateAlongAnatomicalAxes(incrementalTransform2, anatomicalMatrix2, 0, -0.5, 0);

        }
        else if (button_name == "pushButton_posteriorLeft")
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_posteriorLeft");
            //  incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
            //  incrementalTransform->RotateX(-0.5);
            //  incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente

            // incrementalTransform2->Translate(implantCenter2[0], implantCenter2[1], implantCenter2[2]);
            // incrementalTransform2->RotateX(-0.5);
            // incrementalTransform2->Translate(-implantCenter2[0], -implantCenter2[1], -implantCenter2[2]); // implantCente
            incrementalTransform->Translate(origin.x(), origin.y(), origin.z());
            incrementalTransform->RotateWXYZ(0.5, yAxis.x(), yAxis.y(), yAxis.z());
            incrementalTransform->Translate(-origin.x(), -origin.y(), -origin.z());

            incrementalTransform2->Translate(origin2.x(), origin2.y(), origin2.z());
            incrementalTransform2->RotateWXYZ(0.5, yAxis.x(), yAxis.y(), yAxis.z());
            incrementalTransform2->Translate(-origin2.x(), -origin2.y(), -origin2.z());


        }
        else if (button_name == "pushButton_posteriorRight")
        {
            SPDLOG_INFO("PlaneMovement Tibia pushButton_posteriorRight");
            //  incrementalTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
            //   incrementalTransform->RotateX(0.5);
            //   incrementalTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]); // implantCente

            //   incrementalTransform2->Translate(implantCenter2[0], implantCenter2[1], implantCenter2[2]);
            //   incrementalTransform2->RotateX(0.5);
            //   incrementalTransform2->Translate(-implantCenter2[0], -implantCenter2[1], -implantCenter2[2]); // implantCente
            incrementalTransform->Translate(origin.x(), origin.y(), origin.z());
            incrementalTransform->RotateWXYZ(-0.5, yAxis.x(), yAxis.y(), yAxis.z());
            incrementalTransform->Translate(-origin.x(), -origin.y(), -origin.z());

            incrementalTransform2->Translate(origin2.x(), origin2.y(), origin2.z());
            incrementalTransform2->RotateWXYZ(-0.5, yAxis.x(), yAxis.y(), yAxis.z());
            incrementalTransform2->Translate(-origin2.x(), -origin2.y(), -origin2.z());

        }
        else {
            SPDLOG_INFO("PlaneMovement Tibia Invalid condition");
            qDebug() << "Invalid condition";
        }

        // window 1  &  3
        //vtkSmartPointer<vtkTransform> combinedTransform = vtkSmartPointer<vtkTransform>::New();
        combinedTransformt1->SetMatrix(currentMatrix);
        combinedTransformt1->PostMultiply();  // Order matters: apply the new transform *after* current
        combinedTransformt1->Concatenate(incrementalTransform);

        //vtkSmartPointer<vtkMatrix4x4> finalMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
        combinedTransformt1->GetMatrix(finalMatrix1);

        m_tibiaPlaneActor1->SetUserMatrix(finalMatrix1);
        m_tibiaPlaneActor3->SetUserMatrix(finalMatrix1);

        // window 2
        //vtkSmartPointer<vtkTransform> combinedTransformt2 = vtkSmartPointer<vtkTransform>::New();
        combinedTransformt2->SetMatrix(currentMatrix2);
        combinedTransformt2->PostMultiply();
        combinedTransformt2->Concatenate(incrementalTransform2);

        //vtkSmartPointer<vtkMatrix4x4> finalMatrix2 = vtkSmartPointer<vtkMatrix4x4>::New();
        combinedTransformt2->GetMatrix(finalMatrix2);

        m_tibiaPlaneActor2->SetUserMatrix(finalMatrix2);

        qDebug()<<" cutting tibia "<<tibTransPolydata->GetOutput()->GetNumberOfPoints();
        renderer1->RemoveActor(tibia_cutactor1);
        renderer2->RemoveActor(tibia_cutactor2);
        renderer3->RemoveActor(tibia_cutactor3);

        auto polyData = cutTibia(m_tibiaPlane1, tibTransPolydata->GetOutput(), combinedTransformt1);

        qDebug()<<" cutting "<< polyData->GetNumberOfPoints();

        auto mapper1_t = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper1_t->SetInputData(polyData);
        tibia_cutactor1 = vtkSmartPointer<vtkActor>::New();
        tibia_cutactor1->SetMapper(mapper1_t);

        auto mapper3_t = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper3_t->SetInputData(polyData);
        tibia_cutactor3 = vtkSmartPointer<vtkActor>::New();
        tibia_cutactor3->SetMapper(mapper3_t);

        auto polyData2 = cutTibia(m_tibiaPlane2, tibTransPolydata2->GetOutput(), combinedTransformt2);

        qDebug()<<" cutting "<< polyData2->GetNumberOfPoints();

        auto mapper2_t = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper2_t->SetInputData(polyData2);
        tibia_cutactor2 = vtkSmartPointer<vtkActor>::New();
        tibia_cutactor2->SetMapper(mapper2_t);


        if(cut_status == true){
            renderer1->RemoveActor(tibia_cutactor1);
            renderer2->RemoveActor(tibia_cutactor2);
            renderer3->RemoveActor(tibia_cutactor3);

            renderer1->AddActor(tibia_cutactor1);
            renderer2->AddActor(tibia_cutactor2);
            renderer3->AddActor(tibia_cutactor3);
        }

        //        tibia_cutactor1->SetVisibility(false);
        //        tibia_cutactor2->SetVisibility(false);
        //        tibia_cutactor3->SetVisibility(false);
        medialProximalResectionDepth = m_objKinematics->Tibia_medialProximalResectionDepth.toDouble();
        lateralProximalResectionDepth = m_objKinematics->Tibia_lateralProximalResectionDepth.toDouble();


    }

}



void GapBalProcessing::slotFromUiCut(int index_cut)
{
    //    qDebug()<<" index_cut "<<index_cut % 2  ;


    //    if(index_cut % 2 == 0)
    //    {
    //        qDebug()<<" index cut 0 ";

    //        cut_status = true;

    //    }else{


    //    }

}



void GapBalProcessing::applyTransformationToPoints( const QVector<Point3D> &femurPoints,  const Eigen::Matrix4d& FemurtransformMatrix,
                                                    const QVector<Point3D> &tibiaPoints, const Eigen::Matrix4d& TibiatransformMatrix, int mode)
{
    SPDLOG_INFO("applyTransformationToPoints");
    qDebug() << "Inside the transformation function";

    if(mode == 1) // flexion
    {
        SPDLOG_INFO("applyTransformationToPoints flexion");
        int femurCount = std::min(8, femurPoints.size());
        for (int i = 0; i < femurCount; ++i)
        {
            Eigen::Vector4d pt(femurPoints[i].x, femurPoints[i].y, femurPoints[i].z, 1.0);
            Eigen::Vector4d transformed = FemurtransformMatrix * pt;

            landmarks_Flex[i][0] = transformed[0];
            landmarks_Flex[i][1] = transformed[1];
            landmarks_Flex[i][2] = transformed[2];
        }

        int tibiaCount = std::min(6, tibiaPoints.size());
        for (int i = 0; i < tibiaCount; ++i)
        {
            Eigen::Vector4d pt(tibiaPoints[i].x, tibiaPoints[i].y, tibiaPoints[i].z, 1.0);
            Eigen::Vector4d transformed = TibiatransformMatrix * pt;

            int idx = i + 8;  // Start filling from landmarks[8]
            landmarks_Flex[idx][0] = transformed[0];
            landmarks_Flex[idx][1] = transformed[1];
            landmarks_Flex[idx][2] = transformed[2];
        }

        for (int i = 0; i < 14; ++i)
        {
            qDebug() << "landmarks_Flex " << i << ": ("
                     << landmarks_Flex[i][0] << ", "
                     << landmarks_Flex[i][1] << ", "
                     << landmarks_Flex[i][2] << ")";
        }

        for (int i = 0; i < 14; ++i)
        {
            double pos[3] = { landmarks_Flex[i][0], landmarks_Flex[i][1], landmarks_Flex[i][2] };

            vtkSmartPointer<vtkActor> m_regPtActors = vtkSmartPointer<vtkActor>::New();
            m_regPtActors = createSphereActor(pos, 2.5, 1.0, 0.0, 0.0);
            m_regPtActorAssembly2->AddPart(m_regPtActors);
        }
        renderer2->AddActor(m_regPtActorAssembly2); // Red spheres
        m_regPtActorAssembly2->SetVisibility(false);


        //hip - knee
        vtkSmartPointer<vtkLineSource> lineSource_mechaxis = vtkSmartPointer<vtkLineSource>::New();
        lineSource_mechaxis->SetPoint1(landmarks_Flex[0][0] ,landmarks_Flex[0][1] , landmarks_Flex[0][2] );
        lineSource_mechaxis->SetPoint2(landmarks_Flex[1][0],landmarks_Flex[1][1] , landmarks_Flex[1][2] );
        lineSource_mechaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_mechaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_mechaxis->SetInputConnection(lineSource_mechaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_mechaxis = vtkSmartPointer<vtkActor>::New();
        actor_mechaxis->SetMapper(mapper_mechaxis);
        actor_mechaxis->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_mechaxis->GetProperty()->SetLineWidth(3);

        //epicondylar axis

        vtkSmartPointer<vtkLineSource> lineSource_epaxis = vtkSmartPointer<vtkLineSource>::New();
        lineSource_epaxis->SetPoint1(landmarks_Flex[2][0] ,landmarks_Flex[2][1] , landmarks_Flex[2][2] );
        lineSource_epaxis->SetPoint2(landmarks_Flex[3][0] ,landmarks_Flex[3][1], landmarks_Flex[3][2] );
        lineSource_epaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_epaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_epaxis->SetInputConnection(lineSource_epaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_epaxis = vtkSmartPointer<vtkActor>::New();
        actor_epaxis->SetMapper(mapper_epaxis);
        actor_epaxis->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_epaxis->GetProperty()->SetLineWidth(3);


        //distal axis

        vtkSmartPointer<vtkLineSource> lineSource_disaxis = vtkSmartPointer<vtkLineSource>::New();
        lineSource_disaxis->SetPoint1(landmarks_Flex[4][0] ,landmarks_Flex[4][1] , landmarks_Flex[4][2] );
        lineSource_disaxis->SetPoint2(landmarks_Flex[5][0] ,landmarks_Flex[5][1] , landmarks_Flex[5][2]);
        lineSource_disaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_disaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_disaxis->SetInputConnection(lineSource_disaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_disaxis = vtkSmartPointer<vtkActor>::New();
        actor_disaxis->SetMapper(mapper_disaxis);
        actor_disaxis->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_disaxis->GetProperty()->SetLineWidth(4);

        //pos axis

        vtkSmartPointer<vtkLineSource> lineSource_posaxis = vtkSmartPointer<vtkLineSource>::New();
        lineSource_posaxis->SetPoint1(landmarks_Flex[6][0] ,landmarks_Flex[6][1] , landmarks_Flex[6][2] );
        lineSource_posaxis->SetPoint2(landmarks_Flex[7][0] ,landmarks_Flex[7][1] , landmarks_Flex[7][2] );
        lineSource_posaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_posaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_posaxis->SetInputConnection(lineSource_posaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_posaxis = vtkSmartPointer<vtkActor>::New();
        actor_posaxis->SetMapper(mapper_posaxis);
        actor_posaxis->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_posaxis->GetProperty()->SetLineWidth(3);


        //tcenter-anklecenter

        vtkSmartPointer<vtkLineSource> lineSource_tibaxis = vtkSmartPointer<vtkLineSource>::New();

        Point3D anklecenter = {
            (landmarks_Flex[9][0] + landmarks_Flex[10][0]) / 2.0,
            (landmarks_Flex[9][1] + landmarks_Flex[10][1]) / 2.0,
            (landmarks_Flex[9][2] + landmarks_Flex[10][2]) / 2.0
        };



        lineSource_tibaxis->SetPoint1(landmarks_Flex[8][0] ,landmarks_Flex[8][1] , landmarks_Flex[8][2] );
        lineSource_tibaxis->SetPoint2(anklecenter.x ,anklecenter.y, anklecenter.z );
        lineSource_tibaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_tibaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_tibaxis->SetInputConnection(lineSource_tibaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_tibaxis = vtkSmartPointer<vtkActor>::New();
        actor_tibaxis->SetMapper(mapper_tibaxis);
        actor_tibaxis->GetProperty()->SetColor(0.0, 0.0, 1.0);
        actor_tibaxis->GetProperty()->SetLineWidth(3);


        //plateuaxis

        vtkSmartPointer<vtkLineSource> lineSource_plataxis = vtkSmartPointer<vtkLineSource>::New();

        lineSource_plataxis->SetPoint1(landmarks_Flex[11][0] ,landmarks_Flex[11][1] , landmarks_Flex[11][2] );
        lineSource_plataxis->SetPoint2(landmarks_Flex[12][0] ,landmarks_Flex[12][1], landmarks_Flex[12][2] );
        lineSource_plataxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_plataxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_plataxis->SetInputConnection(lineSource_plataxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_plataxis = vtkSmartPointer<vtkActor>::New();
        actor_plataxis->SetMapper(mapper_plataxis);
        actor_plataxis->GetProperty()->SetColor(0.0, 0.0, 1.0);
        actor_plataxis->GetProperty()->SetLineWidth(3);




        femurAssembly_lineactorsFlex->AddPart(actor_mechaxis);
        femurAssembly_lineactorsFlex->AddPart(actor_epaxis);
        femurAssembly_lineactorsFlex->AddPart(actor_disaxis);
        femurAssembly_lineactorsFlex->AddPart(actor_posaxis);

        tibiaAssembly_lineactorsFlex->AddPart(actor_tibaxis);
        tibiaAssembly_lineactorsFlex->AddPart(actor_plataxis);


        renderer2->AddActor(femurAssembly_lineactorsFlex);
        renderer2->AddActor(tibiaAssembly_lineactorsFlex);


        femurAssembly_lineactorsFlex->SetVisibility(false);
        tibiaAssembly_lineactorsFlex->SetVisibility(false);

    }
    else  // extension
    {
        SPDLOG_INFO("applyTransformationToPoints extension");
        int femurCount = std::min(8, femurPoints.size());
        for (int i = 0; i < femurCount; ++i)
        {
            Eigen::Vector4d pt(femurPoints[i].x, femurPoints[i].y, femurPoints[i].z, 1.0);
            Eigen::Vector4d transformed = FemurtransformMatrix * pt;

            landmarks_Ex[i][0] = transformed[0];
            landmarks_Ex[i][1] = transformed[1];
            landmarks_Ex[i][2] = transformed[2];
        }

        int tibiaCount = std::min(6, tibiaPoints.size());
        for (int i = 0; i < tibiaCount; ++i)
        {
            Eigen::Vector4d pt(tibiaPoints[i].x, tibiaPoints[i].y, tibiaPoints[i].z, 1.0);
            Eigen::Vector4d transformed = TibiatransformMatrix * pt;

            int idx = i + 8;  // Start filling from landmarks[8]
            landmarks_Ex[idx][0] = transformed[0];
            landmarks_Ex[idx][1] = transformed[1];
            landmarks_Ex[idx][2] = transformed[2];
        }

        for (int i = 0; i < 14; ++i)
        {
            qDebug() << "landmarks_Ex " << i << ": ("
                     << landmarks_Ex[i][0] << ", "
                     << landmarks_Ex[i][1] << ", "
                     << landmarks_Ex[i][2] << ")";
        }

        for (int i = 0; i < 14; ++i)
        {
            double pos[3] = { landmarks_Ex[i][0], landmarks_Ex[i][1], landmarks_Ex[i][2] };

            vtkSmartPointer<vtkActor> m_regPtActors = vtkSmartPointer<vtkActor>::New();
            m_regPtActors = createSphereActor(pos, 2.5, 1.0, 0.0, 0.0);
            m_regPtActorAssembly1->AddPart(m_regPtActors);
            m_regPtActorAssembly3->AddPart(m_regPtActors);

        }
        renderer1->AddActor(m_regPtActorAssembly1); // Red spheres
        m_regPtActorAssembly1->SetVisibility(false);
        renderer3->AddActor(m_regPtActorAssembly3); // Red spheres
        m_regPtActorAssembly3->SetVisibility(false);


        //hip - knee
        vtkSmartPointer<vtkLineSource> lineSource_mechaxis = vtkSmartPointer<vtkLineSource>::New();
        lineSource_mechaxis->SetPoint1(landmarks_Ex[0][0] ,landmarks_Ex[0][1] , landmarks_Ex[0][2] );
        lineSource_mechaxis->SetPoint2(landmarks_Ex[1][0],landmarks_Ex[1][1] , landmarks_Ex[1][2] );
        lineSource_mechaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_mechaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_mechaxis->SetInputConnection(lineSource_mechaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_mechaxis = vtkSmartPointer<vtkActor>::New();
        actor_mechaxis->SetMapper(mapper_mechaxis);
        actor_mechaxis->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_mechaxis->GetProperty()->SetLineWidth(3);

        //epicondylar axis

        vtkSmartPointer<vtkLineSource> lineSource_epaxis = vtkSmartPointer<vtkLineSource>::New();
        lineSource_epaxis->SetPoint1(landmarks_Ex[2][0] ,landmarks_Ex[2][1] , landmarks_Ex[2][2] );
        lineSource_epaxis->SetPoint2(landmarks_Ex[3][0] ,landmarks_Ex[3][1], landmarks_Ex[3][2] );
        lineSource_epaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_epaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_epaxis->SetInputConnection(lineSource_epaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_epaxis = vtkSmartPointer<vtkActor>::New();
        actor_epaxis->SetMapper(mapper_epaxis);
        actor_epaxis->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_epaxis->GetProperty()->SetLineWidth(3);


        //distal axis

        vtkSmartPointer<vtkLineSource> lineSource_disaxis = vtkSmartPointer<vtkLineSource>::New();
        lineSource_disaxis->SetPoint1(landmarks_Ex[4][0] ,landmarks_Ex[4][1] , landmarks_Ex[4][2] );
        lineSource_disaxis->SetPoint2(landmarks_Ex[5][0] ,landmarks_Ex[5][1] , landmarks_Ex[5][2]);
        lineSource_disaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_disaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_disaxis->SetInputConnection(lineSource_disaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_disaxis = vtkSmartPointer<vtkActor>::New();
        actor_disaxis->SetMapper(mapper_disaxis);
        actor_disaxis->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_disaxis->GetProperty()->SetLineWidth(3);

        //pos axis

        vtkSmartPointer<vtkLineSource> lineSource_posaxis = vtkSmartPointer<vtkLineSource>::New();
        lineSource_posaxis->SetPoint1(landmarks_Ex[6][0] ,landmarks_Ex[6][1] , landmarks_Ex[6][2] );
        lineSource_posaxis->SetPoint2(landmarks_Ex[7][0] ,landmarks_Ex[7][1] , landmarks_Ex[7][2] );
        lineSource_posaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_posaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_posaxis->SetInputConnection(lineSource_posaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_posaxis = vtkSmartPointer<vtkActor>::New();
        actor_posaxis->SetMapper(mapper_posaxis);
        actor_posaxis->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_posaxis->GetProperty()->SetLineWidth(3);


        //tcenter-anklecenter

        vtkSmartPointer<vtkLineSource> lineSource_tibaxis = vtkSmartPointer<vtkLineSource>::New();

        Point3D anklecenter = {
            (landmarks_Ex[9][0] + landmarks_Ex[10][0]) / 2.0,
            (landmarks_Ex[9][1] + landmarks_Ex[10][1]) / 2.0,
            (landmarks_Ex[9][2] + landmarks_Ex[10][2]) / 2.0
        };



        lineSource_tibaxis->SetPoint1(landmarks_Ex[8][0] ,landmarks_Ex[8][1] , landmarks_Ex[8][2] );
        lineSource_tibaxis->SetPoint2(anklecenter.x ,anklecenter.y, anklecenter.z );
        lineSource_tibaxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_tibaxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_tibaxis->SetInputConnection(lineSource_tibaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_tibaxis = vtkSmartPointer<vtkActor>::New();
        actor_tibaxis->SetMapper(mapper_tibaxis);
        actor_tibaxis->GetProperty()->SetColor(0.0, 0.0, 1.0);
        actor_tibaxis->GetProperty()->SetLineWidth(3);


        //plateuaxis

        vtkSmartPointer<vtkLineSource> lineSource_plataxis = vtkSmartPointer<vtkLineSource>::New();

        lineSource_plataxis->SetPoint1(landmarks_Ex[11][0] ,landmarks_Ex[11][1] , landmarks_Ex[11][2] );
        lineSource_plataxis->SetPoint2(landmarks_Ex[12][0] ,landmarks_Ex[12][1], landmarks_Ex[12][2] );
        lineSource_plataxis->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper_plataxis = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_plataxis->SetInputConnection(lineSource_plataxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_plataxis = vtkSmartPointer<vtkActor>::New();
        actor_plataxis->SetMapper(mapper_plataxis);
        actor_plataxis->GetProperty()->SetColor(0.0, 0.0, 1.0);
        actor_plataxis->GetProperty()->SetLineWidth(3);



        //for renderer 3 due to glitch

        vtkSmartPointer<vtkPolyDataMapper> mapper_mechaxis_new = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_mechaxis_new->SetInputConnection(lineSource_mechaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_mechaxis_new = vtkSmartPointer<vtkActor>::New();
        actor_mechaxis_new->SetMapper(mapper_mechaxis_new);
        actor_mechaxis_new->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_mechaxis_new->GetProperty()->SetLineWidth(3);


        vtkSmartPointer<vtkPolyDataMapper> mapper_epaxis_new = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_epaxis_new->SetInputConnection(lineSource_epaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_epaxis_new = vtkSmartPointer<vtkActor>::New();
        actor_epaxis_new->SetMapper(mapper_epaxis_new);
        actor_epaxis_new->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_epaxis_new->GetProperty()->SetLineWidth(3);

        vtkSmartPointer<vtkPolyDataMapper> mapper_disaxis_new = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_disaxis_new->SetInputConnection(lineSource_disaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_disaxis_new = vtkSmartPointer<vtkActor>::New();
        actor_disaxis_new->SetMapper(mapper_disaxis_new);
        actor_disaxis_new->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_disaxis_new->GetProperty()->SetLineWidth(3);

        vtkSmartPointer<vtkPolyDataMapper> mapper_posaxis_new = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_posaxis_new->SetInputConnection(lineSource_posaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_posaxis_new = vtkSmartPointer<vtkActor>::New();
        actor_posaxis_new->SetMapper(mapper_posaxis_new);
        actor_posaxis_new->GetProperty()->SetColor(1.0, 0.0, 0.0);
        actor_posaxis_new->GetProperty()->SetLineWidth(3);


        vtkSmartPointer<vtkPolyDataMapper> mapper_tibaxis_new = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_tibaxis_new->SetInputConnection(lineSource_tibaxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_tibaxis_new = vtkSmartPointer<vtkActor>::New();
        actor_tibaxis_new->SetMapper(mapper_tibaxis_new);
        actor_tibaxis_new->GetProperty()->SetColor(0.0, 0.0, 1.0);
        actor_tibaxis_new->GetProperty()->SetLineWidth(3);

        vtkSmartPointer<vtkPolyDataMapper> mapper_plataxis_new = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper_plataxis_new->SetInputConnection(lineSource_plataxis->GetOutputPort());

        vtkSmartPointer<vtkActor> actor_plataxis_new = vtkSmartPointer<vtkActor>::New();
        actor_plataxis_new->SetMapper(mapper_plataxis_new);
        actor_plataxis_new->GetProperty()->SetColor(0.0, 0.0, 1.0);
        actor_plataxis_new->GetProperty()->SetLineWidth(3);


        ///assembly creation

        femurAssembly_lineactorsExt->AddPart(actor_mechaxis);
        femurAssembly_lineactorsExt->AddPart(actor_epaxis);
        femurAssembly_lineactorsExt->AddPart(actor_disaxis);
        femurAssembly_lineactorsExt->AddPart(actor_posaxis);

        tibiaAssembly_lineactorsExt->AddPart(actor_tibaxis);
        tibiaAssembly_lineactorsExt->AddPart(actor_plataxis);

        femurAssembly_lineactorsExt2->AddPart(actor_mechaxis_new);
        femurAssembly_lineactorsExt2->AddPart(actor_epaxis_new);
        femurAssembly_lineactorsExt2->AddPart(actor_disaxis_new);
        femurAssembly_lineactorsExt2->AddPart(actor_posaxis_new);

        tibiaAssembly_lineactorsExt2->AddPart(actor_tibaxis_new);
        tibiaAssembly_lineactorsExt2->AddPart(actor_plataxis_new);

        renderer1->AddActor(femurAssembly_lineactorsExt);
        renderer3->AddActor(femurAssembly_lineactorsExt2);
        renderer1->AddActor(tibiaAssembly_lineactorsExt);
        renderer3->AddActor(tibiaAssembly_lineactorsExt2);

        femurAssembly_lineactorsExt->SetVisibility(false);
        femurAssembly_lineactorsExt2->SetVisibility(false);
        tibiaAssembly_lineactorsExt->SetVisibility(false);
        tibiaAssembly_lineactorsExt2->SetVisibility(false);

    }
}

void GapBalProcessing::CalculateExternalInternalRotation(double flexed_landmarks[16][3])
{

    SPDLOG_INFO("CalculateExternalInternalRotation");

    Eigen::Vector3d hip(flexed_landmarks[0]);
    Eigen::Vector3d femurKnee(flexed_landmarks[1]);
    Eigen::Vector3d tibiaKnee(flexed_landmarks[8]);
    Eigen::Vector3d medialMalleolus(flexed_landmarks[9]);
    Eigen::Vector3d lateralMalleolus(flexed_landmarks[10]);
    Eigen::Vector3d ankle = (medialMalleolus + lateralMalleolus) / 2.0;
    Eigen::Vector3d medialEpicondyle(flexed_landmarks[2]);
    Eigen::Vector3d lateralEpicondyle(flexed_landmarks[3]);
    Eigen::Vector3d medialPlateau(flexed_landmarks[11]);
    Eigen::Vector3d lateralPlateau(flexed_landmarks[12]);


    Eigen::Vector3d femurAxis = (hip - femurKnee).normalized();
    Eigen::Vector3d tibiaAxis = (ankle - tibiaKnee).normalized();


    Eigen::Vector3d epicondylarLine = (lateralEpicondyle - medialEpicondyle).normalized();
    Eigen::Vector3d plateauLine = (lateralPlateau - medialPlateau).normalized();

    auto projectToPlane = [](const Eigen::Vector3d& v, const Eigen::Vector3d& normal) {
        return (v - normal * v.dot(normal)).normalized();
    };


    Eigen::Vector3d projEpicondylar = projectToPlane(epicondylarLine, femurAxis);
    Eigen::Vector3d projPlateau = projectToPlane(plateauLine, tibiaAxis);


    Eigen::Vector3d femurY = projEpicondylar;
    Eigen::Vector3d femurZ = femurAxis;
    Eigen::Vector3d femurX = femurY.cross(femurZ).normalized();

    Eigen::Vector3d tibiaY = projPlateau;
    Eigen::Vector3d tibiaZ = tibiaAxis;
    Eigen::Vector3d tibiaX = tibiaY.cross(tibiaZ).normalized();

    signedEpicondylarAngle = signedAngle(epicondylarLine, projEpicondylar, femurAxis);
    signedPlateauAngle    = signedAngle(plateauLine, projPlateau, tibiaAxis);

    signedEpicondylarAngle = std::round(signedEpicondylarAngle * 100.0) / 100.0;
    signedPlateauAngle = std::round(signedPlateauAngle * 100.0) / 100.0;

    // Interpretations
    epicondylarInterpretation = (signedEpicondylarAngle < 0) ?
                "Ext" :
                "Int";

    plateauInterpretation = (signedPlateauAngle < 0) ?
                "Ext" :
                "Int";

    // Output
    qDebug() << "Signed Epicondylar Angle: " << signedEpicondylarAngle << "degrees";
    qDebug() << "Interpretation: " << epicondylarInterpretation;
    qDebug() << "Signed Plateau Angle: " << signedPlateauAngle << "degrees";
    qDebug() << "Interpretation: " << plateauInterpretation;


    CommonStorage::instance().setFemurRotation(signedEpicondylarAngle,0);
    CommonStorage::instance().setTibiaRotation(signedPlateauAngle,0);
    CommonStorage::instance().setFemurRotationType(epicondylarInterpretation);
    CommonStorage::instance().setTibiaRotationType(plateauInterpretation);
    emit signalCaptureboolchange();



}


double GapBalProcessing::signedAngle(const Eigen::Vector3d& v1, const Eigen::Vector3d& v2, const Eigen::Vector3d& refNormal) {
    Eigen::Vector3d cross = v1.cross(v2);
    double angle = std::atan2(cross.norm(), v1.dot(v2));  // unsigned angle in radians
    double sign = (cross.dot(refNormal) >= 0.0) ? 1.0 : -1.0;
    return angle * sign * 180.0 / M_PI;  // convert to degrees
}




void GapBalProcessing :: Render1CameraView(){



    interactor_tka[0] =vtkSmartPointer<vtkRenderWindowInteractor>::New();
    style_1[0] = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
    customstyle[0] =  vtkSmartPointer<TKACustomInteractorStyle>::New();
    interactor_tka[0]->SetRenderWindow(renderer1->GetRenderWindow());
    interactor_tka[0]->SetInteractorStyle(customstyle[0]);


    SPDLOG_INFO("Render1CameraView");


    vtkSmartPointer<vtkCamera> camera = renderer1->GetActiveCamera();
    renderer1->ResetCamera();

    double focalPoint[3] = {femurPoints3D[1].x ,femurPoints3D[1].y ,femurPoints3D[1].z};


    double epicondyleAxis[3] = {
        (femurPoints3D[3].x) - (femurPoints3D[2].x),
        (femurPoints3D[3].y) - (femurPoints3D[2].y),
        (femurPoints3D[3].z) - (femurPoints3D[2].z)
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
        ((femurPoints3D[7].x) + (femurPoints3D[6].x)) / 2.0,
        ((femurPoints3D[7].y) + (femurPoints3D[6].y)) / 2.0,
        ((femurPoints3D[7].z) + (femurPoints3D[6].z)) / 2.0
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


    double elevationOffset = 250.0;

    camera->GetPosition(cameraPosition);


    camera->GetViewUp(viewUpVector);


    /*    double*/ norm = sqrt(viewUpVector[0] * viewUpVector[0] +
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


    double zoomViewAngle = 30.0;
    camera->SetViewAngle(zoomViewAngle);


    camera->OrthogonalizeViewUp();
    double position[3];
    camera->GetPosition(position);
    camera->GetFocalPoint(focalPoint);
    camera->GetViewUp(viewUp);

    vtkMath::Normalize(viewUp);

    double distance = 30.0;

    double newPosition[3] = {
        position[0] + viewUp[0] * distance,
        position[1] + viewUp[1] * distance,
        position[2] + viewUp[2] * distance
    };

    vtkCamera* cam = renderer1->GetActiveCamera();

    cam->GetPosition(customstyle[0]->InitialPosition);
    cam->GetFocalPoint(customstyle[0]->InitialFocalPoint);
    cam->GetViewUp(customstyle[0]->viewUpDir);

    double clipRange[2];
    cam->GetClippingRange(clipRange);
    customstyle[0]->initialnearclip = clipRange[0];
    customstyle[0]->initialfarclip = clipRange[1];

    customstyle[0]->initialzoom = cam->GetViewAngle();
    customstyle[0]->initialScale = cam->GetParallelScale();

    customstyle[0]->initialRoll = cam->GetRoll();

    customstyle[0]->useParallelProjection = cam->GetParallelProjection();

    interactor_tka[0]->Initialize();
    renderer1->ResetCameraClippingRange();
    renderer1->GetRenderWindow()->Render();



}



void GapBalProcessing :: Render2CameraView(){


    interactor_tka[1] =vtkSmartPointer<vtkRenderWindowInteractor>::New();
    style_1[1] = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
    customstyle[1] =  vtkSmartPointer<TKACustomInteractorStyle>::New();
    interactor_tka[1]->SetRenderWindow(renderer2->GetRenderWindow());
    interactor_tka[1]->SetInteractorStyle(customstyle[1]);

    SPDLOG_INFO("Render2CameraView");

    vtkSmartPointer<vtkCamera> camera = renderer2->GetActiveCamera();
    renderer2->ResetCamera();

    double focalPoint[3] = {femurPoints3D[1].x ,femurPoints3D[1].y ,femurPoints3D[1].z};


    double epicondyleAxis[3] = {
        (femurPoints3D[3].x) - (femurPoints3D[2].x),
        (femurPoints3D[3].y) - (femurPoints3D[2].y),
        (femurPoints3D[3].z) - (femurPoints3D[2].z)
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
        ((femurPoints3D[7].x) + (femurPoints3D[6].x)) / 2.0,
        ((femurPoints3D[7].y) + (femurPoints3D[6].y)) / 2.0,
        ((femurPoints3D[7].z) + (femurPoints3D[6].z)) / 2.0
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




    camera->SetPosition(cameraPosition);
    camera->SetFocalPoint(focalPoint);
    camera->SetViewUp(-viewUpVector[0], -viewUpVector[1], -viewUpVector[2]);

    //    camera->SetViewAngle(70);
    camera->SetViewAngle(55);
    camera->SetClippingRange(0.1, 2000.0);

    // camera->Elevation(-30);

    vtkCamera* cam2 = renderer2->GetActiveCamera();


    cam2->GetPosition(customstyle[1]->InitialPosition);
    cam2->GetFocalPoint(customstyle[1]->InitialFocalPoint);
    cam2->GetViewUp(customstyle[1]->viewUpDir);

    double clipRange[2];
    cam2->GetClippingRange(clipRange);
    customstyle[1]->initialnearclip = clipRange[0];
    customstyle[1]->initialfarclip = clipRange[1];

    customstyle[1]->initialzoom = cam2->GetViewAngle();              // perspective
    customstyle[1]->initialScale = cam2->GetParallelScale();         // parallel

    customstyle[1]->initialRoll = cam2->GetRoll();                   // optional
    //    customstyle[0]->initialElevation = cam->GetElevation();         // optional
    //    customstyle[0]->initialAzimuth = cam->GetAzimuth();             // optional

    customstyle[1]->useParallelProjection = cam2->GetParallelProjection();  // restore projection mode

    interactor_tka[1]->Initialize();
    renderer2->ResetCameraClippingRange();
    renderer2->GetRenderWindow()->Render();



}



void GapBalProcessing :: Render3CameraView(){

    interactor_tka[2] =vtkSmartPointer<vtkRenderWindowInteractor>::New();
    style_1[2] = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
    customstyle[2] =  vtkSmartPointer<TKACustomInteractorStyle>::New();
    interactor_tka[2]->SetRenderWindow(renderer3->GetRenderWindow());
    interactor_tka[2]->SetInteractorStyle(customstyle[2]);



    SPDLOG_INFO("Render3CameraView");

    vtkSmartPointer<vtkCamera> camera = renderer3->GetActiveCamera();
    renderer3->ResetCamera();

    double focalPoint[3] = {
        femurPoints3D[1].x,
        femurPoints3D[1].y,
        femurPoints3D[1].z
    };

    double epicondyleAxis[3] = {
        femurPoints3D[3].x - femurPoints3D[2].x,
        femurPoints3D[3].y - femurPoints3D[2].y,
        femurPoints3D[3].z - femurPoints3D[2].z
    };
    double norm = sqrt(epicondyleAxis[0]*epicondyleAxis[0] + epicondyleAxis[1]*epicondyleAxis[1] + epicondyleAxis[2]*epicondyleAxis[2]);
    epicondyleAxis[0] /= norm;
    epicondyleAxis[1] /= norm;
    epicondyleAxis[2] /= norm;

    epicondyleAxis[0] *= -1;
    epicondyleAxis[1] *= -1;
    epicondyleAxis[2] *= -1;

    double cameraDistance = 200.0;
    double cameraPosition[3] = {
        focalPoint[0] + cameraDistance * epicondyleAxis[0],
        focalPoint[1] + cameraDistance * epicondyleAxis[1],
        focalPoint[2] + cameraDistance * epicondyleAxis[2]
    };

    double mechAxis[3] = {
        femurPoints3D[0].x - femurPoints3D[1].x,
        femurPoints3D[0].y - femurPoints3D[1].y,
        femurPoints3D[0].z - femurPoints3D[1].z
    };
    norm = sqrt(mechAxis[0]*mechAxis[0] + mechAxis[1]*mechAxis[1] + mechAxis[2]*mechAxis[2]);
    mechAxis[0] /= norm;
    mechAxis[1] /= norm;
    mechAxis[2] /= norm;

    camera->SetPosition(cameraPosition);
    camera->SetFocalPoint(focalPoint);
    camera->SetViewUp(mechAxis);




    camera->SetViewAngle(62);
    camera->SetClippingRange(0.1, 2000.0);
    camera->OrthogonalizeViewUp();

    vtkCamera* cam3 = renderer3->GetActiveCamera();

    cam3->GetPosition(customstyle[2]->InitialPosition);
    cam3->GetFocalPoint(customstyle[2]->InitialFocalPoint);
    cam3->GetViewUp(customstyle[2]->viewUpDir);

    double clipRange[2];
    cam3->GetClippingRange(clipRange);
    customstyle[2]->initialnearclip = clipRange[0];
    customstyle[2]->initialfarclip = clipRange[1];

    customstyle[2]->initialzoom = cam3->GetViewAngle();
    customstyle[2]->initialScale = cam3->GetParallelScale();
    customstyle[2]->initialRoll = cam3->GetRoll();


    customstyle[2]->useParallelProjection = cam3->GetParallelProjection();

    interactor_tka[2]->Initialize();
    renderer3->ResetCameraClippingRange();
    renderer3->GetRenderWindow()->Render();



}
void GapBalProcessing::slotclipsliceno(int femslice, int tibslice, int femhip, int tibankle)
{

    SPDLOG_INFO("slotclipsliceno");

    femsliceno = femslice;
    tibsliceno = tibslice;
    femurhipno = femhip;
    tibankleno= tibankle;


    loadBones(femur_imagebased_stl, 0);
    loadBones(tibia_imagebased_stl, 1);
    qDebug()<<"slotclipsliceno"<<femsliceno<<tibsliceno<<femurhipno<<tibankleno;
}



void GapBalProcessing::slotpatientChkboxSelected(QString patselected)
{
    SPDLOG_INFO("slotpatientChkboxSelected");

    m_qstratientselected= patselected;
}
