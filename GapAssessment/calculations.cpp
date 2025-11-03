#include "calculations.h"
#include "vtkPlaneSource.h"
#include <QtMath>
#include <QElapsedTimer>

Calculations::Calculations(QObject *parent) : QObject(parent)
{
    qDebug() << "Calculations thread ID:" << QThread::currentThreadId();
}

//void Calculations::calculateLaxity(std::array<double, 3>tkneeCenter, std::array<double, 3>ankleCenter, std::array<double, 3>medial_plateau,
//                                   std::array<double, 3>lateral_plateau,  double center[3])
//{
//    QElapsedTimer timer;
//    timer.start();
//    // Z-axis
//    Eigen::Vector3d z_axis(
//                tkneeCenter[0] - ankleCenter[0],
//            tkneeCenter[1] - ankleCenter[1],
//            tkneeCenter[2] - ankleCenter[2]);
//    z_axis.normalize();

//    //X-axis
//    Eigen::Vector3d x_axis(
//                medial_plateau[0] - lateral_plateau[0],
//            medial_plateau[1] - lateral_plateau[1],
//            medial_plateau[2] - lateral_plateau[2]);
//    x_axis.normalize();

//    // Y-axis
//    Eigen::Vector3d y_axis = z_axis.cross(x_axis);
//    y_axis.normalize();

//    x_axis = y_axis.cross(z_axis);
//    x_axis.normalize();

//    Eigen::Vector3d medial_pt(medial_plateau[0], medial_plateau[1], medial_plateau[2]);
//    Eigen::Vector3d lateral_pt(lateral_plateau[0], lateral_plateau[1], lateral_plateau[2]);

//    Eigen::Vector3d lowest_pt = (medial_pt.z() > lateral_pt.z()) ? medial_pt : lateral_pt;

//    Eigen::Vector3d resection_plane_center = {center[0], center[1], center[2]};
//    Eigen::Vector3d resection_plane_normal = z_axis;

//    auto projectOntoPlane = [](const Eigen::Vector3d &pt, const Eigen::Vector3d &planePt, const Eigen::Vector3d &planeNormal) {
//        return pt - (pt - planePt).dot(planeNormal) * planeNormal;
//    };

//    Eigen::Vector3d proj_medial = projectOntoPlane(medial_pt, resection_plane_center, resection_plane_normal);
//    Eigen::Vector3d proj_lateral = projectOntoPlane(lateral_pt, resection_plane_center, resection_plane_normal);

//    //shoot
//    double line_length = 100.0;

//    double medial_start[3] = { proj_medial[0], proj_medial[1], proj_medial[2] };
//    double medial_end[3] = {
//        proj_medial[0] + z_axis[0] * line_length,
//        proj_medial[1] + z_axis[1] * line_length,
//        proj_medial[2] + z_axis[2] * line_length
//    };

//    double lateral_start[3] = { proj_lateral[0], proj_lateral[1], proj_lateral[2] };
//    double lateral_end[3] = {
//        proj_lateral[0] + z_axis[0] * line_length,
//        proj_lateral[1] + z_axis[1] * line_length,
//        proj_lateral[2] + z_axis[2] * line_length
//    };


//    auto getIntersectionOrClosestPoint = [&](double start[3], double end[3], const Eigen::Vector3d &reference) -> IntersectionResult  {
//        double intersectionPoint[3] = {0, 0, 0};
//        IntersectionResult result;
//        result.distance = -1;
//        result.point[0] = result.point[1] = result.point[2] = 0.0;

//        Eigen::Vector3d p1(start[0], start[1], start[2]);
//        Eigen::Vector3d p2(end[0], end[1], end[2]);
//        Eigen::Vector3d dir = (p2 - p1).normalized();
//        Eigen::Vector3d extendedStart = p1 - dir * 100.0;  // Increased extension to 500
//        Eigen::Vector3d extendedEnd = p2 + dir * 100.0;    // Increased extension to 500
//        double extendedStartArr[3] = {extendedStart[0], extendedStart[1], extendedStart[2]};
//        double extendedEndArr[3] = {extendedEnd[0], extendedEnd[1], extendedEnd[2]};

//        vtkSmartPointer<vtkPoints> intersectionPoints = vtkSmartPointer<vtkPoints>::New();

//        //obb first
//        if (obbTree->IntersectWithLine(extendedStartArr, extendedEndArr, intersectionPoints, nullptr) > 0)
//        {
//            //qDebug()<<" obbtree ";
//            double temp[3];
//            intersectionPoints->GetPoint(0, temp);  // Only first intersection
//            Eigen::Vector3d hit(temp[0], temp[1], temp[2]);
//            result.distance = (hit - reference).norm();
//            std::copy(temp, temp + 3, result.point);
//        }
//        else {
//            //qDebug()<<" celllocator ";
//            vtkIdType cellId;
//            int subId;
//            double dist2;
//            cellLocator->FindClosestPoint(start, intersectionPoint, cellId, subId, dist2);

//            Eigen::Vector3d closest(intersectionPoint[0], intersectionPoint[1], intersectionPoint[2]);

//            result.distance = (closest - reference).norm();
//            result.point[0] = closest[0];
//            result.point[1] = closest[1];
//            result.point[2] = closest[2];

//        }
//        return result;
//    };


//    auto resMedial = getIntersectionOrClosestPoint(medial_start, medial_end, proj_medial);
//    auto resLateral = getIntersectionOrClosestPoint(lateral_start, lateral_end, proj_lateral);


//    qDebug()<<" laxity med "<<resMedial.distance << "laxity lateral "<<resLateral.distance;

//}

//added by mehnaz
void Calculations::calculateLaxity(std::array<double, 3> tkneeCenter, std::array<double, 3> ankleCenter,
                                  std::array<double, 3> medial_plateau, std::array<double, 3> lateral_plateau,
                                  double center[3])
{
    qDebug()<<" mehnazs function ----- ";


    Eigen::Vector3d z_axis(
        tkneeCenter[0] - ankleCenter[0],
        tkneeCenter[1] - ankleCenter[1],
        tkneeCenter[2] - ankleCenter[2]
    );
    z_axis.normalize();

    Eigen::Vector3d x_axis(
        medial_plateau[0] - lateral_plateau[0],
        medial_plateau[1] - lateral_plateau[1],
        medial_plateau[2] - lateral_plateau[2]
    );
    x_axis.normalize();

    Eigen::Vector3d y_axis = z_axis.cross(x_axis).normalized();
    x_axis = y_axis.cross(z_axis).normalized();

    Eigen::Vector3d medial_pt(medial_plateau[0], medial_plateau[1], medial_plateau[2]);
    Eigen::Vector3d lateral_pt(lateral_plateau[0], lateral_plateau[1], lateral_plateau[2]);

    Eigen::Vector3d resection_plane_center(center[0], center[1], center[2]);
    Eigen::Vector3d resection_plane_normal = z_axis;

    // Project points onto the resection plane
    auto projectOntoPlane = [](const Eigen::Vector3d &pt, const Eigen::Vector3d &planePt, const Eigen::Vector3d &planeNormal) {
        return pt - (pt - planePt).dot(planeNormal) * planeNormal;
    };

    Eigen::Vector3d proj_medial = projectOntoPlane(medial_pt, resection_plane_center, resection_plane_normal);
    Eigen::Vector3d proj_lateral = projectOntoPlane(lateral_pt, resection_plane_center, resection_plane_normal);

    QVector3D proj_medialQV3D = QVector3D(proj_medial[0], proj_medial[1], proj_medial[2]);
    QVector3D proj_lateralQV3D = QVector3D(proj_lateral[0], proj_lateral[1], proj_lateral[2]);

    if (!femPolyData || femPolyData->GetNumberOfPoints() == 0) {
        qWarning() << "Invalid or empty polyData for femur";
        return;
    }

    double minMedialSquaredDistance = std::numeric_limits<double>::max();
    double minLateralMedialSquaredDistance = std::numeric_limits<double>::max();
    vtkIdType numPoints = femPolyData->GetNumberOfPoints();

    for (vtkIdType i = 0; i < numPoints; ++i) {
        double pt[3];
        femPolyData->GetPoint(i, pt);
        QVector3D point(pt[0], pt[1], pt[2]);

        double medialdistanceSquared = (point - proj_medialQV3D).lengthSquared();
        double lateraldistanceSquared = (point - proj_lateralQV3D).lengthSquared();

        if (medialdistanceSquared < minMedialSquaredDistance) {
            minMedialSquaredDistance = medialdistanceSquared;
            closestMedialPoint = point;
        }

        if (lateraldistanceSquared < minLateralMedialSquaredDistance) {
            minLateralMedialSquaredDistance = lateraldistanceSquared;
            closestLateralPoint = point;
        }
    }

    double medialDist = std::sqrt(minMedialSquaredDistance);
    double lateralDist = std::sqrt(minLateralMedialSquaredDistance);

    emit signalLaxity(medialDist, lateralDist);
    qDebug()<<" laxity med "<<medialDist << "laxity lateral "<<lateralDist;


    // Medial Line
    medialLineSource->SetPoint1(proj_medialQV3D.x(), proj_medialQV3D.y(), proj_medialQV3D.z());
    medialLineSource->SetPoint2(closestMedialPoint.x(), closestMedialPoint.y(), closestMedialPoint.z());
    // Lateral Line
    lateralLineSource->SetPoint1(proj_lateralQV3D.x(), proj_lateralQV3D.y(), proj_lateralQV3D.z());
    lateralLineSource->SetPoint2(closestLateralPoint.x(), closestLateralPoint.y(), closestLateralPoint.z());

    emit signalLines(medialLineSource, lateralLineSource);


}





void Calculations::calculateFlexionAngle(std::array<double, 3> t_kneeCenter,
                                         std::array<double, 3> t_ankleCenter,
                                         std::array<double, 3> hipCenterOld,
                                         std::array<double, 3> fkneeCenterOld)
{
    // Tibia vector: from knee to ankle
    Eigen::Vector3d tibiaVec(
        t_ankleCenter[0] - t_kneeCenter[0],
        t_ankleCenter[1] - t_kneeCenter[1],
        t_ankleCenter[2] - t_kneeCenter[2]);

    // Femur vector: from knee to hip
    Eigen::Vector3d femurVec(
        hipCenterOld[0] - fkneeCenterOld[0],
        hipCenterOld[1] - fkneeCenterOld[1],
        hipCenterOld[2] - fkneeCenterOld[2]);

    // Normalize vectors
    tibiaVec.normalize();
    femurVec.normalize();

    // Compute angle using atan2 for full 0–360° range
    Eigen::Vector3d cross = femurVec.cross(tibiaVec);
    double dot = femurVec.dot(tibiaVec);

    // Reference axis is Z (along the bone axis)
    Eigen::Vector3d referenceAxis = Eigen::Vector3d::UnitZ();

    // Compute signed angle in degrees
    double signedAngleRad = std::atan2(cross.dot(referenceAxis), dot);
    double signedAngleDeg = signedAngleRad * (180.0 / M_PI);

    // Normalize to [0, 360)
    if (signedAngleDeg < 0)
        signedAngleDeg += 360.0;



    double flexionAngle = 180 - signedAngleDeg;

    if (flexionAngle < 0) {
        emit signalHyperextensionDetected(); // e.g., leg bending backward
    }

    emit signalFlexionAngle(flexionAngle);
}


void Calculations::slotFemurPolydata(vtkPolyData *fem)
{
    qDebug()<<" polydata for laxity changed ";
    // Create OBB and cell locator using the stored triangulated mesh
    obbTree->SetDataSet(fem);
    obbTree->BuildLocator();
    obbTree->Update();

    cellLocator->SetDataSet(fem);
    cellLocator->BuildLocator();

    femPolyData = fem;

}


void Calculations::calculateVarusKneeAngle(std::array<double, 3> hipC, std::array<double, 3> fknee,
                                           std::array<double, 3> tknee,std::array<double, 3> ankleT,
                                           std::array<double, 3> f_medEpicondyle, std::array<double, 3> f_latEpicondyle)
{

    //all annotated points
    QVector3D hip(hipC[0], hipC[1], hipC[2]);
    QVector3D femurKnee(fknee[0], fknee[1], fknee[2]);
    QVector3D tibiaKnee(tknee[0], tknee[1], tknee[2]);
    QVector3D ankle(ankleT[0], ankleT[1], ankleT[2]);
    QVector3D medEpiCond(f_medEpicondyle[0], f_medEpicondyle[1], f_medEpicondyle[2]);
    QVector3D latEpiCond(f_latEpicondyle[0], f_latEpicondyle[1], f_latEpicondyle[2]);

    //vectors
    QVector3D femurVec = femurKnee - hip;//hip to kneecenter
    QVector3D epicondylarVec = medEpiCond - latEpiCond;//lat to med
    QVector3D tibiaVec = tibiaKnee - ankle;//ankle to tibialKnee


    //normalization
    QVector3D epicondylarUnit = epicondylarVec.normalized();
    QVector3D femurUnit = femurVec.normalized();
    QVector3D planeNormal = QVector3D::crossProduct(femurUnit, epicondylarUnit).normalized();




    //vector projection  check
    //QVector3D projectedTibia = tibiaVec - QVector3D::dotProduct(tibiaVec, planeNormal) * planeNormal;
    //   QVector3D projectedTibiaNorm = projectedTibia.normalized();
    //   QVector3D projectedFemur = femurVec - QVector3D::dotProduct(femurVec, planeNormal) * planeNormal;
    //   QVector3D projectedFemurNorm = projectedFemur.normalized();
    //   double angleRad = std::acos(QVector3D::dotProduct(projectedFemurNorm, projectedTibiaNorm));
    //   double angleDeg = qRadiansToDegrees(angleRad);

    //projecting tibial knee center to plane
    QVector3D v1 = tibiaKnee - femurKnee;
    double d1 = QVector3D::dotProduct(v1, planeNormal);
    QVector3D projectedKnee = tibiaKnee - d1 * planeNormal;

    //projecting ankle to plane
    QVector3D v2 = ankle - femurKnee;
    double d2 = QVector3D::dotProduct(v2, planeNormal);
    QVector3D projectedAnkle = ankle - d2 * planeNormal;


    QVector3D projectedTibialAxis = (projectedAnkle - projectedKnee).normalized();



    double angleRadians = std::acos(QVector3D::dotProduct(femurUnit, projectedTibialAxis));//cosA
    double angleDegrees = qRadiansToDegrees(angleRadians);
    double acuteAngle = std::min(angleDegrees, 180.0 - angleDegrees);


//    qDebug() << "Angle between femur mechanical axis and projected tibial axis (On the plane):" << acuteAngle << "degrees";
    QVector3D crossCheck = QVector3D::crossProduct(femurUnit, projectedTibialAxis).normalized();//sinA

    double sign = QVector3D::dotProduct(crossCheck, planeNormal);

    QString alignmentType = (sign > 0) ? "Valgus" : "Varus";

    emit signalVarusValgusAngle(abs(acuteAngle), alignmentType.toStdString());

}

