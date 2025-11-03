
/*
 * File Name : KinematicsClass.cpp
 * Version Number: 1
 * Project Code : HTG060D
 * Description of the contents of the file : Class for getting the information from Kinematics module
 * Developer :Divya N S
 * Revision History : 21-8-2024
*/
#include "kinematicsclass.h"

KinematicsClass::KinematicsClass(QObject *parent): QObject{parent}
{

}

//not used

//QHash<QString, QVector<double>> loadLandmarksFromXML(const QString& filePath) {
//    QHash<QString, QVector<double>> landmarks;

//    QFile file(filePath);
//    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
//        qDebug() << "Failed to open XML file.";
//        return landmarks;
//    }

//    QDomDocument doc;
//    if (!doc.setContent(&file)) {
//        qDebug() << "Failed to parse XML file.";
//        file.close();
//        return landmarks;
//    }
//    file.close();

//    QDomElement root = doc.documentElement(); // Root element: PickedPoints
//    QDomNodeList pointNodes = root.childNodes();

//    for (int i = 0; i < pointNodes.count(); i++) {
//        QDomNode node = pointNodes.at(i);
//        if (node.isElement()) {
//            QDomElement pointElement = node.toElement();
//            QString anatomy = pointElement.attribute("anatomy");
//            double x = pointElement.attribute("x").toDouble();
//            double y = pointElement.attribute("y").toDouble();
//            double z = pointElement.attribute("z").toDouble();
//            landmarks[anatomy] = {x, y, z};
//        }
//    }
//    return landmarks;
//}



void KinematicsClass::GetPointsFRomAnnotationmodule(  )
{
    QHash<QString, QVector<double>> dataHash = savelandmark::m_PlanningPoints;

    QVector<double> FHCvalues = dataHash.value("Hip Centre");//Femoral head centre
    m_FemoralMechAxisP1_HipCen[0] = FHCvalues[0];
    m_FemoralMechAxisP1_HipCen[1] = FHCvalues[1];
    m_FemoralMechAxisP1_HipCen[2] = FHCvalues[2];

    QVector<double> FeKneeCentr = dataHash.value("Femoral Knee Centre");
    m_FemoralMechAxisP2_KneeCen[0] = FeKneeCentr[0];
    m_FemoralMechAxisP2_KneeCen[1] = FeKneeCentr[1];
    m_FemoralMechAxisP2_KneeCen[2] = FeKneeCentr[2];

    QVector<double> FLEvalues = dataHash.value("Femoral Lateral Epicondyle");
    m_FemoralTEA_P1_FLE[0] = FLEvalues[0] ;
    m_FemoralTEA_P1_FLE[1] = FLEvalues[1];
    m_FemoralTEA_P1_FLE[2] = FLEvalues[2];

    QVector<double> FMEvalues = dataHash.value("Femoral Medial Epicondyle");
    m_FemoralTEA_P2_FME[0]  =  FMEvalues[0];
    m_FemoralTEA_P2_FME[1]  =  FMEvalues[1];
    m_FemoralTEA_P2_FME[2]  =  FMEvalues[2];

    QVector<double> FLPCvalues = dataHash.value("Femoral Lateral Posterior Condyle");
    m_FemoralPCA_P1_FLPC[0] = FLPCvalues[0];
    m_FemoralPCA_P1_FLPC[1] = FLPCvalues[1];
    m_FemoralPCA_P1_FLPC[2] = FLPCvalues[2];

    QVector<double> FMPCvalues = dataHash.value("Femoral Medial Posterior Condyle");
    m_FemoralPCA_P2_FMPC[0] = FMPCvalues[0];
    m_FemoralPCA_P2_FMPC[1] = FMPCvalues[1];
    m_FemoralPCA_P2_FMPC[2] = FMPCvalues[2];

    //********Femoral component line *************
    int femimplant_posterior_width =13;
    double femcomponentcentrepoint[3] ={m_FemoralMechAxisP2_KneeCen[0] ,m_FemoralMechAxisP2_KneeCen[1]- femimplant_posterior_width,m_FemoralMechAxisP2_KneeCen[2]};

    // Set the length (1 cm on each side of p)
    double half_length = 50.0;


    double direction[3] = {1, 0, 0}; // Example direction vector//{0.9189, 0.3927, -0.0428}; ->for old

    // Normalize the direction vector
    double magnitude = std::sqrt(direction[0] * direction[0] +
            direction[1] * direction[1] +
            direction[2] * direction[2]);
    direction[0] /= magnitude;
    direction[1] /= magnitude;
    direction[2] /= magnitude;

    // Calculate start and end points of the line
    double femcomponentstartPoint[3] = {femcomponentcentrepoint[0] - half_length * direction[0],
                                        femcomponentcentrepoint[1]- half_length* direction[1],
                                        femcomponentcentrepoint[2]- half_length* direction[2]};
    double femcomponentendPoint[3] = {femcomponentcentrepoint[0] + half_length * direction[0],
                                      femcomponentcentrepoint[1]+ half_length* direction[1],
                                      femcomponentcentrepoint[2]+ half_length* direction[2]};


    m_FemoralComponentAxis_P1[0] = femcomponentstartPoint[0];
    m_FemoralComponentAxis_P1[1] = femcomponentstartPoint[1];
    m_FemoralComponentAxis_P1[2] = femcomponentstartPoint[2];

    m_FemoralComponentAxis_P2[0] = femcomponentendPoint[0];
    m_FemoralComponentAxis_P2[1] = femcomponentendPoint[1];
    m_FemoralComponentAxis_P2[2] = femcomponentendPoint[2];

    //--Anotomicalpoints-

    m_FemoralLateralPosteriorCondylePoint[0] =  m_FemoralPCA_P1_FLPC[0];
    m_FemoralLateralPosteriorCondylePoint[1] =  m_FemoralPCA_P1_FLPC[1];
    m_FemoralLateralPosteriorCondylePoint[2] =  m_FemoralPCA_P1_FLPC[2];

    m_FemoralMedialPosteriorCondylePoint[0] = m_FemoralPCA_P2_FMPC[0];
    m_FemoralMedialPosteriorCondylePoint[1] = m_FemoralPCA_P2_FMPC[1];
    m_FemoralMedialPosteriorCondylePoint[2] = m_FemoralPCA_P2_FMPC[2];

    QVector<double> FLDCvalues = dataHash.value("Femoral Lateral Distal Condyle");
    m_femoralLateralDistalCondylePoint[0] = FLDCvalues[0];
    m_femoralLateralDistalCondylePoint[1] = FLDCvalues[1];
    m_femoralLateralDistalCondylePoint[2] = FLDCvalues[2];


    QVector<double> FMDCvalues = dataHash.value("Femoral Medial Distal Condyle");
    m_femoralMedialDistalCondylePoint[0] = FMDCvalues[0];
    m_femoralMedialDistalCondylePoint[1] = FMDCvalues[1];
    m_femoralMedialDistalCondylePoint[2] = FMDCvalues[2];

    //-----------------------TIBIA------------------------------------------------------
    //*************Tibial plateau line********************

    //--commented for testing 17-1-25--
    QVector<double> LPalues = dataHash.value("Tibial Lateral Plateau");
    m_TPL_P1_TlatPlat[0] = LPalues[0];
    m_TPL_P1_TlatPlat[1] = LPalues[1];
    m_TPL_P1_TlatPlat[2] = LPalues[2];
    m_TibialLateralPlateauPoint[0] = m_TPL_P1_TlatPlat[0];
    m_TibialLateralPlateauPoint[1] = m_TPL_P1_TlatPlat[1];
    m_TibialLateralPlateauPoint[2] = m_TPL_P1_TlatPlat[2];

    QVector<double> MPalues = dataHash.value("Tibial Medial Plateau");
    m_TPL_P2_TMedPlat[0]  = MPalues[0];
    m_TPL_P2_TMedPlat[1]  = MPalues[1];
    m_TPL_P2_TMedPlat[2]  = MPalues[2];
    m_TibialMedialPlateauPoint[0] = m_TPL_P2_TMedPlat[0];
    m_TibialMedialPlateauPoint[1] = m_TPL_P2_TMedPlat[1];
    m_TibialMedialPlateauPoint[2] = m_TPL_P2_TMedPlat[2];

    //*************Tibial mechanical axis********************
    QVector<double> TKneecnetre = dataHash.value("Tibial Knee Centre");
    m_TibialMechanicalAxis_P1_TKneCen[0] = TKneecnetre[0];
    m_TibialMechanicalAxis_P1_TKneCen[1] = TKneecnetre[1];
    m_TibialMechanicalAxis_P1_TKneCen[2] = TKneecnetre[2];

    QVector<double> ankle_center(3);  // To store the mean of the two points

    QVector<double> tibLatMall = dataHash.value("Tibial Lateral Malleolus");
    m_tibiallateralmalleolus[0] = tibLatMall[0];
    m_tibiallateralmalleolus[1] = tibLatMall[1];
    m_tibiallateralmalleolus[2] = tibLatMall[2];

    QVector<double> tibMedMall = dataHash.value("Tibial Medial Malleolus");
    m_tibialmedialmalleolus[0] = tibMedMall[0];
    m_tibialmedialmalleolus[1] = tibMedMall[1];
    m_tibialmedialmalleolus[2] = tibMedMall[2];

    // Calculate the mean for each coordinate
    for (int i = 0; i < 3; ++i) {
        ankle_center[i] = (m_tibiallateralmalleolus[i] + m_tibialmedialmalleolus[i]) / 2.0;
    }
    m_TibialMechanicalAxis_P2_TankleCen[0] =  ankle_center[0];
    m_TibialMechanicalAxis_P2_TankleCen[1] =  ankle_center[1];
    m_TibialMechanicalAxis_P2_TankleCen[2] =  ankle_center[2];


    QVector<double> TibiaTuberosity = dataHash.value("Tibia Tuberosity");
    m_tibialtuberosity[0] = TibiaTuberosity[0];
    m_tibialtuberosity[1] = TibiaTuberosity[1];
    m_tibialtuberosity[2] = TibiaTuberosity[2];

}





void KinematicsClass::findResectionDepth_Femur( vtkSmartPointer<vtkPlaneSource> posteriorPlaneSource,
                                              vtkSmartPointer<vtkPlaneSource> distalPlaneSource_fem, vtkAxesActor *axesActor)
{

    QString bone = "femur";
    qDebug()<<" --- Calculating Kinematics values --- ";

    /// find resection depth
    qDebug()<<" Resection depths: ";
    vtkSmartPointer<vtkActor> posteirorPlaneResultMedial = DrawPerpendicularLineToPlane (posteriorPlaneSource, f_MedialPosteriorCondyle);
    qDebug()<<"   Medial posterior resection depth = "<<posteirorPlaneResultMedial->GetLength();
   // Femur_medialPosteriorResectionDepth =QString::number(posteirorPlaneResultMedial->GetLength(),'f', 1);
    if(perpendDepth == true)
        {
       Femur_medialPosteriorResectionDepth =QString::number(posteirorPlaneResultMedial->GetLength(),'f', 1);
        }
       else if(perpendDepth == false)
        {
            Femur_medialPosteriorResectionDepth=QString::number(0,'f', 1);
        }

    vtkSmartPointer<vtkActor> posteirorPlaneResultLateral = DrawPerpendicularLineToPlane (posteriorPlaneSource, f_LateralPosteriorCondyle);
    qDebug()<<"   Lateral posterior resection depth = "<<posteirorPlaneResultLateral->GetLength();
    //Femur_lateralPosteriorResectionDepth =QString::number(posteirorPlaneResultLateral->GetLength(),'f', 1);
    if(perpendDepth == true)
        {
      Femur_lateralPosteriorResectionDepth =QString::number(posteirorPlaneResultLateral->GetLength(),'f', 1);
        }
       else if(perpendDepth == false)
        {
            Femur_lateralPosteriorResectionDepth=QString::number(0,'f', 1);
        }


    vtkSmartPointer<vtkActor> distalMedialLine = DrawParallelLineToPlane (f_MedialDistalCondyle, f_hipCentre, f_KneeCentre, distalPlaneSource_fem ,bone/*,femurMedialDepth*/);
    qDebug()<<"   Medial distal resection depth = "<<distalMedialLine->GetLength();
    //Femur_medialDistalResectionDepth=QString::number(distalMedialLine->GetLength(),'f', 1);
    if(depth == true)
        {
        Femur_medialDistalResectionDepth=QString::number(distalMedialLine->GetLength(),'f', 1);
        }
       else if(depth == false)
        {
            Femur_medialDistalResectionDepth=QString::number(0,'f', 1);
        }

    vtkSmartPointer<vtkActor> distalLateralLine = DrawParallelLineToPlane (f_LateralDistalCondyle, f_hipCentre, f_KneeCentre, distalPlaneSource_fem,bone/*,femurLateralDepth*/);
    qDebug()<<"   Lateral distal resection depth = "<<distalLateralLine->GetLength();
    //Femur_lateralDistalResectionDepth = QString::number(distalLateralLine->GetLength(),'f', 1);
    if(depth == true)
        {
       Femur_lateralDistalResectionDepth = QString::number(distalLateralLine->GetLength(),'f', 1);
        }
      else if(depth == false)
        {
            Femur_lateralDistalResectionDepth=QString::number(0,'f', 1);
        }

    qDebug()<<" Rotations of implant:";

    computeVarusValgus(axesActor, f_hipCentre, f_KneeCentre); // mechanical axis points
    computeInternalExternal(axesActor, f_hipCentre, f_KneeCentre); // mechanical axis points
    computeFlexionExtension(axesActor, f_hipCentre, f_KneeCentre); // mechanical axis points

}


vtkSmartPointer<vtkActor> KinematicsClass::DrawPerpendicularLineToPlane(vtkSmartPointer<vtkPlaneSource> planeSource, double point[3])
{
    // Get plane origin and normal
    double planeOrigin[3];
    planeSource->GetOrigin(planeOrigin);

    double planeNormal[3];
    planeSource->GetNormal(planeNormal);

    // Calculate projection of point onto the plane
    double pointOnPlane[3] = {
        point[0] - planeOrigin[0],
        point[1] - planeOrigin[1],
        point[2] - planeOrigin[2]
    };
    double distanceToPlane = vtkMath::Dot(pointOnPlane, planeNormal); // Distance from point to plane

    double projection[3] = {
        point[0] - distanceToPlane * planeNormal[0],
        point[1] - distanceToPlane * planeNormal[1],
        point[2] - distanceToPlane * planeNormal[2]
    };


    perpendDepth= false;


        if(projection[1] > point[1])
        {
            perpendDepth = true;
        }
        else
        {
           perpendDepth=false;
        }

    vtkSmartPointer<vtkLineSource> lineSource = vtkSmartPointer<vtkLineSource>::New();
    lineSource->SetPoint1(point);
    lineSource->SetPoint2(projection);
    lineSource->Update();

    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    lineMapper->SetInputConnection(lineSource->GetOutputPort());

    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
    lineActor->SetMapper(lineMapper);
    lineActor->GetProperty()->SetColor(0,1,0); // Set line color

    double line_length = lineActor->GetLength();

    return lineActor;
}



vtkSmartPointer<vtkActor> KinematicsClass::DrawParallelLineToPlane(double inputPoints[3], double mainLineP1[3], double mainLineP2[3], vtkSmartPointer<vtkPlaneSource> plane,QString bone/*,bool depth*/) {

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
    qDebug()<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!______________intersection-Z"<<intersection[0]<<intersection[1]<<intersection[2];
    qDebug()<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!______________input-Z"<<inputPoints[0]<<inputPoints[1]<<inputPoints[2];

    qDebug()<<"BONE "<<bone;


    depth= false;
        if(bone =="tibia")
        {
        if(intersection[2]>inputPoints[2])
        {
            depth = true;

        }
        else
        {
           depth=false;
        }
        }
        else if(bone=="femur")
        {
            if(intersection[2]<inputPoints[2])
            {
                depth = true;

            }
            else
            {
               depth=false;
            }
        }
        qDebug()<<"boolDepth"<<depth;


    qDebug()<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!______________";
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


/**
  CALCULATION OF VARUS VALGUS
  inputs: transformed vtk axes actor, endpoints of mechanical axis
  description: difference of angle between z axis of bone and implant
**/
void KinematicsClass::computeVarusValgus(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
    double lineDirection[3] = {
        point2[0] - point1[0],
        point2[1] - point1[1],
        point2[2] - point1[2]
    };
    //    vtkMath::Normalize(lineDirection);

    // Get the Z-axis direction vector of the AxesActor
    vtkLinearTransform* linearTransform = axesActor->GetUserTransform();
    vtkSmartPointer<vtkTransform> transform;
    transform = vtkTransform::SafeDownCast(linearTransform);

    double zAxis[3] = {0, 0, 1};
    transform->TransformVector(zAxis, zAxis); // blue
    vtkMath::Normalize(zAxis);

    double dotProductZ = vtkMath::Dot(zAxis, lineDirection);
    double angleRadiansZ = acos(vtkMath::ClampValue(dotProductZ, -1.0, 1.0)); // Clamp to avoid numerical issues

    double crossProductZ[3];
    vtkMath::Cross(zAxis, lineDirection, crossProductZ);
    double directionZ = crossProductZ[2];


    if (directionZ < 0){
        qDebug()<<"   Varus angle = "<< vtkMath::DegreesFromRadians(angleRadiansZ);
        Femur_valgusVarusAngle = QString::number(vtkMath::DegreesFromRadians(angleRadiansZ),'f', 1);

    }
    else {
        qDebug()<<"   Valgus angle = "<<vtkMath::DegreesFromRadians(angleRadiansZ);
        Femur_valgusVarusAngle = QString::number(vtkMath::DegreesFromRadians(angleRadiansZ),'f', 1);

    }
}

/**
    CALCULATION OF INTERNAL EXTERNAL ROTATION
    INPUTS: transformed axes actor, endpoints of mechanical axis
    Description: a new line perpendicular to mech axis is drawn along y axis, this new line is used for comparison of angles
**/
void KinematicsClass::computeInternalExternal(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
    double lineDirection[3] = {
        point2[0] - point1[0],
        point2[1] - point1[1],
        point2[2] - point1[2]
    };
    //    vtkMath::Normalize(lineDirection);

    double arbitraryVector[3] = {-1.0, 0.0, 0.0};

    // Compute the cross product to get the perpendicular direction
    double perpendicularDirection[3];
    vtkMath::Cross(lineDirection, arbitraryVector, perpendicularDirection);

    vtkMath::Normalize(perpendicularDirection);
    double lineLength = 100.0;

    // Define the start and end points of the perpendicular line
    double perpendicularStart[3] = {point2[0], point2[1], point2[2]};
    double perpendicularEnd[3] = {
        point2[0] + perpendicularDirection[0] * lineLength,
        point2[1] + perpendicularDirection[1] * lineLength,
        point2[2] + perpendicularDirection[2] * lineLength
    };

    /// calculation
    double perpendicularLineDirection[3] = {
        perpendicularEnd[0] - perpendicularStart[0],
        perpendicularEnd[1] - perpendicularStart[1],
        perpendicularEnd[2] - perpendicularStart[2]
    };
    //    vtkMath::Normalize(perpendicularLineDirection);

    // Get the Z-axis direction vector of the AxesActor
    vtkLinearTransform* linearTransform = axesActor->GetUserTransform();
    vtkSmartPointer<vtkTransform> transform;
    transform = vtkTransform::SafeDownCast(linearTransform);

    double yAxis[3] = {0, 1, 0};
    transform->TransformVector(yAxis, yAxis); // blue
    vtkMath::Normalize(yAxis);

    double dotProductY = vtkMath::Dot(yAxis, perpendicularLineDirection);
    double angleRadiansY = acos(vtkMath::ClampValue(dotProductY, -1.0, 1.0)); // Clamp to avoid numerical issues

    double crossProductY[3];
    vtkMath::Cross(yAxis, perpendicularLineDirection, crossProductY);
    double directionY = crossProductY[2]; // Z-component for Z-axis direction


    if (directionY < 0){
        qDebug()<<"   Internal rotation = "<< 180-vtkMath::DegreesFromRadians(angleRadiansY);
        Femur_internalExternalRotationAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansY),'f', 1);

    }
    else {
        qDebug()<<"   External rotation = "<<180-vtkMath::DegreesFromRadians(angleRadiansY);
        Femur_internalExternalRotationAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansY),'f', 1);
    }
}



/**
    CALCULATION OF FLEXION EXTENSION ROTATION
    INPUTS: transformed axes actor, endpoints of mechanical axis
    Description: a new line perpendicular to mech axis is drawn along y axis, this new line is used for comparison of angles
**/
void KinematicsClass::computeFlexionExtension(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
    double lineDirection[3] = {
        point2[0] - point1[0],
        point2[1] - point1[1],
        point2[2] - point1[2]
    };
    //    vtkMath::Normalize(lineDirection);

    double arbitraryVector[3] = {0.0, 1.0, 0.0};

    // Compute the cross product to get the perpendicular direction
    double perpendicularDirection[3];
    vtkMath::Cross(lineDirection, arbitraryVector, perpendicularDirection);

    vtkMath::Normalize(perpendicularDirection);
    double lineLength = 100.0;

    // Define the start and end points of the perpendicular line
    double perpendicularStart[3] = {point2[0], point2[1], point2[2]};
    double perpendicularEnd[3] = {
        point2[0] + perpendicularDirection[0] * lineLength,
        point2[1] + perpendicularDirection[1] * lineLength,
        point2[2] + perpendicularDirection[2] * lineLength
    };


    /// calculation
    double perpendicularLineDirection[3] = {
        perpendicularEnd[0] - perpendicularStart[0],
        perpendicularEnd[1] - perpendicularStart[1],
        perpendicularEnd[2] - perpendicularStart[2]
    };
    //    vtkMath::Normalize(perpendicularLineDirection);

    // Get the Z-axis direction vector of the AxesActor
    vtkLinearTransform* linearTransform = axesActor->GetUserTransform();
    vtkSmartPointer<vtkTransform> transform;
    transform = vtkTransform::SafeDownCast(linearTransform);

    double xAxis[3] = {1, 0, 0};
    transform->TransformVector(xAxis, xAxis); // blue
    vtkMath::Normalize(xAxis);

    double dotProductX = vtkMath::Dot(xAxis, perpendicularLineDirection);
    double angleRadiansX = acos(vtkMath::ClampValue(dotProductX, -1.0, 1.0)); // Clamp to avoid numerical issues

    double crossProductX[3];
    vtkMath::Cross(xAxis, perpendicularLineDirection, crossProductX);
    double directionX = crossProductX[2]; // Z-component for Z-axis direction


    if (directionX < 0){
        qDebug()<<"   Flexion = "<< 180-vtkMath::DegreesFromRadians(angleRadiansX);
        Femur_flexionExtensionAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansX),'f', 1);//divya added

    }
    else {
        qDebug()<<"   Extension = "<< 180-vtkMath::DegreesFromRadians(angleRadiansX);
        Femur_flexionExtensionAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansX),'f', 1);//divya added

    }
}


void KinematicsClass::findResectionDepthTibia(vtkPlaneSource *distalPlaneSource_tib, vtkAxesActor *axesActor_tib)
{
    qDebug()<<" --- Calculating Kinematics values tibia--- ";

    double t_ankleCenter[3];
    for (int i = 0; i < 3; ++i) {
        t_ankleCenter[i] = (t_LateralMalleolus[i] + t_MedialMalleolus[i]) / 2.0;
    }

    /// find resection depth
    qDebug()<<" Resection depths: ";

    QString bone ="tibia";
    vtkSmartPointer<vtkActor> distalMedialLine = DrawParallelLineToPlane
            (t_MedialPlateau, t_KneeCentre, t_ankleCenter, distalPlaneSource_tib,bone/*,tibiaMedialDepth*/);
    qDebug()<<"   Medial tibial resection depth = "<<distalMedialLine->GetLength();
    if(depth == true)
       {
       Tibia_medialProximalResectionDepth =  QString::number(distalMedialLine->GetLength(),'f', 1);
       }
       else if(depth == false)
       {
           Tibia_medialProximalResectionDepth=QString::number(0,'f', 1);
    }
    //Tibia_medialProximalResectionDepth =  QString::number(distalMedialLine->GetLength(),'f', 1);//divya added

    vtkSmartPointer<vtkActor> distalLateralLine = DrawParallelLineToPlane
            (t_LateralPlateau, t_KneeCentre, t_ankleCenter, distalPlaneSource_tib,bone/*,tibiaLateralDepth*/);
    qDebug()<<"   Lateral tibial resection depth = "<<distalLateralLine->GetLength();
    //Tibia_lateralProximalResectionDepth =   QString::number(distalLateralLine->GetLength(),'f', 1);//divya added
    if(depth == true)
     {
    Tibia_lateralProximalResectionDepth =   QString::number(distalLateralLine->GetLength(),'f', 1);
     }
     else if(depth == false)
     {
         Tibia_lateralProximalResectionDepth=QString::number(0,'f', 1);
     }


    qDebug()<<" Rotations of implant:";
    computeVarusValgus_Tibia(axesActor_tib,  t_KneeCentre, t_ankleCenter); // mechanical axis points
    computeInternalExternal_Tibia(axesActor_tib,  t_KneeCentre, t_ankleCenter); // mechanical axis points
    computeFlexionExtension_Tibia(axesActor_tib,  t_KneeCentre, t_ankleCenter); // mechanical axis points

}

//---------Tibia-------------

void KinematicsClass::computeVarusValgus_Tibia(vtkSmartPointer<vtkAxesActor> axesActor,
                                           double point1[3], double point2[3])
{
    double lineDirection[3] = {
        point2[0] - point1[0],
        point2[1] - point1[1],
        point2[2] - point1[2]
    };
    //    vtkMath::Normalize(lineDirection);

    // Get the Z-axis direction vector of the AxesActor
    vtkLinearTransform* linearTransform = axesActor->GetUserTransform();
    vtkSmartPointer<vtkTransform> transform;
    transform = vtkTransform::SafeDownCast(linearTransform);

    double zAxis[3] = {0, 0, 1};
    transform->TransformVector(zAxis, zAxis); // blue
    vtkMath::Normalize(zAxis);

    double dotProductZ = vtkMath::Dot(zAxis, lineDirection);
    double angleRadiansZ = acos(vtkMath::ClampValue(dotProductZ, -1.0, 1.0)); // Clamp to avoid numerical issues

    double crossProductZ[3];
    vtkMath::Cross(zAxis, lineDirection, crossProductZ);
    double directionZ = crossProductZ[2]; // Z-component for Z-axis direction


    if (directionZ < 0){
        qDebug()<<"   Varus angle = "<< vtkMath::DegreesFromRadians(angleRadiansZ);
        Tibia_valgusVarusAngle = QString::number(vtkMath::DegreesFromRadians(angleRadiansZ),'f', 1);
    }
    else {
        qDebug()<<"   Valgus angle = "<<vtkMath::DegreesFromRadians(angleRadiansZ);
        Tibia_valgusVarusAngle = QString::number(vtkMath::DegreesFromRadians(angleRadiansZ),'f', 1);
    }
}

/**
    CALCULATION OF INTERNAL EXTERNAL ROTATION
    INPUTS: transformed axes actor, endpoints of mechanical axis
    Description: a new line perpendicular to mech axis is drawn along y axis, this new line is used for comparison of angles
**/
void KinematicsClass::computeInternalExternal_Tibia(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
    double lineDirection[3] = {
        point2[0] - point1[0],
        point2[1] - point1[1],
        point2[2] - point1[2]
    };
    //    vtkMath::Normalize(lineDirection);

    double arbitraryVector[3] = {-1.0, 0.0, 0.0};

    // Compute the cross product to get the perpendicular direction
    double perpendicularDirection[3];
    vtkMath::Cross(lineDirection, arbitraryVector, perpendicularDirection);

    vtkMath::Normalize(perpendicularDirection);
    double lineLength = 100.0;

    // Define the start and end points of the perpendicular line
    double perpendicularStart[3] = {point2[0], point2[1], point2[2]};
    double perpendicularEnd[3] = {
        point2[0] + perpendicularDirection[0] * lineLength,
        point2[1] + perpendicularDirection[1] * lineLength,
        point2[2] + perpendicularDirection[2] * lineLength
    };

//    vtkSmartPointer<vtkLineSource> perpendicularLine = vtkSmartPointer<vtkLineSource>::New();
//    perpendicularLine->SetPoint1(perpendicularStart);
//    perpendicularLine->SetPoint2(perpendicularEnd);
//    perpendicularLine->Update();
//    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper->SetInputData(perpendicularLine->GetOutput());
//    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
//    actor->SetMapper(mapper);
//    actor->GetProperty()->SetColor(0,1,1);
//    //assembly_->AddPart(actor);


    /// calculation
    double perpendicularLineDirection[3] = {
        perpendicularEnd[0] - perpendicularStart[0],
        perpendicularEnd[1] - perpendicularStart[1],
        perpendicularEnd[2] - perpendicularStart[2]
    };
    //    vtkMath::Normalize(perpendicularLineDirection);

    // Get the Z-axis direction vector of the AxesActor
    vtkLinearTransform* linearTransform = axesActor->GetUserTransform();
    vtkSmartPointer<vtkTransform> transform;
    transform = vtkTransform::SafeDownCast(linearTransform);

    double yAxis[3] = {0, 1, 0};
    transform->TransformVector(yAxis, yAxis); // blue
    vtkMath::Normalize(yAxis);

    double dotProductY = vtkMath::Dot(yAxis, perpendicularLineDirection);
    double angleRadiansY = acos(vtkMath::ClampValue(dotProductY, -1.0, 1.0)); // Clamp to avoid numerical issues

    double crossProductY[3];
    vtkMath::Cross(yAxis, perpendicularLineDirection, crossProductY);
    double directionY = crossProductY[2]; // Z-component for Z-axis direction


    if (directionY < 0){
        qDebug()<<"   Internal rotation = "<< 180-vtkMath::DegreesFromRadians(angleRadiansY);
        Tibia_internalExternalRotationAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansY),'f', 1);
    }
    else {
        qDebug()<<"   External rotation = "<<180-vtkMath::DegreesFromRadians(angleRadiansY);
        Tibia_internalExternalRotationAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansY),'f', 1);
    }
}



/**
    CALCULATION OF FLEXION EXTENSION ROTATION
    INPUTS: transformed axes actor, endpoints of mechanical axis
    Description: a new line perpendicular to mech axis is drawn along y axis, this new line is used for comparison of angles
**/
void KinematicsClass::computeFlexionExtension_Tibia(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
    double lineDirection[3] = {
        point2[0] - point1[0],
        point2[1] - point1[1],
        point2[2] - point1[2]
    };
    //    vtkMath::Normalize(lineDirection);

    double arbitraryVector[3] = {0.0, 1.0, 0.0};

    // Compute the cross product to get the perpendicular direction
    double perpendicularDirection[3];
    vtkMath::Cross(lineDirection, arbitraryVector, perpendicularDirection);

    vtkMath::Normalize(perpendicularDirection);
    double lineLength = 100.0;

    // Define the start and end points of the perpendicular line
    double perpendicularStart[3] = {point2[0], point2[1], point2[2]};
    double perpendicularEnd[3] = {
        point2[0] + perpendicularDirection[0] * lineLength,
        point2[1] + perpendicularDirection[1] * lineLength,
        point2[2] + perpendicularDirection[2] * lineLength
    };

//    vtkSmartPointer<vtkLineSource> perpendicularLine = vtkSmartPointer<vtkLineSource>::New();
//    perpendicularLine->SetPoint1(perpendicularStart);
//    perpendicularLine->SetPoint2(perpendicularEnd);
//    perpendicularLine->Update();
//    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper->SetInputData(perpendicularLine->GetOutput());
//    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
//    actor->SetMapper(mapper);
//    actor->GetProperty()->SetColor(1,1,0);
//    //assembly->AddPart(actor);


    /// calculation
    double perpendicularLineDirection[3] = {
        perpendicularEnd[0] - perpendicularStart[0],
        perpendicularEnd[1] - perpendicularStart[1],
        perpendicularEnd[2] - perpendicularStart[2]
    };
    //    vtkMath::Normalize(perpendicularLineDirection);

    // Get the Z-axis direction vector of the AxesActor
    vtkLinearTransform* linearTransform = axesActor->GetUserTransform();
    vtkSmartPointer<vtkTransform> transform;
    transform = vtkTransform::SafeDownCast(linearTransform);

    double xAxis[3] = {1, 0, 0};
    transform->TransformVector(xAxis, xAxis); // blue
    vtkMath::Normalize(xAxis);

    double dotProductX = vtkMath::Dot(xAxis, perpendicularLineDirection);
    double angleRadiansX = acos(vtkMath::ClampValue(dotProductX, -1.0, 1.0)); // Clamp to avoid numerical issues

    double crossProductX[3];
    vtkMath::Cross(xAxis, perpendicularLineDirection, crossProductX);
    double directionX = crossProductX[2]; // Z-component for Z-axis direction


    if (directionX < 0){
        qDebug()<<"   Flexion = "<< 180-vtkMath::DegreesFromRadians(angleRadiansX);
        Tibia_Posteriorslope = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansX),'f', 1);
    }
    else {
        qDebug()<<"   Extension = "<< 180-vtkMath::DegreesFromRadians(angleRadiansX);
        Tibia_Posteriorslope = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansX),'f', 1);
    }
}







void KinematicsClass::dynamicPlanesFemur(vtkPoints *edges , vtkTransform *transformdataFem, double impThick_dist, double impThick_post)
{
    qDebug()<<" BoneResection::dynamicPlanes:: transforming planes for dynamic cutting FEMUR ";

    // delete previously stored points
    transformedEdgePointsFemur->Reset();
QString bone="femur";
    vtkIdType numPoints = edges->GetNumberOfPoints();

    for (vtkIdType i = 0; i < numPoints; i++)
    {
        double point[3], transformedPoint[3];
        edges->GetPoint(i, point);

        transformdataFem->TransformPoint(point, transformedPoint);

        // Store transformed point
        transformedEdgePointsFemur->InsertNextPoint(transformedPoint);
    }


    // creating new planes
    for (vtkIdType i = 0; i < transformedEdgePointsFemur->GetNumberOfPoints(); i++)
    {
        double point[3];
        transformedEdgePointsFemur->GetPoint(i, point);

        if (i == 0)
        {
            posteriorPlaneTransformed->SetOrigin(point[0], point[1] - impThick_post, point[2]);
        }
        else if (i == 1)
        {
            distalPlaneTransformed->SetPoint1(point[0], point[1], point[2] + impThick_dist);
            posteriorPlaneTransformed->SetPoint2(point[0], point[1] - impThick_post, point[2]);
        }
        else if (i == 2)
        {
            distalPlaneTransformed->SetOrigin(point[0], point[1], point[2] + impThick_dist);
        }
        else if (i == 4)
        {
            posteriorPlaneTransformed->SetPoint1(point[0], point[1] - impThick_post, point[2]);
        }
        else if (i == 6)
        {
            distalPlaneTransformed->SetPoint2(point[0], point[1], point[2] + impThick_dist);
        }
    }

    distalPlaneTransformed->Update();
    posteriorPlaneTransformed->Update();

    qDebug()<<" Dynamic Resection depths: FEMUR";
    vtkSmartPointer<vtkActor> posteirorPlaneResultMedial = DrawPerpendicularLineToPlane (posteriorPlaneTransformed, f_MedialPosteriorCondyle);
    qDebug()<<"   Medial posterior resection depth = "<<posteirorPlaneResultMedial->GetLength();
   // Femur_medialPosteriorResectionDepth =QString::number(posteirorPlaneResultMedial->GetLength(),'f', 1);
    if(perpendDepth == true)
        {
        qDebug()<<"perpendDepth"<<perpendDepth;
       Femur_medialPosteriorResectionDepth =QString::number(posteirorPlaneResultMedial->GetLength(),'f', 1);
        }
       else if(perpendDepth == false)
        {
        qDebug()<<"perpendDepth"<<perpendDepth;
            Femur_medialPosteriorResectionDepth=QString::number(0,'f', 1);
        }




    vtkSmartPointer<vtkActor> posteirorPlaneResultLateral = DrawPerpendicularLineToPlane (posteriorPlaneTransformed, f_LateralPosteriorCondyle);
    qDebug()<<"   Lateral posterior resection depth = "<<posteirorPlaneResultLateral->GetLength();
   // Femur_lateralPosteriorResectionDepth =QString::number(posteirorPlaneResultLateral->GetLength(),'f', 1);
    if(perpendDepth == true)
        {
       Femur_lateralPosteriorResectionDepth =QString::number(posteirorPlaneResultLateral->GetLength(),'f', 1);
        }
       else if(perpendDepth == false)
        {
            Femur_lateralPosteriorResectionDepth=QString::number(0,'f', 1);
        }

    vtkSmartPointer<vtkActor> distalMedialLine = DrawParallelLineToPlane (f_MedialDistalCondyle, f_hipCentre, f_KneeCentre, distalPlaneTransformed,bone/*,femurMedialDepth*/);
    qDebug()<<"femurMedialDepth"<<femurMedialDepth;
    qDebug()<<"   Medial distal resection depth = "<<distalMedialLine->GetLength();
    //Femur_medialDistalResectionDepth=QString::number(distalMedialLine->GetLength(),'f', 1);
    if(depth == true)
        {
        Femur_medialDistalResectionDepth=QString::number(distalMedialLine->GetLength(),'f', 1);
        }
       else if(depth == false)
        {
            Femur_medialDistalResectionDepth=QString::number(0,'f', 1);
        }


    vtkSmartPointer<vtkActor> distalLateralLine = DrawParallelLineToPlane (f_LateralDistalCondyle, f_hipCentre, f_KneeCentre, distalPlaneTransformed,bone/*,femurLateralDepth*/);
   qDebug()<<"femurLateralDepth"<<femurLateralDepth;
    qDebug()<<"   Lateral distal resection depth = "<<distalLateralLine->GetLength();
    //Femur_lateralDistalResectionDepth = QString::number(distalLateralLine->GetLength(),'f', 1);
    if(depth == true)
        {
        Femur_lateralDistalResectionDepth=QString::number(distalLateralLine->GetLength(),'f', 1);
        }
       else if(depth == false)
        {
            Femur_lateralDistalResectionDepth=QString::number(0,'f', 1);
        }



}

void KinematicsClass::dynamicPlanesTibia(vtkPoints *edges, vtkTransform *transformdatatIB, double t_implantPolyThick)
{
    qDebug()<<" BoneResection::dynamicPlanes:: transforming planes for dynamic cutting TIBIA ";
QString bone ="tibia";
    // delete previously stored points
    transformedEdgePointsTibia->Reset();

    vtkIdType numPoints = edges->GetNumberOfPoints();

    for (vtkIdType i = 0; i < numPoints; i++)
    {
        double point[3], transformedPoint[3];
        edges->GetPoint(i, point);

        transformdatatIB->TransformPoint(point, transformedPoint);

        // Store transformed point
        transformedEdgePointsTibia->InsertNextPoint(transformedPoint);
    }

    for (vtkIdType i = 0; i < transformedEdgePointsTibia->GetNumberOfPoints(); i++)
    {
        double pointT[3];
        transformedEdgePointsTibia->GetPoint(i, pointT);

        if (i == 1)
        {
            distalPlaneTransformedTibia->SetPoint1(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
        }
        else if (i == 2)
        {
            distalPlaneTransformedTibia->SetOrigin(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
        }
        else if (i == 6)
        {
            distalPlaneTransformedTibia->SetPoint2(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
        }
    }

    distalPlaneTransformedTibia->Update();


    double t_ankleCenter[3];
    for (int i = 0; i < 3; ++i) {
        t_ankleCenter[i] = (t_LateralMalleolus[i] + t_MedialMalleolus[i]) / 2.0;
    }

    /// find resection depth
    qDebug()<<" Dynamic Resection depths: TIBIA";

    vtkSmartPointer<vtkActor> distalMedialLine = DrawParallelLineToPlane (t_MedialPlateau, t_KneeCentre, t_ankleCenter, distalPlaneTransformedTibia,bone/*,tibiaMedialDepth*/);
//    qDebug()<<"tibiaMedialDepth"<<tibiaMedialDepth;
    qDebug()<<"   Medial tibial resection depth = "<<distalMedialLine->GetLength();
   // Tibia_medialProximalResectionDepth =  QString::number(distalMedialLine->GetLength(),'f', 1);
    if(depth == true)
        {
        Tibia_medialProximalResectionDepth=QString::number(distalMedialLine->GetLength(),'f', 1);
        }
       else if(depth == false)
        {
            Tibia_medialProximalResectionDepth=QString::number(0,'f', 1);
        }

    vtkSmartPointer<vtkActor> distalLateralLine = DrawParallelLineToPlane(t_LateralPlateau, t_KneeCentre, t_ankleCenter, distalPlaneTransformedTibia,bone/*,tibiaLateralDepth*/);
  //   qDebug()<<"tibiaLateralDepth"<<tibiaLateralDepth;
    qDebug()<<"   Lateral tibial resection depth = "<<distalLateralLine->GetLength();
   // Tibia_lateralProximalResectionDepth =   QString::number(distalLateralLine->GetLength(),'f', 1);
    if(depth == true)
        {
        Tibia_lateralProximalResectionDepth=QString::number(distalLateralLine->GetLength(),'f', 1);
        }
       else if(depth == false)
        {
            Tibia_lateralProximalResectionDepth=QString::number(0,'f', 1);
        }
}

