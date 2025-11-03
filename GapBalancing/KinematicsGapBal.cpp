
/*
 * File Name : KinematicsClass.cpp
 * Version Number: 1
 * Project Code : HTG060D
 * Description of the contents of the file : Class for getting the information from Kinematics module
 * Developer :Divya N S
 * Revision History : 21-8-2024
*/
#include "KinematicsGapBal.h"
#include "Imageless/CommonDataStorage.h"


KinematicsGapBal::KinematicsGapBal(QObject *parent): QObject{parent}
{
    SPDLOG_INFO("KinematicsGapBal");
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






//double femur_transformed_landmarks_kin[10][3] = {
//    {95.5136, -291.465, 491.24},     // hip 0
//    {137.047, 141.122, 460.142},     // canal 1
//    {134.045, 163.135, 456.81},      // knee center 2
//    {88.9553, 155.15, 487.378},      // medial epi 3
//    {180.294, 140.313, 466.512},     // lateral epi 4
//    {109.354, 175.533, 480.671},     // medial distal 5
//    {161.547, 167.486, 471.154},     // lateral distal 6
//    {113.942, 152.954, 507.435},     // medial pos 7
//    {166.449, 148.393, 495.863},     // lateral pos 8
//    {115.201, 151.258, 443.758}      // anterior cortex 9
//};

void KinematicsGapBal::GetPointsFRomImplantLandmarks()
{

    //    double landmarks_implant_kin[16][3];
    //    CommonStorage::instance().get_saved_landmarks(landmarks_implant_kin);
    //    // Hip Centre
    //    m_FemoralMechAxisP1_HipCen[0] = landmarks_implant_kin[0][0];
    //    m_FemoralMechAxisP1_HipCen[1] = landmarks_implant_kin[0][1];
    //    m_FemoralMechAxisP1_HipCen[2] = landmarks_implant_kin[0][2];

    //    // Femoral Knee Centre
    //    m_FemoralMechAxisP2_KneeCen[0] = landmarks_implant_kin[2][0];
    //    m_FemoralMechAxisP2_KneeCen[1] = landmarks_implant_kin[2][1];
    //    m_FemoralMechAxisP2_KneeCen[2] = landmarks_implant_kin[2][2];

    //    // Femoral Epicondyles
    //    m_FemoralTEA_P1_FLE[0] = landmarks_implant_kin[4][0];
    //    m_FemoralTEA_P1_FLE[1] = landmarks_implant_kin[4][1];
    //    m_FemoralTEA_P1_FLE[2] = landmarks_implant_kin[4][2];

    //    m_FemoralTEA_P2_FME[0] = landmarks_implant_kin[3][0];
    //    m_FemoralTEA_P2_FME[1] = landmarks_implant_kin[3][1];
    //    m_FemoralTEA_P2_FME[2] = landmarks_implant_kin[3][2];

    //    // Posterior Condyles
    //    m_FemoralPCA_P1_FLPC[0] = landmarks_implant_kin[8][0];
    //    m_FemoralPCA_P1_FLPC[1] = landmarks_implant_kin[8][1];
    //    m_FemoralPCA_P1_FLPC[2] = landmarks_implant_kin[8][2];

    //    m_FemoralPCA_P2_FMPC[0] = landmarks_implant_kin[7][0];
    //    m_FemoralPCA_P2_FMPC[1] = landmarks_implant_kin[7][1];
    //    m_FemoralPCA_P2_FMPC[2] = landmarks_implant_kin[7][2];

    //    // Femoral component axis (generated near knee center)
    //    int femimplant_posterior_width = 13;
    //    double femcomponentcentrepoint[3] = {
    //        m_FemoralMechAxisP2_KneeCen[0],
    //        m_FemoralMechAxisP2_KneeCen[1] - femimplant_posterior_width,
    //        m_FemoralMechAxisP2_KneeCen[2]
    //    };

    //    double direction[3] = {1, 0, 0}; // along x-axis
    //    double magnitude = std::sqrt(direction[0]*direction[0] + direction[1]*direction[1] + direction[2]*direction[2]);
    //    for (int i = 0; i < 3; ++i) direction[i] /= magnitude;

    //    double half_length = 50.0;
    //    for (int i = 0; i < 3; ++i) {
    //        m_FemoralComponentAxis_P1[i] = femcomponentcentrepoint[i] - half_length * direction[i];
    //        m_FemoralComponentAxis_P2[i] = femcomponentcentrepoint[i] + half_length * direction[i];
    //    }

    //    // Distal condyles
    //    m_femoralMedialDistalCondylePoint[0] = landmarks_implant_kin[5][0];
    //    m_femoralMedialDistalCondylePoint[1] = landmarks_implant_kin[5][1];
    //    m_femoralMedialDistalCondylePoint[2] = landmarks_implant_kin[5][2];

    //    m_femoralLateralDistalCondylePoint[0] = landmarks_implant_kin[6][0];
    //    m_femoralLateralDistalCondylePoint[1] = landmarks_implant_kin[6][1];
    //    m_femoralLateralDistalCondylePoint[2] = landmarks_implant_kin[6][2];

    //    // Reuse PCA points for anatomy
    //    for (int i = 0; i < 3; ++i) {
    //        m_FemoralLateralPosteriorCondylePoint[i] = m_FemoralPCA_P1_FLPC[i];
    //        m_FemoralMedialPosteriorCondylePoint[i] = m_FemoralPCA_P2_FMPC[i];
    //    }

    //    // Tibial Plateau
    //    m_TPL_P1_TlatPlat[0] = landmarks_implant_kin[12][0];
    //    m_TPL_P1_TlatPlat[1] = landmarks_implant_kin[12][1];
    //    m_TPL_P1_TlatPlat[2] = landmarks_implant_kin[12][2];
    //    std::copy(std::begin(m_TPL_P1_TlatPlat), std::end(m_TPL_P1_TlatPlat), m_TibialLateralPlateauPoint);

    //    m_TPL_P2_TMedPlat[0] = landmarks_implant_kin[11][0];
    //    m_TPL_P2_TMedPlat[1] = landmarks_implant_kin[11][1];
    //    m_TPL_P2_TMedPlat[2] = landmarks_implant_kin[11][2];
    //    std::copy(std::begin(m_TPL_P2_TMedPlat), std::end(m_TPL_P2_TMedPlat), m_TibialMedialPlateauPoint);

    //    // Tibial Knee Center
    //    m_TibialMechanicalAxis_P1_TKneCen[0] = landmarks_implant_kin[10][0];
    //    m_TibialMechanicalAxis_P1_TKneCen[1] = landmarks_implant_kin[10][1];
    //    m_TibialMechanicalAxis_P1_TKneCen[2] = landmarks_implant_kin[10][2];

    //    // Malleoli and ankle center
    //    for (int i = 0; i < 3; ++i) {
    //        m_tibialmedialmalleolus[i] = landmarks_implant_kin[14][i];
    //        m_tibiallateralmalleolus[i] = landmarks_implant_kin[15][i];
    //        m_TibialMechanicalAxis_P2_TankleCen[i] = (m_tibialmedialmalleolus[i] + m_tibiallateralmalleolus[i]) / 2.0;
    //    }

    //    // Tuberosity
    //    m_tibialtuberosity[0] = landmarks_implant_kin[13][0];
    //    m_tibialtuberosity[1] = landmarks_implant_kin[13][1];
    //    m_tibialtuberosity[2] = landmarks_implant_kin[13][2];
}




//rupika function
//void KinematicsGapBal::findResectionDepth_Femur( vtkSmartPointer<vtkPlaneSource> posteriorPlaneSource,
//                                              vtkSmartPointer<vtkPlaneSource> distalPlaneSource_fem, double landmarks[14][3])
//{
//    qDebug()<<" --- Calculating Kinematics values --- ";


//    QString bone = "femur";

//    /// find resection depth
//    qDebug()<<" Resection depths: ";

//    //santhoshi
//    PMedialline =DrawPerpendicularLineToPlane1(posteriorPlaneSource, landmarks[6], landmarks[0],landmarks[1]);
//    posteirorPlaneResultMedial = DrawPerpendicularLineToPlane (posteriorPlaneSource, landmarks[6]);
//    qDebug()<<"   Medial posterior resection depth = "<<posteirorPlaneResultMedial->GetLength();

//    if(perpendDepth == true)
//        {
//       Femur_medialPosteriorResectionDepth =QString::number(posteirorPlaneResultMedial->GetLength(),'f', 2);
//        }
//       else if(perpendDepth == false)
//        {
//            Femur_medialPosteriorResectionDepth=QString::number(0,'f', 2);
//        }


//    PLateralline = DrawPerpendicularLineToPlane1(posteriorPlaneSource, landmarks[7], landmarks[0],landmarks[1]);
//    posteirorPlaneResultLateral = DrawPerpendicularLineToPlane (posteriorPlaneSource, landmarks[7]);
//    qDebug()<<"   Lateral posterior resection depth = "<<posteirorPlaneResultLateral->GetLength();

//    if(perpendDepth == true)
//        {
//      Femur_lateralPosteriorResectionDepth =QString::number(posteirorPlaneResultLateral->GetLength(),'f', 2);
//        }
//       else if(perpendDepth == false)
//        {
//            Femur_lateralPosteriorResectionDepth=QString::number(0,'f', 2);
//        }


//    DMedialline = DrawParallelLineToPlane1(landmarks[4], landmarks[0],
//    landmarks[1], distalPlaneSource_fem ,bone);
//    distalMedialLine = DrawParallelLineToPlane(landmarks[4], landmarks[0],
//            landmarks[1], distalPlaneSource_fem ,bone);
//    qDebug()<<"   Medial distal resection depth = "<<distalMedialLine->GetLength();

//    if(depth == true)
//        {
//        Femur_medialDistalResectionDepth=QString::number(distalMedialLine->GetLength(),'f', 2);
//        }
//       else if(depth == false)
//        {
//            Femur_medialDistalResectionDepth=QString::number(0,'f', 2);
//        }

//    DLateralline = DrawParallelLineToPlane1 (landmarks[5], landmarks[0], landmarks[1],
//            distalPlaneSource_fem,bone);
//    distalLateralLine = DrawParallelLineToPlane (landmarks[5], landmarks[0], landmarks[1],
//            distalPlaneSource_fem,bone);
//    qDebug()<<"   Lateral distal resection depth = "<<distalLateralLine->GetLength();

//    if(depth == true)
//        {
//       Femur_lateralDistalResectionDepth = QString::number(distalLateralLine->GetLength(),'f', 2);
//        }
//      else if(depth == false)
//        {
//            Femur_lateralDistalResectionDepth=QString::number(0,'f', 2);
//        }

//    qDebug()<<" Rotations of implant:";


////    emit femurResectionPlanesReady(posteirorPlaneResultMedial,
////                                   posteirorPlaneResultLateral,
////                                   distalMedialLine,
////                                   distalLateralLine);
//    emit femurResectionPlanesReady(PMedialline,
//                                   PLateralline,
//                                   DMedialline,
//                                   DLateralline);

//}

//santhoshi
void KinematicsGapBal::findResectionDepth_Femur(vtkSmartPointer<vtkPlaneSource> posteriorPlaneSource,
                                                vtkSmartPointer<vtkPlaneSource> distalPlaneSource_fem,
                                                double landmarks[14][3] , int mode)
{

    SPDLOG_INFO("findResectionDepth_Femur");
    qDebug() << " --- Calculating Kinematics values --- ";


    qDebug() << "mode is : " << mode;

    QString bone = "femur";



    posteirorPlaneResultMedial = DrawPerpendicularLineToPlane(posteriorPlaneSource, landmarks[6]);

    Femur_medialPosteriorResectionDepth = depth_perp ?
                QString::number(posteirorPlaneResultMedial->GetLength(), 'f', 2) :
                QString::number(0, 'f', 2);



    posteirorPlaneResultLateral = DrawPerpendicularLineToPlane(posteriorPlaneSource, landmarks[7]);

      Femur_lateralPosteriorResectionDepth = depth_perp ?
                QString::number(posteirorPlaneResultLateral->GetLength(), 'f', 2) :
                QString::number(0, 'f', 2);







       if(mode == 1){

           distalMedialLine = DrawFemurLineToPlane_imagebased(landmarks[4], landmarks[0], landmarks[1], distalPlaneSource_fem);

           Femur_medialDistalResectionDepth = depth_parallel_femur ?
                       QString::number(distalMedialLine->GetLength(), 'f', 2):
                       QString::number(0, 'f', 2);

       }else{

           distalMedialLine = DrawFemurLineToPlane(landmarks[4], landmarks[0], landmarks[1], distalPlaneSource_fem);

           Femur_medialDistalResectionDepth = depth_parallel_femur ?
                       QString::number(distalMedialLine->GetLength(), 'f', 2):
                       QString::number(0, 'f', 2);
       }






        qDebug() << "medial over ";



        if(mode == 1){
            distalLateralLine = DrawFemurLineToPlane_imagebased(landmarks[5], landmarks[0], landmarks[1], distalPlaneSource_fem);

            Femur_lateralDistalResectionDepth = depth_parallel_femur ?
                        QString::number(distalLateralLine->GetLength(), 'f', 2):
                        QString::number(0, 'f', 2);

        }else{

            distalLateralLine = DrawFemurLineToPlane(landmarks[5], landmarks[0], landmarks[1], distalPlaneSource_fem);

            Femur_lateralDistalResectionDepth = depth_parallel_femur ?
                        QString::number(distalLateralLine->GetLength(), 'f', 2):
                        QString::number(0, 'f', 2);
        }


        qDebug() << "lateral over";


}


vtkSmartPointer<vtkActor> KinematicsGapBal::DrawPerpendicularLineToPlane(vtkSmartPointer<vtkPlaneSource> planeSource, double point[3])
{
     SPDLOG_INFO("DrawPerpendicularLineToPlane");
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

    depth_perp= false;


    if(projection[1]>point[1])
    {
        depth_perp = true;

    }
    else
    {
        depth_perp=false;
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

//vtkSmartPointer<vtkActor> KinematicsGapBal::DrawPerpendicularLineToPlane1(
//        vtkSmartPointer<vtkPlaneSource> planeSource,
//        double point[3],
//double hipCenter[3],
//double femurKneeCenter[3])
//{
//    // Get plane origin and normal
//    double planeOrigin[3];
//    planeSource->GetOrigin(planeOrigin);

//    double planeNormal[3];
//    planeSource->GetNormal(planeNormal);

//    // Vector from Hip Center to Femur Knee Center (constraint direction)
//    double hipToKneeVec[3] = {
//        femurKneeCenter[0] - hipCenter[0],
//        femurKneeCenter[1] - hipCenter[1],
//        femurKneeCenter[2] - hipCenter[2]
//    };
//    vtkMath::Normalize(hipToKneeVec);

//    // Vector from point to plane origin
//    double vecToPlane[3] = {
//        point[0] - planeOrigin[0],
//        point[1] - planeOrigin[1],
//        point[2] - planeOrigin[2]
//    };

//    double distanceToPlane = vtkMath::Dot(vecToPlane, planeNormal);

//    // Basic projection of the point onto the plane
//    double projection[3] = {
//        point[0] - distanceToPlane * planeNormal[0],
//        point[1] - distanceToPlane * planeNormal[1],
//        point[2] - distanceToPlane * planeNormal[2]
//    };

//    // Compute vector of line to draw
//    double lineVec[3] = {
//        projection[0] - point[0],
//        projection[1] - point[1],
//        projection[2] - point[2]
//    };
//    vtkMath::Normalize(lineVec);

//    // Remove any component of lineVec that is aligned with hipToKneeVec
//    double correctionVec[3];
//    vtkMath::ProjectVector(lineVec, hipToKneeVec, correctionVec);
//    for (int i = 0; i < 3; ++i)
//        lineVec[i] -= correctionVec[i];

//    // Recompute projection so the line is orthogonal to hip-knee axis
//    for (int i = 0; i < 3; ++i)
//        projection[i] = point[i] + lineVec[i] * distanceToPlane;

//    // Direction check
//    depth_perp = (projection[1] > point[1]);

//    // Create line source
//    auto lineSource = vtkSmartPointer<vtkLineSource>::New();
//    lineSource->SetPoint1(point);
//    lineSource->SetPoint2(projection);
//    lineSource->Update();

//    auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    mapper->SetInputConnection(lineSource->GetOutputPort());

//    auto actor = vtkSmartPointer<vtkActor>::New();
//    actor->SetMapper(mapper);
//    actor->GetProperty()->SetColor(0, 1, 0);  // Green

//    return actor;
//}



//vtkSmartPointer<vtkActor> KinematicsGapBal::DrawParallelLineToPlane_poly(
//        double inputPoints[3],
//double mainLineP1[3],
//double mainLineP2[3],
//vtkSmartPointer<vtkPolyData> planePolyData,
//QString bone)
//{
//    // Get the direction of the main line
//    double direction[3] = {
//        mainLineP2[0] - mainLineP1[0],
//        mainLineP2[1] - mainLineP1[1],
//        mainLineP2[2] - mainLineP1[2]
//    };

//    // Extract three points from the plane polydata to compute normal
//    double p0[3], p1[3], p2[3];
//    planePolyData->GetPoint(0, p0);
//    planePolyData->GetPoint(1, p1);
//    planePolyData->GetPoint(2, p2);

//    // Compute two vectors in the plane
//    double v1[3] = {p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]};
//    double v2[3] = {p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2]};

//    // Compute the normal using cross product
//    double planeNormal[3];
//    vtkMath::Cross(v1, v2, planeNormal);
//    vtkMath::Normalize(planeNormal); // Normalize for consistency

//    // Use p0 as a point on the plane (origin)
//    double numerator = planeNormal[0] * (p0[0] - inputPoints[0]) +
//            planeNormal[1] * (p0[1] - inputPoints[1]) +
//            planeNormal[2] * (p0[2] - inputPoints[2]);

//    double denominator = planeNormal[0] * direction[0] +
//            planeNormal[1] * direction[1] +
//            planeNormal[2] * direction[2];

//    if (std::abs(denominator) < 1e-6) {
//        std::cerr << "The line is parallel to the plane. No intersection." << std::endl;
//        return nullptr;
//    }

//    double t = numerator / denominator;
//    double intersection[3] = {
//        inputPoints[0] + t * direction[0],
//        inputPoints[1] + t * direction[1],
//        inputPoints[2] + t * direction[2]
//    };

////    qDebug() << "Intersection: " << intersection[0] << intersection[1] << intersection[2];
////    qDebug() << "Input point: " << inputPoints[0] << inputPoints[1] << inputPoints[2];
////    qDebug() << "Bone: " << bone;

//    depth = false;
//    if (bone == "tibia") {
//        depth = intersection[2] > inputPoints[2];
//    } else if (bone == "femur") {
//        depth = intersection[2] < inputPoints[2];
//    }
//    qDebug() << "Depth bool: " << depth;

//    // Create a line from the input point to the intersection
//    vtkSmartPointer<vtkLineSource> lineToPlane = vtkSmartPointer<vtkLineSource>::New();
//    lineToPlane->SetPoint1(inputPoints);
//    lineToPlane->SetPoint2(intersection);

//    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    lineMapper->SetInputConnection(lineToPlane->GetOutputPort());

//    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
//    lineActor->SetMapper(lineMapper);
//    lineActor->GetProperty()->SetColor(0, 1, 0); // Green line
//    lineActor->GetProperty()->SetLineWidth(5);  // Increase thickness, try 2–10

//    return lineActor;
//}



//vtkSmartPointer<vtkActor> KinematicsGapBal::DrawParallelLineToPlane(double inputPoints[3], double mainLineP1[3], double mainLineP2[3], vtkSmartPointer<vtkPlaneSource> plane,QString bone/*,bool depth*/) {

//    // Get the direction of the main line
//    double direction[3];
//    direction[0] = mainLineP2[0] - mainLineP1[0]; // Correcting direction calculation
//    direction[1] = mainLineP2[1] - mainLineP1[1];
//    direction[2] = mainLineP2[2] - mainLineP1[2];

//    // Find the plane's normal
//    double planeNormal[3];
//    plane->GetNormal(planeNormal);

//    // Compute the intersection point
//    double numerator = planeNormal[0] * (plane->GetOrigin()[0] - inputPoints[0]) +
//            planeNormal[1] * (plane->GetOrigin()[1] - inputPoints[1]) +
//            planeNormal[2] * (plane->GetOrigin()[2] - inputPoints[2]);

//    double denominator = planeNormal[0] * direction[0] +
//            planeNormal[1] * direction[1] +
//            planeNormal[2] * direction[2];

//    // Avoid division by zero (line is parallel to the plane)
//    if (std::abs(denominator) < 1e-6) {
//        std::cerr << "The line is parallel to the plane. No intersection." << std::endl;
//        return nullptr;
//    }

//    double t = numerator / denominator;

//    double intersection[3];
//    intersection[0] = inputPoints[0] + t * direction[0];
//    intersection[1] = inputPoints[1] + t * direction[1];
//    intersection[2] = inputPoints[2] + t * direction[2];
////    qDebug()<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!______________intersection-Z"<<intersection[0]<<intersection[1]<<intersection[2];
////    qDebug()<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!______________input-Z"<<inputPoints[0]<<inputPoints[1]<<inputPoints[2];

//    qDebug()<<"BONE "<<bone;


//    depth_parallel= false;
//    if(bone =="tibia")
//    {
//        if(intersection[2]>inputPoints[2])
//        {
//            depth_parallel = true;

//        }
//        else
//        {
//            depth_parallel=false;
//        }
//    }
//    else if(bone=="femur")
//    {
//        if(intersection[2]<inputPoints[2])
//        {
//            depth_parallel = true;

//        }
//        else
//        {
//            depth_parallel=false;
//        }
//    }
//    qDebug()<<"boolDepth"<<depth_parallel;


////    qDebug()<<"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!______________";
//    // Create a line from the input point to the intersection
//    vtkSmartPointer<vtkLineSource> lineToPlane = vtkSmartPointer<vtkLineSource>::New();
//    lineToPlane->SetPoint1(inputPoints);
//    lineToPlane->SetPoint2(intersection);

//    // Create the mapper and actor for the line
//    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    lineMapper->SetInputConnection(lineToPlane->GetOutputPort());

//    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
//    lineActor->SetMapper(lineMapper);
//    lineActor->GetProperty()->SetColor(1, 0, 0);
//    lineActor->GetProperty()->SetLineWidth(5);  // Increase thickness, try 2–10



//    return lineActor;
//}


vtkSmartPointer<vtkActor> KinematicsGapBal::DrawTibiaLineToPlane(
    double inputPoints[3],
    double mainLineP1[3],
    double mainLineP2[3],
    vtkSmartPointer<vtkPlaneSource> plane)
{
      SPDLOG_INFO("DrawTibiaLineToPlane");
    double direction[3] = {
        mainLineP2[0] - mainLineP1[0],
        mainLineP2[1] - mainLineP1[1],
        mainLineP2[2] - mainLineP1[2]
    };

    double planeNormal[3];
    plane->GetNormal(planeNormal);

    double vecToPoint[3] = {
        inputPoints[0] - plane->GetOrigin()[0],
        inputPoints[1] - plane->GetOrigin()[1],
        inputPoints[2] - plane->GetOrigin()[2]
    };

    double dotProduct = vecToPoint[0] * planeNormal[0] +
                        vecToPoint[1] * planeNormal[1] +
                        vecToPoint[2] * planeNormal[2];

    if (dotProduct > 0) {
        qDebug() << "Tibia plane normal is pointing TOWARD the point. Flipping it.";
        planeNormal[0] *= -1;
        planeNormal[1] *= -1;
        planeNormal[2] *= -1;
    } else if (dotProduct < 0) {
        qDebug() << "Tibia plane normal is already pointing AWAY from the point.";
        depth_parallel_tibia = false;
        return nullptr;
    } else {
        qDebug() << "Tibia point lies ON the plane.";
        depth_parallel_tibia = false;
        return nullptr;
    }

    double numerator = planeNormal[0] * (plane->GetOrigin()[0] - inputPoints[0]) +
                       planeNormal[1] * (plane->GetOrigin()[1] - inputPoints[1]) +
                       planeNormal[2] * (plane->GetOrigin()[2] - inputPoints[2]);

    double denominator = planeNormal[0] * direction[0] +
                         planeNormal[1] * direction[1] +
                         planeNormal[2] * direction[2];

    if (std::abs(denominator) < 1e-6) {
        std::cerr << "Tibia line is parallel to the plane. No intersection." << std::endl;
        depth_parallel_tibia = false;
        return nullptr;
    }

    double t = numerator / denominator;

    double intersection[3];
    intersection[0] = inputPoints[0] + t * direction[0];
    intersection[1] = inputPoints[1] + t * direction[1];
    intersection[2] = inputPoints[2] + t * direction[2];

    double intersectionVec[3] = {
        intersection[0] - inputPoints[0],
        intersection[1] - inputPoints[1],
        intersection[2] - inputPoints[2]
    };

    double finalDot = intersectionVec[0] * planeNormal[0] +
                      intersectionVec[1] * planeNormal[1] +
                      intersectionVec[2] * planeNormal[2];

    depth_parallel_tibia = (finalDot > 0);
    qDebug() << "Tibia depth_parallel:" << depth_parallel_tibia;

    vtkSmartPointer<vtkLineSource> lineToPlane = vtkSmartPointer<vtkLineSource>::New();
    lineToPlane->SetPoint1(inputPoints);
    lineToPlane->SetPoint2(intersection);

    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    lineMapper->SetInputConnection(lineToPlane->GetOutputPort());

    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
    lineActor->SetMapper(lineMapper);
    lineActor->GetProperty()->SetColor(1, 0, 0);
    lineActor->GetProperty()->SetLineWidth(5);

    return lineActor;
}




vtkSmartPointer<vtkActor> KinematicsGapBal::DrawFemurLineToPlane(
    double inputPoints[3],
    double mainLineP1[3],
    double mainLineP2[3],
    vtkSmartPointer<vtkPlaneSource> plane)
{
       SPDLOG_INFO("DrawFemurLineToPlane");
    double direction[3] = {
        mainLineP2[0] - mainLineP1[0],
        mainLineP2[1] - mainLineP1[1],
        mainLineP2[2] - mainLineP1[2]
    };

    double planeNormal[3];
    plane->GetNormal(planeNormal);

    double vecToPoint[3] = {
        inputPoints[0] - plane->GetOrigin()[0],
        inputPoints[1] - plane->GetOrigin()[1],
        inputPoints[2] - plane->GetOrigin()[2]
    };

    double dotProduct = vecToPoint[0] * planeNormal[0] +
                        vecToPoint[1] * planeNormal[1] +
                        vecToPoint[2] * planeNormal[2];

    if (dotProduct < 0) {
        qDebug() << "Femur plane normal is pointing AWAY from the point. Flipping it.";
        planeNormal[0] *= -1;
        planeNormal[1] *= -1;
        planeNormal[2] *= -1;
    } else if (dotProduct > 0) {
        qDebug() << "Femur plane normal is already pointing TOWARD the point.";
        depth_parallel_femur = false;
        return nullptr;

    } else {
        qDebug() << "Femur point lies ON the plane.";
        depth_parallel_femur = false;
        return nullptr;
    }

    double numerator = planeNormal[0] * (plane->GetOrigin()[0] - inputPoints[0]) +
                       planeNormal[1] * (plane->GetOrigin()[1] - inputPoints[1]) +
                       planeNormal[2] * (plane->GetOrigin()[2] - inputPoints[2]);

    double denominator = planeNormal[0] * direction[0] +
                         planeNormal[1] * direction[1] +
                         planeNormal[2] * direction[2];

    if (std::abs(denominator) < 1e-6) {
        std::cerr << "Femur line is parallel to the plane. No intersection." << std::endl;
        depth_parallel_femur = false;
        return nullptr;
    }

    double t = numerator / denominator;

    double intersection[3];
    intersection[0] = inputPoints[0] + t * direction[0];
    intersection[1] = inputPoints[1] + t * direction[1];
    intersection[2] = inputPoints[2] + t * direction[2];

    double intersectionVec[3] = {
        intersection[0] - inputPoints[0],
        intersection[1] - inputPoints[1],
        intersection[2] - inputPoints[2]
    };

    double finalDot = intersectionVec[0] * planeNormal[0] +
                      intersectionVec[1] * planeNormal[1] +
                      intersectionVec[2] * planeNormal[2];

    depth_parallel_femur = (finalDot < 0);
    qDebug() << "Femur depth_parallel:" << depth_parallel_femur;

    // Draw the line
    vtkSmartPointer<vtkLineSource> lineToPlane = vtkSmartPointer<vtkLineSource>::New();
    lineToPlane->SetPoint1(inputPoints);
    lineToPlane->SetPoint2(intersection);

    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    lineMapper->SetInputConnection(lineToPlane->GetOutputPort());

    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
    lineActor->SetMapper(lineMapper);
    lineActor->GetProperty()->SetColor(1, 0, 0);
    lineActor->GetProperty()->SetLineWidth(5);

    return lineActor;
}


vtkSmartPointer<vtkActor> KinematicsGapBal::DrawFemurLineToPlane_imagebased(
    double inputPoints[3],
    double mainLineP1[3],
    double mainLineP2[3],
    vtkSmartPointer<vtkPlaneSource> plane)
{
        SPDLOG_INFO("DrawFemurLineToPlane_imagebased");
    double direction[3] = {
        mainLineP2[0] - mainLineP1[0],
        mainLineP2[1] - mainLineP1[1],
        mainLineP2[2] - mainLineP1[2]
    };

    double planeNormal[3];
    plane->GetNormal(planeNormal);

    double vecToPoint[3] = {
        inputPoints[0] - plane->GetOrigin()[0],
        inputPoints[1] - plane->GetOrigin()[1],
        inputPoints[2] - plane->GetOrigin()[2]
    };

    double dotProduct = vecToPoint[0] * planeNormal[0] +
                        vecToPoint[1] * planeNormal[1] +
                        vecToPoint[2] * planeNormal[2];

    if (dotProduct > 0) {
        qDebug() << "Femur plane normal is pointing TOWARD the point. Flipping it.";
        planeNormal[0] *= -1;
        planeNormal[1] *= -1;
        planeNormal[2] *= -1;
    } else if (dotProduct < 0) {
        qDebug() << "Femur plane normal is already pointing AWAY from the point.";
        depth_parallel_femur = false;
        return nullptr;
    } else {
        qDebug() << "Femur point lies ON the plane.";
        depth_parallel_femur = false;
        return nullptr;
    }

    // Compute intersection
    double numerator = planeNormal[0] * (plane->GetOrigin()[0] - inputPoints[0]) +
                       planeNormal[1] * (plane->GetOrigin()[1] - inputPoints[1]) +
                       planeNormal[2] * (plane->GetOrigin()[2] - inputPoints[2]);

    double denominator = planeNormal[0] * direction[0] +
                         planeNormal[1] * direction[1] +
                         planeNormal[2] * direction[2];

    if (std::abs(denominator) < 1e-6) {
        std::cerr << "Femur line is parallel to the plane. No intersection." << std::endl;
        depth_parallel_femur = false;
        return nullptr;
    }

    double t = numerator / denominator;

    double intersection[3];
    intersection[0] = inputPoints[0] + t * direction[0];
    intersection[1] = inputPoints[1] + t * direction[1];
    intersection[2] = inputPoints[2] + t * direction[2];

    // Compute dot product of intersection direction with normal
    double intersectionVec[3] = {
        intersection[0] - inputPoints[0],
        intersection[1] - inputPoints[1],
        intersection[2] - inputPoints[2]
    };

    double finalDot = intersectionVec[0] * planeNormal[0] +
                      intersectionVec[1] * planeNormal[1] +
                      intersectionVec[2] * planeNormal[2];

    depth_parallel_femur = (finalDot > 0);  // away = true
    qDebug() << "Femur depth_parallel:" << depth_parallel_femur;

    // Draw the line
    vtkSmartPointer<vtkLineSource> lineToPlane = vtkSmartPointer<vtkLineSource>::New();
    lineToPlane->SetPoint1(inputPoints);
    lineToPlane->SetPoint2(intersection);

    vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    lineMapper->SetInputConnection(lineToPlane->GetOutputPort());

    vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
    lineActor->SetMapper(lineMapper);
    lineActor->GetProperty()->SetColor(1, 0, 0);
    lineActor->GetProperty()->SetLineWidth(5);

    return lineActor;
}






//vtkSmartPointer<vtkActor> KinematicsGapBal::DrawParallelLineToPlane1(
//        double inputPoints[3],
//double mainLineP1[3],
//double mainLineP2[3],
//vtkSmartPointer<vtkPlaneSource> plane,
//QString bone)
//{
//    // Direction of main line
//    double direction[3] = {
//        mainLineP2[0] - mainLineP1[0],
//        mainLineP2[1] - mainLineP1[1],
//        mainLineP2[2] - mainLineP1[2]
//    };

//    vtkMath::Normalize(direction);

//    // Plane normal
//    double planeNormal[3];
//    plane->GetNormal(planeNormal);

//    // Plane origin
//    double planeOrigin[3];
//    plane->GetOrigin(planeOrigin);

//    // Compute line-plane intersection
//    double numerator = vtkMath::Dot(planeNormal, planeOrigin) - vtkMath::Dot(planeNormal, inputPoints);
//    double denominator = vtkMath::Dot(planeNormal, direction);

//    if (std::abs(denominator) < 1e-6) {
//        qWarning() << "Line is parallel to plane. No intersection.";
//        return nullptr;
//    }

//    double t = numerator / denominator;

//    double intersection[3] = {
//        inputPoints[0] + t * direction[0],
//        inputPoints[1] + t * direction[1],
//        inputPoints[2] + t * direction[2]
//    };

////    qDebug() << "Intersection:" << intersection[0] << intersection[1] << intersection[2];
////    qDebug() << "Input:" << inputPoints[0] << inputPoints[1] << inputPoints[2];
////    qDebug() << "Bone:" << bone;

//    // Evaluate depth
//    depth = false;
//    if (bone == "tibia") {
//        depth = (intersection[2] > inputPoints[2]);
//    } else if (bone == "femur") {
//        depth = (intersection[2] < inputPoints[2]);
//    }
//    qDebug() << "boolDepth:" << depth;

//    // Create line actor
//    auto lineToPlane = vtkSmartPointer<vtkLineSource>::New();
//    lineToPlane->SetPoint1(inputPoints);
//    lineToPlane->SetPoint2(intersection);

//    auto lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    lineMapper->SetInputConnection(lineToPlane->GetOutputPort());

//    auto lineActor = vtkSmartPointer<vtkActor>::New();
//    lineActor->SetMapper(lineMapper);
//    lineActor->GetProperty()->SetColor(1, 0, 0);  // Red
//    lineActor->GetProperty()->SetLineWidth(5);    // Thick line

//    return lineActor;
//}


/**
  CALCULATION OF VARUS VALGUS
  inputs: transformed vtk axes actor, endpoints of mechanical axis
  description: difference of angle between z axis of bone and implant
**/
void KinematicsGapBal::computeVarusValgus(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
         SPDLOG_INFO("computeVarusValgus");
    qDebug() << "Inside varus valgus";

    // Calculate the line direction vector from point1 to point2
    double lineDirection[3] = {
        point2[0] - point1[0],
        point2[1] - point1[1],
        point2[2] - point1[2]
    };

    // Normalize the line direction vector
    vtkMath::Normalize(lineDirection);

    vtkLinearTransform* transform = axesActor->GetUserTransform();

    if (!transform)
    {
          SPDLOG_WARN("computeVarusValgus: axesActor has no UserTransform set");
        std::cerr << "Warning: axesActor has no UserTransform set!" << std::endl;
        return;
    }

    // Get the transformation matrix
    vtkSmartPointer<vtkMatrix4x4> matrix = vtkSmartPointer<vtkMatrix4x4>::New();
    transform->GetMatrix(matrix);

    qDebug() << "Axes Actor Transform Matrix:";
    for (int i = 0; i < 4; ++i)
    {
        QString row;
        for (int j = 0; j < 4; ++j)
        {
            row += QString::number(matrix->GetElement(i, j), 'f', 4) + " ";
        }
        qDebug() << row;
    }

    // Compute the Z-axis direction from the transform (it's assumed to be pointing down)
    double zAxis[3] = {0, 0, 1};
    transform->TransformVector(zAxis, zAxis); // Apply the transform to the Z-axis
    vtkMath::Normalize(zAxis);

    // Calculate the dot product between the normalized z-axis and line direction
    double dotProductZ = vtkMath::Dot(zAxis, lineDirection);
    qDebug() << "dot product is"  << dotProductZ;

    // Calculate the angle in radians
    double angleRadiansZ = acos(vtkMath::ClampValue(dotProductZ, -1.0, 1.0)); // Clamp to avoid numerical issues
    qDebug() << "angle radian "  << angleRadiansZ;

    // Cross product to check the direction (varus or valgus)
    double crossProductZ[3];
    vtkMath::Cross(zAxis, lineDirection, crossProductZ);
    double directionZ = crossProductZ[2];

    // Determine if the angle is varus or valgus based on the direction of the cross product
    if (directionZ < 0)
    {


        qDebug() << "   Varus angle = " << vtkMath::DegreesFromRadians(angleRadiansZ);
        Femur_valgusVarusAngle = QString::number(vtkMath::DegreesFromRadians(angleRadiansZ), 'f', 2);
    }
    else
    {
        qDebug() << "   Valgus angle = " << vtkMath::DegreesFromRadians(angleRadiansZ);
        Femur_valgusVarusAngle = QString::number(vtkMath::DegreesFromRadians(angleRadiansZ), 'f', 2);
    }
}

/**
    CALCULATION OF INTERNAL EXTERNAL ROTATION
    INPUTS: transformed axes actor, endpoints of mechanical axis
    Description: a new line perpendicular to mech axis is drawn along y axis, this new line is used for comparison of angles
**/
void KinematicsGapBal::computeInternalExternal(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
     SPDLOG_INFO("computeInternalExternal");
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
        Femur_internalExternalRotationAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansY),'f', 2);

    }
    else {
        qDebug()<<"   External rotation = "<<180-vtkMath::DegreesFromRadians(angleRadiansY);
        Femur_internalExternalRotationAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansY),'f', 2);
    }
}



/**
    CALCULATION OF FLEXION EXTENSION ROTATION
    INPUTS: transformed axes actor, endpoints of mechanical axis
    Description: a new line perpendicular to mech axis is drawn along y axis, this new line is used for comparison of angles
**/
void KinematicsGapBal::computeFlexionExtension(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
      SPDLOG_INFO("computeFlexionExtension");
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
        Femur_flexionExtensionAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansX),'f', 2);//divya added

    }
    else {
        qDebug()<<"   Extension = "<< 180-vtkMath::DegreesFromRadians(angleRadiansX);
        Femur_flexionExtensionAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansX),'f', 2);//divya added

    }
}



void KinematicsGapBal::findResectionDepthTibia(vtkPlaneSource* distalPlaneSource_tib, double landmarks[14][3])
{

    SPDLOG_INFO("findResectionDepthTibia");
    qDebug() << "--- Calculating Kinematics values tibia ---";

    double t_ankleCenter[3];
    for (int i = 0; i < 3; ++i) {
        t_ankleCenter[i] = (landmarks[10][i] + landmarks[9][i]) / 2.0;
    }



    QString bone = "tibia";

    vtkSmartPointer<vtkActor> distalMedialLine = DrawTibiaLineToPlane(
                landmarks[11], landmarks[8], t_ankleCenter, distalPlaneSource_tib
            );

    if (depth_parallel_tibia == true)
    {

        Tibia_medialProximalResectionDepth = QString::number(distalMedialLine->GetLength(), 'f', 2);

    }
    else
    {

        Tibia_medialProximalResectionDepth = QString::number(0, 'f', 2);
    }


    vtkSmartPointer<vtkActor> distalLateralLine = DrawTibiaLineToPlane(
                landmarks[12], landmarks[8], t_ankleCenter, distalPlaneSource_tib
            );

    if (depth_parallel_tibia == true)
    {

        Tibia_lateralProximalResectionDepth = QString::number(distalLateralLine->GetLength(), 'f', 2);

    }
    else
    {
         Tibia_lateralProximalResectionDepth = QString::number(0, 'f', 2);
    }


}



void KinematicsGapBal::findResectionDepthTibia_polydata(vtkPolyData* distalPlanePolyData, vtkAxesActor* axesActor_tib)
{

//    double landmarks_implant_kin[16][3];
//    CommonStorage::instance().get_saved_landmarks(landmarks_implant_kin);


////    qDebug() << " --- Calculating Kinematics values tibia--- ";

//    double t_ankleCenter[3];
//    for (int i = 0; i < 3; ++i) {
//        t_ankleCenter[i] = (landmarks_implant_kin[15][i] + landmarks_implant_kin[14][i]) / 2.0;
//    }

//    /// find resection depth
////    qDebug() << " Resection depths: ";

//    QString bone = "tibia";

//    vtkSmartPointer<vtkActor> distalMedialLine = DrawParallelLineToPlane_poly(
//                landmarks_implant_kin[11], landmarks_implant_kin[10], t_ankleCenter, distalPlanePolyData, bone);

////    qDebug() << "   Medial tibial resection depth = " << distalMedialLine->GetLength();

//    if (depth) {
//        Tibia_medialProximalResectionDepth = QString::number(distalMedialLine->GetLength(), 'f', 2);
//    } else {
//        Tibia_medialProximalResectionDepth = QString::number(0, 'f', 2);
//    }

//    vtkSmartPointer<vtkActor> distalLateralLine = DrawParallelLineToPlane_poly(
//                landmarks_implant_kin[12], landmarks_implant_kin[10], t_ankleCenter, distalPlanePolyData, bone);

////    qDebug() << "   Lateral tibial resection depth = " << distalLateralLine->GetLength();

//    if (depth) {
//        Tibia_lateralProximalResectionDepth = QString::number(distalLateralLine->GetLength(), 'f', 2);
//    } else {
//        Tibia_lateralProximalResectionDepth = QString::number(0, 'f', 2);
//    }

//    qDebug() << " Rotations of implant:";
    // computeVarusValgus_Tibia(...);
    // computeInternalExternal_Tibia(...);
    // computeFlexionExtension_Tibia(...);
}

//---------Tibia-------------

void KinematicsGapBal::computeVarusValgus_Tibia(vtkSmartPointer<vtkAxesActor> axesActor,
                                                double point1[3], double point2[3])
{
     SPDLOG_INFO("computeVarusValgus_Tibia");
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
        Tibia_valgusVarusAngle = QString::number(vtkMath::DegreesFromRadians(angleRadiansZ),'f', 2);
    }
    else {
        qDebug()<<"   Valgus angle = "<<vtkMath::DegreesFromRadians(angleRadiansZ);
        Tibia_valgusVarusAngle = QString::number(vtkMath::DegreesFromRadians(angleRadiansZ),'f', 2);
    }
}

/**
    CALCULATION OF INTERNAL EXTERNAL ROTATION
    INPUTS: transformed axes actor, endpoints of mechanical axis
    Description: a new line perpendicular to mech axis is drawn along y axis, this new line is used for comparison of angles
**/
void KinematicsGapBal::computeInternalExternal_Tibia(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
     SPDLOG_INFO("computeInternalExternal_Tibia");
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
        Tibia_internalExternalRotationAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansY),'f', 2);
    }
    else {
        qDebug()<<"   External rotation = "<<180-vtkMath::DegreesFromRadians(angleRadiansY);
        Tibia_internalExternalRotationAngle = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansY),'f', 2);
    }
}



/**
    CALCULATION OF FLEXION EXTENSION ROTATION
    INPUTS: transformed axes actor, endpoints of mechanical axis
    Description: a new line perpendicular to mech axis is drawn along y axis, this new line is used for comparison of angles
**/
void KinematicsGapBal::computeFlexionExtension_Tibia(vtkSmartPointer<vtkAxesActor> axesActor, double point1[3], double point2[3])
{
    SPDLOG_INFO("computeFlexionExtension_Tibia");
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
        Tibia_Posteriorslope = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansX),'f', 2);
    }
    else {
        qDebug()<<"   Extension = "<< 180-vtkMath::DegreesFromRadians(angleRadiansX);
        Tibia_Posteriorslope = QString::number(180-vtkMath::DegreesFromRadians(angleRadiansX),'f', 2);
    }
}







void KinematicsGapBal::dynamicPlanesFemur(vtkPoints *edges , vtkTransform *transformdataFem, double impThick_dist, double impThick_post , double impThick_ant , double impXLength_fem ,double  impYLength_fem , double impLength_antCham , double impLength_ant)
{

//    double landmarks_implant_kin[16][3];
//    CommonStorage::instance().get_saved_landmarks(landmarks_implant_kin);

//    double landmarks_flexed_kin[16][3];
//    CommonStorage::instance().get_saved_flexed_landmarks(landmarks_flexed_kin);


//    /// drawing planes
//    vtkSmartPointer<vtkPlaneSource> distalPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
//    vtkSmartPointer<vtkPlaneSource> anteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();
//    vtkSmartPointer<vtkPlaneSource> posteriorPlaneSourcebb = vtkSmartPointer<vtkPlaneSource>::New();

//    qDebug()<<" BoneResection::dynamicPlanes:: transforming planes for dynamic cutting FEMUR ";

//    // delete previously stored points
//    transformedEdgePointsFemur->Reset();
//    QString bone="femur";
//    vtkIdType numPoints = edges->GetNumberOfPoints();

//    for (vtkIdType i = 0; i < numPoints; i++)
//    {
//        double point[3], transformedPoint[3];
//        edges->GetPoint(i, point);

//        transformdataFem->TransformPoint(point, transformedPoint);

//        // Store transformed point
//        transformedEdgePointsFemur->InsertNextPoint(transformedPoint);
//    }


//    // creating new planes
//    for (vtkIdType i = 0; i < transformedEdgePointsFemur->GetNumberOfPoints(); i++)
//    {
//        double point[3];
//        transformedEdgePointsFemur->GetPoint(i, point);

//        if (i == 0)
//        {
//            posteriorPlaneTransformed->SetOrigin(point[0], point[1] - impThick_post, point[2]);
//            posteriorPlaneSourcebb->SetOrigin(point[0], point[1], point[2]);

//        }
//        else if (i == 1)
//        {
//            distalPlaneTransformed->SetPoint1(point[0], point[1], point[2] + impThick_dist);
//            posteriorPlaneTransformed->SetPoint2(point[0], point[1] - impThick_post, point[2]);


//            distalPlaneSourcebb->SetPoint1(point[0], point[1], point[2]);
//            posteriorPlaneSourcebb->SetPoint2(point[0], point[1], point[2]);


//        }
//        else if (i == 2)
//        {
//            distalPlaneTransformed->SetOrigin(point[0], point[1], point[2] + impThick_dist);
//            anteriorPlaneTransformed->SetPoint1(point[0], point[1] + impThick_ant, point[2]);

//            distalPlaneSourcebb->SetOrigin(point[0], point[1], point[2]);
//            anteriorPlaneSourcebb->SetPoint1(point[0], point[1], point[2]);
//        }
//        else if (i == 4)
//        {
//            posteriorPlaneTransformed->SetPoint1(point[0], point[1] - impThick_post, point[2]);
//            posteriorPlaneSourcebb->SetPoint1(point[0], point[1], point[2]);

//        }
//        else if( i == 5 ){
//            anteriorPlaneTransformed->SetPoint2(point[0], point[1] + impThick_ant, point[2]);
//            anteriorPlaneSourcebb->SetPoint2(point[0], point[1], point[2]);
//        }
//        else if (i == 6)
//        {
//            distalPlaneTransformed->SetPoint2(point[0], point[1], point[2] + impThick_dist);
//            anteriorPlaneTransformed->SetOrigin(point[0], point[1] + impThick_ant, point[2]);

//            distalPlaneSourcebb->SetPoint2(point[0], point[1], point[2]);
//            anteriorPlaneSourcebb->SetOrigin(point[0], point[1], point[2]);
//        }

//        distalPlaneTransformed->Update();
//        posteriorPlaneTransformed->Update();
//        anteriorPlaneTransformed->Update();

//        //chamfer cuts
//        anteriorDistalChamferTransformed = drawAnteriorDistalChamferPlane(
//                    anteriorPlaneTransformed, distalPlaneTransformed, impXLength_fem, impYLength_fem , impThick_ant , impLength_antCham , impLength_ant);


//        PosteriorDistalChamferTransformed = drawPosteriorDistalChamferPlane
//                (posteriorPlaneSourcebb, distalPlaneSourcebb);




//        double distalOrigin[3], distalPoint1[3], distalPoint2[3];
//        double posteriorOrigin[3], posteriorPoint1[3], posteriorPoint2[3];

//        double antOrigin[3] , antPoint1[3] , antPoint2[3];
//        double antDistalchamfOrigin[3] , antDistalchamfPoint1[3] , antDistalchamfPoint2[3];
//        double antPoschamfOrigin[3] , antPoschamfPoint1[3] , antPoschamfPoint2[3];

//        distalPlaneTransformed->GetOrigin(distalOrigin);
//        distalPlaneTransformed->GetPoint1(distalPoint1);
//        distalPlaneTransformed->GetPoint2(distalPoint2);

//        posteriorPlaneTransformed->GetOrigin(posteriorOrigin);
//        posteriorPlaneTransformed->GetPoint1(posteriorPoint1);
//        posteriorPlaneTransformed->GetPoint2(posteriorPoint2);


//        anteriorPlaneTransformed->GetOrigin(antOrigin);
//        anteriorPlaneTransformed->GetPoint1(antPoint1);
//        anteriorPlaneTransformed->GetPoint2(antPoint2);

//        anteriorDistalChamferTransformed->GetOrigin(antDistalchamfOrigin);
//        anteriorDistalChamferTransformed->GetPoint1(antDistalchamfPoint1);
//        anteriorDistalChamferTransformed->GetPoint2(antDistalchamfPoint2);

//        PosteriorDistalChamferTransformed->GetOrigin(antPoschamfOrigin);
//        PosteriorDistalChamferTransformed->GetPoint1(antPoschamfPoint1);
//        PosteriorDistalChamferTransformed->GetPoint2(antPoschamfPoint2);




//        // Save these values in CommonStorage
//        CommonStorage::instance().save_plane_data(
//                    distalOrigin, distalPoint1, distalPoint2,
//                    posteriorOrigin, posteriorPoint1, posteriorPoint2,
//                    antOrigin , antPoint1 , antPoint2,
//                    antDistalchamfOrigin , antDistalchamfPoint1 , antDistalchamfPoint2,
//                    antPoschamfOrigin , antPoschamfPoint1 , antPoschamfPoint2

//                    );


//        qDebug()<<" Dynamic Resection depths: FEMUR";
//        //PMedialline = DrawParallelLineFromPoint (landmarks_implant_kin[7], landmarks_implant_kin[0],landmarks_implant_kin[1]);
//        posteirorPlaneResultMedial = DrawPerpendicularLineToPlane (posteriorPlaneTransformed, landmarks_implant_kin[7]);
//        qDebug()<<"   Medial posterior resection depth = "<<posteirorPlaneResultMedial->GetLength();
//        // Femur_medialPosteriorResectionDepth =QString::number(posteirorPlaneResultMedial->GetLength(),'f', 2);
//        if(depth_perp == true)
//        {
//            Femur_medialPosteriorResectionDepth =QString::number(posteirorPlaneResultMedial->GetLength(),'f', 2);
//        }
//        else if(depth_perp == false)
//        {
//            Femur_medialPosteriorResectionDepth=QString::number(0,'f', 2);
//        }



//        //PLateralline = DrawParallelLineFromPoint (landmarks_implant_kin[8], landmarks_implant_kin[0],landmarks_implant_kin[1]);
//        posteirorPlaneResultLateral = DrawPerpendicularLineToPlane (posteriorPlaneTransformed, landmarks_implant_kin[8]);
//        qDebug()<<"   Lateral posterior resection depth = "<<posteirorPlaneResultLateral->GetLength();
//        // Femur_lateralPosteriorResectionDepth =QString::number(posteirorPlaneResultLateral->GetLength(),'f', 2);
//        if(depth_perp == true)
//        {
//            Femur_lateralPosteriorResectionDepth =QString::number(posteirorPlaneResultLateral->GetLength(),'f', 2);
//        }
//        else if(depth_perp == false)
//        {
//            Femur_lateralPosteriorResectionDepth=QString::
//                    number(0,'f', 2);
//        }


//        //DMedialline = DrawParallelLineFromPoint (landmarks_implant_kin[5], landmarks_implant_kin[0],landmarks_implant_kin[1]);
//        distalMedialLine = DrawParallelLineToPlane (landmarks_implant_kin[5], landmarks_implant_kin[0], landmarks_implant_kin[2], distalPlaneTransformed,bone/*,femurMedialDepth*/);
//        qDebug()<<"femurMedialDepth"<<femurMedialDepth;
//        qDebug()<<"   Medial distal resection depth = "<<distalMedialLine->GetLength();
//        //Femur_medialDistalResectionDepth=QString::number(distalMedialLine->GetLength(),'f', 2);
//        if(depth_parallel == true)
//        {
//            Femur_medialDistalResectionDepth=QString::number(distalMedialLine->GetLength(),'f', 2);
//        }
//        else if(depth_parallel == false)
//        {
//            Femur_medialDistalResectionDepth=QString::number(0,'f', 2);
//        }


//        //    DLateralline = DrawParallelLineFromPoint (landmarks_implant_kin[6], landmarks_implant_kin[0],landmarks_implant_kin[1]);
//        distalLateralLine = DrawParallelLineToPlane (landmarks_implant_kin[6], landmarks_implant_kin[0], landmarks_implant_kin[2], distalPlaneTransformed,bone/*,femurLateralDepth*/);
//        qDebug()<<"femurLateralDepth"<<femurLateralDepth;
//        qDebug()<<"   Lateral distal resection depth = "<<distalLateralLine->GetLength();
//        //Femur_lateralDistalResectionDepth = QString::number(distalLateralLine->GetLength(),'f', 2);
//        if(depth == true)
//        {
//            Femur_lateralDistalResectionDepth=QString::number(distalLateralLine->GetLength(),'f', 2);
//        }
//        else if(depth == false)
//        {
//            Femur_lateralDistalResectionDepth=QString::number(0,'f', 2);
//        }

//    }

}

void KinematicsGapBal::dynamicPlanesTibia(vtkPoints *edges, vtkTransform *transformdatatIB, double t_implantPolyThick)
{

//    double landmarks_implant_kin[16][3];
//    CommonStorage::instance().get_saved_landmarks(landmarks_implant_kin);

//    double landmarks_flexed_kin[16][3];
//    CommonStorage::instance().get_saved_flexed_landmarks(landmarks_flexed_kin);


//    qDebug()<<" BoneResection::dynamicPlanes:: transforming planes for dynamic cutting TIBIA ";
//    QString bone ="tibia";
//    // delete previously stored points
//    transformedEdgePointsTibia->Reset();

//    vtkIdType numPoints = edges->GetNumberOfPoints();

//    for (vtkIdType i = 0; i < numPoints; i++)
//    {
//        double point[3], transformedPoint[3];
//        edges->GetPoint(i, point);

//        transformdatatIB->TransformPoint(point, transformedPoint);

//        // Store transformed point
//        transformedEdgePointsTibia->InsertNextPoint(transformedPoint);
//    }

//    for (vtkIdType i = 0; i < transformedEdgePointsTibia->GetNumberOfPoints(); i++)
//    {
//        double pointT[3];
//        transformedEdgePointsTibia->GetPoint(i, pointT);

//        if (i == 1)
//        {
//            distalPlaneTransformedTibia->SetPoint1(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
//        }
//        else if (i == 2)
//        {
//            distalPlaneTransformedTibia->SetOrigin(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
//        }
//        else if (i == 6)
//        {
//            distalPlaneTransformedTibia->SetPoint2(pointT[0], pointT[1], pointT[2] + t_implantPolyThick);
//        }
//    }

//    distalPlaneTransformedTibia->Update();



//    double tibiaOrigin[3], tibiaPoint1[3], tibiaPoint2[3];


//    distalPlaneTransformedTibia->GetOrigin(tibiaOrigin);
//    distalPlaneTransformedTibia->GetPoint1(tibiaPoint1);
//    distalPlaneTransformedTibia->GetPoint2(tibiaPoint2);


//    // Save these values in CommonStorage
//    CommonStorage::instance().save_plane_data_tibia(
//                tibiaOrigin , tibiaPoint1 , tibiaPoint2
//                );
//    double t_ankleCenter[3];
//    t_ankleCenter[0] = (landmarks_implant_kin[15][0] + landmarks_implant_kin[14][0]) / 2.0;
//    t_ankleCenter[1] = (landmarks_implant_kin[15][1] + landmarks_implant_kin[14][1]) / 2.0;
//    t_ankleCenter[2] = (landmarks_implant_kin[15][2] + landmarks_implant_kin[14][2]) / 2.0;


//    /// find resection depth
//    qDebug()<<" Dynamic Resection depths: TIBIA";

//    vtkSmartPointer<vtkActor> distalMedialLine = DrawParallelLineToPlane (landmarks_implant_kin[11], landmarks_implant_kin[10], t_ankleCenter, distalPlaneTransformedTibia,bone/*,tibiaMedialDepth*/);
//    //    qDebug()<<"tibiaMedialDepth"<<tibiaMedialDepth;
//    qDebug()<<"   Medial tibial resection depth = "<<distalMedialLine->GetLength();
//    // Tibia_medialProximalResectionDepth =  QString::number(distalMedialLine->GetLength(),'f', 2);
//    if(depth == true)
//    {
//        Tibia_medialProximalResectionDepth=QString::number(distalMedialLine->GetLength(),'f', 2);
//    }
//    else if(depth == false)
//    {
//        Tibia_medialProximalResectionDepth=QString::number(0,'f', 2);
//    }

//    vtkSmartPointer<vtkActor> distalLateralLine = DrawParallelLineToPlane(landmarks_implant_kin[12], landmarks_implant_kin[10], t_ankleCenter, distalPlaneTransformedTibia,bone/*,tibiaLateralDepth*/);
//    //   qDebug()<<"tibiaLateralDepth"<<tibiaLateralDepth;
//    qDebug()<<"   Lateral tibial resection depth = "<<distalLateralLine->GetLength();
//    // Tibia_lateralProximalResectionDepth =   QString::number(distalLateralLine->GetLength(),'f', 2);
//    if(depth == true)
//    {
//        Tibia_lateralProximalResectionDepth=QString::number(distalLateralLine->GetLength(),'f', 2);
//    }
//    else if(depth == false)
//    {
//        Tibia_lateralProximalResectionDepth=QString::number(0,'f', 2);
//    }
}



vtkSmartPointer<vtkPlaneSource> KinematicsGapBal::drawAnteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1,
                                                                                 vtkSmartPointer<vtkPlaneSource> plane2,
                                                                                 double implantXlength, double implantYlength, double impThick_ant , double impLength_antCham, double impLength_ant)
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



vtkSmartPointer<vtkPlaneSource> KinematicsGapBal::drawPosteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1, vtkSmartPointer<vtkPlaneSource> plane2)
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



std::array<double, 3> KinematicsGapBal::CalculatePoint(double point1[3], double point2[3], double distance)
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




