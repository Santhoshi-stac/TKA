#include "ImplantPlanesLoader.h"
#include "vtkLinearExtrusionFilter.h"
#include <vtkProperty.h>
#include <vtkFeatureEdges.h>




ImplantPlanesLoader::ImplantPlanesLoader(QWidget *parent) : QWidget(parent)
{
     SPDLOG_INFO("ImplantPlanesLoader ");
    qDebug()<<" implant planes loading class ";

    m_objKinematics = new KinematicsGapBal();



}

//Function to load the stl implants
//void ImplantPlanesLoader::AssiginingSTLReaders_Fem(QString Femurpath)
//{
//    //Femoral implant load
//    stlReader_Femur->SetFileName(Femurpath.toStdString().c_str());
//    stlReader_Femur->Update();
//}


//void ImplantPlanesLoader::AssiginingSTLReaders_Tib(QString Tibiapath)
//{
//    //Tibial implant load
//    stlReader_Tibia->SetFileName(Tibiapath.toStdString().c_str());
//    stlReader_Tibia->Update();
//}

//vtkSmartPointer<vtkActor> ImplantPlanesLoader::createPlanes(double length, double width)
//{
//    vtkSmartPointer<vtkPlaneSource> planeSource = vtkSmartPointer<vtkPlaneSource>::New();
//    planeSource->SetOrigin(-length / 2.0, -width / 2.0, 0.0);
//    planeSource->SetPoint1(length / 2.0, -width / 2.0, 0.0);
//    planeSource->SetPoint2(-length / 2.0, width / 2.0, 0.0);
//    planeSource->Update();

//    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper->SetInputConnection(planeSource->GetOutputPort());

//    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
//    actor->SetMapper(mapper);
//    actor->GetProperty()->SetColor(1,0,0);

//    return actor;

//}

//std::vector<vtkSmartPointer<vtkAssembly> > ImplantPlanesLoader::LoadImplantPlanes()
//{
//    /// drawing planes
//    vtkSmartPointer<vtkPlaneSource> distalPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
//    vtkSmartPointer<vtkPlaneSource> anteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
//    vtkSmartPointer<vtkPlaneSource> posteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
//    if (edgePoints_fem->GetNumberOfPoints() == 0) {
//        qDebug()<<"imagbased mode in gap balancing";
//        edgePointsbb_fem= femur_plane_bb;
//    } else if (edgePoints_fem->GetNumberOfPoints() != 0){
//        qDebug()<<"imagless mode in gap balancing";
//        edgePointsbb_fem= edgePoints_fem;

//    }

//    for (vtkIdType i = 0; i < edgePoints_fem->GetNumberOfPoints(); i++)
//    {
//        double point[3];
//        edgePoints_fem->GetPoint(i, point);

//        if (i == 0)
//        {
//            posteriorPlaneSource->SetOrigin(point[0], point[1] - impThick_post, point[2]);
//            posteriorPlaneSourcebb->SetOrigin(point[0], point[1], point[2]);

//        }
//        else if (i == 1)
//        {
//            distalPlaneSource_fem->SetPoint1(point[0], point[1], point[2] + impThick_dist);
//            posteriorPlaneSource->SetPoint2(point[0], point[1] - impThick_post, point[2]);

//            distalPlaneSourcebb->SetPoint1(point[0], point[1], point[2]);
//            posteriorPlaneSourcebb->SetPoint2(point[0], point[1], point[2]);
//        }
//        else if (i == 2)
//        {
//            distalPlaneSource_fem->SetOrigin(point[0], point[1], point[2] + impThick_dist);
//            anteriorPlaneSource->SetPoint1(point[0], point[1] + impThick_ant, point[2]);

//            distalPlaneSourcebb->SetOrigin(point[0], point[1], point[2]);
//            anteriorPlaneSourcebb->SetPoint1(point[0], point[1], point[2]);
//        }
//        else if (i == 4)
//        {
//            posteriorPlaneSource->SetPoint1(point[0], point[1] - impThick_post, point[2]);
//            posteriorPlaneSourcebb->SetPoint1(point[0], point[1], point[2]);
//        }
//        else if (i == 5)
//        {
//            anteriorPlaneSource->SetPoint2(point[0], point[1] + impThick_ant, point[2]);
//            anteriorPlaneSourcebb->SetPoint2(point[0], point[1], point[2]);
//        }
//        else if (i == 6)
//        {
//            distalPlaneSource_fem->SetPoint2(point[0], point[1], point[2] + impThick_dist);
//            anteriorPlaneSource->SetOrigin(point[0], point[1] + impThick_ant, point[2]);

//            distalPlaneSourcebb->SetPoint2(point[0], point[1], point[2]);
//            anteriorPlaneSourcebb->SetOrigin(point[0], point[1], point[2]);
//        }
//    }

//    distalPlaneSource_fem->Update();
//    anteriorPlaneSource->Update();
//    posteriorPlaneSource->Update();

//    double distPlaneCenter[3]; distalPlaneSource_fem->GetCenter(distPlaneCenter);
//    double antPlaneCenter[3]; anteriorPlaneSource->GetCenter(antPlaneCenter);
//    double postPlaneCenter[3]; posteriorPlaneSource->GetCenter(postPlaneCenter);

//    //chamfer cuts
//    anteriorDistalChamferPlaneSource = drawAnteriorDistalChamferPlane(
//                anteriorPlaneSource, distalPlaneSource_fem, impXLength_fem, impYLength_fem);

//    posteriorDistalChamferPlaneSource = drawPosteriorDistalChamferPlane
//            (posteriorPlaneSourcebb, distalPlaneSourcebb);



//    //    implantPlanesFemur->AddPart(createActorsPlane(posteriorPlaneSource));
//    //    implantPlanesFemur->AddPart(createActorsPlane(anteriorPlaneSource));
//    //    implantPlanesFemur->AddPart(createActorsPlane(distalPlaneSource_fem));
//    //    implantPlanesFemur->AddPart(createActorsPlane(anteriorDistalChamferPlaneSource));
//    //    implantPlanesFemur->AddPart(createActorsPlane(posteriorDistalChamferPlaneSource));


//    implantPlanesFemur->AddPart(createActorsPlane(posteriorPlaneSource , 1)); // Fully opaque
//    implantPlanesFemur->AddPart(createActorsPlane(distalPlaneSource_fem , 1)); // Fully opaque
//    implantPlanesFemur->AddPart(createActorsPlane(anteriorPlaneSource, 0)); // 30% transparent
//    implantPlanesFemur->AddPart(createActorsPlane(anteriorDistalChamferPlaneSource, 0)); // 30% transparent
//    implantPlanesFemur->AddPart(createActorsPlane(posteriorDistalChamferPlaneSource, 0)); // 30% transparent


//    implantPlanesFemur2->AddPart(createActorsPlane(posteriorPlaneSource , 1)); // Fully opaque
//    implantPlanesFemur2->AddPart(createActorsPlane(distalPlaneSource_fem , 1)); // Fully opaque
//    implantPlanesFemur2->AddPart(createActorsPlane(anteriorPlaneSource, 0)); // 30% transparent
//    implantPlanesFemur2->AddPart(createActorsPlane(anteriorDistalChamferPlaneSource, 0)); // 30% transparent
//    implantPlanesFemur2->AddPart(createActorsPlane(posteriorDistalChamferPlaneSource, 0)); // 30% transparent


//    implantPlanesFemur3->AddPart(createActorsPlane(posteriorPlaneSource , 1)); // Fully opaque
//    implantPlanesFemur3->AddPart(createActorsPlane(distalPlaneSource_fem , 1)); // Fully opaque
//    implantPlanesFemur3->AddPart(createActorsPlane(anteriorPlaneSource, 0)); // 30% transparent
//    implantPlanesFemur3->AddPart(createActorsPlane(anteriorDistalChamferPlaneSource, 0)); // 30% transparent
//    implantPlanesFemur3->AddPart(createActorsPlane(posteriorDistalChamferPlaneSource, 0)); // 30% transparent



//    implantPlanesFemur->SetUserTransform(femurplane_transform);
//    implantPlanesFemur2->SetUserTransform(femurplane_transform);
//    implantPlanesFemur3->SetUserTransform(femurplane_transform);

//    m_ImplantPlaneActors.push_back(implantPlanesFemur); // femur planes
//    m_ImplantPlaneActors.push_back(implantPlanesFemur2); // femur planes
//    m_ImplantPlaneActors.push_back(implantPlanesFemur3); // femur planes


//    //     for tibia plane
//    if (edgePoints_tib->GetNumberOfPoints() == 0) {
//        edgePointsbb_tib= Tibia_plane_bb;
//    } else {
//        edgePointsbb_tib= edgePoints_tib;
//    }


//    for (vtkIdType i = 0; i < edgePoints_tib->GetNumberOfPoints(); i++)
//    {
//        double pointT[3];
//        edgePoints_tib->GetPoint(i, pointT);

//        if (i == 1)
//        {
//            distalPlaneSource_tib->SetPoint1(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
//        }
//        else if (i == 2)
//        {
//            distalPlaneSource_tib->SetOrigin(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
//        }
//        else if (i == 6)
//        {
//            distalPlaneSource_tib->SetPoint2(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
//        }
//    }

//    distalPlaneSource_tib->Update();




//    implantPlanesTibia1->AddPart(createActorsPlane(distalPlaneSource_tib, 1));
//    implantPlanesTibia2->AddPart(createActorsPlane(distalPlaneSource_tib , 1));
//    implantPlanesTibia3->AddPart(createActorsPlane(distalPlaneSource_tib , 1));
//    implantPlanesTibia1->SetUserTransform(tibiaplane_transform);
//    implantPlanesTibia2->SetUserTransform(tibiaplane_transform);
//    implantPlanesTibia3->SetUserTransform(tibiaplane_transform);

//    m_ImplantPlaneActors.push_back(implantPlanesTibia1); // tiiba planes
//    m_ImplantPlaneActors.push_back(implantPlanesTibia2); // tiiba planes
//    m_ImplantPlaneActors.push_back(implantPlanesTibia3); // tiiba planes

//    return m_ImplantPlaneActors;
//}






//vtkSmartPointer<vtkActor> ImplantPlanesLoader::createActorsPlane(vtkPlaneSource *p)
//{
//    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper->SetInputConnection(p->GetOutputPort());

//    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
//    actor->SetMapper(mapper);
//    actor->GetProperty()->SetColor(1,0,0);

//    return actor;
//}


//vtkSmartPointer<vtkActor> ImplantPlanesLoader::createActorsPlane(vtkPlaneSource *p, double opacity)
//{
//    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper->SetInputConnection(p->GetOutputPort());

//    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
//    actor->SetMapper(mapper);
//    actor->GetProperty()->SetColor(1, 0, 0);
//    actor->GetProperty()->SetOpacity(opacity); // Set opacity

//    return actor;
//}


//double ImplantPlanesLoader::calulateRotAngle(double p1[3], double p2[3])
//{
//    // Compute the direction vector
//    double direction[3];
//    direction[0] = p2[0] - p1[0];
//    direction[1] = p2[1] - p1[1];
//    direction[2] = p2[2] - p1[2];

//    // Normalize the direction vector
//    vtkMath::Normalize(direction);

//    // Compute the rotation axis and angle
//    double zAxis[3] = {0, 0, 1}; // Default Z-axis
//    double rotationAxis[3];
//    vtkMath::Cross(zAxis, direction, rotationAxis); // Find rotation axis
//    double angle = vtkMath::DegreesFromRadians(acos(vtkMath::Dot(zAxis, direction)));

//    return angle ;
//}



//std::vector<vtkSmartPointer<vtkActor>>ImplantPlanesLoader::LoadImplant(double* femoralhipcenter,double* femoralkneecenter ,
//                                                                       double* f_LatDisCon ,double* f_MedDisCon,
//                                                                       double* tibialkneecenter, double* tib_lateralmalleolus, double* tib_medialmalleolus)
//{


//    //Stl reader
//    AssiginingSTLReaders_Fem(m_direc_femoralimplant);//for femur
//    AssiginingSTLReaders_Tib(m_direc_tibialimplant);

//    stlReader_Femur->GetOutput()->GetBounds(stlbounds_femur);
//    stlReader_Femur->GetOutput()->GetBounds(implantBounds_femur);

//    impXLength_fem = std::abs(implantBounds_femur[1] - implantBounds_femur[0]);  // max_x - min_x
//    impYLength_fem = std::abs(implantBounds_femur[3] - implantBounds_femur[2]);  // max_y - min_y
//    impZLength_fem = std::abs(implantBounds_femur[5] - implantBounds_femur[4]);  // max_z - min_z

//    qDebug()<<" Med dis = "<<f_MedDisCon[0]<<f_MedDisCon[1]<<f_MedDisCon[2];
//    qDebug()<<" Lat dis = "<<f_LatDisCon[0]<<f_LatDisCon[1]<<f_LatDisCon[2];

//    centerX_fem = (f_LatDisCon[0] + f_MedDisCon[0]) / 2.0;
//    centerY_fem = (f_LatDisCon[1] + f_MedDisCon[1]) / 2.0;
//    centerZ_fem = (f_LatDisCon[2] + f_MedDisCon[2]) / 2.0;

//    vtkSmartPointer<vtkPolyData> implantdata_fem = transformData(stlReader_Femur->GetOutput(),centerX_fem,centerY_fem,centerZ_fem,"femur");
//    implantdata_fem->Modified();

//    //Anterior Femur
//    mapper_fem_Anter->SetInputData(implantdata_fem);// fr phantom data
//    mapper_fem_Anter->ScalarVisibilityOn();
//    mapper_fem_Anter->Update();
//    actor_fem_Anter->SetMapper(mapper_fem_Anter);
//    actor_fem_Anter->SetProperty(Actproperty);


//    double mechAngle = calulateRotAngle(femoralhipcenter, femoralkneecenter);
//    qDebug()<<" mech angle "<<mechAngle;

//    axesActor_femur->SetTotalLength(100,100,100); // x red // y green // z blue

//    // place axes actor at center of implant
//    double implantCenter[3];
//    implantCenter[0] = actor_fem_Anter->GetCenter()[0];
//    implantCenter[1] = actor_fem_Anter->GetCenter()[1];
//    implantCenter[2] = actor_fem_Anter->GetCenter()[2];
//    axesActor_femur->SetPosition(implantCenter);

//    vtkSmartPointer<vtkTransform> t_allignMech_ImplantAxis_fem =   vtkSmartPointer<vtkTransform>::New();
//    t_allignMech_ImplantAxis_fem->PostMultiply();
//    t_allignMech_ImplantAxis_fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
//    t_allignMech_ImplantAxis_fem->RotateY(mechAngle);
//    t_allignMech_ImplantAxis_fem->RotateZ(0);
//    t_allignMech_ImplantAxis_fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCenter
//    axesActor_femur->SetUserTransform(t_allignMech_ImplantAxis_fem);
//    actor_fem_Anter->SetUserTransform(t_allignMech_ImplantAxis_fem);

//    vtkSmartPointer<vtkCubeSource> boundingBox_femur = vtkSmartPointer<vtkCubeSource>::New();
//    boundingBox_femur->SetBounds(implantBounds_femur);
//    boundingBox_femur->Update();
//    implantBoxdata_femur = transformData(boundingBox_femur->GetOutput(),centerX_fem,centerY_fem,centerZ_fem,"femur");
//    qDebug()<<" implant bounds femur --- "<<implantBoxdata_femur->GetBounds()[0]<<implantBoxdata_femur->GetBounds()[1];

//    vtkSmartPointer<vtkTransformPolyDataFilter> t_implantBoxFilter_femur = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//    t_implantBoxFilter_femur->SetTransform(t_allignMech_ImplantAxis_fem);
//    t_implantBoxFilter_femur->SetInputData(implantBoxdata_femur);
//    t_implantBoxFilter_femur->Update();

//    vtkSmartPointer<vtkFeatureEdges> featureEdges_femur = vtkSmartPointer<vtkFeatureEdges>::New();
//    featureEdges_femur->SetInputData(t_implantBoxFilter_femur->GetOutput());
//    featureEdges_femur->FeatureEdgesOn();
//    featureEdges_femur->NonManifoldEdgesOn();
//    featureEdges_femur->BoundaryEdgesOn();
//    featureEdges_femur->ManifoldEdgesOn();
//    featureEdges_femur->Update();

//    vtkSmartPointer<vtkPolyData> edges_femur = featureEdges_femur->GetOutput();
//    edgePoints_fem = edges_femur->GetPoints();

//    actorAssem_fem_Anter->AddPart(actor_fem_Anter) ;//added on 17-1-25
//    //-----------Distal Femur----------------

//    mapper_fem_Distal->SetInputData(implantdata_fem);
//    mapper_fem_Distal->ScalarVisibilityOn();
//    mapper_fem_Distal->Update();

//    actor_fem_Distal->SetMapper(mapper_fem_Distal);
//    actor_fem_Distal->SetProperty(Actproperty);
//    actor_fem_Distal->SetUserTransform(t_allignMech_ImplantAxis_fem);//added on 24-1-25

//    actorAssem_fem_Distal->AddPart(actor_fem_Distal); //added on 17-1-25

//    //----Lateral Femur----
//    mapper_fem_Lateral->SetInputData(implantdata_fem);
//    mapper_fem_Lateral->ScalarVisibilityOn();
//    mapper_fem_Lateral->Update();

//    actor_fem_Lateral->SetMapper(mapper_fem_Lateral);
//    actor_fem_Lateral->SetProperty(Actproperty);
//    actor_fem_Lateral->SetUserTransform(t_allignMech_ImplantAxis_fem);//added on 24-1-25

//    actorAssem_fem_Lateral->AddPart(actor_fem_Lateral);//added on 17-1-25



//    stlReader_Tibia->GetOutput()->GetBounds(stlbounds_tibia);
//    stlReader_Tibia->GetOutput()->GetBounds(implantBounds_tibia);

//    impXLength_tib = std::abs(implantBounds_tibia[1] - implantBounds_tibia[0]);  // max_x - min_x
//    impYLength_tib = std::abs(implantBounds_tibia[3] - implantBounds_tibia[2]);  // max_y - min_y
//    impZLength_tib = std::abs(implantBounds_tibia[5] - implantBounds_tibia[4]);  // max_z - min_z
//    qDebug()<<" stl dims tibia"<<impXLength_tib<<impYLength_tib<<impZLength_tib;

//    vtkSmartPointer<vtkPolyData> implantdata_tib = transformData(stlReader_Tibia->GetOutput(),tibialkneecenter[0],tibialkneecenter[1],tibialkneecenter[2],"tibia");

//    // tibia mapper
//    mapper_tib_Anter->SetInputData(implantdata_tib);
//    mapper_tib_Anter->ScalarVisibilityOn();
//    mapper_tib_Anter->Update();

//    //tibia actor
//    actor_tib_Anter->SetMapper(mapper_tib_Anter);
//    actor_tib_Anter->SetProperty(Actproperty);

//    axesActor_tib->SetTotalLength(100,100,100); // x red // y green // z blue
//    double centerX_tibMall = (tib_lateralmalleolus[0] + tib_medialmalleolus[0]) / 2.0;
//    double centerY_tibMall = (tib_lateralmalleolus[1] + tib_medialmalleolus[1]) / 2.0;
//    double centerZ_tibMall = (tib_lateralmalleolus[2] + tib_medialmalleolus[2]) / 2.0;

//    double t_malleolus_centre[3] = {centerX_tibMall, centerY_tibMall, centerZ_tibMall};

//    double mechAngle_tib = calulateRotAngle(tibialkneecenter, t_malleolus_centre);
//    qDebug()<<" mech angle tibia = "<<mechAngle_tib;


//    // place axes actor at center of implant
//    double implantCenter_tibia[3];
//    implantCenter_tibia[0] = actor_tib_Anter->GetCenter()[0];
//    implantCenter_tibia[1] = actor_tib_Anter->GetCenter()[1];
//    implantCenter_tibia[2] = actor_tib_Anter->GetCenter()[2];

//    axesActor_tib->SetPosition(implantCenter_tibia);

//    vtkSmartPointer<vtkTransform> t_allignMech_ImplantAxis_tib =   vtkSmartPointer<vtkTransform>::New();
//    t_allignMech_ImplantAxis_tib->PostMultiply();
//    t_allignMech_ImplantAxis_tib->Translate(-implantCenter_tibia[0], -implantCenter_tibia[1], -implantCenter_tibia[2]);
//    t_allignMech_ImplantAxis_tib->RotateY(mechAngle_tib);
//    t_allignMech_ImplantAxis_tib->RotateZ(0);
//    t_allignMech_ImplantAxis_tib->Translate(implantCenter_tibia[0], implantCenter_tibia[1], implantCenter_tibia[2]); // implantCenter
//    axesActor_tib->SetUserTransform(t_allignMech_ImplantAxis_tib);
//    actor_tib_Anter->SetUserTransform(t_allignMech_ImplantAxis_tib);



//    vtkSmartPointer<vtkCubeSource> boundingBox_tibia = vtkSmartPointer<vtkCubeSource>::New();
//    boundingBox_tibia->SetBounds(implantBounds_tibia);
//    boundingBox_tibia->Update();
//    implantBoxdata_tibia = transformData(boundingBox_tibia->GetOutput(),tibialkneecenter[0],tibialkneecenter[1],tibialkneecenter[2],"tibia");
//    qDebug()<<" implant bounds tibia--- "<<implantBoxdata_tibia->GetBounds()[0]<<implantBoxdata_tibia->GetBounds()[1];

//    vtkSmartPointer<vtkTransformPolyDataFilter> t_implantBoxFilter_tibia =vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//    t_implantBoxFilter_tibia->SetTransform(t_allignMech_ImplantAxis_tib);
//    t_implantBoxFilter_tibia->SetInputData(implantBoxdata_tibia);
//    t_implantBoxFilter_tibia->Update();

//    vtkSmartPointer<vtkFeatureEdges> featureEdges_tibia = vtkSmartPointer<vtkFeatureEdges>::New();
//    featureEdges_tibia->SetInputData(t_implantBoxFilter_tibia->GetOutput());
//    featureEdges_tibia->FeatureEdgesOn();
//    featureEdges_tibia->NonManifoldEdgesOn();
//    featureEdges_tibia->BoundaryEdgesOn();
//    featureEdges_tibia->ManifoldEdgesOn();
//    featureEdges_tibia->Update();

//    vtkSmartPointer<vtkPolyData> edges_tib = featureEdges_tibia->GetOutput();
//    edgePoints_tib = edges_tib->GetPoints();

//    actorAssem_tib_Anter->AddPart(actor_tib_Anter);

//    //Distal Tibia
//    mapper_tib_Distal->SetInputData(implantdata_tib);
//    mapper_tib_Distal->ScalarVisibilityOn();
//    mapper_tib_Distal->Update();
//    actor_tib_Distal->SetMapper(mapper_tib_Distal);
//    actor_tib_Distal->SetProperty(Actproperty);
//    actor_tib_Distal->SetUserTransform(t_allignMech_ImplantAxis_tib); //added on 24-1-25

//    actorAssem_tib_Distal->AddPart(actor_tib_Distal);// added on 17-1-25

//    //Lateral Tibia
//    mapper_tib_Lateral->SetInputData(implantdata_tib);
//    mapper_tib_Lateral->ScalarVisibilityOn();
//    mapper_tib_Lateral->Update();
//    actor_tib_Lateral->SetMapper(mapper_tib_Lateral);
//    actor_tib_Lateral->SetProperty(Actproperty);
//    actor_tib_Lateral->SetUserTransform(t_allignMech_ImplantAxis_tib); //added on 24-1-25

//    actorAssem_tib_Lateral->AddPart(actor_tib_Lateral);// added on 17-1-25

//    //Adding Actors to the vector
//    m_ImplantActors.push_back(actor_fem_Anter);
//    m_ImplantActors.push_back(actor_fem_Distal);
//    m_ImplantActors.push_back(actor_fem_Lateral);

//    m_ImplantActors.push_back(actor_tib_Anter);
//    m_ImplantActors.push_back(actor_tib_Distal);
//    m_ImplantActors.push_back(actor_tib_Lateral);



//    return m_ImplantActors;
//}


//void ImplantPlanesLoader::DynamicupdationofPlanes(QString btn_nm, vtkPolyData* implant_sourcedata, vtkTransform* transformdata)
//{


//    //Femur dynamic cut 18-1-25
//    if(btn_nm =="pushButton_FAup"  ||  btn_nm =="pushButton_FAleftdown" ||  btn_nm =="pushButton_FArightdown"||
//            btn_nm =="pushButton_FDup" ||  btn_nm =="pushButton_FDleftdown" ||  btn_nm =="pushButton_FDrightdown"||
//            btn_nm =="pushButton_FLup" ||  btn_nm =="pushButton_FLleftdown" ||  btn_nm =="pushButton_FLrightdown" ||
//            btn_nm == "pushButton_FAdown" || btn_nm == "pushButton_FDdown" || btn_nm == "pushButton_FLdown" ||
//            btn_nm =="pushButton_FLleft" ||btn_nm =="pushButton_FLright" || btn_nm == "pushButton_flexionleft" ||btn_nm == "pushButton_flexionright"
//            /*btn_nm =="pushButton_FAleft" ||  btn_nm =="pushButton_FAright" ||
//                                                                            btn_nm =="pushButton_FDleft" ||  btn_nm =="pushButton_FDright"*/)

//    {
//        if(btn_nm =="pushButton_FAup" ||  btn_nm =="pushButton_FLup" || btn_nm == "pushButton_flexionleft" ||btn_nm == "pushButton_flexionright")
//        {
//            qDebug()<<" ImplantLoad::DynamicupdationofPlanes::Femur::cond1";
//            m_objKinematics->dynamicPlanesFemur(edgePoints_fem.GetPointer(),  transformdata, impThick_dist, impThick_post , impThick_ant , impXLength_fem , impYLength_fem , impLength_antCham , impLength_ant);
//        }
//        else if(btn_nm == "pushButton_FAdown" || btn_nm =="pushButton_FAleftdown" ||btn_nm =="pushButton_FArightdown"
//                || btn_nm == "pushButton_FDdown" ||  btn_nm =="pushButton_FDleftdown" ||  btn_nm =="pushButton_FDrightdown"
//                || btn_nm == "pushButton_FLdown"||  btn_nm =="pushButton_FLleftdown" ||  btn_nm =="pushButton_FLrightdown"
//                || btn_nm =="pushButton_FLleft" ||btn_nm =="pushButton_FLright"
//                || btn_nm =="pushButton_FDup" )
//        {
//            qDebug()<<" ImplantLoad::DynamicupdationofPlanes::Femur::cond2";


//            m_objKinematics->dynamicPlanesFemur(edgePoints_fem.GetPointer(),  transformdata, impThick_dist, impThick_post , impThick_ant , impXLength_fem , impYLength_fem , impLength_antCham , impLength_ant);

//        }



//    }
//    //Tibia  dynamic cut
//    if(btn_nm =="pushButton_TAup" || btn_nm =="pushButton_TAdown" ||  btn_nm =="pushButton_TAleftdown" ||btn_nm =="pushButton_TArightdown"
//            ||btn_nm =="pushButton_TDup" || btn_nm =="pushButton_TDdown" || btn_nm =="pushButton_TDleftdown" ||  btn_nm =="pushButton_TDrightdown"||
//            btn_nm =="pushButton_TLup" || btn_nm =="pushButton_TLdown" ||  btn_nm =="pushButton_TLleftdown"||  btn_nm =="pushButton_TLrightdown" ||btn_nm == "pushButton_posteriorLeft" ||  btn_nm =="pushButton_posteriorRight")
//    {


//        distalPlaneSource_tib->Update();
//        if(btn_nm == "pushButton_TAup" || btn_nm == "pushButton_TAleftdown" || btn_nm == "pushButton_TArightdown"||
//                btn_nm == "pushButton_TDup" || btn_nm == "pushButton_TDleftdown" || btn_nm == "pushButton_TDrightdown"||
//                btn_nm == "pushButton_TLup" || btn_nm == "pushButton_TLleftdown" || btn_nm == "pushButton_TLrightdown"|| btn_nm == "pushButton_TDdown" || btn_nm == "pushButton_posteriorLeft" ||  btn_nm == "pushButton_posteriorRight")
//        {

//            m_objKinematics->dynamicPlanesTibia(edgePoints_tib.GetPointer(),  transformdata, t_implantPolyThick);

//        }
//        else if(btn_nm == "pushButton_TAdown"  /*|| btn_nm == "pushButton_TDdown"*/ || btn_nm == "pushButton_TLdown" )
//        {


//            m_objKinematics->dynamicPlanesTibia(edgePoints_tib.GetPointer(),  transformdata, t_implantPolyThick);

//        }
//    }
//}


void ImplantPlanesLoader::slotplanningplanes(vtkPoints *edgesfem , vtkTransform *transformdataFem,vtkPoints *edgestib , vtkTransform *transformdataTib, double implthick_post, double implthick_ant)
{
     SPDLOG_INFO("slotplanningplanes in gap balancing ");
    m_bisplanningplanes= true;
    qDebug()<<"slotplanningplanes in gap balancing";

    femur_plane_bb = edgesfem;
    femurplane_transform = transformdataFem;
    Tibia_plane_bb = edgestib;
    tibiaplane_transform = transformdataTib;

}

void ImplantPlanesLoader::slotfemurplanedB(QMap<int, double> femurDetails)
{
      SPDLOG_INFO("slotfemurplanedB in gap balancing ");
    qDebug()<<"slotfemurplanedB";
    AP_dimension  = femurDetails.values().at(1);
    ML_dimension = femurDetails.values().at(2);
    L1 = femurDetails.values().at(3);
    L2 = femurDetails.values().at(4);
    L3 =femurDetails.values().at(5);
    L4 = femurDetails.values().at(6);
    Posterior_thickness =femurDetails.values().at(7);
    Posterior_sideheight = femurDetails.values().at(8);
    anterior_sideheight = femurDetails.values().at(9);
    distal_thickness = femurDetails.values().at(10);
    Theta1 = femurDetails.values().at(11);
    Theta2 = femurDetails.values().at(12);
    Theta3 = femurDetails.values().at(13);
    Theta4 =femurDetails.values().at(14);

    if(m_ImplantcreationAndLoadingNotFirstTime)
        emit sigImplantCreationAndLoading();

    m_ImplantcreationAndLoadingNotFirstTime = true;
}

vtkSmartPointer<vtkPolyData> ImplantPlanesLoader::transformPolydata(vtkMatrix4x4 *mat, vtkPolyData *poly)
{
       SPDLOG_INFO("transforming polydata in gap balancing ");
    qDebug()<<" transforming polydata "<<poly->GetNumberOfPoints();

    vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
    t2->Identity();
    t2->SetMatrix(mat);

    vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    tf2->SetInputData(poly);
    tf2->SetTransform(t2);
    tf2->Update();

    return tf2->GetOutput();
}



vtkSmartPointer<vtkActor> ImplantPlanesLoader::CreateFemurPlanesActor(const FemurPlanes& planes)
{
      SPDLOG_INFO("CreateFemurPlanesActor");
    qDebug()<<"ImplantPlanesLoader::CreateFemurPlanesActor ";

    vtkSmartPointer<vtkPlane> posteriorChamferClipPlane = vtkSmartPointer<vtkPlane>::New();
    posteriorChamferClipPlane->SetNormal(posteriorDistalChamferPlaneSource->GetNormal());
    posteriorChamferClipPlane->SetOrigin(posteriorDistalChamferPlaneSource->GetOrigin());

    vtkSmartPointer<vtkPlane> anteriorChamferClipPlane = vtkSmartPointer<vtkPlane>::New();
    anteriorChamferClipPlane->SetNormal(anteriorDistalChamferPlaneSource->GetNormal());
    anteriorChamferClipPlane->SetOrigin(anteriorDistalChamferPlaneSource->GetOrigin());

    vtkSmartPointer<vtkClipPolyData> clipper1 = vtkSmartPointer<vtkClipPolyData>::New();
    clipper1->SetInputConnection(distalPlaneSource_fem->GetOutputPort());
    clipper1->SetClipFunction(posteriorChamferClipPlane);
    clipper1->Update();

    vtkSmartPointer<vtkClipPolyData> clipper2 = vtkSmartPointer<vtkClipPolyData>::New();
    clipper2->SetInputConnection(posteriorPlaneSource->GetOutputPort());
    clipper2->SetClipFunction(posteriorChamferClipPlane);
    clipper2->Update();

    vtkSmartPointer<vtkClipPolyData> clipper3 = vtkSmartPointer<vtkClipPolyData>::New();
    clipper3->SetInputConnection(anteriorPlaneSource->GetOutputPort());
    clipper3->SetClipFunction(anteriorChamferClipPlane);
    clipper3->InsideOutOn();
    clipper3->Update();

    vtkSmartPointer<vtkClipPolyData> clipper4 = vtkSmartPointer<vtkClipPolyData>::New();
    clipper4->SetInputConnection(clipper1->GetOutputPort());
    clipper4->SetClipFunction(anteriorChamferClipPlane);
    clipper4->InsideOutOn();
    clipper4->Update();


    // Append all the individual planes
    vtkNew<vtkAppendPolyData> appendFilter;
    appendFilter->AddInputData(clipper4->GetOutput());
    appendFilter->AddInputData(clipper2->GetOutput());
    appendFilter->AddInputData(planes.posteriorChamfer);
    appendFilter->AddInputData(clipper3->GetOutput());
    appendFilter->AddInputData(planes.anteriorChamfer);
    appendFilter->Update();

    // Clean the data to avoid duplicate points
    vtkNew<vtkCleanPolyData> cleaner;
    cleaner->SetInputConnection(appendFilter->GetOutputPort());
    cleaner->Update();
 //added by athiyaman - 16/07/25
    // Extrude slightly to give thickness (e.g., 1.0 mm)
    vtkNew<vtkLinearExtrusionFilter> extruder;
    extruder->SetInputConnection(cleaner->GetOutputPort());
    extruder->SetExtrusionTypeToNormalExtrusion();
    extruder->SetVector(0.0, 0.0, 1.0);       // Adjust direction as needed
    extruder->SetScaleFactor(1.0);            // Thickness in mm
    extruder->Update();

    // Create mapper
    vtkNew<vtkPolyDataMapper> mapper;
    mapper->SetInputConnection(extruder->GetOutputPort());

    // Create actor
    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
 // Solid, sleek appearance
    actor->GetProperty()->SetColor(0.2, 0.8, 0.3);             // Greenish
    actor->GetProperty()->SetOpacity(1.0);                     // Fully opaque
    actor->GetProperty()->SetRepresentationToSurface();        // Solid surface
    actor->GetProperty()->BackfaceCullingOff();                // Show both sides

    // Optional: Sleek material appearance
    actor->GetProperty()->SetAmbient(0.3);
    actor->GetProperty()->SetDiffuse(0.6);
    actor->GetProperty()->SetSpecular(0.3);
    actor->GetProperty()->SetSpecularPower(20);

    // Optional: Customize appearance
   
    actor->GetProperty()->LightingOff();
    //    actor->GetProperty()->SetOpacity(0.5);         // semi-transparent

    return actor;
}

FemurPlanes ImplantPlanesLoader::LoadFemurPlanningPlanes(vtkMatrix4x4 *mat)
{

    if (m_bisplanningplanes){
        qDebug()<<" LoadFemurPlanningPlanes"; SPDLOG_INFO("LoadFemurPlanningPlanes");

        mat->Print(std::cout);

        /// drawing planes
        vtkSmartPointer<vtkPlaneSource> distalPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
        vtkSmartPointer<vtkPlaneSource> anteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
        vtkSmartPointer<vtkPlaneSource> posteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();

    vtkSmartPointer<vtkPoints> transformedPoints = vtkSmartPointer<vtkPoints>::New();

    for (vtkIdType i = 0; i < femur_plane_bb->GetNumberOfPoints(); ++i)
    {
        double pt[3];
        femur_plane_bb->GetPoint(i, pt);

        double pt4[4] = { pt[0], pt[1], pt[2], 1.0 }; // make it homogeneous
        double transformedPt[4];

            femurplane_transform->MultiplyPoint(pt4, transformedPt); // apply matrix // was mat
            transformedPoints->InsertNextPoint(transformedPt[0], transformedPt[1], transformedPt[2]);
        }


    for (vtkIdType i = 0; i < transformedPoints->GetNumberOfPoints(); i++)
    {
        double point[3];
        transformedPoints->GetPoint(i, point);

        if (i == 0)
        {
            posteriorPlaneSource->SetOrigin(point[0], point[1] - impThick_post, point[2]);
            posteriorPlaneSourcebb->SetOrigin(point[0], point[1], point[2]);

        }
        else if (i == 1)
        {
            distalPlaneSource_fem->SetPoint1(point[0], point[1], point[2] + impThick_dist);
            posteriorPlaneSource->SetPoint2(point[0], point[1] - impThick_post, point[2]);

            distalPlaneSourcebb->SetPoint1(point[0], point[1], point[2]);
            posteriorPlaneSourcebb->SetPoint2(point[0], point[1], point[2]);
        }
        else if (i == 2)
        {
            distalPlaneSource_fem->SetOrigin(point[0], point[1], point[2] + impThick_dist);
            anteriorPlaneSource->SetPoint1(point[0], point[1] + impThick_ant, point[2]);

            distalPlaneSourcebb->SetOrigin(point[0], point[1], point[2]);
            anteriorPlaneSourcebb->SetPoint1(point[0], point[1], point[2]);
        }
        else if (i == 4)
        {
            posteriorPlaneSource->SetPoint1(point[0], point[1] - impThick_post, point[2]);
            posteriorPlaneSourcebb->SetPoint1(point[0], point[1], point[2]);
        }
        else if (i == 5)
        {
            anteriorPlaneSource->SetPoint2(point[0], point[1] + impThick_ant, point[2]);
            anteriorPlaneSourcebb->SetPoint2(point[0], point[1], point[2]);
        }
        else if (i == 6)
        {
            distalPlaneSource_fem->SetPoint2(point[0], point[1], point[2] + impThick_dist);
            anteriorPlaneSource->SetOrigin(point[0], point[1] + impThick_ant, point[2]);

            distalPlaneSourcebb->SetPoint2(point[0], point[1], point[2]);
            anteriorPlaneSourcebb->SetOrigin(point[0], point[1], point[2]);
        }
    }

    distalPlaneSource_fem->Update();
    anteriorPlaneSource->Update();
    posteriorPlaneSource->Update();
	
	 // ---- Add Extrusion to Give Thickness ---- //
        double thickness = 1.0; // Adjust as needed (in mm or units matching your dataset)

        auto extrudePlane = [&](vtkSmartPointer<vtkPlaneSource> planeSource, double thickness)
            -> vtkSmartPointer<vtkPolyData> {
            vtkSmartPointer<vtkLinearExtrusionFilter> extrude = vtkSmartPointer<vtkLinearExtrusionFilter>::New();
            extrude->SetInputConnection(planeSource->GetOutputPort());
            extrude->SetExtrusionTypeToNormalExtrusion();
            extrude->SetScaleFactor(thickness);
            extrude->CappingOn();
            extrude->Update();
            return extrude->GetOutput();
        };

        vtkSmartPointer<vtkPolyData> distalThick = extrudePlane(distalPlaneSource_fem, thickness);
        vtkSmartPointer<vtkPolyData> anteriorThick = extrudePlane(anteriorPlaneSource, thickness);
        vtkSmartPointer<vtkPolyData> posteriorThick = extrudePlane(posteriorPlaneSource, thickness);


    double distPlaneCenter[3]; distalPlaneSource_fem->GetCenter(distPlaneCenter);
    double antPlaneCenter[3]; anteriorPlaneSource->GetCenter(antPlaneCenter);
    double postPlaneCenter[3]; posteriorPlaneSource->GetCenter(postPlaneCenter);

    //chamfer cuts
    anteriorDistalChamferPlaneSource = drawAnteriorDistalChamferPlane(
                anteriorPlaneSource, distalPlaneSource_fem, impXLength_fem, impYLength_fem);

    posteriorDistalChamferPlaneSource = drawPosteriorDistalChamferPlane
            (posteriorPlaneSourcebb, distalPlaneSourcebb);



        FemurPlanes planes;
        planes.distal = transformPolydata(mat, distalThick);
        planes.posterior = transformPolydata(mat, posteriorThick);
        planes.posteriorChamfer = transformPolydata(mat, posteriorDistalChamferPlaneSource->GetOutput());
        planes.anterior =  transformPolydata(mat, anteriorThick);
        planes.anteriorChamfer =  transformPolydata(mat, anteriorDistalChamferPlaneSource->GetOutput());

        return planes;
    }
    else
    {
          SPDLOG_INFO("Skipping FemurPlanningPlanes: m_bisplanningplanes is false");
        qDebug() << "Skipping FemurPlanningPlanes: m_bisplanningplanes is false";

        // Return dummy/empty FemurPlanes
        FemurPlanes dummyPlanes;
        dummyPlanes.distal = vtkSmartPointer<vtkPolyData>::New();
        dummyPlanes.posterior = vtkSmartPointer<vtkPolyData>::New();
        dummyPlanes.posteriorChamfer = vtkSmartPointer<vtkPolyData>::New();
        dummyPlanes.anterior = vtkSmartPointer<vtkPolyData>::New();
        dummyPlanes.anteriorChamfer = vtkSmartPointer<vtkPolyData>::New();

        return dummyPlanes;
    }
}


std::array<double, 3> ImplantPlanesLoader::CalculatePoint(double point1[3], double point2[3], double distance)
{
     SPDLOG_INFO("CalculatePoint");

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


vtkSmartPointer<vtkPlaneSource> ImplantPlanesLoader::drawAnteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1,
                                                                                    vtkSmartPointer<vtkPlaneSource> plane2,
                                                                                    double implantXlength, double implantYlength)
{
      SPDLOG_INFO("drawAnteriorDistalChamferPlane");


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


    std::array<double, 3> tst2 = CalculatePoint(plane2Point2, plane2Point3, impThick_ant-impLength_antCham);
    double lateralDistalChampt[3] = {tst2[0], tst2[1], tst2[2]};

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

    std::array<double, 3> tst3 = CalculatePoint(plane1Point2, plane1Origin, -impLength_ant);
    double medialAnteriorChampt[3] = {tst3[0], tst3[1], tst3[2]};


    std::array<double, 3> tst4 = CalculatePoint(plane1Point3, plane1Point1, -impLength_ant);
    double lateralAnteriorChampt[3] = {tst4[0], tst4[1], tst4[2]};


    vtkSmartPointer<vtkPlaneSource> chamferplane = vtkSmartPointer<vtkPlaneSource>::New();
    chamferplane->SetOrigin(medialDistalChampt);
    chamferplane->SetPoint1(lateralDistalChampt);
    chamferplane->SetPoint2(lateralAnteriorChampt);
    chamferplane->Update();

    return chamferplane;

}

vtkSmartPointer<vtkPlaneSource> ImplantPlanesLoader::drawPosteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1, vtkSmartPointer<vtkPlaneSource> plane2)
{
    SPDLOG_INFO("drawPosteriorDistalChamferPlane");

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


vtkSmartPointer<vtkPolyData> ImplantPlanesLoader::LoadTibiaPlanningPlanes(vtkMatrix4x4 *mat)
{
    if(m_bisplanningplanes){
         SPDLOG_INFO("LoadTibiaPlanningPlanes");

               qDebug()<<" LoadTibiaPlanningPlanes";

           vtkSmartPointer<vtkPoints> transformedPoints = vtkSmartPointer<vtkPoints>::New();
           vtkIdType numPoints = Tibia_plane_bb->GetNumberOfPoints();


           for (vtkIdType i = 0; i < numPoints; i++)
           {
               double pt[3];
               double transformedPt[3];

               Tibia_plane_bb->GetPoint(i, pt);
               tibiaplane_transform->TransformPoint(pt, transformedPt);
               transformedPoints->InsertNextPoint(transformedPt);

       //            double pt4[3] = { pt[0], pt[1], pt[2]}; // make it homogeneous
       //            tibiaplane_transform->MultiplyPoint(pt4, transformedPt); // apply matrix
       //            transformedPoints->InsertNextPoint(transformedPt[0], transformedPt[1], transformedPt[2]);

               }

           for (vtkIdType i = 0; i < transformedPoints->GetNumberOfPoints(); i++)
           {
               double pointT[3];
               transformedPoints->GetPoint(i, pointT);

               if (i == 1)
               {
                   distalPlaneSource_tib->SetPoint1(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
               }
               else if (i == 2)
               {
                   distalPlaneSource_tib->SetOrigin(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
               }
               else if (i == 6)
               {
                   distalPlaneSource_tib->SetPoint2(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
               }
           }

               distalPlaneSource_tib->Update();

               vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
               t2->Identity();
               t2->SetMatrix(mat);

               vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
               tf2->SetInputConnection(distalPlaneSource_tib->GetOutputPort());
               tf2->SetTransform(t2);
               tf2->Update();

               return tf2->GetOutput();
           }
           else {
               qDebug()<<" Planning planes to saved ";

               return vtkSmartPointer<vtkPolyData>::New();
           }
}


FemurPlanes ImplantPlanesLoader::LoadFemurPlanes(double femoralHipCenter[3], double femoralKneeCenter[3],
double meddistalcondyle[3], double latdistalcondyle[3], vtkMatrix4x4 *femMat, vtkMatrix4x4 *finalMatrixOut )
{
    SPDLOG_INFO("LoadFemurPlanes");

    // -------------------- FEMUR PLANES --------------------
    double centerX = AP_dimension / 2.0;
    double centerY = ML_dimension / 2.0;
    double centerZ = 0.0;

    auto offsetPoint = [&](double& x, double& y, double& z) {
        x -= centerX;
        y -= centerY;
        z -= centerZ;
    };

//    // DISTAL PLANE
//    double origin1X = 0.0, origin1Y = 0.0, origin1Z = 0.0;
//    double point1X = width_ap, point1Y = 0.0, point1Z = 0.0;
//    double point2X = 0.0, point2Y = ML_dimension, point2Z = 0.0;
//    offsetPoint(origin1X, origin1Y, origin1Z);
//    offsetPoint(point1X, point1Y, point1Z);
//    offsetPoint(point2X, point2Y, point2Z);
//    distalPlaneSource_fem->SetOrigin(origin1X, origin1Y, origin1Z);
//    distalPlaneSource_fem->SetPoint1(point1X, point1Y, point1Z);
//    distalPlaneSource_fem->SetPoint2(point2X, point2Y, point2Z);
//    distalPlaneSource_fem->SetResolution(1, 1);
//    distalPlaneSource_fem->Update();


//    // POSTERIOR PLANE
//    double L5 = width_ap - (L1 + L2 + Posterior_thickness);
//    double origin2X = L1 + L2 + L5, origin2Y = 0.0, origin2Z = -distal_thickness;
//    double zForward = Posterior_sideheight - distal_thickness;
//    double yPosEnd = origin2Y + ML_dimension;
//    double point1X2 = origin2X, point1Y2 = origin2Y, point1Z2 = zForward;
//    double point2X2 = origin2X, point2Y2 = yPosEnd, point2Z2 = -distal_thickness;
//    offsetPoint(origin2X, origin2Y, origin2Z);
//    offsetPoint(point1X2, point1Y2, point1Z2);
//    offsetPoint(point2X2, point2Y2, point2Z2);
//    posteriorPlaneSource->SetOrigin(origin2X, origin2Y, origin2Z);
//    posteriorPlaneSource->SetPoint1(point1X2, point1Y2, point1Z2);
//    posteriorPlaneSource->SetPoint2(point2X2, point2Y2, point2Z2);
//    posteriorPlaneSource->SetResolution(1, 1);
//    posteriorPlaneSource->Update();


//    // POSTERIOR CHAMFER
//    double base = L2 - L4;
//    double theta4Rad = (180 - Theta4) * DEG2RAD;
//    double origin3X = L1 + L4 + L5, origin3Y = 0.0, origin3Z = 0.0;
//    double depthZ = base * tan(theta4Rad);
//    double point1X3 = origin3X + base, point1Y3 = origin3Y, point1Z3 = depthZ;
//    double point2X3 = origin3X, point2Y3 = origin3Y + ML_dimension, point2Z3 = origin3Z;
//    offsetPoint(origin3X, origin3Y, origin3Z);
//    offsetPoint(point1X3, point1Y3, point1Z3);
//    offsetPoint(point2X3, point2Y3, point2Z3);
//    posteriorDistalChamferPlaneSource->SetOrigin(origin3X, origin3Y, origin3Z);
//    posteriorDistalChamferPlaneSource->SetPoint1(point1X3, point1Y3, point1Z3);
//    posteriorDistalChamferPlaneSource->SetPoint2(point2X3, point2Y3, point2Z3);
//    posteriorDistalChamferPlaneSource->SetResolution(1, 1);
//    posteriorDistalChamferPlaneSource->Update();


//    // ANTERIOR PLANE
//    double theta1Rad = (180 - Theta1) * DEG2RAD;
//    double X_forward = slant_sideheight * cos(theta1Rad);
//    double z_forward = slant_sideheight * sin(theta1Rad);
//    double X_backward = distal_thickness * cos(theta1Rad);
//    double z_backward = distal_thickness * sin(theta1Rad);
//    double origin4X = L5 + X_backward, origin4Y = 0.0, origin4Z = -z_backward;
//    double point1X4 = L5 - X_forward, point1Y4 = 0.0, point1Z4 = z_forward;
//    double point2X4 = origin4X, point2Y4 = origin4Y + ML_dimension, point2Z4 = origin4Z;
//    offsetPoint(origin4X, origin4Y, origin4Z);
//    offsetPoint(point1X4, point1Y4, point1Z4);
//    offsetPoint(point2X4, point2Y4, point2Z4);
//    anteriorPlaneSource->SetOrigin(origin4X, origin4Y, origin4Z);
//    anteriorPlaneSource->SetPoint1(point1X4, point1Y4, point1Z4);
//    anteriorPlaneSource->SetPoint2(point2X4, point2Y4, point2Z4);
//    anteriorPlaneSource->SetResolution(1, 1);
//    anteriorPlaneSource->Update();


//    // ANTERIOR CHAMFER
//    double theta3 = (180 - Theta3);
//    double theta5 = 180 - (Theta1 + theta3);
//    double theta3Rad = theta3 * DEG2RAD;
//    double theta5Rad = theta5 * DEG2RAD;
//    double side_b = L1 - L3;
//    double side_a = (side_b * sin(theta3Rad)) / sin(theta5Rad);
//    double origin5X = L5 + side_b, origin5Y = 0.0, origin5Z = 0.0;
//    double Point2X = L5 - (side_a * cos(theta1Rad));
//    double Point2Y = 0.0;
//    double Point2Z = side_a * sin(theta1Rad);
//    double Point3X = origin5X, Point3Y = origin5Y + ML_dimension, Point3Z = origin5Z;

//    // Apply offset to all points
//    offsetPoint(origin5X, origin5Y, origin5Z);
//    offsetPoint(Point2X, Point2Y, Point2Z);
//    offsetPoint(Point3X, Point3Y, Point3Z);

//    anteriorDistalChamferPlaneSource->SetOrigin(origin5X, origin5Y, origin5Z);
//    anteriorDistalChamferPlaneSource->SetPoint1(Point2X, Point2Y, Point2Z);
//    anteriorDistalChamferPlaneSource->SetPoint2(Point3X, Point3Y, Point3Z);
//    anteriorDistalChamferPlaneSource->SetResolution(1, 1);
//    anteriorDistalChamferPlaneSource->Update();


    //TRANSFORM FOR FEMUR PLANE
    double midpoint[3];
    for (int i = 0; i < 3; ++i) {
        midpoint[i] = (meddistalcondyle[i] + latdistalcondyle[i]) / 2.0;
    }

    double xAxis[3] = {
        femoralHipCenter[0] - femoralKneeCenter[0],
        femoralHipCenter[1] - femoralKneeCenter[1],
        femoralHipCenter[2] - femoralKneeCenter[2]
    };
    vtkMath::Normalize(xAxis);

    double yAxis[3] = {
        latdistalcondyle[0] - meddistalcondyle[0],
        latdistalcondyle[1] - meddistalcondyle[1],
        latdistalcondyle[2] - meddistalcondyle[2]
    };
    vtkMath::Normalize(yAxis);

    double zAxis[3];
    vtkMath::Cross(xAxis, yAxis, zAxis);
    vtkMath::Normalize(zAxis);

    vtkMath::Cross(zAxis, xAxis, yAxis);
    vtkMath::Normalize(yAxis);

    vtkSmartPointer<vtkMatrix4x4> matrix = vtkSmartPointer<vtkMatrix4x4>::New();

    matrix->SetElement(0, 0, xAxis[0]);
    matrix->SetElement(1, 0, xAxis[1]);
    matrix->SetElement(2, 0, xAxis[2]);
    matrix->SetElement(3, 0, 0.0);

    matrix->SetElement(0, 1, yAxis[0]);
    matrix->SetElement(1, 1, yAxis[1]);
    matrix->SetElement(2, 1, yAxis[2]);
    matrix->SetElement(3, 1, 0.0);

    matrix->SetElement(0, 2, zAxis[0]);
    matrix->SetElement(1, 2, zAxis[1]);
    matrix->SetElement(2, 2, zAxis[2]);
    matrix->SetElement(3, 2, 0.0);

    matrix->SetElement(0, 3, midpoint[0]);
    matrix->SetElement(1, 3, midpoint[1]);
    matrix->SetElement(2, 3, midpoint[2]);
    matrix->SetElement(3, 3, 1.0);

//    vtkSmartPointer<vtkTransform> transform_plane = vtkSmartPointer<vtkTransform>::New();
//    transform_plane->PostMultiply(); // apply in order
//    transform_plane->RotateZ(180);
//    transform_plane->RotateY(90);
//    transform_plane->Concatenate(matrix);
//    transform_plane->Concatenate(femMat);

//    // Transform individual planes
//    auto transformPlaneData = [&](vtkSmartPointer<vtkPlaneSource> planeSource) -> vtkSmartPointer<vtkPolyData> {
//        vtkNew<vtkTransformPolyDataFilter> transformer;
//        transformer->SetInputConnection(planeSource->GetOutputPort());
//        transformer->SetTransform(transform_plane);
//        transformer->Update();

//        vtkSmartPointer<vtkPolyData> output = vtkSmartPointer<vtkPolyData>::New();
//        output->ShallowCopy(transformer->GetOutput());
//        return output;
//    };

//    vtkSmartPointer<vtkPolyData> distalPlaneTransformed = transformPlaneData(distalPlaneSource_fem);
//    vtkSmartPointer<vtkPolyData> posteriorPlaneTransformed = transformPlaneData(posteriorPlaneSource);
//    vtkSmartPointer<vtkPolyData> postChamferPlaneTransformed = transformPlaneData(posteriorDistalChamferPlaneSource);
//    vtkSmartPointer<vtkPolyData> anteriorPlaneTransformed = transformPlaneData(anteriorPlaneSource);
//    vtkSmartPointer<vtkPolyData> antChamferPlaneTransformed = transformPlaneData(anteriorDistalChamferPlaneSource);


    // Apply the transformation to all points before setting them
    double assemblyCenterX = AP_dimension / 2.0;
    double assemblyCenterY = ML_dimension / 2.0;
    double assemblyCenterZ = 0.0;
    vtkNew<vtkTransform> assemblyTransform;
//    assemblyTransform->Translate(femoralKneeCenter[0], femoralKneeCenter[1], femoralKneeCenter[2]);
//    assemblyTransform->RotateX(180);
//    assemblyTransform->RotateZ(90);
    assemblyTransform->PostMultiply();
    assemblyTransform->RotateZ(180);
    assemblyTransform->RotateY(90);
    assemblyTransform->Concatenate(matrix);
//    assemblyTransform->Concatenate(femMat);
//    assemblyTransform->Translate(-assemblyCenterX, -assemblyCenterY, -assemblyCenterZ);

    double transformedPoint[3];

    double origin1[3] = {0.0, 0.0, 0.0};
    double point1[3] = {AP_dimension, 0.0, 0.0};
    double point2[3] = {0.0, ML_dimension, 0.0};

    offsetPoint(origin1[0], origin1[1], origin1[2]);
    assemblyTransform->TransformPoint(origin1, transformedPoint);
    distalPlaneSource_fem->SetOrigin(transformedPoint);
    offsetPoint(point1[0], point1[1], point1[2]);
    assemblyTransform->TransformPoint(point1, transformedPoint);
    distalPlaneSource_fem->SetPoint1(transformedPoint);
    offsetPoint(point2[0], point2[1], point2[2]);
    assemblyTransform->TransformPoint(point2, transformedPoint);
    distalPlaneSource_fem->SetPoint2(transformedPoint);
    distalPlaneSource_fem->SetResolution(1, 1);
    distalPlaneSource_fem->Update();

    double L5 = AP_dimension - (L1 + L2 + Posterior_thickness);
    double origin2X = L1 + L2 + L5;
    double origin2Y = 0.0;
    double zForward = Posterior_sideheight - distal_thickness;
    double yPosEnd = origin2Y + ML_dimension;

    double posteriorOrigin[3] = {origin2X, origin2Y, -distal_thickness};
    double posteriorP1[3] = {origin2X, origin2Y, zForward};
    double posteriorP2[3] = {origin2X, yPosEnd, -distal_thickness};

    offsetPoint(posteriorOrigin[0], posteriorOrigin[1], posteriorOrigin[2]);
    assemblyTransform->TransformPoint(posteriorOrigin, transformedPoint);
    posteriorPlaneSource->SetOrigin(transformedPoint);
    offsetPoint(posteriorP1[0], posteriorP1[1], posteriorP1[2]);
    assemblyTransform->TransformPoint(posteriorP1, transformedPoint);
    posteriorPlaneSource->SetPoint1(transformedPoint);
    offsetPoint(posteriorP2[0], posteriorP2[1], posteriorP2[2]);
    assemblyTransform->TransformPoint(posteriorP2, transformedPoint);
    posteriorPlaneSource->SetPoint2(transformedPoint);
    posteriorPlaneSource->SetResolution(1, 1);
    posteriorPlaneSource->Update();

    double base = L2 - L4;
    double theta4 = 180.0 - Theta4;
    double theta4Rad = theta4 * DEG2RAD;
    double origin3X = L1 + L4 + L5;
    double depthZ = base * tan(theta4Rad);

    double chamferOrigin[3] = {origin3X, 0.0, 0.0};
    double chamferP1[3] = {origin3X + base, 0.0, depthZ};
    double chamferP2[3] = {origin3X, ML_dimension, 0.0};

    offsetPoint(chamferOrigin[0], chamferOrigin[1], chamferOrigin[2]);
    assemblyTransform->TransformPoint(chamferOrigin, transformedPoint);
    posteriorDistalChamferPlaneSource->SetOrigin(transformedPoint);
    offsetPoint(chamferP1[0], chamferP1[1], chamferP1[2]);
    assemblyTransform->TransformPoint(chamferP1, transformedPoint);
    posteriorDistalChamferPlaneSource->SetPoint1(transformedPoint);
    offsetPoint(chamferP2[0], chamferP2[1], chamferP2[2]);
    assemblyTransform->TransformPoint(chamferP2, transformedPoint);
    posteriorDistalChamferPlaneSource->SetPoint2(transformedPoint);
    posteriorDistalChamferPlaneSource->SetResolution(1, 1);
    posteriorDistalChamferPlaneSource->Update();


    double theta1 = 180.0 - Theta1;
    double theta1Rad = theta1 * DEG2RAD;
    double X_forward = anterior_sideheight * cos(theta1Rad);
    double z_forward = anterior_sideheight * sin(theta1Rad);
    double X_backward = distal_thickness * cos(theta1Rad);
    double z_backward = distal_thickness * sin(theta1Rad);

    double origin4X = L5 + X_backward;
    double point1X = L5 - X_forward;

    double anteriorOrigin[3] = {origin4X, 0.0, -z_backward};
    double anteriorP1[3] = {point1X, 0.0, z_forward};
    double anteriorP2[3] = {origin4X, ML_dimension, -z_backward};

    offsetPoint(anteriorOrigin[0], anteriorOrigin[1], anteriorOrigin[2]);
    assemblyTransform->TransformPoint(anteriorOrigin, transformedPoint);
    anteriorPlaneSource->SetOrigin(transformedPoint);
    offsetPoint(anteriorP1[0], anteriorP1[1], anteriorP1[2]);
    assemblyTransform->TransformPoint(anteriorP1, transformedPoint);
    anteriorPlaneSource->SetPoint1(transformedPoint);
    offsetPoint(anteriorP2[0], anteriorP2[1], anteriorP2[2]);
    assemblyTransform->TransformPoint(anteriorP2, transformedPoint);
    anteriorPlaneSource->SetPoint2(transformedPoint);
    anteriorPlaneSource->SetResolution(1, 1);
    anteriorPlaneSource->Update();

    double theta3 = 180.0 - Theta3;
    double theta5 = 180.0 - (Theta1 + theta3);
    double theta3Rad = theta3 * DEG2RAD;
    double theta5Rad = theta5 * DEG2RAD;
    double side_b = L1 - L3;
    double side_a = (side_b * sin(theta3Rad)) / sin(theta5Rad);

    double origin5X = L5 + side_b;
    double Point2X = L5 - (side_a * cos(theta1Rad));
    double Point2Z = side_a * sin(theta1Rad);

    double chamferAOrigin[3] = {origin5X, 0.0, 0.0};
    double chamferAP1[3] = {Point2X, 0.0, Point2Z};
    double chamferAP2[3] = {origin5X, ML_dimension, 0.0};

    offsetPoint(chamferAOrigin[0], chamferAOrigin[1], chamferAOrigin[2]);
    assemblyTransform->TransformPoint(chamferAOrigin, transformedPoint);
    anteriorDistalChamferPlaneSource->SetOrigin(transformedPoint);
    offsetPoint(chamferAP1[0], chamferAP1[1], chamferAP1[2]);
    assemblyTransform->TransformPoint(chamferAP1, transformedPoint);
    anteriorDistalChamferPlaneSource->SetPoint1(transformedPoint);
    offsetPoint(chamferAP2[0], chamferAP2[1], chamferAP2[2]);
    assemblyTransform->TransformPoint(chamferAP2, transformedPoint);
    anteriorDistalChamferPlaneSource->SetPoint2(transformedPoint);
    anteriorDistalChamferPlaneSource->SetResolution(1, 1);
    anteriorDistalChamferPlaneSource->Update();

//    vtkSmartPointer<vtkPlane> posteriorChamferClipPlane = vtkSmartPointer<vtkPlane>::New();
//    posteriorChamferClipPlane->SetNormal(posteriorDistalChamferPlaneSource->GetNormal());
//    posteriorChamferClipPlane->SetOrigin(posteriorDistalChamferPlaneSource->GetOrigin());

//    vtkSmartPointer<vtkPlane> anteriorChamferClipPlane = vtkSmartPointer<vtkPlane>::New();
//    anteriorChamferClipPlane->SetNormal(anteriorDistalChamferPlaneSource->GetNormal());
//    anteriorChamferClipPlane->SetOrigin(anteriorDistalChamferPlaneSource->GetOrigin());

//    vtkSmartPointer<vtkClipPolyData> clipper1 = vtkSmartPointer<vtkClipPolyData>::New();
//    clipper1->SetInputConnection(distalPlaneSource_fem->GetOutputPort());
//    clipper1->SetClipFunction(posteriorChamferClipPlane);
//    clipper1->Update();

//    vtkSmartPointer<vtkClipPolyData> clipper2 = vtkSmartPointer<vtkClipPolyData>::New();
//    clipper2->SetInputConnection(posteriorPlaneSource->GetOutputPort());
//    clipper2->SetClipFunction(posteriorChamferClipPlane);
//    clipper2->Update();

//    vtkSmartPointer<vtkClipPolyData> clipper3 = vtkSmartPointer<vtkClipPolyData>::New();
//    clipper3->SetInputConnection(anteriorPlaneSource->GetOutputPort());
//    clipper3->SetClipFunction(anteriorChamferClipPlane);
//    clipper3->InsideOutOn();
//    clipper3->Update();

//    vtkSmartPointer<vtkClipPolyData> clipper4 = vtkSmartPointer<vtkClipPolyData>::New();
//    clipper4->SetInputConnection(clipper1->GetOutputPort());
//    clipper4->SetClipFunction(anteriorChamferClipPlane);
//    clipper4->InsideOutOn();
//    clipper4->Update();

    FemurPlanes planes;
    planes.distal = distalPlaneSource_fem->GetOutput();
    planes.posterior = posteriorPlaneSource->GetOutput();
    planes.posteriorChamfer = posteriorDistalChamferPlaneSource->GetOutput();
    planes.anterior = anteriorPlaneSource->GetOutput();
    planes.anteriorChamfer = anteriorDistalChamferPlaneSource->GetOutput();

//    vtkSmartPointer<vtkMatrix4x4> finalMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
//    finalMatrix->DeepCopy(transform_plane->GetMatrix());
//    finalMatrixOut->DeepCopy(finalMatrix); // output to caller

    return planes;
}

vtkSmartPointer<vtkPolyData> ImplantPlanesLoader::LoadTibiaPlanes(double tibialKneeCenter[3], double medMalleolus[3], double latMalleolus[3],
double medPlateau[3], double latPlateau[3], vtkMatrix4x4 *tibMat, vtkMatrix4x4* finalMatrixOut)
{



    SPDLOG_INFO("LoadTibiaPlanes");

    // 1. X-axis (Mediolateral): lateral - medial plateau
        double xAxis1[3] = {
            latPlateau[0] - medPlateau[0],
            latPlateau[1] - medPlateau[1],
            latPlateau[2] - medPlateau[2]
        };
        vtkMath::Normalize(xAxis1);

        // 2. Z-axis (Long axis): ankle center - knee center
        double ankleCenter[3] = {
            (latMalleolus[0] + medMalleolus[0]) / 2.0,
            (latMalleolus[1] + medMalleolus[1]) / 2.0,
            (latMalleolus[2] + medMalleolus[2]) / 2.0
        };
        double zAxis1[3] = {
            ankleCenter[0] - tibialKneeCenter[0],
            ankleCenter[1] - tibialKneeCenter[1],
            ankleCenter[2] - tibialKneeCenter[2]
        };
        vtkMath::Normalize(zAxis1);

        // 3. Y-axis: cross(Z, X)
        double yAxis1[3];
        vtkMath::Cross(zAxis1, xAxis1, yAxis1);
        vtkMath::Normalize(yAxis1);


    double plateauCenter[3] = {
        (medPlateau[0] + latPlateau[0]) / 2.0,
        (medPlateau[1] + latPlateau[1]) / 2.0,
        (medPlateau[2] + latPlateau[2]) / 2.0
    };

    vtkNew<vtkMatrix4x4> matrix1;
    for (int i = 0; i < 3; ++i) {
        matrix1->SetElement(i, 0, xAxis1[i]);
        matrix1->SetElement(i, 1, yAxis1[i]);
        matrix1->SetElement(i, 2, zAxis1[i]);
        matrix1->SetElement(i, 3, plateauCenter[i]);
    }
    matrix1->SetElement(3, 3, 1.0);

    vtkNew<vtkTransform> tibTransform;
    tibTransform->SetMatrix(matrix1);
    tibTransform->RotateZ(90);
    tibTransform->RotateY(180); // Optional flip
    //tibTransform->Concatenate(tibMat);

    double half_ML = tib_ML_dimension / 2.0;
    double half_AP = tib_AP_dimension / 2.0;

    distalPlaneSource_tib->SetOrigin(-half_ML, -half_AP, 0.0);
    distalPlaneSource_tib->SetPoint1(half_ML, -half_AP, 0.0);
    distalPlaneSource_tib->SetPoint2(-half_ML, half_AP, 0.0);
    distalPlaneSource_tib->SetResolution(1, 1);
    distalPlaneSource_tib->Update();

    vtkNew<vtkTransformPolyDataFilter> temp;
    temp->SetInputData(distalPlaneSource_tib->GetOutput());
    temp->SetTransform(tibTransform);
    temp->Update();

    vtkSmartPointer<vtkMatrix4x4> finalMatrix = vtkSmartPointer<vtkMatrix4x4>::New();
    finalMatrix->DeepCopy(tibTransform->GetMatrix());
    finalMatrixOut->DeepCopy(finalMatrix); // output to caller

    return  temp->GetOutput();
}




//std::vector<vtkSmartPointer<vtkActor>> ImplantPlanesLoader::LoadImagelessPlanes(double femoralHipCenter[3],double femoralKneeCenter[3],
//double meddistalcondyle[3],double latdistalcondyle[3],double tibialKneeCenter[3],double medMalleolus[3],double latMalleolus[3],
//double medPlateau[3],double latPlateau[3], vtkMatrix4x4* femMat, vtkMatrix4x4* tibMat)
//{
//    m_PlaneActors.clear(); // Clear previous actors

//    // -------------------- FEMUR PLANES --------------------
//    double centerX = width_ap / 2.0;
//    double centerY = length_ml / 2.0;
//    double centerZ = 0.0;

//    auto offsetPoint = [&](double& x, double& y, double& z) {
//        x -= centerX;
//        y -= centerY;
//        z -= centerZ;
//    };

//    // DISTAL PLANE
//    double origin1X = 0.0, origin1Y = 0.0, origin1Z = 0.0;
//    double point1X = width_ap, point1Y = 0.0, point1Z = 0.0;
//    double point2X = 0.0, point2Y = ML_dimension, point2Z = 0.0;
//    offsetPoint(origin1X, origin1Y, origin1Z);
//    offsetPoint(point1X, point1Y, point1Z);
//    offsetPoint(point2X, point2Y, point2Z);
//    distalPlaneSource_fem->SetOrigin(origin1X, origin1Y, origin1Z);
//    distalPlaneSource_fem->SetPoint1(point1X, point1Y, point1Z);
//    distalPlaneSource_fem->SetPoint2(point2X, point2Y, point2Z);
//    distalPlaneSource_fem->SetResolution(1, 1);
//    distalPlaneSource_fem->Update();

//    vtkNew<vtkPolyDataMapper> mapper1;
//    mapper1->SetInputConnection(distalPlaneSource_fem->GetOutputPort());
//    vtkNew<vtkActor> actor1;
//    actor1->GetProperty()->SetColor(0,1,0);
//    actor1->SetMapper(mapper1);

//    // POSTERIOR PLANE
//    double L5 = width_ap - (L1 + L2 + Posterior_thickness);
//    double origin2X = L1 + L2 + L5, origin2Y = 0.0, origin2Z = -distal_thickness;
//    double zForward = Posterior_sideheight - distal_thickness;
//    double yPosEnd = origin2Y + ML_dimension;
//    double point1X2 = origin2X, point1Y2 = origin2Y, point1Z2 = zForward;
//    double point2X2 = origin2X, point2Y2 = yPosEnd, point2Z2 = -distal_thickness;
//    offsetPoint(origin2X, origin2Y, origin2Z);
//    offsetPoint(point1X2, point1Y2, point1Z2);
//    offsetPoint(point2X2, point2Y2, point2Z2);
//    posteriorPlaneSource->SetOrigin(origin2X, origin2Y, origin2Z);
//    posteriorPlaneSource->SetPoint1(point1X2, point1Y2, point1Z2);
//    posteriorPlaneSource->SetPoint2(point2X2, point2Y2, point2Z2);
//    posteriorPlaneSource->SetResolution(1, 1);
//    posteriorPlaneSource->Update();

//    vtkNew<vtkPolyDataMapper> mapper2;
//    mapper2->SetInputConnection(posteriorPlaneSource->GetOutputPort());
//    vtkNew<vtkActor> actor2;
//    actor2->GetProperty()->SetColor(0,1,0);
//    actor2->SetMapper(mapper2);

//    // POSTERIOR CHAMFER
//    double base = L2 - L4;
//    double theta4Rad = (180 - Theta4) * DEG2RAD;
//    double origin3X = L1 + L4 + L5, origin3Y = 0.0, origin3Z = 0.0;
//    double depthZ = base * tan(theta4Rad);
//    double point1X3 = origin3X + base, point1Y3 = origin3Y, point1Z3 = depthZ;
//    double point2X3 = origin3X, point2Y3 = origin3Y + ML_dimension, point2Z3 = origin3Z;
//    offsetPoint(origin3X, origin3Y, origin3Z);
//    offsetPoint(point1X3, point1Y3, point1Z3);
//    offsetPoint(point2X3, point2Y3, point2Z3);
//    posteriorDistalChamferPlaneSource->SetOrigin(origin3X, origin3Y, origin3Z);
//    posteriorDistalChamferPlaneSource->SetPoint1(point1X3, point1Y3, point1Z3);
//    posteriorDistalChamferPlaneSource->SetPoint2(point2X3, point2Y3, point2Z3);
//    posteriorDistalChamferPlaneSource->SetResolution(1, 1);
//    posteriorDistalChamferPlaneSource->Update();

//    vtkNew<vtkPolyDataMapper> mapper3;
//    mapper3->SetInputConnection(posteriorDistalChamferPlaneSource->GetOutputPort());
//    vtkNew<vtkActor> actor3;
//    actor3->GetProperty()->SetColor(0,1,0);
//    actor3->SetMapper(mapper3);

//    // ANTERIOR PLANE
//    double theta1Rad = (180 - Theta1) * DEG2RAD;
//    double X_forward = slant_sideheight * cos(theta1Rad);
//    double z_forward = slant_sideheight * sin(theta1Rad);
//    double X_backward = distal_thickness * cos(theta1Rad);
//    double z_backward = distal_thickness * sin(theta1Rad);
//    double origin4X = L5 + X_backward, origin4Y = 0.0, origin4Z = -z_backward;
//    double point1X4 = L5 - X_forward, point1Y4 = 0.0, point1Z4 = z_forward;
//    double point2X4 = origin4X, point2Y4 = origin4Y + ML_dimension, point2Z4 = origin4Z;
//    offsetPoint(origin4X, origin4Y, origin4Z);
//    offsetPoint(point1X4, point1Y4, point1Z4);
//    offsetPoint(point2X4, point2Y4, point2Z4);
//    anteriorPlaneSource->SetOrigin(origin4X, origin4Y, origin4Z);
//    anteriorPlaneSource->SetPoint1(point1X4, point1Y4, point1Z4);
//    anteriorPlaneSource->SetPoint2(point2X4, point2Y4, point2Z4);
//    anteriorPlaneSource->SetResolution(1, 1);
//    anteriorPlaneSource->Update();

//    vtkNew<vtkPolyDataMapper> mapper4;
//    mapper4->SetInputConnection(anteriorPlaneSource->GetOutputPort());
//    vtkNew<vtkActor> actor4;
//    actor4->GetProperty()->SetColor(0,1,0);
//    actor4->SetMapper(mapper4);

//    // ANTERIOR CHAMFER
//    double theta3 = (180 - Theta3);
//    double theta5 = 180 - (Theta1 + theta3);
//    double theta3Rad = theta3 * DEG2RAD;
//    double theta5Rad = theta5 * DEG2RAD;
//    double side_b = L1 - L3;
//    double side_a = (side_b * sin(theta3Rad)) / sin(theta5Rad);
//    double origin5X = L5 + side_b, origin5Y = 0.0, origin5Z = 0.0;
//    double Point2X = L5 - (side_a * cos(theta1Rad));
//    double Point2Y = 0.0;
//    double Point2Z = side_a * sin(theta1Rad);
//    double Point3X = origin5X, Point3Y = origin5Y + ML_dimension, Point3Z = origin5Z;

//    // Apply offset to all points
//    offsetPoint(origin5X, origin5Y, origin5Z);
//    offsetPoint(Point2X, Point2Y, Point2Z);
//    offsetPoint(Point3X, Point3Y, Point3Z);

//    anteriorDistalChamferPlaneSource->SetOrigin(origin5X, origin5Y, origin5Z);
//    anteriorDistalChamferPlaneSource->SetPoint1(Point2X, Point2Y, Point2Z);
//    anteriorDistalChamferPlaneSource->SetPoint2(Point3X, Point3Y, Point3Z);
//    anteriorDistalChamferPlaneSource->SetResolution(1, 1);
//    anteriorDistalChamferPlaneSource->Update();

//    vtkNew<vtkPolyDataMapper> mapper5;
//    mapper5->SetInputConnection(anteriorDistalChamferPlaneSource->GetOutputPort());
//    vtkNew<vtkActor> actor5;
//    actor5->GetProperty()->SetColor(0,1,0);
//    actor5->SetMapper(mapper5);

//    implantPlanesFemur->AddPart(actor1);
//    implantPlanesFemur->AddPart(actor2);
//    implantPlanesFemur->AddPart(actor3);
//    implantPlanesFemur->AddPart(actor4);
//    implantPlanesFemur->AddPart(actor5);

//    //TRANSFORM FOR FEMUR PLANE
//    double midpoint[3];
//    for (int i = 0; i < 3; ++i) {
//        midpoint[i] = (meddistalcondyle[i] + latdistalcondyle[i]) / 2.0;
//    }

//    double xAxis[3] = {
//        femoralHipCenter[0] - femoralKneeCenter[0],
//        femoralHipCenter[1] - femoralKneeCenter[1],
//        femoralHipCenter[2] - femoralKneeCenter[2]
//    };
//    vtkMath::Normalize(xAxis);

//    double yAxis[3] = {
//        latdistalcondyle[0] - meddistalcondyle[0],
//        latdistalcondyle[1] - meddistalcondyle[1],
//        latdistalcondyle[2] - meddistalcondyle[2]
//    };
//    vtkMath::Normalize(yAxis);

//    double zAxis[3];
//    vtkMath::Cross(xAxis, yAxis, zAxis);
//    vtkMath::Normalize(zAxis);

//    vtkMath::Cross(zAxis, xAxis, yAxis);
//    vtkMath::Normalize(yAxis);

//    vtkSmartPointer<vtkMatrix4x4> matrix = vtkSmartPointer<vtkMatrix4x4>::New();

//    matrix->SetElement(0, 0, xAxis[0]);
//    matrix->SetElement(1, 0, xAxis[1]);
//    matrix->SetElement(2, 0, xAxis[2]);
//    matrix->SetElement(3, 0, 0.0);

//    matrix->SetElement(0, 1, yAxis[0]);
//    matrix->SetElement(1, 1, yAxis[1]);
//    matrix->SetElement(2, 1, yAxis[2]);
//    matrix->SetElement(3, 1, 0.0);

//    matrix->SetElement(0, 2, zAxis[0]);
//    matrix->SetElement(1, 2, zAxis[1]);
//    matrix->SetElement(2, 2, zAxis[2]);
//    matrix->SetElement(3, 2, 0.0);

//    matrix->SetElement(0, 3, midpoint[0]);
//    matrix->SetElement(1, 3, midpoint[1]);
//    matrix->SetElement(2, 3, midpoint[2]);
//    matrix->SetElement(3, 3, 1.0);

//    vtkSmartPointer<vtkTransform> transform_plane = vtkSmartPointer<vtkTransform>::New();
//    transform_plane->PostMultiply(); // apply in order
//    transform_plane->RotateX(180);
//    transform_plane->RotateY(90);
//    transform_plane->Concatenate(matrix);
//    transform_plane->Concatenate(femMat);

//    actor1->SetUserTransform(transform_plane);
//    actor2->SetUserTransform(transform_plane);
//    actor3->SetUserTransform(transform_plane);
//    actor4->SetUserTransform(transform_plane);
//    actor5->SetUserTransform(transform_plane);

//    m_PlaneActors.push_back(actor1);
//    m_PlaneActors.push_back(actor2);
//    m_PlaneActors.push_back(actor3);
//    m_PlaneActors.push_back(actor4);
//    m_PlaneActors.push_back(actor5);

//    // -------------------- TIBIA PLANE --------------------
//    double MLVector[3] = {
//        latPlateau[0] - medPlateau[0],
//        latPlateau[1] - medPlateau[1],
//        latPlateau[2] - medPlateau[2]
//    };
//    vtkMath::Normalize(MLVector);

//    double ankleCenter[3] = {
//        (latMalleolus[0] + medMalleolus[0]) / 2.0,
//        (latMalleolus[1] + medMalleolus[1]) / 2.0,
//        (latMalleolus[2] + medMalleolus[2]) / 2.0
//    };

//    double zAxis1[3] = {
//        ankleCenter[0] - tibialKneeCenter[0],
//        ankleCenter[1] - tibialKneeCenter[1],
//        ankleCenter[2] - tibialKneeCenter[2]
//    };
//    vtkMath::Normalize(zAxis1);

//    double yAxis1[3];
//    vtkMath::Cross(zAxis1, MLVector, yAxis1);
//    vtkMath::Normalize(yAxis1);

//    double xAxis1[3];
//    vtkMath::Cross(yAxis1, zAxis1, xAxis1);
//    vtkMath::Normalize(xAxis1);

//    double plateauCenter[3] = {
//        (medPlateau[0] + latPlateau[0]) / 2.0,
//        (medPlateau[1] + latPlateau[1]) / 2.0,
//        (medPlateau[2] + latPlateau[2]) / 2.0
//    };

//    vtkNew<vtkMatrix4x4> matrix1;
//    for (int i = 0; i < 3; ++i) {
//        matrix1->SetElement(i, 0, xAxis1[i]);
//        matrix1->SetElement(i, 1, yAxis1[i]);
//        matrix1->SetElement(i, 2, zAxis1[i]);
//        matrix1->SetElement(i, 3, plateauCenter[i]);
//    }
//    matrix1->SetElement(3, 3, 1.0);

//    vtkNew<vtkTransform> tibTransform;
//    tibTransform->SetMatrix(matrix1);
//    tibTransform->RotateZ(90);
//    tibTransform->RotateY(180); // Optional flip
//    tibTransform->Concatenate(tibMat);

//    double half_ML = tib_ML_dimension / 2.0;
//    double half_AP = tib_AP_dimension / 2.0;

//    distalPlaneSource_tib->SetOrigin(-half_ML, -half_AP, 0.0);
//    distalPlaneSource_tib->SetPoint1(half_ML, -half_AP, 0.0);
//    distalPlaneSource_tib->SetPoint2(-half_ML, half_AP, 0.0);
//    distalPlaneSource_tib->SetResolution(1, 1);
//    distalPlaneSource_tib->Update();

//    vtkNew<vtkTransformPolyDataFilter> temp;
//    temp->SetInputData(distalPlaneSource_tib->GetOutput());
//    temp->SetTransform(tibTransform);
//    temp->Update();

//    vtkNew<vtkPolyDataMapper> tib_plane_mapper;
//    tib_plane_mapper->SetInputConnection(temp->GetOutputPort());

//    vtkNew<vtkActor> tibia_plane_actor;
//    tibia_plane_actor->SetMapper(tib_plane_mapper);
//    tibia_plane_actor->GetProperty()->SetColor(1, 0, 0);
//    //    tibia_plane_actor->SetUserTransform(tibTransform);

//    m_PlaneActors.push_back(tibia_plane_actor);

//    return m_PlaneActors;

//}
