/*
 * File Name : ImplantLoad.cpp
 * Version Number: 1
 * Project Code : HTG060D
 * Description of the contents of the file : Header file of Class for loading the implant model
 * Developer :Divya N S
 * Revision History : 28-8-2024
*/
#include "implantload.h"

ImplantLoad::ImplantLoad(QWidget *parent)
    : QWidget{parent}
{
    //-----added on 30-12-2024---------
    m_objVisualiseAxis = new VisaliseAxis;
    m_objKinematics = new KinematicsClass;

    //-----------------------

    Actproperty->SetColor(0.50, 0.55, 0.60);  // Set to a metallic-like color (e.g., light gray)
//    Actproperty->SetSpecular(1.0);         // Full specular reflection for shininess
//    Actproperty->SetSpecularPower(50);     // Higher value for smaller, sharper highlights
//    Actproperty->SetDiffuse(0.5);          // Reduce diffuse to increase the metallic effect
//    Actproperty->SetAmbient(0.5);// Increase ambient for a more reflective appearance


}

std::vector<vtkSmartPointer<vtkActor>>ImplantLoad::LoadedImplant(double* femoralhipcenter,double* femoralkneecenter ,
                                                                 double* f_LatDisCon ,double* f_MedDisCon,
                                                                 double* tibialkneecenter, double* tib_lateralmalleolus, double* tib_medialmalleolus)
{


    //Stl reader
    AssiginingSTLReaders_Fem(m_direc_femoralimplant);//for femur
    AssiginingSTLReaders_Tib(m_direc_tibialimplant);

    stlReader_Femur->GetOutput()->GetBounds(stlbounds_femur);
    stlReader_Femur->GetOutput()->GetBounds(implantBounds_femur);

    impXLength_fem = std::abs(implantBounds_femur[1] - implantBounds_femur[0]);  // max_x - min_x
    impYLength_fem = std::abs(implantBounds_femur[3] - implantBounds_femur[2]);  // max_y - min_y
    impZLength_fem = std::abs(implantBounds_femur[5] - implantBounds_femur[4]);  // max_z - min_z

    qDebug()<<" Med dis = "<<f_MedDisCon[0]<<f_MedDisCon[1]<<f_MedDisCon[2];
    qDebug()<<" Lat dis = "<<f_LatDisCon[0]<<f_LatDisCon[1]<<f_LatDisCon[2];

     centerX_fem = (f_LatDisCon[0] + f_MedDisCon[0]) / 2.0;
     centerY_fem = (f_LatDisCon[1] + f_MedDisCon[1]) / 2.0;
     centerZ_fem = (f_LatDisCon[2] + f_MedDisCon[2]) / 2.0;

    vtkSmartPointer<vtkPolyData> implantdata_fem = transformData(stlReader_Femur->GetOutput(),centerX_fem,centerY_fem,centerZ_fem,"femur");
    implantdata_fem->Modified();

//    double implantCenter[3];
//    implantdata_fem->GetCenter(implantCenter);

    //Anterior Femur
    //Mapper
    mapper_fem_Anter->SetInputData(implantdata_fem);// fr phantom data
    mapper_fem_Anter->ScalarVisibilityOn();
    mapper_fem_Anter->Update();

    //Actor
    actor_fem_Anter->SetMapper(mapper_fem_Anter);
    actor_fem_Anter->SetProperty(Actproperty);


    double mechAngle = m_objVisualiseAxis->calulateRotAngle(femoralhipcenter, femoralkneecenter);
    qDebug()<<" mech angle "<<mechAngle;

    double distAngle = m_objVisualiseAxis->calulateRotAngle(f_MedDisCon, f_LatDisCon);
    qDebug()<<" dist angle "<<distAngle;

    axesActor_femur->SetTotalLength(100,100,100); // x red // y green // z blue

    // place axes actor at center of implant
    double implantCenter[3];
    implantCenter[0] = actor_fem_Anter->GetCenter()[0];
    implantCenter[1] = actor_fem_Anter->GetCenter()[1];
    implantCenter[2] = actor_fem_Anter->GetCenter()[2];
    axesActor_femur->SetPosition(implantCenter);

    vtkSmartPointer<vtkTransform> t_allignMech_ImplantAxis_fem =   vtkSmartPointer<vtkTransform>::New();
    t_allignMech_ImplantAxis_fem->PostMultiply();
    t_allignMech_ImplantAxis_fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
    t_allignMech_ImplantAxis_fem->RotateY(mechAngle);
    t_allignMech_ImplantAxis_fem->RotateZ(0);
    t_allignMech_ImplantAxis_fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCenter
    axesActor_femur->SetUserTransform(t_allignMech_ImplantAxis_fem);
    actor_fem_Anter->SetUserTransform(t_allignMech_ImplantAxis_fem);

    vtkSmartPointer<vtkCubeSource> boundingBox_femur = vtkSmartPointer<vtkCubeSource>::New();
    boundingBox_femur->SetBounds(implantBounds_femur);
    boundingBox_femur->Update();
    implantBoxdata_femur = transformData(boundingBox_femur->GetOutput(),centerX_fem,centerY_fem,centerZ_fem,"femur");
    qDebug()<<" implant bounds femur --- "<<implantBoxdata_femur->GetBounds()[0]<<implantBoxdata_femur->GetBounds()[1];

    vtkSmartPointer<vtkTransformPolyDataFilter> t_implantBoxFilter_femur = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    t_implantBoxFilter_femur->SetTransform(t_allignMech_ImplantAxis_fem);
    t_implantBoxFilter_femur->SetInputData(implantBoxdata_femur);
    t_implantBoxFilter_femur->Update();

    vtkSmartPointer<vtkFeatureEdges> featureEdges_femur = vtkSmartPointer<vtkFeatureEdges>::New();
    featureEdges_femur->SetInputData(t_implantBoxFilter_femur->GetOutput());
    featureEdges_femur->FeatureEdgesOn();
    featureEdges_femur->NonManifoldEdgesOn();
    featureEdges_femur->BoundaryEdgesOn();
    featureEdges_femur->ManifoldEdgesOn();
    featureEdges_femur->Update();

    vtkSmartPointer<vtkPolyData> edges_femur = featureEdges_femur->GetOutput();
    edgePoints_fem = edges_femur->GetPoints();

    actorAssem_fem_Anter->AddPart(actor_fem_Anter) ;//added on 17-1-25
    //-----------Distal Femur----------------

    mapper_fem_Distal->SetInputData(implantdata_fem);
    mapper_fem_Distal->ScalarVisibilityOn();
    mapper_fem_Distal->Update();

    actor_fem_Distal->SetMapper(mapper_fem_Distal);
    actor_fem_Distal->SetProperty(Actproperty);
    actor_fem_Distal->SetUserTransform(t_allignMech_ImplantAxis_fem);//added on 24-1-25

    actorAssem_fem_Distal->AddPart(actor_fem_Distal); //added on 17-1-25

    //----Lateral Femur----
    mapper_fem_Lateral->SetInputData(implantdata_fem);
    mapper_fem_Lateral->ScalarVisibilityOn();
    mapper_fem_Lateral->Update();

    actor_fem_Lateral->SetMapper(mapper_fem_Lateral);
    actor_fem_Lateral->SetProperty(Actproperty);
    actor_fem_Lateral->SetUserTransform(t_allignMech_ImplantAxis_fem);//added on 24-1-25

    actorAssem_fem_Lateral->AddPart(actor_fem_Lateral);//added on 17-1-25



    stlReader_Tibia->GetOutput()->GetBounds(stlbounds_tibia);
    stlReader_Tibia->GetOutput()->GetBounds(implantBounds_tibia);

    impXLength_tib = std::abs(implantBounds_tibia[1] - implantBounds_tibia[0]);  // max_x - min_x
    impYLength_tib = std::abs(implantBounds_tibia[3] - implantBounds_tibia[2]);  // max_y - min_y
    impZLength_tib = std::abs(implantBounds_tibia[5] - implantBounds_tibia[4]);  // max_z - min_z
    qDebug()<<" stl dims tibia"<<impXLength_tib<<impYLength_tib<<impZLength_tib;

    vtkSmartPointer<vtkPolyData> implantdata_tib = transformData(stlReader_Tibia->GetOutput(),tibialkneecenter[0],tibialkneecenter[1],tibialkneecenter[2],"tibia");

    // tibia mapper
    mapper_tib_Anter->SetInputData(implantdata_tib);
    mapper_tib_Anter->ScalarVisibilityOn();
    mapper_tib_Anter->Update();

    //tibia actor
    actor_tib_Anter->SetMapper(mapper_tib_Anter);
    actor_tib_Anter->SetProperty(Actproperty);

    axesActor_tib->SetTotalLength(100,100,100); // x red // y green // z blue
    double centerX_tibMall = (tib_lateralmalleolus[0] + tib_medialmalleolus[0]) / 2.0;
    double centerY_tibMall = (tib_lateralmalleolus[1] + tib_medialmalleolus[1]) / 2.0;
    double centerZ_tibMall = (tib_lateralmalleolus[2] + tib_medialmalleolus[2]) / 2.0;

    double t_malleolus_centre[3] = {centerX_tibMall, centerY_tibMall, centerZ_tibMall};

    double mechAngle_tib = m_objVisualiseAxis->calulateRotAngle(tibialkneecenter, t_malleolus_centre);
    qDebug()<<" mech angle tibia = "<<mechAngle_tib;


    // place axes actor at center of implant
    double implantCenter_tibia[3];
    implantCenter_tibia[0] = actor_tib_Anter->GetCenter()[0];
    implantCenter_tibia[1] = actor_tib_Anter->GetCenter()[1];
    implantCenter_tibia[2] = actor_tib_Anter->GetCenter()[2];

    axesActor_tib->SetPosition(implantCenter_tibia);

    vtkSmartPointer<vtkTransform> t_allignMech_ImplantAxis_tib =   vtkSmartPointer<vtkTransform>::New();
    t_allignMech_ImplantAxis_tib->PostMultiply();
    t_allignMech_ImplantAxis_tib->Translate(-implantCenter_tibia[0], -implantCenter_tibia[1], -implantCenter_tibia[2]);
    t_allignMech_ImplantAxis_tib->RotateY(mechAngle_tib);
    t_allignMech_ImplantAxis_tib->RotateZ(0);
    t_allignMech_ImplantAxis_tib->Translate(implantCenter_tibia[0], implantCenter_tibia[1], implantCenter_tibia[2]); // implantCenter
    axesActor_tib->SetUserTransform(t_allignMech_ImplantAxis_tib);
    actor_tib_Anter->SetUserTransform(t_allignMech_ImplantAxis_tib);

    vtkSmartPointer<vtkCubeSource> boundingBox_tibia = vtkSmartPointer<vtkCubeSource>::New();
    boundingBox_tibia->SetBounds(implantBounds_tibia);
    boundingBox_tibia->Update();
    implantBoxdata_tibia = transformData(boundingBox_tibia->GetOutput(),tibialkneecenter[0],tibialkneecenter[1],tibialkneecenter[2],"tibia");
    qDebug()<<" implant bounds tibia--- "<<implantBoxdata_tibia->GetBounds()[0]<<implantBoxdata_tibia->GetBounds()[1];

    vtkSmartPointer<vtkTransformPolyDataFilter> t_implantBoxFilter_tibia =vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    t_implantBoxFilter_tibia->SetTransform(t_allignMech_ImplantAxis_tib);
    t_implantBoxFilter_tibia->SetInputData(implantBoxdata_tibia);
    t_implantBoxFilter_tibia->Update();

    vtkSmartPointer<vtkFeatureEdges> featureEdges_tibia = vtkSmartPointer<vtkFeatureEdges>::New();
    featureEdges_tibia->SetInputData(t_implantBoxFilter_tibia->GetOutput());
    featureEdges_tibia->FeatureEdgesOn();
    featureEdges_tibia->NonManifoldEdgesOn();
    featureEdges_tibia->BoundaryEdgesOn();
    featureEdges_tibia->ManifoldEdgesOn();
    featureEdges_tibia->Update();
    vtkSmartPointer<vtkPolyData> edges_tib = featureEdges_tibia->GetOutput();
    edgePoints_tib = edges_tib->GetPoints();

    actorAssem_tib_Anter->AddPart(actor_tib_Anter);

    //Distal Tibia
    mapper_tib_Distal->SetInputData(implantdata_tib);
    mapper_tib_Distal->ScalarVisibilityOn();
    mapper_tib_Distal->Update();
    actor_tib_Distal->SetMapper(mapper_tib_Distal);
    actor_tib_Distal->SetProperty(Actproperty);
    actor_tib_Distal->SetUserTransform(t_allignMech_ImplantAxis_tib); //added on 24-1-25

    actorAssem_tib_Distal->AddPart(actor_tib_Distal);// added on 17-1-25

    //Lateral Tibia
    mapper_tib_Lateral->SetInputData(implantdata_tib);
    mapper_tib_Lateral->ScalarVisibilityOn();
    mapper_tib_Lateral->Update();
    actor_tib_Lateral->SetMapper(mapper_tib_Lateral);
    actor_tib_Lateral->SetProperty(Actproperty);
    actor_tib_Lateral->SetUserTransform(t_allignMech_ImplantAxis_tib); //added on 24-1-25

    actorAssem_tib_Lateral->AddPart(actor_tib_Lateral);// added on 17-1-25

    //Adding Actors to the vector
    m_ImplantActors.push_back(actor_fem_Anter);
    m_ImplantActors.push_back(actor_fem_Distal);
    m_ImplantActors.push_back(actor_fem_Lateral);
    m_ImplantActors.push_back(actor_tib_Anter);
    m_ImplantActors.push_back(actor_tib_Distal);
    m_ImplantActors.push_back(actor_tib_Lateral);


    return m_ImplantActors;
}




//Function to load the stl implants
void ImplantLoad::AssiginingSTLReaders_Fem(QString Femurpath)
{
    //Femoral implant load
    stlReader_Femur->SetFileName(Femurpath.toStdString().c_str());
    stlReader_Femur->Update();

//    // Step 3: Apply smoothing filter
//    smoothFemurImplant->SetInputConnection(stlReader_Femur->GetOutputPort());
//    smoothFemurImplant->SetNumberOfIterations(60);     // More smoothing
//    smoothFemurImplant->SetRelaxationFactor(0.2);       // Aggressive smoothing
//    smoothFemurImplant->FeatureEdgeSmoothingOff();      // Preserve sharp edges
//    smoothFemurImplant->BoundarySmoothingOn();          // Smooth boundaries
//    smoothFemurImplant->SetConvergence(0.01);          // Stop when changes are minimal           // Smooth boundaries or not
//    smoothFemurImplant->Update();



}

void ImplantLoad::AssiginingSTLReaders_Tib(QString Tibiapath)
{
    //Tibial implant load
    stlReader_Tibia->SetFileName(Tibiapath.toStdString().c_str());
    stlReader_Tibia->Update();


}



vtkSmartPointer<vtkSTLReader> ImplantLoad::LoadDifferentSizedImplant_Femur(QString btnname)
{
    if(btnname == "m_qpbfemurin")//if + in femur is clicked
    {

        clickednumber_femur = clickednumber_femur + 1;
        if(clickednumber_femur >= 3)
            clickednumber_femur = 3;
        //qDebug()<<"m_qpbfemurin = "<<clickednumber_femur;

    }
    else if(btnname == "m_qpbfemurde")//if - in femur is clicked
    {
        clickednumber_femur = clickednumber_femur - 1;
        if(clickednumber_femur <= 0)
            clickednumber_femur = 1;

        //qDebug()<<"m_qpbfemurde = "<<clickednumber_femur;
    }


    if(clickednumber_femur == 1)
    {

        //Femur implant load
        AssiginingSTLReaders_Fem(m_direc_femoralimplant);

    }
    else if(clickednumber_femur == 2)
    {
        //qDebug()<<"boxval = 2";
        //Femur implant load
        AssiginingSTLReaders_Fem(m_SpcImplant_1_Path);

    }
    else if(clickednumber_femur == 3)
    {
        //qDebug()<<"boxval = 3";
        //Femur implant load
        AssiginingSTLReaders_Fem(m_TibImplant_1_Path);

    }


    return  stlReader_Femur;
}

vtkSmartPointer<vtkSTLReader> ImplantLoad::LoadDifferentSizedImplant_Tibia(QString btnname)
{
    if(btnname == "m_qpbtibiain")//if + in tibia is clicked
    {

        clickednumber_tibia = clickednumber_tibia + 1;
        if(clickednumber_tibia >= 3)
            clickednumber_tibia = 3;
        //qDebug()<<"m_qpbtibiain = "<<clickednumber_tibia;

    }
    else if(btnname == "m_qpbtibiade")//if - in tibia is clicked
    {
        clickednumber_tibia = clickednumber_tibia - 1;
        if(clickednumber_tibia <= 0)
            clickednumber_tibia = 1;

        //qDebug()<<"m_qpbtibiade = "<<clickednumber_tibia;
    }

    if(clickednumber_tibia == 1)
    {
        // qDebug()<<"boxval = 1";
        //Femur implant load
        AssiginingSTLReaders_Tib(m_direc_tibialimplant);

    }
    else if(clickednumber_tibia == 2)
    {
        //qDebug()<<"boxval = 2";
        //Femur implant load
        AssiginingSTLReaders_Tib(m_SpcImplant_1_Path);

    }
    else if(clickednumber_tibia == 3)
    {
        //qDebug()<<"boxval = 3";
        //Femur implant load
        AssiginingSTLReaders_Tib(m_TibImplant_1_Path);

    }
    return  stlReader_Tibia;
}

vtkSmartPointer<vtkSTLReader> ImplantLoad::LoadDifferentSizedImplant_TibSpacer(QString btnname)
{
    if(btnname == "m_qpbpolyin")//if + in poly is clicked
    {

        clickednumber_poly = clickednumber_poly + 1;
        if(clickednumber_poly >= 3)
            clickednumber_poly = 3;
        //qDebug()<<"m_qpbpolyin = "<<clickednumber_poly;

    }
    else if(btnname == "m_qpbpolyde")//if - in poly is clicked
    {
        clickednumber_poly = clickednumber_poly - 1;
        if(clickednumber_poly <= 0)
            clickednumber_poly = 1;

        //qDebug()<<"m_qpbpolyde = "<<clickednumber_poly;
    }

    if(clickednumber_poly == 1)
    {
        // qDebug()<<"boxval = 1";
        //Femur implant load
        //AssiginingSTLReaders_TibSpc(m_direc_spacerimplant);

    }
    else if(clickednumber_poly == 2)
    {
        //qDebug()<<"boxval = 2";
        //Femur implant load
        //AssiginingSTLReaders_TibSpc(m_TibImplant_2_Path);

    }
    else if(clickednumber_poly == 3)
    {
        //qDebug()<<"boxval = 3";
        //Femur implant load
        //AssiginingSTLReaders_TibSpc(m_FemImplant_2_Path);

    }
    return stlReader_TibiaSpacer;
}


void ImplantLoad::getImplantStlPath(const QString &qstrStlFemur, const QString &qstrStlTibia, const QString &qsselKnee)
{
    m_direc_femoralimplant = qstrStlFemur;
    m_direc_tibialimplant = qstrStlTibia;
    qDebug()<<"getImplantStlPath"<<m_direc_femoralimplant<<m_direc_tibialimplant;
}
//---------added on30-12-2024-----------------
vtkSmartPointer<vtkPolyData> ImplantLoad::transformData(vtkSmartPointer<vtkPolyData> poly,double centerX, double centerY, double centerZ, QString m_part)
{
    //    qDebug()<<" number of cells in polydata "<<poly->GetNumberOfCells();

    if(m_part == "femur")
    {
        vtkNew<vtkTransform> transform;
        transform->RotateZ(0);

        vtkNew<vtkTransformPolyDataFilter> transformFilter;
        transformFilter->SetTransform(transform);
        transformFilter->SetInputData(poly);
        transformFilter->Update();

        vtkNew<vtkTransform> t;
        t->Translate(centerX, centerY, centerZ);

        vtkNew<vtkTransformPolyDataFilter> tf;
        tf->SetTransform(t);
        tf->SetInputConnection(transformFilter->GetOutputPort());
        tf->Update();

        vtkNew<vtkTransform> t0;
        t0->Translate(0, 0, -impZLength_fem/2);

        vtkSmartPointer<vtkTransformPolyDataFilter> implantTransformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        implantTransformFilter->SetTransform(t0);
        implantTransformFilter->SetInputConnection(tf->GetOutputPort());
        implantTransformFilter->Update();

        return implantTransformFilter->GetOutput();
    }
    else if(m_part == "tibia")
    {

        vtkNew<vtkTransform> transform;
        transform->RotateX(180);

        vtkNew<vtkTransformPolyDataFilter> transformFilter;
        transformFilter->SetTransform(transform);
        transformFilter->SetInputData(poly);
        transformFilter->Update();

        vtkNew<vtkTransform> t;
        t->Translate(centerX, centerY, centerZ); //tibial knee centre

        vtkNew<vtkTransformPolyDataFilter> tf;
        tf->SetTransform(t);
        tf->SetInputConnection(transformFilter->GetOutputPort());
        tf->Update();

        vtkNew<vtkTransform> t0;
        t0->Translate(0, 0, t_implantTopThick);

        vtkSmartPointer<vtkTransformPolyDataFilter> implantTransformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        implantTransformFilter->SetTransform(t0);
        implantTransformFilter->SetInputConnection(tf->GetOutputPort());
        implantTransformFilter->Update();

        return implantTransformFilter->GetOutput();
    }
}

void ImplantLoad::cropStl_Femur(vtkPolyData* surfacefemurdata,vtkRenderer* anteriorFemur_renderer,vtkRenderer* DistalFemur_renderer, vtkRenderer* posteriorFemur_renderer,
                                double* f_LateralEpicondyle, double* f_MedialEpicondyle)
{
    //qDebug()<<"cropStl_Femur"<<f_LateralEpicondyle[0]<<f_LateralEpicondyle[1]<<f_LateralEpicondyle[2];

      /// drawing planes
      vtkSmartPointer<vtkPlaneSource> distalPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
      vtkSmartPointer<vtkPlaneSource> anteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
      vtkSmartPointer<vtkPlaneSource> posteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();

      for (vtkIdType i = 0; i < edgePoints_fem->GetNumberOfPoints(); i++)
      {
          double point[3];
          edgePoints_fem->GetPoint(i, point);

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

      double distPlaneCenter[3]; distalPlaneSource_fem->GetCenter(distPlaneCenter);
      double antPlaneCenter[3]; anteriorPlaneSource->GetCenter(antPlaneCenter);
      double postPlaneCenter[3]; posteriorPlaneSource->GetCenter(postPlaneCenter);

      //chamfer cuts
      anteriorDistalChamferPlaneSource = m_objVisualiseAxis->drawAnteriorDistalChamferPlane(
                  anteriorPlaneSource, distalPlaneSource_fem, impXLength_fem, impYLength_fem, anteriorFemur_renderer);


      posteriorDistalChamferPlaneSource = m_objVisualiseAxis->drawPosteriorDistalChamferPlane
              (posteriorPlaneSourcebb, distalPlaneSourcebb);

      /// cropping part
      double boneXLength = vtkMath::Distance2BetweenPoints(f_MedialEpicondyle, f_LateralEpicondyle);
      boneXLength = std::sqrt(boneXLength);

      vtkSmartPointer<vtkCubeSource> boundingBoxBone = vtkSmartPointer<vtkCubeSource>::New();
      boundingBoxBone->SetXLength(boneXLength*1.5);
      boundingBoxBone->SetYLength(boneXLength);
      boundingBoxBone->SetZLength(boneXLength);
      boundingBoxBone->SetCenter(actor_fem_Anter->GetCenter());
      boundingBoxBone->Update();

      vtkNew<vtkImplicitPolyDataDistance> implicitFunction;
      implicitFunction->SetInput(boundingBoxBone->GetOutput()); //bbt implantBBTransformFilter


          clipperCutFem->SetInputData(surfacefemurdata);
          clipperCutFem->SetClipFunction(implicitFunction);
          clipperCutFem->SetInsideOut(true); // Set to true to keep the inside part
          clipperCutFem->Update();


          vtkNew<vtkFillHolesFilter> holeFillerinside;
          holeFillerinside->SetInputConnection(clipperCutFem->GetOutputPort());
          holeFillerinside->SetHoleSize(10000.0);
          holeFillerinside->Update();



      //----divya used the clipping part as seperate function for dynamic updation of cutting planes-----
      FirstCutFem = ClippingFn_Femur(holeFillerinside->GetOutput(),distalPlaneSource_fem,
                                     posteriorPlaneSource,
                                     anteriorPlaneSource,
                                     posteriorDistalChamferPlaneSource,
                                     anteriorDistalChamferPlaneSource,
                                     m_dummytransformTest);//17-1-25

      bonetopClipper_fem->SetInputData(surfacefemurdata);
      bonetopClipper_fem->SetClipFunction(implicitFunction);
      bonetopClipper_fem->SetInsideOut(false); // Set to true to keep the inside part
      bonetopClipper_fem->Update();


      holeFilleroutsideside->SetInputConnection(bonetopClipper_fem->GetOutputPort());
      holeFilleroutsideside->SetHoleSize(10000.0);
      holeFilleroutsideside->Update();


      //-------Combine the cropped data and non cropped upper part-----------
      appendFilter_combined_femur->AddInputData(FirstCutFem);
      appendFilter_combined_femur->AddInputData(holeFilleroutsideside->GetOutput());
      appendFilter_combined_femur->Update();

      //---------Appending plane and stl tohether using assembly-OK------------
      //***********Anterior femur***********
      //distalplane



      extrusionFEM_ante_distalpl->SetInputConnection(distalPlaneSource_fem->GetOutputPort());
      extrusionFEM_ante_distalpl->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_ante_distalpl->SetVector(0, 0, 1);
      extrusionFEM_ante_distalpl->SetScaleFactor(1.5);
      extrusionFEM_ante_distalpl->Update();

      m_MapperFEM_ante_distalpl->SetInputData(extrusionFEM_ante_distalpl->GetOutput());
      m_MapperFEM_ante_distalpl->Update();
      m_ActorFEM_ante_distalpl->SetMapper(m_MapperFEM_ante_distalpl);
      m_ActorFEM_ante_distalpl->SetVisibility(true);//placing the cutting plane along with the implant but not showing it.
      m_ActorFEM_ante_distalpl->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_ante_distalpl->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_ante_distalpl->ForceOpaqueOn();
      actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_distalpl);


      //anteriorplane


      extrusionFEM_ante_anteriorpl->SetInputConnection(anteriorPlaneSource->GetOutputPort());
      extrusionFEM_ante_anteriorpl->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_ante_anteriorpl->SetVector(0, 0, 1);
      extrusionFEM_ante_anteriorpl->SetScaleFactor(-1.5);
      extrusionFEM_ante_anteriorpl->Update();

      m_MapperFEM_ante_anteriorpl->SetInputData(extrusionFEM_ante_anteriorpl->GetOutput());
      m_MapperFEM_ante_anteriorpl->Update();
      m_ActorFEM_ante_anteriorpl->SetMapper(m_MapperFEM_ante_anteriorpl);
      m_ActorFEM_ante_anteriorpl->SetVisibility(true);
      m_ActorFEM_ante_anteriorpl->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_ante_anteriorpl->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_ante_anteriorpl->ForceOpaqueOn();
      actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_anteriorpl);

      //posteriorplane

      extrusionFEM_ante_posteripl->SetInputConnection(posteriorPlaneSource->GetOutputPort());
      extrusionFEM_ante_posteripl->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_ante_posteripl->SetVector(0, 0, 1);
      extrusionFEM_ante_posteripl->SetScaleFactor(1.5);
      extrusionFEM_ante_posteripl->Update();


      m_MapperFEM_ante_posteripl->SetInputData(extrusionFEM_ante_posteripl->GetOutput());
      m_MapperFEM_ante_posteripl->Update();
      m_ActorFEM_ante_posteripl->SetMapper(m_MapperFEM_ante_posteripl);
      m_ActorFEM_ante_posteripl->SetVisibility(true);
      m_ActorFEM_ante_posteripl->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_ante_posteripl->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_ante_posteripl->ForceOpaqueOn();
     actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_posteripl);

      //chamferplane1


      extrusionFEM_ante_Chamf1->SetInputConnection(anteriorDistalChamferPlaneSource->GetOutputPort());
      extrusionFEM_ante_Chamf1->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_ante_Chamf1->SetVector(0, 0, 1);
      extrusionFEM_ante_Chamf1->SetScaleFactor(1.5);
      extrusionFEM_ante_Chamf1->Update();


      m_MapperFEM_ante_Chamf1->SetInputData(extrusionFEM_ante_Chamf1->GetOutput());
      m_MapperFEM_ante_Chamf1->Update();
      m_ActorFEM_ante_Chamf1->SetMapper(m_MapperFEM_ante_Chamf1);
      m_ActorFEM_ante_Chamf1->SetVisibility(true);
      m_ActorFEM_ante_Chamf1->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_ante_Chamf1->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_ante_Chamf1->ForceOpaqueOn();
      actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_Chamf1);
      //chamferplane2



      extrusionFEM_ante_Chamf2->SetInputConnection(posteriorDistalChamferPlaneSource->GetOutputPort());
      extrusionFEM_ante_Chamf2->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_ante_Chamf2->SetVector(0, 0, 1);
      extrusionFEM_ante_Chamf2->SetScaleFactor(1.5);
      extrusionFEM_ante_Chamf2->Update();


      m_MapperFEM_ante_Chamf2->SetInputData(extrusionFEM_ante_Chamf2->GetOutput());
      m_MapperFEM_ante_Chamf2->Update();
      m_ActorFEM_ante_Chamf2->SetMapper(m_MapperFEM_ante_Chamf2);
      m_ActorFEM_ante_Chamf2->SetVisibility(true);
      m_ActorFEM_ante_Chamf2->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_ante_Chamf2->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_ante_Chamf2->ForceOpaqueOn();
      actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_Chamf2);
      //***********Distal femur***************
      //distalplane

      extrusionFEM_dist_distalpl->SetInputConnection(distalPlaneSource_fem->GetOutputPort());
      extrusionFEM_dist_distalpl->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_dist_distalpl->SetVector(0, 0, 1);
      extrusionFEM_dist_distalpl->SetScaleFactor(1.5);
      extrusionFEM_dist_distalpl->Update();


      m_MapperFEM_dist_distalpl->SetInputData(extrusionFEM_dist_distalpl->GetOutput());
      m_MapperFEM_dist_distalpl->Update();
      m_ActorFEM_dist_distalpl->SetMapper(m_MapperFEM_dist_distalpl);
      m_ActorFEM_dist_distalpl->SetVisibility(true);//placing the cutting plane along with the implant but not showing it.
      m_ActorFEM_dist_distalpl->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_dist_distalpl->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_dist_distalpl->ForceOpaqueOn();
      actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_distalpl);

      //anteriorplane

      extrusionFEM_dist_anteriorpl->SetInputConnection(anteriorPlaneSource->GetOutputPort());
      extrusionFEM_dist_anteriorpl->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_dist_anteriorpl->SetVector(0, 0, 1);
      extrusionFEM_dist_anteriorpl->SetScaleFactor(-1.5);
      extrusionFEM_dist_anteriorpl->Update();


      m_MapperFEM_dist_anteriorpl->SetInputData(extrusionFEM_dist_anteriorpl->GetOutput());
      m_MapperFEM_dist_anteriorpl->Update();
      m_ActorFEM_dist_anteriorpl->SetMapper(m_MapperFEM_dist_anteriorpl);
      m_ActorFEM_dist_anteriorpl->SetVisibility(true);
      m_ActorFEM_dist_anteriorpl->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_dist_anteriorpl->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_dist_anteriorpl->ForceOpaqueOn();
      actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_anteriorpl);

      //posteriorplane

      extrusionFEM_dist_posteripl->SetInputConnection(posteriorPlaneSource->GetOutputPort());
      extrusionFEM_dist_posteripl->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_dist_posteripl->SetVector(0, 0, 1);
      extrusionFEM_dist_posteripl->SetScaleFactor(1.5);
      extrusionFEM_dist_posteripl->Update();

      m_MapperFEM_dist_posteripl->SetInputData(extrusionFEM_dist_posteripl->GetOutput());
      m_MapperFEM_dist_posteripl->Update();
      m_ActorFEM_dist_posteripl->SetMapper(m_MapperFEM_dist_posteripl);
      m_ActorFEM_dist_posteripl->SetVisibility(true);
      m_ActorFEM_dist_posteripl->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_dist_posteripl->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_dist_posteripl->ForceOpaqueOn();
      //m_ActorFEM_dist_posteripl->GetProperty()->SetOpacity(0.4);
      actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_posteripl);

      //chamferplane1

      extrusionFEM_dist_Chamf1->SetInputConnection(anteriorDistalChamferPlaneSource->GetOutputPort());
      extrusionFEM_dist_Chamf1->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_dist_Chamf1->SetVector(0, 0, 1);
      extrusionFEM_dist_Chamf1->SetScaleFactor(1.5);
      extrusionFEM_dist_Chamf1->Update();

      m_MapperFEM_dist_Chamf1->SetInputData(extrusionFEM_dist_Chamf1->GetOutput());
      m_MapperFEM_dist_Chamf1->Update();
      m_ActorFEM_dist_Chamf1->SetMapper(m_MapperFEM_dist_Chamf1);
      m_ActorFEM_dist_Chamf1->SetVisibility(true);
      m_ActorFEM_dist_Chamf1->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_dist_Chamf1->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_dist_Chamf1->ForceOpaqueOn();
      actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_Chamf1);

      //chamferplane2

      extrusionFEM_dist_Chamf2->SetInputConnection(posteriorDistalChamferPlaneSource->GetOutputPort());
      extrusionFEM_dist_Chamf2->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_dist_Chamf2->SetVector(0, 0, 1);
      extrusionFEM_dist_Chamf2->SetScaleFactor(1.5);
      extrusionFEM_dist_Chamf2->Update();

      m_MapperFEM_dist_Chamf2->SetInputData(extrusionFEM_dist_Chamf2->GetOutput());
      m_MapperFEM_dist_Chamf2->Update();
      m_ActorFEM_dist_Chamf2->SetMapper(m_MapperFEM_dist_Chamf2);
      m_ActorFEM_dist_Chamf2->SetVisibility(true);
      m_ActorFEM_dist_Chamf2->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_dist_Chamf2->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_dist_Chamf2->ForceOpaqueOn();
      actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_Chamf2);


      //***********Lateral femur***************

      //distalplane


      extrusionFEM_later_distalpl->SetInputConnection(distalPlaneSource_fem->GetOutputPort());
      extrusionFEM_later_distalpl->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_later_distalpl->SetVector(0, 0, 1);
      extrusionFEM_later_distalpl->SetScaleFactor(1.5);
      extrusionFEM_later_distalpl->Update();

      m_MapperFEM_later_distalpl->SetInputData(extrusionFEM_later_distalpl->GetOutput());
      m_MapperFEM_later_distalpl->Update();
      m_ActorFEM_later_distalpl->SetMapper(m_MapperFEM_later_distalpl);
      m_ActorFEM_later_distalpl->SetVisibility(true);//placing the cutting plane along with the implant but not showing it.
      m_ActorFEM_later_distalpl->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_later_distalpl->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_later_distalpl->ForceOpaqueOn();
      actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_distalpl);

      //anteriorplane

      extrusionFEM_later_anteriorpl->SetInputConnection(anteriorPlaneSource->GetOutputPort());
      extrusionFEM_later_anteriorpl->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_later_anteriorpl->SetVector(0, 0, 1);
      extrusionFEM_later_anteriorpl->SetScaleFactor(-1.5);
      extrusionFEM_later_anteriorpl->Update();

      m_MapperFEM_later_anteriorpl->SetInputData(extrusionFEM_later_anteriorpl->GetOutput());
      m_MapperFEM_later_anteriorpl->Update();
      m_ActorFEM_later_anteriorpl->SetMapper(m_MapperFEM_later_anteriorpl);
      m_ActorFEM_later_anteriorpl->SetVisibility(true);
      m_ActorFEM_later_anteriorpl->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_later_anteriorpl->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_later_anteriorpl->ForceOpaqueOn();
      actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_anteriorpl);

      //posteriorplane

      extrusionFEM_later_posteripl->SetInputConnection(posteriorPlaneSource->GetOutputPort());
      extrusionFEM_later_posteripl->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_later_posteripl->SetVector(0, 0, 1);
      extrusionFEM_later_posteripl->SetScaleFactor(1.5);
      extrusionFEM_later_posteripl->Update();

      m_MapperFEM_later_posteripl->SetInputData(extrusionFEM_later_posteripl->GetOutput());
      m_MapperFEM_later_posteripl->Update();
      m_ActorFEM_later_posteripl->SetMapper(m_MapperFEM_later_posteripl);
      m_ActorFEM_later_posteripl->SetVisibility(true);
      m_ActorFEM_later_posteripl->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_later_posteripl->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_later_posteripl->ForceOpaqueOn();
     actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_posteripl);

      //chamferplane1

      extrusionFEM_later_Chamf1->SetInputConnection(anteriorDistalChamferPlaneSource->GetOutputPort());
      extrusionFEM_later_Chamf1->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_later_Chamf1->SetVector(0, 0, 1);
      extrusionFEM_later_Chamf1->SetScaleFactor(1.5);
      extrusionFEM_later_Chamf1->Update();

      m_MapperFEM_later_Chamf1->SetInputData(extrusionFEM_later_Chamf1->GetOutput());
      m_MapperFEM_later_Chamf1->Update();
      m_ActorFEM_later_Chamf1->SetMapper(m_MapperFEM_later_Chamf1);
      m_ActorFEM_later_Chamf1->SetVisibility(true);
      m_ActorFEM_later_Chamf1->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_later_Chamf1->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_later_Chamf1->ForceOpaqueOn();
      actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_Chamf1);

      //chamferplane2

      extrusionFEM_later_Chamf2->SetInputConnection(posteriorDistalChamferPlaneSource->GetOutputPort());
      extrusionFEM_later_Chamf2->SetExtrusionTypeToNormalExtrusion();
      extrusionFEM_later_Chamf2->SetVector(0, 0, 1);
      extrusionFEM_later_Chamf2->SetScaleFactor(1.5);
      extrusionFEM_later_Chamf2->Update();

      m_MapperFEM_later_Chamf2->SetInputData(extrusionFEM_later_Chamf2->GetOutput());
      m_MapperFEM_later_Chamf2->Update();
      m_ActorFEM_later_Chamf2->SetMapper(m_MapperFEM_later_Chamf2);
      m_ActorFEM_later_Chamf2->SetVisibility(true);
      m_ActorFEM_later_Chamf2->GetProperty()->SetColor(0.0, 1.0, 0.0);
      m_ActorFEM_later_Chamf2->GetProperty()->SetOpacity(0.3);
      m_ActorFEM_later_Chamf2->ForceOpaqueOn();
      actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_Chamf2);
      //------------------------

      emit SignalCutdata_femur1(appendFilter_combined_femur->GetOutput());
//    //qDebug()<<"cropStl_Femur"<<f_LateralEpicondyle[0]<<f_LateralEpicondyle[1]<<f_LateralEpicondyle[2];

//    /// drawing planes
//    vtkSmartPointer<vtkPlaneSource> distalPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
//    vtkSmartPointer<vtkPlaneSource> anteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
//    vtkSmartPointer<vtkPlaneSource> posteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();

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
//    anteriorDistalChamferPlaneSource = m_objVisualiseAxis->drawAnteriorDistalChamferPlane(
//                anteriorPlaneSource, distalPlaneSource_fem, impXLength_fem, impYLength_fem, anteriorFemur_renderer);


//    posteriorDistalChamferPlaneSource = m_objVisualiseAxis->drawPosteriorDistalChamferPlane
//            (posteriorPlaneSourcebb, distalPlaneSourcebb);

//    /// cropping part
//    double boneXLength = vtkMath::Distance2BetweenPoints(f_MedialEpicondyle, f_LateralEpicondyle);
//    boneXLength = std::sqrt(boneXLength);

//    vtkSmartPointer<vtkCubeSource> boundingBoxBone = vtkSmartPointer<vtkCubeSource>::New();
//    boundingBoxBone->SetXLength(boneXLength*1.5);
//    boundingBoxBone->SetYLength(boneXLength);
//    boundingBoxBone->SetZLength(boneXLength);
//    boundingBoxBone->SetCenter(actor_fem_Anter->GetCenter());
//    boundingBoxBone->Update();

//    vtkNew<vtkImplicitPolyDataDistance> implicitFunction;
//    implicitFunction->SetInput(boundingBoxBone->GetOutput()); //bbt implantBBTransformFilter

//    //    vtkNew<vtkClipPolyData> clipper;
//        clipperCutFem->SetInputData(surfacefemurdata);
//        clipperCutFem->SetClipFunction(implicitFunction);
//        clipperCutFem->SetInsideOut(true); // Set to true to keep the inside part
//        clipperCutFem->Update();

//        vtkNew<vtkFillHolesFilter> holeFillerinside;
//        holeFillerinside->SetInputConnection(clipperCutFem->GetOutputPort());
//        holeFillerinside->SetHoleSize(10000.0);
//        holeFillerinside->Update();

//    //----divya used the clipping part as seperate function for dynamic updation of cutting planes-----
//    FirstCutFem = ClippingFn_Femur(holeFillerinside->GetOutput(),distalPlaneSource_fem,
//                                   posteriorPlaneSource,
//                                   anteriorPlaneSource,
//                                   posteriorDistalChamferPlaneSource,
//                                   anteriorDistalChamferPlaneSource,
//                                   m_dummytransformTest);//17-1-25

//    bonetopClipper_fem->SetInputData(surfacefemurdata);
//    bonetopClipper_fem->SetClipFunction(implicitFunction);
//    bonetopClipper_fem->SetInsideOut(false); // Set to true to keep the inside part
//    bonetopClipper_fem->Update();



//    holeFilleroutsideside->SetInputConnection(bonetopClipper_fem->GetOutputPort());
//    holeFilleroutsideside->SetHoleSize(10000.0);
//    holeFilleroutsideside->Update();

//    //-------Combine the cropped data and non cropped upper part-----------
//    appendFilter_combined_femur->AddInputData(FirstCutFem);
//    appendFilter_combined_femur->AddInputData(holeFilleroutsideside->GetOutput());
//    appendFilter_combined_femur->Update();

//    //---------Appending plane and stl tohether using assembly-OK------------
//    //***********Anterior femur***********
//    //distalplane
//    m_MapperFEM_ante_distalpl->SetInputData(distalPlaneSource_fem->GetOutput());
//    m_MapperFEM_ante_distalpl->Update();
//    m_ActorFEM_ante_distalpl->SetMapper(m_MapperFEM_ante_distalpl);
//    m_ActorFEM_ante_distalpl->SetVisibility(false);//placing the cutting plane along with the implant but not showing it.

//    actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_distalpl);

//    //anteriorplane
//    m_MapperFEM_ante_anteriorpl->SetInputData(anteriorPlaneSource->GetOutput());
//    m_MapperFEM_ante_anteriorpl->Update();
//    m_ActorFEM_ante_anteriorpl->SetMapper(m_MapperFEM_ante_anteriorpl);
//    m_ActorFEM_ante_anteriorpl->SetVisibility(false);

//    actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_anteriorpl);

//    //posteriorplane
//    m_MapperFEM_ante_posteripl->SetInputData(posteriorPlaneSource->GetOutput());
//    m_MapperFEM_ante_posteripl->Update();
//    m_ActorFEM_ante_posteripl->SetMapper(m_MapperFEM_ante_posteripl);
//    m_ActorFEM_ante_posteripl->SetVisibility(false);

//    actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_posteripl);

//    //chamferplane1
//    m_MapperFEM_ante_Chamf1->SetInputData(anteriorDistalChamferPlaneSource->GetOutput());
//    m_MapperFEM_ante_Chamf1->Update();
//    m_ActorFEM_ante_Chamf1->SetMapper(m_MapperFEM_ante_Chamf1);
//    m_ActorFEM_ante_Chamf1->SetVisibility(false);


//    actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_Chamf1);

//    //chamferplane2
//    m_MapperFEM_ante_Chamf2->SetInputData(posteriorDistalChamferPlaneSource->GetOutput());
//    m_MapperFEM_ante_Chamf2->Update();
//    m_ActorFEM_ante_Chamf2->SetMapper(m_MapperFEM_ante_Chamf2);
//    m_ActorFEM_ante_Chamf2->SetVisibility(false);

//    actorAssem_fem_Anter->AddPart(m_ActorFEM_ante_Chamf2);

//    //***********Distal femur***************
//    //distalplane
//    m_MapperFEM_dist_distalpl->SetInputData(distalPlaneSource_fem->GetOutput());
//    m_MapperFEM_dist_distalpl->Update();
//    m_ActorFEM_dist_distalpl->SetMapper(m_MapperFEM_dist_distalpl);
//    m_ActorFEM_dist_distalpl->SetVisibility(false);//placing the cutting plane along with the implant but not showing it.

//    actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_distalpl);

//    //anteriorplane
//    m_MapperFEM_dist_anteriorpl->SetInputData(anteriorPlaneSource->GetOutput());
//    m_MapperFEM_dist_anteriorpl->Update();
//    m_ActorFEM_dist_anteriorpl->SetMapper(m_MapperFEM_dist_anteriorpl);
//    m_ActorFEM_dist_anteriorpl->SetVisibility(false);

//    actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_anteriorpl);

//    //posteriorplane
//    m_MapperFEM_dist_posteripl->SetInputData(posteriorPlaneSource->GetOutput());
//    m_MapperFEM_dist_posteripl->Update();
//    m_ActorFEM_dist_posteripl->SetMapper(m_MapperFEM_dist_posteripl);
//    m_ActorFEM_dist_posteripl->SetVisibility(false);

//    actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_posteripl);

//    //chamferplane1
//    m_MapperFEM_dist_Chamf1->SetInputData(anteriorDistalChamferPlaneSource->GetOutput());
//    m_MapperFEM_dist_Chamf1->Update();
//    m_ActorFEM_dist_Chamf1->SetMapper(m_MapperFEM_dist_Chamf1);
//    m_ActorFEM_dist_Chamf1->SetVisibility(false);

//    actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_Chamf1);

//    //chamferplane2
//    m_MapperFEM_dist_Chamf2->SetInputData(posteriorDistalChamferPlaneSource->GetOutput());
//    m_MapperFEM_dist_Chamf2->Update();
//    m_ActorFEM_dist_Chamf2->SetMapper(m_MapperFEM_dist_Chamf2);
//    m_ActorFEM_dist_Chamf2->SetVisibility(false);

//    actorAssem_fem_Distal->AddPart(m_ActorFEM_dist_Chamf2);

//    //***********Lateral femur***************

//    //distalplane
//    m_MapperFEM_later_distalpl->SetInputData(distalPlaneSource_fem->GetOutput());
//    m_MapperFEM_later_distalpl->Update();
//    m_ActorFEM_later_distalpl->SetMapper(m_MapperFEM_later_distalpl);
//    m_ActorFEM_later_distalpl->SetVisibility(false);//placing the cutting plane along with the implant but not showing it.

//    actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_distalpl);

//    //anteriorplane
//    m_MapperFEM_later_anteriorpl->SetInputData(anteriorPlaneSource->GetOutput());
//    m_MapperFEM_later_anteriorpl->Update();
//    m_ActorFEM_later_anteriorpl->SetMapper(m_MapperFEM_later_anteriorpl);
//    m_ActorFEM_later_anteriorpl->SetVisibility(false);

//    actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_anteriorpl);

//    //posteriorplane
//    m_MapperFEM_later_posteripl->SetInputData(posteriorPlaneSource->GetOutput());
//    m_MapperFEM_later_posteripl->Update();
//    m_ActorFEM_later_posteripl->SetMapper(m_MapperFEM_later_posteripl);
//    m_ActorFEM_later_posteripl->SetVisibility(false);

//    actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_posteripl);

//    //chamferplane1
//    m_MapperFEM_later_Chamf1->SetInputData(anteriorDistalChamferPlaneSource->GetOutput());
//    m_MapperFEM_later_Chamf1->Update();
//    m_ActorFEM_later_Chamf1->SetMapper(m_MapperFEM_later_Chamf1);
//    m_ActorFEM_later_Chamf1->SetVisibility(false);

//    actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_Chamf1);

//    //chamferplane2
//    m_MapperFEM_later_Chamf2->SetInputData(posteriorDistalChamferPlaneSource->GetOutput());
//    m_MapperFEM_later_Chamf2->Update();
//    m_ActorFEM_later_Chamf2->SetMapper(m_MapperFEM_later_Chamf2);
//    m_ActorFEM_later_Chamf2->SetVisibility(false);

//    actorAssem_fem_Lateral->AddPart(m_ActorFEM_later_Chamf2);
//    //------------------------

//    emit SignalCutdata_femur1(appendFilter_combined_femur->GetOutput());
}

void ImplantLoad::cropStl_Tibia(vtkPolyData* surfacetibiadata,vtkRenderer* anteriorTibia_renderer,vtkRenderer* DistalTibia_renderer, vtkRenderer* posteriorTibia_renderer,
                                double* t_LateralPlateau, double* t_MedialPlateau)
{

    vtkSmartPointer<vtkPlaneSource> distalPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();

    for (vtkIdType i = 0; i < edgePoints_tib->GetNumberOfPoints(); i++)
    {
        double pointT[3];
        edgePoints_tib->GetPoint(i, pointT);

        if (i == 1)
        {

            distalPlaneSource_tib->SetPoint1(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
            distalPlaneSourcebb->SetPoint1(pointT[0], pointT[1], pointT[2]);
        }
        else if (i == 2)
        {


            distalPlaneSource_tib->SetOrigin(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
            distalPlaneSourcebb->SetOrigin(pointT[0], pointT[1], pointT[2]);
        }
        else if (i == 6)
        {

            distalPlaneSource_tib->SetPoint2(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
            distalPlaneSourcebb->SetPoint2(pointT[0], pointT[1], pointT[2]);
        }
    }

    distalPlaneSource_tib->Update();

    double distPlaneCenter[3];
    distalPlaneSource_tib->GetCenter(distPlaneCenter);

    qDebug()<< "plane normal Orignal = " << distalPlaneSource_tib->GetNormal()[0]
            << distalPlaneSource_tib->GetNormal()[1]<< distalPlaneSource_tib->GetNormal()[2];
    qDebug()<< "plane origin Orignal = " << distalPlaneSource_tib->GetOrigin()[0]<<
               distalPlaneSource_tib->GetOrigin()[1]<<distalPlaneSource_tib->GetOrigin()[2];


    /// cropping part
    double boneXLength = vtkMath::Distance2BetweenPoints(t_MedialPlateau, t_LateralPlateau);
    boneXLength = std::sqrt(boneXLength);

    vtkSmartPointer<vtkCubeSource> boundingBoxBone = vtkSmartPointer<vtkCubeSource>::New();
    boundingBoxBone->SetXLength(boneXLength*2.5);
    boundingBoxBone->SetYLength(boneXLength*2.5);
    boundingBoxBone->SetZLength(boneXLength*2.5);
    boundingBoxBone->SetCenter(actor_tib_Anter->GetCenter());
    boundingBoxBone->Update();

    vtkNew<vtkImplicitPolyDataDistance> implicitFunction;
    implicitFunction->SetInput(boundingBoxBone->GetOutput()); //bbt implantBBTransformFilter

    //    vtkNew<vtkClipPolyData> clipper;
    //    clipper->SetInputData(surfacetibiadata);
    //    clipper->SetClipFunction(implicitFunction);
    //    clipper->SetInsideOut(true); // Set to true to keep the inside part
    //    clipper->Update();

    //----divya used the clipping part as seperate function for dynamic updation of cutting planes-----
    FirstCutTib = ClippingFn_Tibia(surfacetibiadata,distalPlaneSource_tib,0, m_dummytransformTest);


    //vtkNew<vtkClipPolyData> bonetopClipper;
    bonetopClipper->SetInputData(surfacetibiadata);
    bonetopClipper->SetClipFunction(implicitFunction);
    bonetopClipper->SetInsideOut(false); // Set to true to keep the inside part
    bonetopClipper->Update();

    //-------Combine the cropped data and non cropped upper part-----------
    appendFilter_combined_tibia->AddInputData(FirstCutTib);
    appendFilter_combined_tibia->AddInputData(bonetopClipper->GetOutput());
    appendFilter_combined_tibia->Update();

    //---------Appending plane and stl tohether using assembly-OK------------
    //Anterior tibia

    extrusiontib_ante_distalpl->SetInputConnection(distalPlaneSource_tib->GetOutputPort());
    extrusiontib_ante_distalpl->SetExtrusionTypeToNormalExtrusion();
    extrusiontib_ante_distalpl->SetVector(0, 0, 1);
    extrusiontib_ante_distalpl->SetScaleFactor(1.5);
    extrusiontib_ante_distalpl->Update();

    m_Mappertib_ante_distalpl->SetInputData(extrusiontib_ante_distalpl->GetOutput());
    m_Mappertib_ante_distalpl->Update();
    m_Actortib_ante_distalpl->SetMapper(m_Mappertib_ante_distalpl);
    m_Actortib_ante_distalpl->SetVisibility(true);//placing the cutting plane along with the implant but not showing it.
    m_Actortib_ante_distalpl->GetProperty()->SetColor(0.0, 1.0, 0.0);
    m_Actortib_ante_distalpl->GetProperty()->SetOpacity(0.3);
    m_Actortib_ante_distalpl->ForceOpaqueOn();
    actorAssem_tib_Anter->AddPart(m_Actortib_ante_distalpl);

    //Distal tibia

    extrusiontib_dist_distalpl->SetInputConnection(distalPlaneSource_tib->GetOutputPort());
    extrusiontib_dist_distalpl->SetExtrusionTypeToNormalExtrusion();
    extrusiontib_dist_distalpl->SetVector(0, 0, 1);
    extrusiontib_dist_distalpl->SetScaleFactor(1.5);
    extrusiontib_dist_distalpl->Update();

    m_Mappertib_dist_distalpl->SetInputData(extrusiontib_dist_distalpl->GetOutput());
    m_Mappertib_dist_distalpl->Update();
    m_Actortib_dist_distalpl->SetMapper(m_Mappertib_dist_distalpl);
    m_Actortib_dist_distalpl->SetVisibility(true);//placing the cutting plane along with the implant but not showing it.
    m_Actortib_dist_distalpl->GetProperty()->SetColor(0.0, 1.0, 0.0);
    m_Actortib_dist_distalpl->GetProperty()->SetOpacity(0.3);
    m_Actortib_dist_distalpl->ForceOpaqueOn();
    actorAssem_tib_Distal->AddPart(m_Actortib_dist_distalpl);

    //Lateral tibia

    extrusiontib_later_distalpl->SetInputConnection(distalPlaneSource_tib->GetOutputPort());
    extrusiontib_later_distalpl->SetExtrusionTypeToNormalExtrusion();
    extrusiontib_later_distalpl->SetVector(0, 0, 1);
    extrusiontib_later_distalpl->SetScaleFactor(1.5);
    extrusiontib_later_distalpl->Update();

    m_Mappertib_later_distalpl->SetInputData(extrusiontib_later_distalpl->GetOutput());
    m_Mappertib_later_distalpl->Update();
    m_Actortib_later_distalpl->SetMapper(m_Mappertib_later_distalpl);
    m_Actortib_later_distalpl->SetVisibility(true);//placing the cutting plane along with the implant but not showing it.
    m_Actortib_later_distalpl->GetProperty()->SetColor(0.0, 1.0, 0.0);
    m_Actortib_later_distalpl->GetProperty()->SetOpacity(0.3);
    m_Actortib_later_distalpl->ForceOpaqueOn();
    actorAssem_tib_Lateral->AddPart(m_Actortib_later_distalpl);
    //------------------------
//    m_Mappertib_ante_distalpl->SetInputData(distalPlaneSource_tib->GetOutput());
//    m_Mappertib_ante_distalpl->Update();
//    m_Actortib_ante_distalpl->SetMapper(m_Mappertib_ante_distalpl);
//    m_Actortib_ante_distalpl->SetVisibility(false);//placing the cutting plane along with the implant but not showing it.

//    actorAssem_tib_Anter->AddPart(m_Actortib_ante_distalpl);

//    //Distal tibia
//    m_Mappertib_dist_distalpl->SetInputData(distalPlaneSource_tib->GetOutput());
//    m_Mappertib_dist_distalpl->Update();
//    m_Actortib_dist_distalpl->SetMapper(m_Mappertib_dist_distalpl);
//    m_Actortib_dist_distalpl->SetVisibility(false);//placing the cutting plane along with the implant but not showing it.

//    actorAssem_tib_Distal->AddPart(m_Actortib_dist_distalpl);

//    //Lateral tibia
//    m_Mappertib_later_distalpl->SetInputData(distalPlaneSource_tib->GetOutput());
//    m_Mappertib_later_distalpl->Update();
//    m_Actortib_later_distalpl->SetMapper(m_Mappertib_later_distalpl);
//    m_Actortib_later_distalpl->SetVisibility(false);//placing the cutting plane along with the implant but not showing it.

//    actorAssem_tib_Lateral->AddPart(m_Actortib_later_distalpl);
    //------------------------

    emit SignalCutdata_tibia1(appendFilter_combined_tibia->GetOutput()); //testing
}


//-------------------------------------------------------------------
//vtkSmartPointer<vtkPolyData> ImplantLoad::ClipPolyDataWithPlane(vtkSmartPointer<vtkPolyData> inputPolyData, vtkSmartPointer<vtkPlaneSource> planeSource,
//                                                                int side,vtkSmartPointer<vtkTransform> m_transd ,QString kneepart)
//{
//    vtkSmartPointer<vtkPolyData> planePolyData_obj1 =  vtkSmartPointer<vtkPolyData> ::New();

//    //-----divya added-----
//    if(kneepart == "femur")
//    {
//        vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter_femPlanes = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//        transformFilter_femPlanes->RemoveAllInputs();
//        transformFilter_femPlanes->SetInputData(planeSource->GetOutput());
//        transformFilter_femPlanes->SetTransform(m_transd); // Apply the assembly transform
//        transformFilter_femPlanes->Update();
//        planePolyData_obj1 = transformFilter_femPlanes->GetOutput();

//    }
//    else if(kneepart == "tibia")
//    {
//        vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter_TibiaPlanes = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//        transformFilter_TibiaPlanes->RemoveAllInputs();
//        transformFilter_TibiaPlanes->SetInputData(planeSource->GetOutput());
//        transformFilter_TibiaPlanes->SetTransform(m_transd); // Apply the assembly transform
//        transformFilter_TibiaPlanes->Update();
//        planePolyData_obj1 = transformFilter_TibiaPlanes->GetOutput();

//    }


//    // Create an implicit function from the plane polydata
//    implicitDistance_obj1->SetInput(planePolyData_obj1);

//    // Clip the polydata
//    clipper_Obj1->RemoveAllInputs();
//    clipper_Obj1->SetInputData(inputPolyData /*decimator->GetOutput()*/);
//    clipper_Obj1->SetClipFunction(implicitDistance_obj1);  // Clip using the plane
//    clipper_Obj1->GenerateClippedOutputOff();// DIVYA ADDED 23-1-25

//    if (side == 0)
//    {
//        clipper_Obj1->InsideOutOn(); // Clipping above the plane
//    }
//    else
//    {
//        clipper_Obj1->InsideOutOff(); // Clipping below the plane
//    }

//    //timer->StartTimer();//---testing

//    clipper_Obj1->Update();



//    return clipper_Obj1/*subdivider*/->GetOutput();
//}



vtkSmartPointer<vtkPolyData> ImplantLoad::ClipPolyDataWithPlane(vtkSmartPointer<vtkPolyData> inputPolyData, vtkSmartPointer<vtkPlaneSource> planeSource, int side,vtkSmartPointer<vtkTransform> m_transd
                                                                ,QString kneepart)
{
    double origin[3], point1[3], point2[3];
    planeSource->GetOutput()->GetPoint(0, origin);
    planeSource->GetOutput()->GetPoint(1, point1);
    planeSource->GetOutput()->GetPoint(2, point2);

      double v1[3], v2[3], normal[3];
      vtkMath::Subtract(point1, origin, v1);
      vtkMath::Subtract(point2, origin, v2);
      vtkMath::Cross(v1, v2, normal);
      vtkMath::Normalize(normal);

      double transformedOrigin[3], transformedNormal[3];
      m_transd->TransformPoint(origin, transformedOrigin);
      m_transd->TransformNormalAtPoint(origin, normal, transformedNormal);

      if (side == 0) {
          for (int i = 0; i < 3; ++i)
              transformedNormal[i] = -transformedNormal[i];
      }


      vtkSmartPointer<vtkPlane> clipPlane = vtkSmartPointer<vtkPlane>::New();
      clipPlane->SetOrigin(transformedOrigin);
      clipPlane->SetNormal(transformedNormal);
      clipPlane->Modified();

      qDebug() << "---- Transformed Plane Origin:" << transformedOrigin[0] << transformedOrigin[1] << transformedOrigin[2];
      qDebug() << "---- Transformed Plane Normal:" << transformedNormal[0] << transformedNormal[1] << transformedNormal[2];

      vtkSmartPointer<vtkPlaneCollection> planes = vtkSmartPointer<vtkPlaneCollection>::New();
      planes->AddItem(clipPlane);
      planes->Modified();


      vtkSmartPointer<vtkClipClosedSurface> clipper = vtkSmartPointer<vtkClipClosedSurface>::New();
      clipper->SetInputData(inputPolyData);
      clipper->SetClippingPlanes(planes);
      clipper->SetGenerateFaces(true);
      clipper->SetPassPointData(true);
      clipper->SetBaseColor(1.0, 1.0, 1.0);  // Base mesh color
      clipper->SetClipColor(0.5, 0.0, 0.0);  // Clipped face color
      clipper->Update();
      double bounds[6];
      inputPolyData->GetBounds(bounds);
      qDebug() << "---------------Bounds: Z from " << bounds[4] << " to " << bounds[5];
      qDebug() << "---------------Plane Origin Z: " << transformedOrigin[2];

      return clipper->GetOutput();
//    //vtkSmartPointer<vtkPolyData> planePolyData_obj1 =  vtkSmartPointer<vtkPolyData> ::New(); //Commented on 13-02-25 as it for not properly clipping
//   vtkSmartPointer<vtkPlane> clipPlane_obj1 = vtkSmartPointer<vtkPlane>::New();//Kiran Added for clipping 13-02-25

//    //-----divya added-----
//    if(kneepart == "femur")
//    {
//        vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter_femPlanes = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//        transformFilter_femPlanes->RemoveAllInputs();
//        transformFilter_femPlanes->SetInputData(planeSource->GetOutput());
//        transformFilter_femPlanes->SetTransform(m_transd); // Apply the assembly transform
//        transformFilter_femPlanes->Update();
//        //planePolyData_obj1 = transformFilter_femPlanes->GetOutput();
//        //------------Added by kiran to retrive the orgin and normal for applying it the plane for clipping in femur------------

//        vtkSmartPointer<vtkPolyData> transformedPlane = transformFilter_femPlanes->GetOutput();

//        // Extract transformed origin
//        double transformedOrigin[3];
//        transformedPlane->GetPoint(0, transformedOrigin); // First point is origin

//        // Extract transformed normal
//        double transformedNormal[3];
//        double p1[3], p2[3];

//        transformedPlane->GetPoint(1, p1); // Second point
//        transformedPlane->GetPoint(2, p2); // Third point

//        vtkMath::Subtract(p1, transformedOrigin, p1);
//        vtkMath::Subtract(p2, transformedOrigin, p2);
//        vtkMath::Cross(p1, p2, transformedNormal);
//        vtkMath::Normalize(transformedNormal);

//        // Set to plane
//        clipPlane_obj1->SetOrigin(transformedOrigin);
//        clipPlane_obj1->SetNormal(transformedNormal);

////        qDebug() << "Transformed Plane Origin: " << transformedOrigin[0] << transformedOrigin[1] << transformedOrigin[2];
////        qDebug() << "Transformed Plane Normal: " << transformedNormal[0] << transformedNormal[1] << transformedNormal[2];

//    }
//    else if(kneepart == "tibia")
//    {
//        vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter_TibiaPlanes = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//        transformFilter_TibiaPlanes->RemoveAllInputs();
//        transformFilter_TibiaPlanes->SetInputData(planeSource->GetOutput());
//        transformFilter_TibiaPlanes->SetTransform(m_transd); // Apply the assembly transform
//        transformFilter_TibiaPlanes->Update();
//       // planePolyData_obj1 = transformFilter_TibiaPlanes->GetOutput();

//        //------------Added by kiran to retrive the orgin and normal for applying it the plane for clipping in femur------------
//        vtkSmartPointer<vtkPolyData> transformedPlane = transformFilter_TibiaPlanes->GetOutput();

//        // Extract transformed origin
//        double transformedOrigin[3];
//        transformedPlane->GetPoint(0, transformedOrigin); // First point is origin

//        // Extract transformed normal
//        double transformedNormal[3];
//        double p1[3], p2[3];

//        transformedPlane->GetPoint(1, p1); // Second point
//        transformedPlane->GetPoint(2, p2); // Third point

//        vtkMath::Subtract(p1, transformedOrigin, p1);
//        vtkMath::Subtract(p2, transformedOrigin, p2);
//        vtkMath::Cross(p1, p2, transformedNormal);
//        vtkMath::Normalize(transformedNormal);

//        // Set to vtkPlane
//        clipPlane_obj1->SetOrigin(transformedOrigin);
//        clipPlane_obj1->SetNormal(transformedNormal);

////        qDebug() << "Transformed Plane Origin: " << transformedOrigin[0] << transformedOrigin[1] << transformedOrigin[2];
////        qDebug() << "Transformed Plane Normal: " << transformedNormal[0] << transformedNormal[1] << transformedNormal[2];

//    }


//    // Create an implicit function from the plane polydata
//   // implicitDistance_obj1->SetInput(planePolyData_obj1); //commented on 13-02-25


//    // Clip the polydata
//    clipper_Obj1->RemoveAllInputs();
//    clipper_Obj1->SetInputData(inputPolyData /*decimator->GetOutput()*/);
//   // clipper_Obj1->SetClipFunction(implicitDistance_obj1);  // Clip using the plane //commented on 13-02-25
//    clipper_Obj1->SetClipFunction(clipPlane_obj1);//Kiran Added for clipping 13-02-25

//    clipper_Obj1->GenerateClippedOutputOff();// DIVYA ADDED 23-1-25

//    if (side == 0)
//    {
//        clipper_Obj1->InsideOutOn(); // Clipping above the plane
//    }
//    else
//    {
//        clipper_Obj1->InsideOutOff(); // Clipping below the plane
//    }

//    //timer->StartTimer();//---testing

//    clipper_Obj1->Update();

////    clipper_Obj1->SetClipFunction(nullptr);
////    clipPlane_obj1 = nullptr;

//    return clipper_Obj1/*subdivider*/->GetOutput();
}






//Divya added on 10-1-2025
//void ImplantLoad::DynamicupdationofPlanes(QString btn_nm, vtkPolyData* implant_sourcedata, vtkTransform* transformdata)
//{


//    //Femur dynamic cut 18-1-25
//    if(btn_nm =="pushButton_FAup"  ||  btn_nm =="pushButton_FAleftdown" ||  btn_nm =="pushButton_FArightdown"||
//            btn_nm =="pushButton_FDup" ||  btn_nm =="pushButton_FDleftdown" ||  btn_nm =="pushButton_FDrightdown"||
//            btn_nm =="pushButton_FLup" ||  btn_nm =="pushButton_FLleftdown" ||  btn_nm =="pushButton_FLrightdown" ||
//            btn_nm == "pushButton_FAdown" || btn_nm == "pushButton_FDdown" || btn_nm == "pushButton_FLdown" ||
//            btn_nm =="pushButton_FLleft" ||btn_nm =="pushButton_FLright"
//            /*btn_nm =="pushButton_FAleft" ||  btn_nm =="pushButton_FAright" ||
//                                                            btn_nm =="pushButton_FDleft" ||  btn_nm =="pushButton_FDright"*/)

//    {
//        if(btn_nm =="pushButton_FAup" ||  btn_nm =="pushButton_FLup")
//        {
//            qDebug()<<" ImplantLoad::DynamicupdationofPlanes::Femur::cond1";

//            UpdatedCutfemur = ClippingFn_Femur(FirstCutFem,distalPlaneSource_fem, posteriorPlaneSource, anteriorPlaneSource,
//                                               posteriorDistalChamferPlaneSource, anteriorDistalChamferPlaneSource, transformdata);

//            m_objKinematics->dynamicPlanesFemur(edgePoints_fem.GetPointer(),  transformdata, impThick_dist, impThick_post);

//            UpdatedCutfemur->Modified();


//        }
//        else if(btn_nm == "pushButton_FAdown" || btn_nm =="pushButton_FAleftdown" ||btn_nm =="pushButton_FArightdown"
//                || btn_nm == "pushButton_FDdown" ||  btn_nm =="pushButton_FDleftdown" ||  btn_nm =="pushButton_FDrightdown"
//                || btn_nm == "pushButton_FLdown"||  btn_nm =="pushButton_FLleftdown" ||  btn_nm =="pushButton_FLrightdown"
//                || btn_nm =="pushButton_FLleft" ||btn_nm =="pushButton_FLright"
//                || btn_nm =="pushButton_FDup" )
//        {
//            qDebug()<<" ImplantLoad::DynamicupdationofPlanes::Femur::cond2";

//            UpdatedCutfemur = ClippingFn_Femur(implant_sourcedata,distalPlaneSource_fem,
//                                               posteriorPlaneSource,
//                                               anteriorPlaneSource,
//                                               posteriorDistalChamferPlaneSource,
//                                               anteriorDistalChamferPlaneSource,
//                                               transformdata);

//            m_objKinematics->dynamicPlanesFemur(edgePoints_fem.GetPointer(),  transformdata, impThick_dist, impThick_post);


//            UpdatedCutfemur->Modified();
//        }

//        if(m_fem_firsttime == true)
//        {
//            appendFilter_combined_femur->RemoveAllInputs();
//            appendFilter_combined_femur->AddInputData(UpdatedCutfemur);
//            appendFilter_combined_femur->AddInputData(holeFilleroutsideside->GetOutput());
//            m_fem_firsttime = false;
//        }

//        //updating the firstcutfem
//        FirstCutFem = UpdatedCutfemur;
//        appendFilter_combined_femur->Update();

//    }
//    //Tibia  dynamic cut
//    if(btn_nm =="pushButton_TAup" || btn_nm =="pushButton_TAdown" ||  btn_nm =="pushButton_TAleftdown" ||btn_nm =="pushButton_TArightdown"
//            ||btn_nm =="pushButton_TDup" || btn_nm =="pushButton_TDdown" || btn_nm =="pushButton_TDleftdown" ||  btn_nm =="pushButton_TDrightdown"||
//            btn_nm =="pushButton_TLup" || btn_nm =="pushButton_TLdown" ||  btn_nm =="pushButton_TLleftdown"||  btn_nm =="pushButton_TLrightdown")
//    {


//        distalPlaneSource_tib->Update();
//        if(btn_nm == "pushButton_TAup" || btn_nm == "pushButton_TAleftdown" || btn_nm == "pushButton_TArightdown"||
//                btn_nm == "pushButton_TDup" || btn_nm == "pushButton_TDleftdown" || btn_nm == "pushButton_TDrightdown"||
//                btn_nm == "pushButton_TLup" || btn_nm == "pushButton_TLleftdown" || btn_nm == "pushButton_TLrightdown"|| btn_nm == "pushButton_TDdown")
//        {
//            //qDebug()<<" Cp1";
//            UpdatedCuttibia = ClippingFn_Tibia(implant_sourcedata, distalPlaneSource_tib,0, transformdata);
//            UpdatedCuttibia->Modified();

//            m_objKinematics->dynamicPlanesTibia(edgePoints_tib.GetPointer(),  transformdata, t_implantPolyThick);

//        }
//        else if(btn_nm == "pushButton_TAdown"  /*|| btn_nm == "pushButton_TDdown"*/ || btn_nm == "pushButton_TLdown" )
//        {
//            //qDebug()<<" Cp2";
//            UpdatedCuttibia = ClippingFn_Tibia(FirstCutTib, distalPlaneSource_tib,0, transformdata);
//            UpdatedCuttibia->Modified();

//            m_objKinematics->dynamicPlanesTibia(edgePoints_tib.GetPointer(),  transformdata, t_implantPolyThick);

//        }


//        if(m_tib_firsttime == true)
//        {
//            appendFilter_combined_tibia->RemoveAllInputs();
//            appendFilter_combined_tibia->AddInputData(UpdatedCuttibia);
//            appendFilter_combined_tibia->AddInputData(bonetopClipper->GetOutput());
//            m_tib_firsttime = false;
//        }

//        //updating the firstcuttib
//        FirstCutTib = UpdatedCuttibia;

//        distalPlaneSource_tib->Update();
//        appendFilter_combined_tibia->Update();

//    }
//}





//kiran
void ImplantLoad::DynamicupdationofPlanes(QString btn_nm, vtkPolyData* implant_sourcedata, vtkTransform* transformdata)
{


    //Femur dynamic cut 18-1-25
    if(btn_nm =="pushButton_FAup"  ||  btn_nm =="pushButton_FAleftdown" ||  btn_nm =="pushButton_FArightdown"||
            btn_nm =="pushButton_FDup" ||  btn_nm =="pushButton_FDleftdown" ||  btn_nm =="pushButton_FDrightdown"||
            btn_nm =="pushButton_FLup" ||  btn_nm =="pushButton_FLleftdown" ||  btn_nm =="pushButton_FLrightdown" ||
            btn_nm == "pushButton_FAdown" || btn_nm == "pushButton_FDdown" || btn_nm == "pushButton_FLdown" ||
            btn_nm =="pushButton_FLleft" ||btn_nm =="pushButton_FLright" ||
            btn_nm =="pushButton_FAleft" ||  btn_nm =="pushButton_FAright" ||
                                                            btn_nm =="pushButton_FDleft" ||  btn_nm =="pushButton_FDright")

    {
        if(btn_nm =="pushButton_FAup" ||  btn_nm =="pushButton_FLup")
        {
            qDebug()<<" ImplantLoad::DynamicupdationofPlanes::Femur::cond1";

            UpdatedCutfemur = ClippingFn_Femur(implant_sourcedata,distalPlaneSource_fem, posteriorPlaneSource, anteriorPlaneSource,
                                               posteriorDistalChamferPlaneSource, anteriorDistalChamferPlaneSource, transformdata);

            m_objKinematics->dynamicPlanesFemur(edgePoints_fem.GetPointer(),  transformdata, impThick_dist, impThick_post);

            UpdatedCutfemur->Modified();


        }
        else if(btn_nm == "pushButton_FAdown" || btn_nm =="pushButton_FAleftdown" ||btn_nm =="pushButton_FArightdown"
                || btn_nm == "pushButton_FDdown" ||  btn_nm =="pushButton_FDleftdown" ||  btn_nm =="pushButton_FDrightdown"
                || btn_nm == "pushButton_FLdown"||  btn_nm =="pushButton_FLleftdown" ||  btn_nm =="pushButton_FLrightdown"
                || btn_nm =="pushButton_FLleft" ||btn_nm =="pushButton_FLright"
                || btn_nm =="pushButton_FDup"||btn_nm =="pushButton_FAleft" ||  btn_nm =="pushButton_FAright"
                || btn_nm =="pushButton_FDleft" ||  btn_nm =="pushButton_FDright" )
        {
            qDebug()<<" ImplantLoad::DynamicupdationofPlanes::Femur::cond2";

            UpdatedCutfemur = ClippingFn_Femur(FirstCutFem,distalPlaneSource_fem,
                                               posteriorPlaneSource,
                                               anteriorPlaneSource,
                                               posteriorDistalChamferPlaneSource,
                                               anteriorDistalChamferPlaneSource,
                                               transformdata);

            m_objKinematics->dynamicPlanesFemur(edgePoints_fem.GetPointer(),  transformdata, impThick_dist, impThick_post);


            UpdatedCutfemur->Modified();
        }

        if(m_fem_firsttime == true)
        {
            appendFilter_combined_femur->RemoveAllInputs();
            appendFilter_combined_femur->AddInputData(UpdatedCutfemur);
            appendFilter_combined_femur->AddInputData(holeFilleroutsideside->GetOutput());
            m_fem_firsttime = false;
        }

        //updating the firstcutfem
        FirstCutFem = UpdatedCutfemur;
        appendFilter_combined_femur->Update();

    }
//    //Tibia  dynamic cut
//    if(btn_nm =="pushButton_TAup" || btn_nm =="pushButton_TAdown" ||  btn_nm =="pushButton_TAleftdown" ||btn_nm =="pushButton_TArightdown"
//            ||btn_nm =="pushButton_TDup" || btn_nm =="pushButton_TDdown" || btn_nm =="pushButton_TDleftdown" ||  btn_nm =="pushButton_TDrightdown"||
//            btn_nm =="pushButton_TLup" || btn_nm =="pushButton_TLdown" ||  btn_nm =="pushButton_TLleftdown"||  btn_nm =="pushButton_TLrightdown"
//            ||btn_nm =="pushButton_TAleft" ||  btn_nm =="pushButton_TAright" ||
//            btn_nm =="pushButton_TDleft" ||  btn_nm =="pushButton_TDright")
        if(btn_nm =="pushButton_TAup" || btn_nm =="pushButton_TAdown" ||  btn_nm =="pushButton_TAleftdown" ||btn_nm =="pushButton_TArightdown"
                ||btn_nm =="pushButton_TDup" || btn_nm =="pushButton_TDdown" || btn_nm =="pushButton_TDleftdown" ||  btn_nm =="pushButton_TDrightdown"||
                btn_nm =="pushButton_TLup" || btn_nm =="pushButton_TLdown" ||  btn_nm =="pushButton_TLleftdown"||  btn_nm =="pushButton_TLrightdown"
                ||btn_nm =="pushButton_TAleft" ||  btn_nm =="pushButton_TAright" ||
                btn_nm =="pushButton_TDleft" ||  btn_nm =="pushButton_TDright" || btn_nm =="pushButton_TLright" || btn_nm =="pushButton_TLleft" )


    {


        distalPlaneSource_tib->Update();
//        if(btn_nm == "pushButton_TAup" || btn_nm == "pushButton_TAleftdown" || btn_nm == "pushButton_TArightdown"||
//                btn_nm == "pushButton_TDup" || btn_nm == "pushButton_TDleftdown" || btn_nm == "pushButton_TDrightdown"||
//                btn_nm == "pushButton_TLup" || btn_nm == "pushButton_TLleftdown" || btn_nm == "pushButton_TLrightdown"|| btn_nm == "pushButton_TDdown "
//                ||btn_nm =="pushButton_TAleft" ||  btn_nm =="pushButton_TAright" ||
//                btn_nm =="pushButton_TDleft" ||  btn_nm =="pushButton_TDright" || btn_nm =="pushButton_TLright" || btn_nm =="pushButton_TLleft" ||btn_nm == "pushButton_TAdown"  || btn_nm == "pushButton_TLdown" )
//        {
            //qDebug()<<" Cp1";
            UpdatedCuttibia = ClippingFn_Tibia(implant_sourcedata, distalPlaneSource_tib,0, transformdata);
            UpdatedCuttibia->Modified();

            m_objKinematics->dynamicPlanesTibia(edgePoints_tib.GetPointer(),  transformdata, t_implantPolyThick);

//        }
//        else if(btn_nm == "pushButton_TAdown"  || btn_nm == "pushButton_TDdown" || btn_nm == "pushButton_TLdown" )
//        {
//            //qDebug()<<" Cp2";
//            UpdatedCuttibia = ClippingFn_Tibia(FirstCutTib, distalPlaneSource_tib,0, transformdata);
//            UpdatedCuttibia->Modified();

//            m_objKinematics->dynamicPlanesTibia(edgePoints_tib.GetPointer(),  transformdata, t_implantPolyThick);

//        }


        if(m_tib_firsttime == true)
        {
            appendFilter_combined_tibia->RemoveAllInputs();
            appendFilter_combined_tibia->AddInputData(UpdatedCuttibia);
            appendFilter_combined_tibia->AddInputData(bonetopClipper->GetOutput());
            m_tib_firsttime = false;
        }

        //updating the firstcuttib
        FirstCutTib = UpdatedCuttibia;

        distalPlaneSource_tib->Update();
        appendFilter_combined_tibia->Update();

    }
}







vtkSmartPointer<vtkPolyData> ImplantLoad::ClippingFn_Tibia(vtkPolyData* surfacetibiadata1,vtkPlaneSource* distalPlaneSource_tib1, int side, vtkTransform* transData)
{
    clippedPolyData_tibia = ClipPolyDataWithPlane(surfacetibiadata1, distalPlaneSource_tib1, side/*0*/, transData, "tibia"); // 0
    clippedPolyData_tibia->Modified();

    //----divya added logic for closing the cut part--------
    //Closing the clipped data(will not get expected results with vtkFillholesFilter bcz the boundary of the hole can be missing)
    //Extract boundary edges of the clipped polydata

    featureEdgesdistTib->RemoveAllInputs();
    featureEdgesdistTib->SetInputData(clippedPolyData_tibia);
    featureEdgesdistTib->BoundaryEdgesOn();
    featureEdgesdistTib->FeatureEdgesOff();
    featureEdgesdistTib->ManifoldEdgesOff();
    featureEdgesdistTib->NonManifoldEdgesOff();
    featureEdgesdistTib->Update();

    //Fill the extracted boundary

    boundaryEdgesdistTib = featureEdgesdistTib->GetOutput();

    // Clean up boundary edges
    cleanEdges_tib->RemoveAllInputs();
    cleanEdges_tib->SetInputData(boundaryEdgesdistTib);
    cleanEdges_tib->Update();

    //Fill the hole using vtkContourTriangulator
    triangulator_distTib->RemoveAllInputs();
    triangulator_distTib->SetInputData(cleanEdges_tib->GetOutput());
    triangulator_distTib->Update();

    //Set color to the filled boundary
    BoundaryfilledColorcut_tib->RemoveAllObservers();
    BoundaryfilledColorcut_tib->SetNumberOfComponents(3);
    BoundaryfilledColorcut_tib->SetNumberOfTuples(triangulator_distTib->GetOutput()->GetNumberOfCells());
    BoundaryfilledColorcut_tib->FillComponent(0, 101);  // Red channel
    BoundaryfilledColorcut_tib->FillComponent(1, 101);  // Green channel
    BoundaryfilledColorcut_tib->FillComponent(2, 101);  // Blue channel
    triangulator_distTib->GetOutput()->GetCellData()->SetScalars(BoundaryfilledColorcut_tib);

    //SetColor to the original cut data:
    BoundaryfilledOriData1_tib->RemoveAllObservers();
    BoundaryfilledOriData1_tib->SetNumberOfComponents(3);
    BoundaryfilledOriData1_tib->SetNumberOfTuples(clippedPolyData_tibia->GetNumberOfCells());
    BoundaryfilledOriData1_tib->FillComponent(0, 255);  // Red channel
    BoundaryfilledOriData1_tib->FillComponent(1, 255);  // Green channel
    BoundaryfilledOriData1_tib->FillComponent(2, 255);  // Blue channel
    clippedPolyData_tibia->GetCellData()->SetScalars(BoundaryfilledOriData1_tib);

    clippedPolyData_tibia->Modified();

    appendFilter_cut1_Tib->RemoveAllInputs();
    appendFilter_cut1_Tib->AddInputData(clippedPolyData_tibia);
    appendFilter_cut1_Tib->AddInputData(triangulator_distTib->GetOutput());
    appendFilter_cut1_Tib->Update();

    //------------------Apply the transform to plane----------
    m_Actortib_ante_distalpl->SetUserTransform(transData);
    m_Actortib_dist_distalpl->SetUserTransform(transData);
    m_Actortib_later_distalpl->SetUserTransform(transData);

//-------------------------------------------

    return appendFilter_cut1_Tib->GetOutput();

    //-----------------------------------------------
}

vtkSmartPointer<vtkPolyData> ImplantLoad::ClippingFn_Femur(vtkPolyData * surfacefemurdata,
                                                           vtkPlaneSource *distalplaneFm,
                                                           vtkPlaneSource *posterioplaneFem,
                                                           vtkPlaneSource *anteriorplaneFem,
                                                           vtkPlaneSource *Chamf1planeFem,
                                                           vtkPlaneSource *Chamf2planeFem,
                                                           vtkTransform * transformdataFem)
{
    qDebug()<<" *********Cut1**************";
    clippedPolyData_femur1 = ClipPolyDataWithPlane(clipperCutFem->GetOutput(), distalplaneFm, 0, transformdataFem,"femur"); // 0
    clippedPolyData_femur1->Modified();

    cleanEdgescut1_Fem->RemoveAllInputs();
    cleanEdgescut1_Fem->SetInputData(clippedPolyData_femur1);
    cleanEdgescut1_Fem->Update();

    fillHolesFemur1->SetInputData(cleanEdgescut1_Fem->GetOutput());
    fillHolesFemur1->SetHoleSize(10000);
    fillHolesFemur1->Update();

    normalsFemur1->SetInputData(fillHolesFemur1->GetOutput());
    normalsFemur1->ConsistencyOn();
    normalsFemur1->SplittingOff();
    normalsFemur1->Update();


//    ////*********Cut2**************
    clippedPolyData_femur2 = ClipPolyDataWithPlane(normalsFemur1->GetOutput(), anteriorplaneFem, 1,transformdataFem, "femur"); // 1
    clippedPolyData_femur2->Modified();

    cleanEdgescut2_Fem->RemoveAllInputs();
    cleanEdgescut2_Fem->SetInputData(clippedPolyData_femur2);
    cleanEdgescut2_Fem->Update();

    fillHolesFemur2->SetInputData(cleanEdgescut2_Fem->GetOutput());
    fillHolesFemur2->SetHoleSize(10000);
    fillHolesFemur2->Update();

    normalsFemur2->SetInputData(fillHolesFemur2->GetOutput());
    normalsFemur2->ConsistencyOn();
    normalsFemur2->SplittingOff();
    normalsFemur2->Update();
//    //*********Cut3**************
    clippedPolyData_femur3 = ClipPolyDataWithPlane(normalsFemur2->GetOutput(), posterioplaneFem, 0, transformdataFem, "femur"); // 0
    clippedPolyData_femur3->Modified();

    cleanEdgescut3_Fem->RemoveAllInputs();
    cleanEdgescut3_Fem->SetInputData(clippedPolyData_femur3);
    cleanEdgescut3_Fem->Update();

    fillHolesFemur3->SetInputData(cleanEdgescut3_Fem->GetOutput());
    fillHolesFemur3->SetHoleSize(10000);
    fillHolesFemur3->Update();

    normalsFemur3->SetInputData(fillHolesFemur3->GetOutput());
    normalsFemur3->ConsistencyOn();
    normalsFemur3->SplittingOff();
    normalsFemur3->Update();

//    //*********Cut4**************
    clippedPolyData_femur4 = ClipPolyDataWithPlane(normalsFemur3->GetOutput(), Chamf1planeFem, 0, transformdataFem, "femur"); // 0
    clippedPolyData_femur4->Modified();

    cleanEdgescut4_Fem->RemoveAllInputs();
    cleanEdgescut4_Fem->SetInputData(clippedPolyData_femur4);
    cleanEdgescut4_Fem->Update();


    fillHolesFemur4->SetInputData(cleanEdgescut4_Fem->GetOutput());
    fillHolesFemur4->SetHoleSize(10000);
    fillHolesFemur4->Update();

    normalsFemur4->SetInputData(fillHolesFemur4->GetOutput());
    normalsFemur4->ConsistencyOn();
    normalsFemur4->SplittingOff();
    normalsFemur4->Update();

//    //*****Cut5***********
    clippedPolyData_femur5 = ClipPolyDataWithPlane(normalsFemur4->GetOutput(), Chamf2planeFem, 0, transformdataFem, "femur"); // 0
    clippedPolyData_femur5->Modified();

    cleanEdgescut5_Fem ->RemoveAllInputs();
    cleanEdgescut5_Fem->SetInputData(clippedPolyData_femur5);
    cleanEdgescut5_Fem->Update();



    fillHolesFemur5->SetInputData(cleanEdgescut5_Fem->GetOutput());
    fillHolesFemur5->SetHoleSize(10000);
    fillHolesFemur5->Update();

    normalsFemur5->SetInputData(fillHolesFemur5->GetOutput());
    normalsFemur5->ConsistencyOn();
    normalsFemur5->SplittingOff();
    normalsFemur5->Update();


    //-----------Apply the transform to the planes-----------------
    m_ActorFEM_ante_anteriorpl->SetUserTransform(transformdataFem);
    m_ActorFEM_ante_posteripl->SetUserTransform(transformdataFem);
    m_ActorFEM_ante_distalpl->SetUserTransform(transformdataFem);
    m_ActorFEM_ante_Chamf2->SetUserTransform(transformdataFem);
    m_ActorFEM_ante_Chamf1->SetUserTransform(transformdataFem);


    m_ActorFEM_dist_anteriorpl->SetUserTransform(transformdataFem);
    m_ActorFEM_dist_posteripl->SetUserTransform(transformdataFem);
    m_ActorFEM_dist_distalpl->SetUserTransform(transformdataFem);
    m_ActorFEM_dist_Chamf1->SetUserTransform(transformdataFem);
    m_ActorFEM_dist_Chamf2->SetUserTransform(transformdataFem);


    m_ActorFEM_later_anteriorpl->SetUserTransform(transformdataFem);
    m_ActorFEM_later_posteripl->SetUserTransform(transformdataFem);
    m_ActorFEM_later_distalpl->SetUserTransform(transformdataFem);
    m_ActorFEM_later_Chamf1->SetUserTransform(transformdataFem);
    m_ActorFEM_later_Chamf2->SetUserTransform(transformdataFem);
    m_ActorFEM_later_Chamf2->Modified();


   //----------------------------------------------------------


    return normalsFemur5->GetOutput();
//    qDebug()<<" *********Cut1**************";
//    clippedPolyData_femur1 = ClipPolyDataWithPlane(surfacefemurdata, distalplaneFm, 0, transformdataFem,"femur"); // 0
//    clippedPolyData_femur1->Modified();
//    //----divya added logic for closing the cut part--------
//    //Closing the clipped data(will not get expected results with vtkFillholesFilter bcz the boundary of the hole can be missing)
//    //Extract boundary edges of the clipped polydata

//    featureEdgescut1Fem->RemoveAllInputs();
//    featureEdgescut1Fem->SetInputData(clippedPolyData_femur1);
//    featureEdgescut1Fem->BoundaryEdgesOn();
//    featureEdgescut1Fem->FeatureEdgesOff();
//    featureEdgescut1Fem->ManifoldEdgesOff();
//    featureEdgescut1Fem->NonManifoldEdgesOff();
//    featureEdgescut1Fem->Update();

//    //Fill the extracted boundary
//    boundaryEdgesFemcut1 = featureEdgescut1Fem->GetOutput();

//    // Clean up boundary edges
//    cleanEdgescut1_Fem->RemoveAllInputs();
//    cleanEdgescut1_Fem->SetInputData(boundaryEdgesFemcut1);
//    cleanEdgescut1_Fem->Update();

//    //Fill the hole using vtkContourTriangulator
//    triangulatorcut1_Fem->RemoveAllInputs();
//    triangulatorcut1_Fem->SetInputData(cleanEdgescut1_Fem->GetOutput());
//    triangulatorcut1_Fem->Update();

//    //Set color to the filled boundary
//    Boundaryfilledcut1_Fem->RemoveAllObservers();
//    Boundaryfilledcut1_Fem->SetNumberOfComponents(3);
//    Boundaryfilledcut1_Fem->SetNumberOfTuples(triangulatorcut1_Fem->GetOutput()->GetNumberOfCells());
//    Boundaryfilledcut1_Fem->FillComponent(0, 101);  // Red channel
//    Boundaryfilledcut1_Fem->FillComponent(1, 101);  // Green channel
//    Boundaryfilledcut1_Fem->FillComponent(2, 101);  // Blue channel
//    triangulatorcut1_Fem->GetOutput()->GetCellData()->SetScalars(Boundaryfilledcut1_Fem);

//    //SetColor to the original cut data:
//    BoundaryfilledOriData1_Fem->SetNumberOfComponents(3);
//    BoundaryfilledOriData1_Fem->SetNumberOfTuples(clippedPolyData_femur1->GetNumberOfCells());
//    BoundaryfilledOriData1_Fem->FillComponent(0, 255);  // Red channel
//    BoundaryfilledOriData1_Fem->FillComponent(1, 255);  // Green channel
//    BoundaryfilledOriData1_Fem->FillComponent(2, 255);  // Blue channel

//    clippedPolyData_femur1->GetCellData()->SetScalars(BoundaryfilledOriData1_Fem);
//    clippedPolyData_femur1->Modified();

//    appendFilter_cut1_Fem->RemoveAllInputs();
//    appendFilter_cut1_Fem->AddInputData(clippedPolyData_femur1);
//    appendFilter_cut1_Fem->AddInputData(triangulatorcut1_Fem->GetOutput());
//    appendFilter_cut1_Fem->Update();
//    //-----------------------------------------------

//    ////*********Cut2**************
//    clippedPolyData_femur2 = ClipPolyDataWithPlane(appendFilter_cut1_Fem->GetOutput(), anteriorplaneFem, 1,transformdataFem, "femur"); // 1
//    clippedPolyData_femur2->Modified();
//    //----divya added logic for closing the cut part--------
//    //Closing the clipped data(will not get expected results with vtkFillholesFilter bcz the boundary of the hole can be missing)
//    //Extract boundary edges of the clipped polydata

//    featureEdgescut2Fem->RemoveAllInputs();
//    featureEdgescut2Fem->SetInputData(clippedPolyData_femur2);
//    featureEdgescut2Fem->BoundaryEdgesOn();
//    featureEdgescut2Fem->FeatureEdgesOff();
//    featureEdgescut2Fem->ManifoldEdgesOff();
//    featureEdgescut2Fem->NonManifoldEdgesOff();
//    featureEdgescut2Fem->Update();

//    //Fill the extracted boundary
//    boundaryEdgesFemcut2 = featureEdgescut2Fem->GetOutput();

//    // Clean up boundary edges
//    cleanEdgescut2_Fem->RemoveAllInputs();
//    cleanEdgescut2_Fem->SetInputData(boundaryEdgesFemcut2);
//    cleanEdgescut2_Fem->Update();

//    //Fill the hole using vtkContourTriangulator
//    triangulatorcut2_Fem->RemoveAllInputs();
//    triangulatorcut2_Fem->SetInputData(cleanEdgescut2_Fem->GetOutput());
//    triangulatorcut2_Fem->Update();

//    //Set color to the filled boundary
//    Boundaryfilledcut2_Fem->RemoveAllObservers();
//    Boundaryfilledcut2_Fem->SetNumberOfComponents(3);
//    Boundaryfilledcut2_Fem->SetNumberOfTuples(triangulatorcut2_Fem->GetOutput()->GetNumberOfCells());
//    Boundaryfilledcut2_Fem->FillComponent(0, 101);  // Red channel
//    Boundaryfilledcut2_Fem->FillComponent(1, 101);  // Green channel
//    Boundaryfilledcut2_Fem->FillComponent(2, 101);  // Blue channel

//    triangulatorcut2_Fem->GetOutput()->GetCellData()->SetScalars(Boundaryfilledcut2_Fem);

//    //SetColor to the original cut data:
//    //vtkSmartPointer<vtkUnsignedCharArray> BoundaryfilledOriData2 =vtkSmartPointer<vtkUnsignedCharArray>::New();

//    BoundaryfilledOriData2_Fem->SetNumberOfComponents(3);
//    BoundaryfilledOriData2_Fem->SetNumberOfTuples(clippedPolyData_femur2->GetNumberOfCells());
//    BoundaryfilledOriData2_Fem->FillComponent(0, 255);  // Red channel
//    BoundaryfilledOriData2_Fem->FillComponent(1, 255);  // Green channel
//    BoundaryfilledOriData2_Fem->FillComponent(2, 255);  // Blue channel
//    clippedPolyData_femur2->GetCellData()->SetScalars(BoundaryfilledOriData2_Fem);
//    clippedPolyData_femur2->Modified();

//    appendFilter_cut2_Fem->RemoveAllInputs();
//    appendFilter_cut2_Fem->AddInputData(clippedPolyData_femur2);
//    appendFilter_cut2_Fem->AddInputData(triangulatorcut2_Fem->GetOutput());
//    appendFilter_cut2_Fem->Update();
//    //-----------------------------------------------

//    //*********Cut3**************
//    clippedPolyData_femur3 = ClipPolyDataWithPlane(appendFilter_cut2_Fem->GetOutput(), posterioplaneFem, 0, transformdataFem, "femur"); // 0
//    clippedPolyData_femur3->Modified();

//    //----divya added logic for closing the cut part--------
//    //Closing the clipped data(will not get expected results with vtkFillholesFilter bcz the boundary of the hole can be missing)
//    //Extract boundary edges of the clipped polydata

//    featureEdgescut3Fem->RemoveAllInputs();
//    featureEdgescut3Fem->SetInputData(clippedPolyData_femur3);
//    featureEdgescut3Fem->BoundaryEdgesOn();
//    featureEdgescut3Fem->FeatureEdgesOff();
//    featureEdgescut3Fem->ManifoldEdgesOff();
//    featureEdgescut3Fem->NonManifoldEdgesOff();
//    featureEdgescut3Fem->Update();

//    //Fill the extracted boundary
//    boundaryEdgesFemcut3 = featureEdgescut3Fem->GetOutput();

//    // Clean up boundary edges
//    cleanEdgescut3_Fem->RemoveAllInputs();
//    cleanEdgescut3_Fem->SetInputData(boundaryEdgesFemcut3);
//    cleanEdgescut3_Fem->Update();

//    //Fill the hole using vtkContourTriangulator
//    triangulatorcut3_Fem->RemoveAllInputs();
//    triangulatorcut3_Fem->SetInputData(cleanEdgescut3_Fem->GetOutput());
//    triangulatorcut3_Fem->Update();

//    //Set color to the filled boundary
//    Boundaryfilledcut3_Fem->SetNumberOfComponents(3);
//    Boundaryfilledcut3_Fem->SetNumberOfTuples(triangulatorcut3_Fem->GetOutput()->GetNumberOfCells());
//    Boundaryfilledcut3_Fem->FillComponent(0, 101);  // Red channel
//    Boundaryfilledcut3_Fem->FillComponent(1, 101);  // Green channel
//    Boundaryfilledcut3_Fem->FillComponent(2, 101);  // Blue channel
//    triangulatorcut3_Fem->GetOutput()->GetCellData()->SetScalars(Boundaryfilledcut3_Fem);

//    //SetColor to the original cut data:
//    BoundaryfilledOriData3_Fem->SetNumberOfComponents(3);
//    BoundaryfilledOriData3_Fem->SetNumberOfTuples(clippedPolyData_femur3->GetNumberOfCells());
//    BoundaryfilledOriData3_Fem->FillComponent(0, 255);  // Red channel
//    BoundaryfilledOriData3_Fem->FillComponent(1, 255);  // Green channel
//    BoundaryfilledOriData3_Fem->FillComponent(2, 255);  // Blue channel
//    clippedPolyData_femur3->GetCellData()->SetScalars(BoundaryfilledOriData3_Fem);
//    clippedPolyData_femur3->Modified();

//    appendFilter_cut3_Fem->RemoveAllInputs();
//    appendFilter_cut3_Fem->AddInputData(clippedPolyData_femur3);
//    appendFilter_cut3_Fem->AddInputData(triangulatorcut3_Fem->GetOutput());
//    appendFilter_cut3_Fem->Update();
//    //-----------------------------------------------

//    //*********Cut4**************
//    clippedPolyData_femur4 = ClipPolyDataWithPlane(appendFilter_cut3_Fem->GetOutput(), Chamf1planeFem, 0, transformdataFem, "femur"); // 0
//    clippedPolyData_femur4->Modified();

//    //----divya added logic for closing the cut part--------
//    //Closing the clipped data(will not get expected results with vtkFillholesFilter bcz the boundary of the hole can be missing)
//    //Extract boundary edges of the clipped polydata
//    featureEdgescut4Fem->RemoveAllInputs();
//    featureEdgescut4Fem->SetInputData(clippedPolyData_femur4);
//    featureEdgescut4Fem->BoundaryEdgesOn();
//    featureEdgescut4Fem->FeatureEdgesOff();
//    featureEdgescut4Fem->ManifoldEdgesOff();
//    featureEdgescut4Fem->NonManifoldEdgesOff();
//    featureEdgescut4Fem->Update();

//    //Fill the extracted boundary
//    boundaryEdgesFemcut4 = featureEdgescut4Fem->GetOutput();

//    // Clean up boundary edges
//    cleanEdgescut4_Fem->RemoveAllInputs();
//    cleanEdgescut4_Fem->SetInputData(boundaryEdgesFemcut4);
//    cleanEdgescut4_Fem->Update();

//    //Fill the hole using vtkContourTriangulator
//    triangulatorcut4_Fem->RemoveAllInputs();
//    triangulatorcut4_Fem->SetInputData(cleanEdgescut4_Fem->GetOutput());
//    triangulatorcut4_Fem->Update();

//    //Set color to the filled boundary
//    Boundaryfilledcut4_Fem->RemoveAllObservers();
//    Boundaryfilledcut4_Fem->SetNumberOfComponents(3);
//    Boundaryfilledcut4_Fem->SetNumberOfTuples(triangulatorcut4_Fem->GetOutput()->GetNumberOfCells());
//    Boundaryfilledcut4_Fem->FillComponent(0, 101);  // Red channel
//    Boundaryfilledcut4_Fem->FillComponent(1, 101);  // Green channel
//    Boundaryfilledcut4_Fem->FillComponent(2, 101);  // Blue channel
//    triangulatorcut4_Fem->GetOutput()->GetCellData()->SetScalars(Boundaryfilledcut4_Fem);

//    //SetColor to the original cut data:
//    vtkSmartPointer<vtkUnsignedCharArray> BoundaryfilledOriData4 =vtkSmartPointer<vtkUnsignedCharArray>::New();
//    BoundaryfilledOriData4->SetNumberOfComponents(3);
//    BoundaryfilledOriData4->SetNumberOfTuples(clippedPolyData_femur4->GetNumberOfCells());
//    BoundaryfilledOriData4->FillComponent(0, 255);  // Red channel
//    BoundaryfilledOriData4->FillComponent(1, 255);  // Green channel
//    BoundaryfilledOriData4->FillComponent(2, 255);  // Blue channel
//    clippedPolyData_femur4->GetCellData()->SetScalars(BoundaryfilledOriData4);
//    clippedPolyData_femur4->Modified();

//    appendFilter_cut4_Fem ->RemoveAllInputs();
//    appendFilter_cut4_Fem->AddInputData(clippedPolyData_femur4);
//    appendFilter_cut4_Fem->AddInputData(triangulatorcut4_Fem->GetOutput());
//    appendFilter_cut4_Fem->Update();
//    //-----------------------------------------------

//    //*****Cut5***********
//    clippedPolyData_femur5 = ClipPolyDataWithPlane(appendFilter_cut4_Fem->GetOutput(), Chamf2planeFem, 0, transformdataFem, "femur"); // 0
//    clippedPolyData_femur5->Modified();

//    //----divya added logic for closing the cut part--------
//    //Closing the clipped data(will not get expected results with vtkFillholesFilter bcz the boundary of the hole can be missing)
//    //Extract boundary edges of the clipped polydata
//    featureEdgescut5Fem->RemoveAllInputs();
//    featureEdgescut5Fem->SetInputData(clippedPolyData_femur5);
//    featureEdgescut5Fem->BoundaryEdgesOn();
//    featureEdgescut5Fem->FeatureEdgesOff();
//    featureEdgescut5Fem->ManifoldEdgesOff();
//    featureEdgescut5Fem->NonManifoldEdgesOff();
//    featureEdgescut5Fem->Update();

//    //Fill the extracted boundary
//    boundaryEdgesFemcut5 = featureEdgescut5Fem->GetOutput();

//    // Clean up boundary edges
//    cleanEdgescut5_Fem ->RemoveAllInputs();
//    cleanEdgescut5_Fem->SetInputData(boundaryEdgesFemcut5);
//    cleanEdgescut5_Fem->Update();

//    //Fill the hole using vtkContourTriangulator
//    triangulatorcut5_Fem->RemoveAllInputs();
//    triangulatorcut5_Fem->SetInputData(cleanEdgescut5_Fem->GetOutput());
//    triangulatorcut5_Fem->Update();


//    //Set color to the filled boundary
//    Boundaryfilledcut5_Fem ->RemoveAllObservers();
//    Boundaryfilledcut5_Fem->SetNumberOfComponents(3);
//    Boundaryfilledcut5_Fem->SetNumberOfTuples(triangulatorcut5_Fem->GetOutput()->GetNumberOfCells());
//    Boundaryfilledcut5_Fem->FillComponent(0, 127);  // Red channel
//    Boundaryfilledcut5_Fem->FillComponent(1, 140);  // Green channel
//    Boundaryfilledcut5_Fem->FillComponent(2, 153);  // Blue channel
//    triangulatorcut5_Fem->GetOutput()->GetCellData()->SetScalars(Boundaryfilledcut5_Fem);

//    //SetColor to the original cut data:
//    BoundaryfilledOriData5_Fem->RemoveAllObservers();
//    BoundaryfilledOriData5_Fem->SetNumberOfComponents(3);
//    BoundaryfilledOriData5_Fem->SetNumberOfTuples(clippedPolyData_femur5->GetNumberOfCells());
//    BoundaryfilledOriData5_Fem->FillComponent(0, 127);  // Red channel
//    BoundaryfilledOriData5_Fem->FillComponent(1, 140);  // Green channel
//    BoundaryfilledOriData5_Fem->FillComponent(2, 153);  // Blue channel
//    clippedPolyData_femur5->GetCellData()->SetScalars(BoundaryfilledOriData5_Fem);
//    clippedPolyData_femur5->Modified();

//    appendFilter_cut5_Fem->RemoveAllInputs();
//    appendFilter_cut5_Fem->AddInputData(clippedPolyData_femur5);
//    appendFilter_cut5_Fem->AddInputData(triangulatorcut5_Fem->GetOutput());
//    appendFilter_cut5_Fem->Update();
//    //-----------------------------------------------

//    return appendFilter_cut5_Fem->GetOutput();
}


void ImplantLoad::implantName(const QString qstrFem, const QString qstrTib ,const QString FemurStringFolder,const QString TibiaStringPoly)
{
    m_direc_femoralimplant =QDir::currentPath()+"/Implants/"+FemurStringFolder+"/" +qstrFem;  // "C:/Users/cdac/Desktop/DHANYA/Dataset/Implant files_CDAC_28_11_24/"+FemurStringFolder+"/" +qstrFem;
    qDebug()<<"Femoral implant path"<<m_direc_femoralimplant;
    m_direc_tibialimplant=QDir::currentPath()+"/Implants/Tibia with Poly/"+qstrTib+"/"+TibiaStringPoly;
    //"C:/Users/cdac/Desktop/DHANYA/Dataset/Implant files_CDAC_28_11_24/Tibia with Poly/"+qstrTib+"/"+TibiaStringPoly;
    qDebug()<<"Tibial Implant path"<<m_direc_tibialimplant;


}
