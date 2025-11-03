#include "dynamicresection.h"

DynamicResection::DynamicResection(QObject *parent) : QObject(parent)
{

    qDebug()<<" dynamic res "<<QThread::currentThreadId();
    SPDLOG_INFO("DynamicResection - {}", QThread::currentThreadId());

}



void DynamicResection::CalculateDistalFemurResDepth(vtkTransform *transform, bool isGapBalDone)
{
    SPDLOG_INFO("CalculateDistalFemurResDepth");

    double medialDistalDistance = 0;
    double lateralDistalDistance = 0;
    bool planeMatchStatus = false;
/*
    vtkSmartPointer<vtkPlaneSource> */distalPlaneT = generateTransformedPlane(transform->GetMatrix());

    auto vtkplane = vtkSmartPointer<vtkPlane>::New();
    vtkplane->SetOrigin(distalPlaneT->GetOrigin());
    vtkplane->SetNormal(distalPlaneT->GetNormal());

    if(isGapBalDone){

        double t;  // parametric location along line
        std::array<double, 3> medialDistalIntersection;
        int result = vtkplane->IntersectWithLine(medialDistalExtensionPoint.data(), medialDistalEndPoint.data(), t, medialDistalIntersection.data());

        auto vtkplane2 = vtkSmartPointer<vtkPlane>::New();
        vtkplane2->SetOrigin(distalFemurResectionPlaneSource->GetOrigin());
        vtkplane2->SetNormal(distalFemurResectionPlaneSource->GetNormal());

        std::array<double, 3> medialDistalIntersection2;
        result = vtkplane2->IntersectWithLine(medialDistalExtensionPoint.data(), medialDistalEndPoint.data(), t, medialDistalIntersection2.data());

        if (result) {
            double dx = medialDistalIntersection[0] - medialDistalIntersection2[0];
            double dy = medialDistalIntersection[1] - medialDistalIntersection2[1];
            double dz = medialDistalIntersection[2] - medialDistalIntersection2[2];

            medialDistalDistance = std::sqrt(dx*dx + dy*dy + dz*dz);
        } else {
//            qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }

        //std::cout << "Distance from medial distal to intersection: " << medialDistalDistance << std::endl;

        std::array<double, 3> lateralDistalIntersection;
        result = vtkplane->IntersectWithLine(lateralDistalExtensionPoint.data(), lateralDistalEndPoint.data(), t, lateralDistalIntersection.data());

        std::array<double, 3> lateralDistalIntersection2;
        result = vtkplane2->IntersectWithLine(lateralDistalExtensionPoint.data(), lateralDistalEndPoint.data(), t, lateralDistalIntersection2.data());

        if (result) {
            double ddx = lateralDistalIntersection[0] - lateralDistalIntersection2[0];
            double ddy = lateralDistalIntersection[1] - lateralDistalIntersection2[1];
            double ddz = lateralDistalIntersection[2] - lateralDistalIntersection2[2];

            lateralDistalDistance = std::sqrt(ddx*ddx + ddy*ddy + ddz*ddz);
        } else {
//            qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }

        //std::cout << "Distance from medial distal to intersection: " << lateralDistalDistance << std::endl;
    } else {
        double t;
        std::array<double, 3> medIntersection;
        int result = vtkplane->IntersectWithLine(medialDistalExtensionPoint.data(), medialDistalEndPoint.data(), t, medIntersection.data());

        if (result) {
//            qDebug() << "Intersection at: " << medIntersection[0] << ", " << medIntersection[1] << ", " << medIntersection[2] ;
            SPDLOG_INFO("Intersection at: {}, {}, {}", medIntersection[0], medIntersection[1],medIntersection[2]);

            double dx = medIntersection[0] - f_medDistCondT[0];
            double dy = medIntersection[1] - f_medDistCondT[1];
            double dz = medIntersection[2] - f_medDistCondT[2];

            medialDistalDistance = std::sqrt(dx*dx + dy*dy + dz*dz);

            if(f_medDistCondT[0] < medIntersection[0]){
                //qDebug()<<" medialDistalDistance here ";
            }
            else {
                //qDebug()<<" medialDistalDistance else here ";
                medialDistalDistance = -medialDistalDistance;
            }



        } else {
//            qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }



        std::array<double, 3> latIntersection;
        result = vtkplane->IntersectWithLine(lateralDistalExtensionPoint.data(), lateralDistalEndPoint.data(), t, latIntersection.data());

        if (result) {
//            qDebug() << "Intersection at: " << latIntersection[0] << ", " << latIntersection[1] << ", " << latIntersection[2] ;
            SPDLOG_INFO("Intersection at: {}, {}, {}",latIntersection[0], latIntersection[1],latIntersection[2]);
            double dx = latIntersection[0] - f_latDistCondT[0];
            double dy = latIntersection[1] - f_latDistCondT[1];
            double dz = latIntersection[2] - f_latDistCondT[2];

            lateralDistalDistance = std::sqrt(dx*dx + dy*dy + dz*dz);



            if(f_latDistCondT[0] < latIntersection[0]){
                //qDebug()<<" lateralDistalDistance here ";
            }
            else {
                //qDebug()<<" lateralDistalDistance else here ";
                lateralDistalDistance = -lateralDistalDistance;
            }

        } else {
//            qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }
    }

    auto clamp = [](double val, double minVal, double maxVal) -> double {
        if (val < minVal) return minVal;
        if (val > maxVal) return maxVal;
        return val;
    };

    double* planeNormal = distalPlaneT->GetNormal();  // (n_x, n_y, n_z)

    // ---------------- VARUS / VALGUS (coronal tilt) ----------------
    double normalXY[3] = {-planeNormal[0], -planeNormal[1], 0.0};
    vtkMath::Normalize(normalXY);

    double xAxis[3] = {1.0, 0.0, 0.0};

//    double dotVV = vtkMath::Dot(xAxis, normalXY);
//    dotVV = clamp(dotVV, -1.0, 1.0);
//    double vvRad = acos(dotVV);
//    double vvDeg = vtkMath::DegreesFromRadians(vvRad);

//    if(vvDeg>90){
//        vvDeg = vvDeg - 180;
//    }

//    double vvSign = (normalXY[1] >= 0 ? 1.0 : -1.0);
//    double vv = vvDeg * vvSign;


    // Calculate dot product and clamp
    double dotVV = vtkMath::Dot(xAxis, normalXY);
    dotVV = clamp(dotVV, -1.0, 1.0);

    // Angle magnitude from acos (0 to pi)
    double vvRad = acos(dotVV);

    // Calculate cross product vector
    double cross[3];
    vtkMath::Cross(xAxis, normalXY, cross);

    // Reference axis (e.g., Z-axis for XY plane)
    double refAxis[3] = {0.0, 0.0, 1.0};

    // Determine sign of angle based on dot product of cross and reference axis
    double sign = vtkMath::Dot(cross, refAxis);

    // Apply sign to angle
    if (sign < 0) {
        vvRad = -vvRad;
    }

    // Convert to degrees
    double vvDeg = vtkMath::DegreesFromRadians(vvRad);

    // Optional: keep angle in range -90 to 90 or -180 to 180 as needed
    if (vvDeg > 90) {
        vvDeg -= 180;
    } else if (vvDeg < -90) {
        vvDeg += 180;
    }

    double vv = vvDeg;


    //    qDebug() << "dotVV:" << dotVV
    //             << "vvRad:" << vvRad
    //             << "vvDeg:" << vvDeg
    //             << "vvSign:" << vvSign
    //             << "Varus/Valgus:" << vv;

    //flexion extension
//    double normalXZ[3] = {-planeNormal[0], 0.0, -planeNormal[2]};
//    vtkMath::Normalize(normalXZ);

//    double dotFE = vtkMath::Dot(xAxis, normalXZ);
//    dotFE = clamp(dotFE, -1.0, 1.0);
//    double feRad = acos(dotFE);
//    double feDeg = vtkMath::DegreesFromRadians(feRad);

//    if(feDeg>90){
//        feDeg = feDeg - 180;
//    }

//    double feSign = (normalXZ[2] >= 0 ? 1.0 : -1.0);
//    double fe = feDeg * feSign;

    double normalXZ[3] = {-planeNormal[0], 0.0, -planeNormal[2]};
    vtkMath::Normalize(normalXZ);

    // Dot product and clamp
    double dotFE = vtkMath::Dot(xAxis, normalXZ);
    dotFE = clamp(dotFE, -1.0, 1.0);

    // Angle magnitude (0 to pi)
    double feRad = acos(dotFE);

    // Cross product to find sign
    double crossfe[3];
    vtkMath::Cross(xAxis, normalXZ, crossfe);

    // Reference axis for XZ plane is usually Y-axis: (0,1,0)
    double refAxisfe[3] = {0.0, 1.0, 0.0};

    // Sign based on dot product of cross and reference axis
    double signfe = vtkMath::Dot(crossfe, refAxisfe);

    // Apply sign
    if (signfe < 0) {
        feRad = -feRad;
    }

    // Convert to degrees
    double feDeg = vtkMath::DegreesFromRadians(feRad);

    // Optional: keep angle within -90 to 90 or -180 to 180 range, if you want
    if (feDeg > 90) {
        feDeg -= 180;
    } else if (feDeg < -90) {
        feDeg += 180;
    }

    double fe = feDeg;

//    qDebug() << "dotFE:" << dotFE
//             << "feRad:" << feRad
//             << "feDeg:" << feDeg
//             << "feSign:" << feSign
//             << "Flexion/Extension:" << fe;

    emit sendDistance("distal", medialDistalDistance, lateralDistalDistance, vv, fe);

    QStringList newRow = {"distal", QString::number(hipCenterT[0]), QString::number(hipCenterT[1]), QString::number(hipCenterT[2]),
                          QString::number(f_kneecenterT[0]), QString::number(f_kneecenterT[1]), QString::number(f_kneecenterT[2]),
                          QString::number(f_medDistCondT[0]), QString::number(f_medDistCondT[1]), QString::number(f_medDistCondT[2]),
                          QString::number(f_latDistCondT[0]), QString::number(f_latDistCondT[1]), QString::number(f_latDistCondT[2]),
                          QString::number(distalPlaneT->GetOrigin()[0]) , QString::number(distalPlaneT->GetOrigin()[1]) , QString::number(distalPlaneT->GetOrigin()[2]) ,
                          QString::number(distalPlaneT->GetNormal()[0]) , QString::number(distalPlaneT->GetNormal()[1]) , QString::number(distalPlaneT->GetNormal()[2]) ,
                          QString::number(medialDistalDistance), QString::number(lateralDistalDistance), QString::number(vv), QString::number(fe)};
    writeToCSV(dirPath, newRow);

    if(isGapBalDone){

        if(checkPlaneAlignment(distalPlaneT->GetCenter(), distalPlaneT->GetNormal(), distalFemurResectionPlaneSource->GetCenter(),
                               distalFemurResectionPlaneSource->GetNormal())){
            planeMatchStatus = true;
        }
        emit planeStatus(planeMatchStatus);
    }

}

void DynamicResection::CalculateTibiaResDepth(vtkTransform *transformMatstlinRef, bool isGapBalDone)
{
    //    qDebug()<<" CalculateTibiaResDepth "<<QThread::currentThreadId();
    SPDLOG_INFO("CalculateTibiaResDepth");


    double medialPlatDistance = 0;
    double lateralPlatDistance = 0;
    bool planeMatchStatus = false;

  /*  vtkSmartPointer<vtkPlaneSource>*/ tibiaPlaneT = generateTransformedPlane(transformMatstlinRef->GetMatrix());

    auto vtkplane = vtkSmartPointer<vtkPlane>::New();
    vtkplane->SetOrigin(tibiaPlaneT->GetOrigin());
    vtkplane->SetNormal(tibiaPlaneT->GetNormal());

    if(isGapBalDone){

    double t;  // parametric location along line
    std::array<double, 3> medialPlatIntersection;
    int result = vtkplane->IntersectWithLine(medialPlatExtensionPoint.data(), medialPlatEndPoint.data(), t, medialPlatIntersection.data());


    auto vtkplane2 = vtkSmartPointer<vtkPlane>::New();
    vtkplane2->SetOrigin(tibiaResectionPlaneSource->GetOrigin());
    vtkplane2->SetNormal(tibiaResectionPlaneSource->GetNormal());

    std::array<double, 3> medialPlatIntersection2;
    result = vtkplane2->IntersectWithLine(medialPlatExtensionPoint.data(), medialPlatEndPoint.data(), t, medialPlatIntersection2.data());

    double dx = medialPlatIntersection[0] - medialPlatIntersection2[0];
    double dy = medialPlatIntersection[1] - medialPlatIntersection2[1];
    double dz = medialPlatIntersection[2] - medialPlatIntersection2[2];

    medialPlatDistance = std::sqrt(dx*dx + dy*dy + dz*dz);

    //std::cout << "Distance from medial Plat to intersection: " << medialPlatDistance << std::endl;

    std::array<double, 3> lateralPlatIntersection;
    result = vtkplane->IntersectWithLine(lateralPlatExtensionPoint.data(), lateralPlatEndPoint.data(), t, lateralPlatIntersection.data());

    std::array<double, 3> lateralPlatIntersection2;
    result = vtkplane2->IntersectWithLine(lateralPlatExtensionPoint.data(), lateralPlatEndPoint.data(), t, lateralPlatIntersection2.data());

    double ddx = lateralPlatIntersection[0] - lateralPlatIntersection2[0];
    double ddy = lateralPlatIntersection[1] - lateralPlatIntersection2[1];
    double ddz = lateralPlatIntersection[2] - lateralPlatIntersection2[2];

    lateralPlatDistance = std::sqrt(ddx*ddx + ddy*ddy + ddz*ddz);

    //std::cout << "Distance from medial Plat to intersection: " << lateralPlatDistance << std::endl;
    }
    else{
        double t;
        std::array<double, 3> medIntersection;
        int result = vtkplane->IntersectWithLine(medialPlatExtensionPoint.data(), medialPlatEndPoint.data(), t, medIntersection.data());

        if (result) {
//            qDebug() << "Intersection at: " << medIntersection[0] << ", " << medIntersection[1] << ", " << medIntersection[2] ;
            SPDLOG_INFO("Intersection at: {}, {}, {}",medIntersection[0], medIntersection[1],medIntersection[2]);
            double dx = medIntersection[0] - t_medPlatT[0];
            double dy = medIntersection[1] - t_medPlatT[1];
            double dz = medIntersection[2] - t_medPlatT[2];

            medialPlatDistance = std::sqrt(dx*dx + dy*dy + dz*dz);
        } else {
//            qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }



        std::array<double, 3> latIntersection;
        result = vtkplane->IntersectWithLine(lateralPlatExtensionPoint.data(), lateralPlatEndPoint.data(), t, latIntersection.data());

        if (result) {
//            qDebug() << "Intersection at: " << latIntersection[0] << ", " << latIntersection[1] << ", " << latIntersection[2] ;
            SPDLOG_INFO("Intersection at: {}, {}, {}",latIntersection[0], latIntersection[1],latIntersection[2]);
            double dx = latIntersection[0] - t_latPlatT[0];
            double dy = latIntersection[1] - t_latPlatT[1];
            double dz = latIntersection[2] - t_latPlatT[2];

            lateralPlatDistance = std::sqrt(dx*dx + dy*dy + dz*dz);
        } else {
//            qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }



        /// changing signs of resection depth -- rupika
        if(t_medPlatT[0] < medIntersection[0]){
            //qDebug()<<" medialPlatDistance here ";
        }
        else {
            //qDebug()<<" medialPlatDistance else here ";
            medialPlatDistance = -medialPlatDistance;
        }

        if(t_latPlatT[0] < latIntersection[0]){
            //qDebug()<<" lateralPlatDistance here ";
        }
        else {
            //qDebug()<<" lateralPlatDistance else here ";
            lateralPlatDistance = -lateralPlatDistance;
        }

    }

    auto clamp = [](double val, double minVal, double maxVal) -> double {
        if (val < minVal) return minVal;
        if (val > maxVal) return maxVal;
        return val;
    };
    double* planeNormal = tibiaPlaneT->GetNormal();  // (n_x, n_y, n_z)

    double normalXY[3] = { -planeNormal[0], -planeNormal[1], 0.0 };

    if (vtkMath::Norm(normalXY) > 1e-6)
        vtkMath::Normalize(normalXY);

    double xAxis[3] = { 1.0, 0.0, 0.0 };

//    double dotVV = vtkMath::Dot(xAxis, normalXY);
//    dotVV = clamp(dotVV, -1.0, 1.0);
//    double vvDeg = vtkMath::DegreesFromRadians(acos(dotVV));

//    if(vvDeg>90){
//        vvDeg = vvDeg - 180;
//    }

//    double vvSign = (normalXY[1] >= 0 ? -1.0 : 1.0);
//    double vv = vvDeg * vvSign;

    // Calculate dot product and clamp
    double dotVV = vtkMath::Dot(xAxis, normalXY);
    dotVV = clamp(dotVV, -1.0, 1.0);

    // Angle magnitude from acos (0 to pi)
    double vvRad = acos(dotVV);

    // Calculate cross product vector
    double cross[3];
    vtkMath::Cross(xAxis, normalXY, cross);

    // Reference axis (e.g., Z-axis for XY plane)
    double refAxis[3] = {0.0, 0.0, 1.0};

    // Determine sign of angle based on dot product of cross and reference axis
    double sign = vtkMath::Dot(cross, refAxis);

    // Apply sign to angle
    if (sign < 0) {
        vvRad = -vvRad;
    }

    // Convert to degrees
    double vvDeg = vtkMath::DegreesFromRadians(vvRad);

    // Optional: keep angle in range -90 to 90 or -180 to 180 as needed
    if (vvDeg > 90) {
        vvDeg -= 180;
    } else if (vvDeg < -90) {
        vvDeg += 180;
    }

    double vv = -vvDeg;


    // ---------------- POSTERIOR SLOPE (sagittal tilt) ----------------
//    double normalXZ[3] = { -planeNormal[0], 0.0, -planeNormal[2] };

//    if (vtkMath::Norm(normalXZ) > 1e-6)
//        vtkMath::Normalize(normalXZ);
//    double dotSlope = vtkMath::Dot(xAxis, normalXZ);
//    dotSlope = clamp(dotSlope, -1.0, 1.0);
//    double slopeDeg = vtkMath::DegreesFromRadians(acos(dotSlope));

//    double slopeSign = (normalXZ[2] <= 0 ? 1.0 : -1.0);
//    double slope = slopeDeg * slopeSign;

    double normalXZ[3] = {-planeNormal[0], 0.0, -planeNormal[2]};
    vtkMath::Normalize(normalXZ);

    // Dot product and clamp
    double dotFE = vtkMath::Dot(xAxis, normalXZ);
    dotFE = clamp(dotFE, -1.0, 1.0);

    // Angle magnitude (0 to pi)
    double feRad = acos(dotFE);

    // Cross product to find sign
    double crossfe[3];
    vtkMath::Cross(xAxis, normalXZ, crossfe);

    // Reference axis for XZ plane is usually Y-axis: (0,1,0)
    double refAxisfe[3] = {0.0, 1.0, 0.0};

    // Sign based on dot product of cross and reference axis
    double signfe = vtkMath::Dot(crossfe, refAxisfe);

    // Apply sign
    if (signfe < 0) {
        feRad = -feRad;
    }

    // Convert to degrees
    double feDeg = vtkMath::DegreesFromRadians(feRad);

    // Optional: keep angle within -90 to 90 or -180 to 180 range, if you want
    if (feDeg > 90) {
        feDeg -= 180;
    } else if (feDeg < -90) {
        feDeg += 180;
    }

    double slope = feDeg;

    emit sendDistance("proximal", medialPlatDistance, lateralPlatDistance, vv, slope);

    QStringList newRow = {"proximal", QString::number(t_kneecenterT[0]), QString::number(t_kneecenterT[1]), QString::number(t_kneecenterT[2]),
                          QString::number(t_anklecenterT[0]), QString::number(0), QString::number(0),
                          QString::number(t_medPlatT[0]), QString::number(t_medPlatT[1]), QString::number(t_medPlatT[2]),
                          QString::number(t_latPlatT[0]), QString::number(t_latPlatT[1]), QString::number(t_latPlatT[2]),
                          QString::number(tibiaPlaneT->GetOrigin()[0]) , QString::number(tibiaPlaneT->GetOrigin()[1]) , QString::number(tibiaPlaneT->GetOrigin()[2]) ,
                          QString::number(tibiaPlaneT->GetNormal()[0]) , QString::number(tibiaPlaneT->GetNormal()[1]) , QString::number(tibiaPlaneT->GetNormal()[2]) ,
                          QString::number(medialPlatDistance), QString::number(lateralPlatDistance), QString::number(vv), QString::number(slope)};
    writeToCSV(dirPath, newRow);

    if(isGapBalDone){
        if(checkPlaneAlignment(tibiaPlaneT->GetCenter(), tibiaPlaneT->GetNormal(),
                               tibiaResectionPlaneSource->GetCenter(), tibiaResectionPlaneSource->GetNormal())){
            planeMatchStatus = true;
        }
        emit planeStatus(planeMatchStatus);
    }
}

void DynamicResection::CalculatePosteriorFemurResDepth(vtkTransform *transformMatstlinRef, bool isGapBalDone)
{
    //    qDebug()<<" CalculatePosteriorFemurResDepth "<<QThread::currentThreadId();
    SPDLOG_INFO("CalculatePosteriorFemurResDepth");

    double medialPostDistance  = 0;
    double lateralPostDistance = 0;
    bool planeMatchStatus = false;

   /* vtkSmartPointer<vtkPlaneSource>*/ posteriorPlaneT = generateTransformedPlane(transformMatstlinRef->GetMatrix());

    auto vtkplane = vtkSmartPointer<vtkPlane>::New();
    vtkplane->SetOrigin(posteriorPlaneT->GetOrigin());
    vtkplane->SetNormal(posteriorPlaneT->GetNormal());

    if(isGapBalDone){

        double t;  // parametric location along line
        std::array<double, 3> medialPostIntersection;
        int result = vtkplane->IntersectWithLine(medialPostExtensionPoint.data(), medialPostEndPoint.data(), t, medialPostIntersection.data());

        auto vtkplane2 = vtkSmartPointer<vtkPlane>::New();
        vtkplane2->SetOrigin(posteriorFemurResectionPlaneSource->GetOrigin());
        vtkplane2->SetNormal(posteriorFemurResectionPlaneSource->GetNormal());

        std::array<double, 3> medialPostIntersection2;
        result = vtkplane2->IntersectWithLine(medialPostExtensionPoint.data(), medialPostEndPoint.data(), t, medialPostIntersection2.data());

        if (result) {
            double dx = medialPostIntersection[0] - medialPostIntersection2[0];
            double dy = medialPostIntersection[1] - medialPostIntersection2[1];
            double dz = medialPostIntersection[2] - medialPostIntersection2[2];

            medialPostDistance = std::sqrt(dx*dx + dy*dy + dz*dz);
        } else {
            //qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }


        //std::cout << "Distance from medial Post to intersection: " << medialPostDistance << std::endl;

        std::array<double, 3> lateralPostIntersection;
        result = vtkplane->IntersectWithLine(lateralPostExtensionPoint.data(), lateralPostEndPoint.data(), t, lateralPostIntersection.data());

        if (result) {
            std::array<double, 3> lateralPostIntersection2;
            result = vtkplane2->IntersectWithLine(lateralPostExtensionPoint.data(), lateralPostEndPoint.data(), t, lateralPostIntersection2.data());

            double ddx = lateralPostIntersection[0] - lateralPostIntersection2[0];
            double ddy = lateralPostIntersection[1] - lateralPostIntersection2[1];
            double ddz = lateralPostIntersection[2] - lateralPostIntersection2[2];

            lateralPostDistance = std::sqrt(ddx*ddx + ddy*ddy + ddz*ddz);
        } else {
//            qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }


        //std::cout << "Distance from medial Post to intersection: " << lateralPostDistance << std::endl;
    }
    else{
        double t;
        std::array<double, 3> medIntersection;
        int result = vtkplane->IntersectWithLine(medialPostExtensionPoint.data(), medialPostEndPoint.data(), t, medIntersection.data());

        if (result) {
            //qDebug() << "Intersection at: " << medIntersection[0] << ", " << medIntersection[1] << ", " << medIntersection[2] ;
            SPDLOG_INFO("Intersection at: {}, {}, {}",medIntersection[0], medIntersection[1],medIntersection[2]);
            double dx = medIntersection[0] - f_medPostCondT[0];
            double dy = medIntersection[1] - f_medPostCondT[1];
            double dz = medIntersection[2] - f_medPostCondT[2];

            medialPostDistance = std::sqrt(dx*dx + dy*dy + dz*dz);
        } else {
//            qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }



        std::array<double, 3> latIntersection;
        result = vtkplane->IntersectWithLine(lateralPostExtensionPoint.data(), lateralPostEndPoint.data(), t, latIntersection.data());

        if (result) {
//            qDebug() << "Intersection at: " << latIntersection[0] << ", " << latIntersection[1] << ", " << latIntersection[2] ;
            SPDLOG_INFO("Intersection at: {}, {}, {}",latIntersection[0], latIntersection[1],latIntersection[2]);
            double dx = latIntersection[0] - f_latPostCondT[0];
            double dy = latIntersection[1] - f_latPostCondT[1];
            double dz = latIntersection[2] - f_latPostCondT[2];

            lateralPostDistance = std::sqrt(dx*dx + dy*dy + dz*dz);
        } else {
//            qDebug() << "No intersection within the segment." ;
            SPDLOG_INFO("No intersection within the segment.");
        }
        /// changing signs of resection depth -- rupika
		if(f_medPostCondT[2] > medIntersection[2]){
            //qDebug()<<" medialPostDistance here ";
		}
        else {
            //qDebug()<<" medialPostDistance else here ";
            medialPostDistance = -medialPostDistance;
        }

		if(f_latPostCondT[2] > latIntersection[2]){
            //qDebug()<<" lateralPostDistance here ";
        }
        else {
            //qDebug()<<" lateralPostDistance else here ";
            lateralPostDistance = -lateralPostDistance;
        }
    }

    auto clamp = [](double val, double minVal, double maxVal) -> double {
        if (val < minVal) return minVal;
        if (val > maxVal) return maxVal;
        return val;
    };

    if(isDistalCutDone) {

        double planeNormal[3];
        double* origNormal = posteriorPlaneT->GetNormal();
        planeNormal[0] = origNormal[0];
        planeNormal[1] = origNormal[1];
        planeNormal[2] = origNormal[2];

        //qDebug() << "Before normalize:";
        //qDebug() << "distalCutPlaneNormal:" << distalCutPlaneNormal[0] << distalCutPlaneNormal[1] << distalCutPlaneNormal[2];
        //qDebug() << "planeNormal:" << planeNormal[0] << planeNormal[1] << planeNormal[2];

        vtkMath::Normalize(planeNormal);

        //qDebug() << "distalCutPlaneNormal:" << distalCutPlaneNormal[0] << distalCutPlaneNormal[1] << distalCutPlaneNormal[2];
        //qDebug() << "planeNormal:" << planeNormal[0] << planeNormal[1] << planeNormal[2];

        double dot = vtkMath::Dot(distalCutPlaneNormal, planeNormal);
        dot = clamp(dot, -1.0, 1.0);
        double Rad = acos(dot);
        double Deg = vtkMath::DegreesFromRadians(Rad);
        //qDebug() << "distal posterior plane angle: " << Deg;

        if(Deg >=83 && Deg <=97) {

            // ---------------- Internal/External ----------------
            double normalYZ[3] = {0.0, planeNormal[1], planeNormal[2]};
            vtkMath::Normalize(normalYZ);

            double zAxis[3] = {0.0, 0.0, 1.0};

            double dotVV = vtkMath::Dot(zAxis, planeNormal);
            dotVV = clamp(dotVV, -1.0, 1.0);
            double vvRad = acos(dotVV);
            double vvDeg = vtkMath::DegreesFromRadians(vvRad);

            if(vvDeg>90)
                vvDeg = vvDeg - 180;

            double vvSign = (normalYZ[1] >= 0 ? 1.0 : -1.0);
            intExt = vvDeg * vvSign;
        }

    }

    qDebug() << "medialPostDistance: " << medialPostDistance << "lateralPostDistance: " << lateralPostDistance;

    emit sendDistance("posterior", medialPostDistance, lateralPostDistance, intExt, 0.0);

    QStringList newRow = {"posterior", QString::number(hipCenterT[0]), QString::number(hipCenterT[1]), QString::number(hipCenterT[2]),
                          QString::number(f_kneecenterT[0]), QString::number(f_kneecenterT[1]), QString::number(f_kneecenterT[2]),
                          QString::number(f_medPostCondT[0]), QString::number(f_medPostCondT[1]), QString::number(f_medPostCondT[2]),
                          QString::number(f_latPostCondT[0]), QString::number(f_latPostCondT[1]), QString::number(f_latPostCondT[2]),
                          QString::number(posteriorPlaneT->GetOrigin()[0]) , QString::number(posteriorPlaneT->GetOrigin()[1]) , QString::number(posteriorPlaneT->GetOrigin()[2]) ,
                          QString::number(posteriorPlaneT->GetNormal()[0]) , QString::number(posteriorPlaneT->GetNormal()[1]) , QString::number(posteriorPlaneT->GetNormal()[2]) ,
                          QString::number(medialPostDistance), QString::number(lateralPostDistance), QString::number(0.0), QString::number(intExt)};
    writeToCSV(dirPath, newRow);

    if(checkPlaneAlignment(posteriorPlaneT->GetCenter(), posteriorPlaneT->GetNormal(),
                           posteriorFemurResectionPlaneSource->GetCenter(), posteriorFemurResectionPlaneSource->GetNormal())){
        planeMatchStatus = true;
    }

    emit planeStatus(planeMatchStatus);
}

void DynamicResection::generateResectionPlanes(const Eigen::Vector3d &distalFemurOrigin, const Eigen::Vector3d &distalFemurPoint1, const Eigen::Vector3d &distalFemurPoint2, const Eigen::Vector3d &proximalTibiaOrigin, const Eigen::Vector3d &proximalTibiaPoint1, const Eigen::Vector3d &proximalTibiaPoint2, const Eigen::Vector3d &posteriorFemurOrigin, const Eigen::Vector3d &posteriorFemurPoint1, const Eigen::Vector3d &posteriorFemurPoint2)
{
    qDebug() <<"generateResectionPlanes";
    SPDLOG_INFO("generateResectionPlanes");
    distalFemurResectionPlaneSource = createPlane(distalFemurOrigin, distalFemurPoint1, distalFemurPoint2);
    tibiaResectionPlaneSource = createPlane(proximalTibiaOrigin, proximalTibiaPoint1, proximalTibiaPoint2);
    posteriorFemurResectionPlaneSource = createPlane(posteriorFemurOrigin, posteriorFemurPoint1, posteriorFemurPoint2);
}

std::array<double, 3> DynamicResection::transformPoint(std::array<double, 3> input , const Eigen::Matrix4d& transformMatrix)
{
    SPDLOG_INFO("transformpoint");
    Eigen::Vector4d homogeneousPt(input[0], input[1], input[2], 1.0);  // Convert to homogeneous
    Eigen::Vector4d result = transformMatrix * homogeneousPt;

    std::array<double, 3> out;
    out[0] = result(0);
    out[1] = result(1);
    out[2] = result(2);

    return out;
}

void DynamicResection::readRegValues( QVector<WorldLandmarkPoint> fem,  QVector<WorldLandmarkPoint> tib)
{
    SPDLOG_INFO("readRegValues");
    qDebug()<<" reg vals ";
    for (const WorldLandmarkPoint &point : fem)
    {
        qDebug() << "Name:" << point.landmarkName;
        SPDLOG_INFO("Name: {}", point.landmarkName.toUtf8().constData());


        if (QString::compare(point.landmarkName.trimmed(), "hip centre", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched hip");
            qDebug()<<" matched hip ";
            hipCenter[0] = point.coordinates[0];
            hipCenter[1] = point.coordinates[1];
            hipCenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Knee Centre", Qt::CaseInsensitive) == 0)
        {
             SPDLOG_INFO("matched Femoral Knee Centre");
            qDebug()<<" matched Femoral Knee Centre ";
            f_kneecenter[0] = point.coordinates[0];
            f_kneecenter[1] = point.coordinates[1];
            f_kneecenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Epicondyle", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched Femoral Med Epicondyle");
            qDebug()<<" matched Femoral Med Epicondyle ";
            f_medEpicondyle[0] = point.coordinates[0];
            f_medEpicondyle[1] = point.coordinates[1];
            f_medEpicondyle[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Epicondyle", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched Femoral Lat Epicondyle");
            qDebug()<<" matched Femoral Lat Epicondyle ";
            f_latEpicondyle[0] = point.coordinates[0];
            f_latEpicondyle[1] = point.coordinates[1];
            f_latEpicondyle[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Distal Condyle", Qt::CaseInsensitive) == 0)
        {
             SPDLOG_INFO(" matched f_medDistCond ");
            qDebug()<<" matched f_medDistCond ";
            f_medDistCond[0] = point.coordinates[0];
            f_medDistCond[1] = point.coordinates[1];
            f_medDistCond[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Distal Condyle", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO(" matched f_latDistCond ");
            qDebug()<<" matched f_latDistCond ";
            f_latDistCond[0] = point.coordinates[0];
            f_latDistCond[1] = point.coordinates[1];
            f_latDistCond[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Posterior Condyle", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO(" matched  f_medPostCond ");
            qDebug()<<" matched  f_medPostCond ";
            f_medPostCond[0] = point.coordinates[0];
            f_medPostCond[1] = point.coordinates[1];
            f_medPostCond[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Posterior Condyle", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO(" matched  f_latPostCond ");
            qDebug()<<" matched  f_latPostCond ";
            f_latPostCond[0] = point.coordinates[0];
            f_latPostCond[1] = point.coordinates[1];
            f_latPostCond[2] = point.coordinates[2];
        }
    }
    for (const WorldLandmarkPoint &point : tib)
    {
        if (QString::compare(point.landmarkName.trimmed(), "Tibial Knee Centre", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched t_kneecenter");
            qDebug()<<" matched t_kneecenter ";
            t_kneecenter[0] = point.coordinates[0];
            t_kneecenter[1] = point.coordinates[1];
            t_kneecenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Malleolus", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched t_medmall");
            qDebug()<<" matched t_medmall ";
            t_medMall[0] = point.coordinates[0];
            t_medMall[1] = point.coordinates[1];
            t_medMall[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Malleolus", Qt::CaseInsensitive) == 0)
        {
            qDebug()<<" matched t_latMall ";
             SPDLOG_INFO("matched t_latMall ");
            t_latMall[0] = point.coordinates[0];
            t_latMall[1] = point.coordinates[1];
            t_latMall[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Plateau", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched t_medPlat");
            qDebug()<<" matched t_medPlat ";
            t_medPlat[0] = point.coordinates[0];
            t_medPlat[1] = point.coordinates[1];
            t_medPlat[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Plateau", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched t_latPlat ");
            qDebug()<<" matched t_latPlat ";
            t_latPlat[0] = point.coordinates[0];
            t_latPlat[1] = point.coordinates[1];
            t_latPlat[2] = point.coordinates[2];
        }

    }
    t_anklecenter = {(t_latMall[0] + t_medMall[0]) / 2.0, (t_latMall[1] + t_medMall[1]) / 2.0,
                     (t_latMall[2] + t_medMall[2]) / 2.0};

    hipCenterT = transformPoint(hipCenter, ptRegmatrixF);
    f_kneecenterT = transformPoint(f_kneecenter, ptRegmatrixF);
    f_medEpicondT = transformPoint(f_medEpicondyle, ptRegmatrixF);
    f_latEpicondT = transformPoint(f_latEpicondyle, ptRegmatrixF);
    f_medDistCondT = transformPoint(f_medDistCond, ptRegmatrixF);
    f_latDistCondT = transformPoint(f_latDistCond, ptRegmatrixF);
    f_medPostCondT = transformPoint(f_medPostCond, ptRegmatrixF);
    f_latPostCondT = transformPoint(f_latPostCond, ptRegmatrixF);

    t_kneecenterT = transformPoint(t_kneecenter, ptRegmatrixT);
    t_anklecenterT = transformPoint(t_anklecenter, ptRegmatrixT);
    t_medPlatT = transformPoint(t_medPlat, ptRegmatrixT);
    t_latPlatT = transformPoint(t_latPlat, ptRegmatrixT);

    //        auto hipA = PlotLandmarksWithSpheres(hipCenterT);
    //    auto fkneeA = PlotLandmarksWithSpheres(f_kneecenterT);
    //    auto fmeddis = PlotLandmarksWithSpheres(f_medDistCondT);
    //    auto flatdis = PlotLandmarksWithSpheres(f_latDistCondT);
    //    auto fmedpost = PlotLandmarksWithSpheres(f_medPostCondT);
    //    auto flatpost = PlotLandmarksWithSpheres(f_latPostCondT);

    //    auto tkneeC = PlotLandmarksWithSpheres(t_kneecenterT);
    //    auto tangleC = PlotLandmarksWithSpheres(t_anklecenterT);
    //    auto tmedplat = PlotLandmarksWithSpheres(t_medPlatT);
    //    auto tlatplat = PlotLandmarksWithSpheres(t_latPlatT);

    //        testAssembly->AddPart(hipA);
    //        testAssembly->AddPart(fkneeA);
    //        testAssembly->AddPart(fmeddis);
    //        testAssembly->AddPart(flatdis);
    //        testAssembly->AddPart(fmedpost);
    //        testAssembly->AddPart(flatpost);

    //        testAssembly->AddPart(tkneeC);
    //        testAssembly->AddPart(tangleC);
    //        testAssembly->AddPart(tmedplat);
    //        testAssembly->AddPart(tlatplat);

//    auto hiplineSource = vtkSmartPointer<vtkLineSource>::New();
//    hiplineSource->SetPoint1(hipCenterT.data());
//    hiplineSource->SetPoint2(f_kneecenterT.data());
//    hiplineSource->Update();

//    auto hipLineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
//    hipLineMapper->SetInputData(hiplineSource->GetOutput());

//    auto hipLineActor = vtkSmartPointer<vtkActor>::New();
//    hipLineActor->SetMapper(hipLineMapper);
//    hipLineActor->GetProperty()->SetLineWidth(2);
//    hipLineActor->GetProperty()->SetColor(1,0,0);

//    testAssembly->AddPart(hipLineActor);

    // Compute direction vector for femur
    std::array<double, 3> dir;
    for (int i = 0; i < 3; ++i)
        dir[i] = f_kneecenterT[i] - hipCenterT[i];

    // Compute length of direction vector
    double mag = std::sqrt(dir[0]*dir[0] + dir[1]*dir[1] + dir[2]*dir[2]);

    // Normalize and scale to 100
    for (int i = 0; i < 3; ++i)
        dir[i] = (dir[i] / mag) * 250.0;

    // Compute new end point starting from medial and lateral distal point
    for (int i = 0; i < 3; ++i) {
        medialDistalEndPoint[i] = f_medDistCondT[i] + dir[i];
        lateralDistalEndPoint[i] = f_latDistCondT[i] + dir[i];
        medialDistalExtensionPoint[i] = f_medDistCondT[i] - dir[i];
        lateralDistalExtensionPoint[i] = f_latDistCondT[i] - dir[i];
    }

//     Create new line
//        auto medDisLine = vtkSmartPointer<vtkLineSource>::New();
//        medDisLine->SetPoint1(f_medDistCondT.data());
//        medDisLine->SetPoint2(medialDistalEndPoint.data());
//        medDisLine->Update();

//        auto medDisLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
//        medDisLineMap->SetInputData(medDisLine->GetOutput());
//        auto medDisLineActor = vtkSmartPointer<vtkActor>::New();
//        medDisLineActor->SetMapper(medDisLineMap);
//        medDisLineActor->GetProperty()->SetLineWidth(2);
//        medDisLineActor->GetProperty()->SetColor(1,0,0);

//        testAssembly->AddPart(medDisLineActor);

    //extending medial distal line
    //    auto medDisLineExt = vtkSmartPointer<vtkLineSource>::New();
    //    medDisLineExt->SetPoint1(f_medDistCondT.data());
    //    medDisLineExt->SetPoint2(medialDistalExtensionPoint.data());
    //    medDisLineExt->Update();

    //    auto medDisLineExtMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    medDisLineExtMap->SetInputData(medDisLineExt->GetOutput());
    //    auto medDisLineExtActor = vtkSmartPointer<vtkActor>::New();
    //    medDisLineExtActor->SetMapper(medDisLineExtMap);

    //    testAssembly->AddPart(medDisLineExtActor);

    // Create new line
    //    auto latDisLine = vtkSmartPointer<vtkLineSource>::New();
    //    latDisLine->SetPoint1(f_latDistCondT.data());
    //    latDisLine->SetPoint2(lateralDistalEndPoint.data());
    //    latDisLine->Update();

    //    auto latDisLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    latDisLineMap->SetInputData(latDisLine->GetOutput());
    //    auto latDisLineActor = vtkSmartPointer<vtkActor>::New();
    //    latDisLineActor->SetMapper(latDisLineMap);
    //    latDisLineActor->GetProperty()->SetLineWidth(2);
    //    latDisLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(latDisLineActor);

    //extensing lateral line
    //    auto latDisLineExt = vtkSmartPointer<vtkLineSource>::New();
    //    latDisLineExt->SetPoint1(f_latDistCondT.data());
    //    latDisLineExt->SetPoint2(lateralDistalExtensionPoint.data());
    //    latDisLineExt->Update();

    //    auto latDisLineExtMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    latDisLineExtMap->SetInputData(latDisLineExt->GetOutput());
    //    auto latDisLineExtActor = vtkSmartPointer<vtkActor>::New();
    //    latDisLineExtActor->SetMapper(latDisLineExtMap);

    //    testAssembly->AddPart(latDisLineExtActor);

    //compute lines parellel to whiteside line for posterior
    double zAxis[3] = {0.0, 0.0, 0.1};
    double origin[3] = {0.0, 0.0, 0.0};
    std::array<double, 3> perp;
    for (int i = 0; i < 3; ++i)
        perp[i] = zAxis[i] - origin[i];
        //perp[i] = whitesideStart[i] - whitesideEnd[i];

    double magPerp = std::sqrt(perp[0]*perp[0] + perp[1]*perp[1] + perp[2]*perp[2]);
    for (int i = 0; i < 3; ++i)
        perp[i] = (perp[i] / magPerp) * 250.0;

    for (int i = 0; i < 3; ++i) {
        medialPostEndPoint[i] = f_medPostCondT[i] + perp[i];
        lateralPostEndPoint[i] = f_latPostCondT[i] + perp[i];
        medialPostExtensionPoint[i] = f_medPostCondT[i] - perp[i];
        lateralPostExtensionPoint[i] = f_latPostCondT[i] - perp[i];
    }

    //create medial line
    //    auto medPostLine = vtkSmartPointer<vtkLineSource>::New();
    //    medPostLine->SetPoint1(f_medPostCondT.data());
    //    medPostLine->SetPoint2(medialPostEndPoint.data());
    //    medPostLine->Update();

    //    auto medPostLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    medPostLineMap->SetInputData(medPostLine->GetOutput());
    //    auto medPostLineActor = vtkSmartPointer<vtkActor>::New();
    //    medPostLineActor->SetMapper(medPostLineMap);
    //    medPostLineActor->GetProperty()->SetLineWidth(2);
    //    medPostLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(medPostLineActor);

    //extending medial line
    //    auto medPostExtLine = vtkSmartPointer<vtkLineSource>::New();
    //    medPostExtLine->SetPoint1(f_medPostCondT.data());
    //    medPostExtLine->SetPoint2(medialPostExtensionPoint.data());
    //    medPostExtLine->Update();

    //    auto medPostExtLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    medPostExtLineMap->SetInputData(medPostExtLine->GetOutput());
    //    auto medPostExtLineActor = vtkSmartPointer<vtkActor>::New();
    //    medPostExtLineActor->SetMapper(medPostExtLineMap);
    //    medPostExtLineActor->GetProperty()->SetLineWidth(2);
    //    medPostExtLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(medPostExtLineActor);

    // Create lateral line
    //    auto latPostLine = vtkSmartPointer<vtkLineSource>::New();
    //    latPostLine->SetPoint1(f_latPostCondT.data());
    //    latPostLine->SetPoint2(lateralPostEndPoint.data());
    //    latPostLine->Update();

    //    auto latPostLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    latPostLineMap->SetInputData(latPostLine->GetOutput());
    //    auto latPostLineActor = vtkSmartPointer<vtkActor>::New();
    //    latPostLineActor->SetMapper(latPostLineMap);
    //    latPostLineActor->GetProperty()->SetLineWidth(2);
    //    latPostLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(latPostLineActor);

    //extensing lateral line
    //    auto latPostExtLine = vtkSmartPointer<vtkLineSource>::New();
    //    latPostExtLine->SetPoint1(f_latPostCondT.data());
    //    latPostExtLine->SetPoint2(lateralPostExtensionPoint.data());
    //    latPostExtLine->Update();

    //    auto latPostExtLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    latPostExtLineMap->SetInputData(latPostExtLine->GetOutput());
    //    auto latPostExtLineActor = vtkSmartPointer<vtkActor>::New();
    //    latPostExtLineActor->SetMapper(latPostExtLineMap);
    //    latPostExtLineActor->GetProperty()->SetLineWidth(2);
    //    latPostExtLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(latPostExtLineActor);

    //draw line parellel to tibia
    //    auto tiblineSource = vtkSmartPointer<vtkLineSource>::New();
    //    tiblineSource->SetPoint1(t_anklecenterT.data());
    //    tiblineSource->SetPoint2(t_kneecenterT.data());
    //    tiblineSource->Update();

    //    auto tibLineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    tibLineMapper->SetInputData(tiblineSource->GetOutput());

    //    auto tibLineActor = vtkSmartPointer<vtkActor>::New();
    //    tibLineActor->SetMapper(tibLineMapper);
    //    tibLineActor->GetProperty()->SetLineWidth(2);
    //    tibLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(tibLineActor);

    //compute direction vector for tibia
    std::array<double, 3> dirTib;
    for (int i = 0; i < 3; ++i)
        dirTib[i] = t_kneecenterT[i] - t_anklecenterT[i];

    // Compute length of direction vector
    double magTib = std::sqrt(dirTib[0]*dirTib[0] + dirTib[1]*dirTib[1] + dirTib[2]*dirTib[2]);

    // Normalize and scale to 100
    for (int i = 0; i < 3; ++i)
        dirTib[i] = (dirTib[i] / magTib) * 250.0;

    // Compute new end point starting from medial and lateral plateu point
    for (int i = 0; i < 3; ++i) {
        medialPlatEndPoint[i] = t_medPlatT[i] + dirTib[i];
        lateralPlatEndPoint[i] = t_latPlatT[i] + dirTib[i];
        medialPlatExtensionPoint[i] = t_medPlatT[i] - dirTib[i];
        lateralPlatExtensionPoint[i] = t_latPlatT[i] - dirTib[i];
    }

    // Create medial line
    //    auto medPlatLine = vtkSmartPointer<vtkLineSource>::New();
    //    medPlatLine->SetPoint1(t_medPlatT.data());
    //    medPlatLine->SetPoint2(medialPlatEndPoint.data());
    //    medPlatLine->Update();

    //    auto medPlatLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    medPlatLineMap->SetInputData(medPlatLine->GetOutput());
    //    auto medPlatLineActor = vtkSmartPointer<vtkActor>::New();
    //    medPlatLineActor->SetMapper(medPlatLineMap);
    //    medPlatLineActor->GetProperty()->SetLineWidth(2);
    //    medPlatLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(medPlatLineActor);

    // extensing medial line
    //    auto medPlatExtLine = vtkSmartPointer<vtkLineSource>::New();
    //    medPlatExtLine->SetPoint1(t_medPlatT.data());
    //    medPlatExtLine->SetPoint2(medialPlatExtensionPoint.data());
    //    medPlatExtLine->Update();

    //    auto medPlatExtLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    medPlatExtLineMap->SetInputData(medPlatExtLine->GetOutput());
    //    auto medPlatExtLineActor = vtkSmartPointer<vtkActor>::New();
    //    medPlatExtLineActor->SetMapper(medPlatExtLineMap);
    //    medPlatExtLineActor->GetProperty()->SetLineWidth(2);
    //    medPlatExtLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(medPlatExtLineActor);

    // Create lateral line
    //    auto latPlatLine = vtkSmartPointer<vtkLineSource>::New();
    //    latPlatLine->SetPoint1(t_latPlatT.data());
    //    latPlatLine->SetPoint2(lateralPlatEndPoint.data());
    //    latPlatLine->Update();

    //    auto latPlatLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    latPlatLineMap->SetInputData(latPlatLine->GetOutput());
    //    auto latPlatLineActor = vtkSmartPointer<vtkActor>::New();
    //    latPlatLineActor->SetMapper(latPlatLineMap);
    //    latPlatLineActor->GetProperty()->SetLineWidth(2);
    //    latPlatLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(latPlatLineActor);

    // extending lateral line
    //    auto latPlatExtLine = vtkSmartPointer<vtkLineSource>::New();
    //    latPlatExtLine->SetPoint1(t_latPlatT.data());
    //    latPlatExtLine->SetPoint2(lateralPlatExtensionPoint.data());
    //    latPlatExtLine->Update();

    //    auto latPlatExtLineMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    //    latPlatExtLineMap->SetInputData(latPlatExtLine->GetOutput());
    //    auto latPlatExtLineActor = vtkSmartPointer<vtkActor>::New();
    //    latPlatExtLineActor->SetMapper(latPlatExtLineMap);
    //    latPlatExtLineActor->GetProperty()->SetLineWidth(2);
    //    latPlatExtLineActor->GetProperty()->SetColor(1,0,0);

    //    testAssembly->AddPart(latPlatExtLineActor);

    emit signalGotvalues(hipCenterT, f_kneecenterT,f_medEpicondT,f_latEpicondT ,f_medDistCondT ,f_latDistCondT,f_medPostCondT ,f_latPostCondT , t_kneecenterT ,
                         t_anklecenterT ,t_medPlatT ,t_latPlatT );

    //for loading the axeses according to new registered points everytime
    //femurAxeses = nullptr;
    //femurAxeses1 = nullptr;
    //tibiaAxeses = nullptr;
    //tibiaAxeses1 = nullptr;
    //femurAxeses = vtkSmartPointer<vtkAssembly>::New();
    //femurAxeses1 = vtkSmartPointer<vtkAssembly>::New();
    //tibiaAxeses = vtkSmartPointer<vtkAssembly>::New();
    //tibiaAxeses1 = vtkSmartPointer<vtkAssembly>::New();

    //santhoshi
    femurAxeses->GetParts()->RemoveAllItems();
    femurAxeses1->GetParts()->RemoveAllItems();
    tibiaAxeses->GetParts()->RemoveAllItems();
    tibiaAxeses1->GetParts()->RemoveAllItems();
    //santhoshi

    //drawing axeses
    auto mechAxisFemur = vtkSmartPointer<vtkLineSource>::New();
    mechAxisFemur->SetPoint1(hipCenterT.data());
    mechAxisFemur->SetPoint2(f_kneecenterT.data());
    mechAxisFemur->Update();

    auto mechAxisFemurMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    mechAxisFemurMap->SetInputData(mechAxisFemur->GetOutput());
    auto mechAxisFemurActor = vtkSmartPointer<vtkActor>::New();
    mechAxisFemurActor->SetMapper(mechAxisFemurMap);
    mechAxisFemurActor->GetProperty()->SetLineWidth(4);
    mechAxisFemurActor->GetProperty()->SetColor(1,1,1);

    femurAxeses->AddPart(mechAxisFemurActor);

    auto distalAxisLine = vtkSmartPointer<vtkLineSource>::New();
    distalAxisLine->SetPoint1(f_medDistCondT.data());
    distalAxisLine->SetPoint2(f_latDistCondT.data());
    distalAxisLine->Update();

    auto distalAxisMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    distalAxisMap->SetInputData(distalAxisLine->GetOutput());
    auto distalAxisActor = vtkSmartPointer<vtkActor>::New();
    distalAxisActor->SetMapper(distalAxisMap);
    distalAxisActor->GetProperty()->SetLineWidth(4);
    distalAxisActor->GetProperty()->SetColor(1,1,1);

    femurAxeses->AddPart(distalAxisActor);

    auto epicondAxisLine = vtkSmartPointer<vtkLineSource>::New();
    epicondAxisLine->SetPoint1(f_medEpicondT.data());
    epicondAxisLine->SetPoint2(f_latEpicondT.data());
    epicondAxisLine->Update();

    auto epicondAxisMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    epicondAxisMap->SetInputData(epicondAxisLine->GetOutput());
    auto epicondAxisActor = vtkSmartPointer<vtkActor>::New();
    epicondAxisActor->SetMapper(epicondAxisMap);
    epicondAxisActor->GetProperty()->SetLineWidth(4);
    epicondAxisActor->GetProperty()->SetColor(1,1,1);

    femurAxeses->AddPart(epicondAxisActor);

    auto mechAxisFemurMap1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    mechAxisFemurMap1->SetInputData(mechAxisFemur->GetOutput());
    auto mechAxisFemurActor1 = vtkSmartPointer<vtkActor>::New();
    mechAxisFemurActor1->SetMapper(mechAxisFemurMap1);
    mechAxisFemurActor1->GetProperty()->SetLineWidth(4);
    mechAxisFemurActor1->GetProperty()->SetColor(1,1,1);

    femurAxeses1->AddPart(mechAxisFemurActor1);

    auto distalAxisMap1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    distalAxisMap1->SetInputData(distalAxisLine->GetOutput());
    auto distalAxisActor1 = vtkSmartPointer<vtkActor>::New();
    distalAxisActor1->SetMapper(distalAxisMap1);
    distalAxisActor1->GetProperty()->SetLineWidth(4);
    distalAxisActor1->GetProperty()->SetColor(1,1,1);

    femurAxeses1->AddPart(distalAxisActor1);

    auto epicondAxisMap1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    epicondAxisMap1->SetInputData(epicondAxisLine->GetOutput());
    auto epicondAxisActor1 = vtkSmartPointer<vtkActor>::New();
    epicondAxisActor1->SetMapper(epicondAxisMap1);
    epicondAxisActor1->GetProperty()->SetLineWidth(4);
    epicondAxisActor1->GetProperty()->SetColor(1,1,1);

    femurAxeses1->AddPart(epicondAxisActor1);

    auto mechAxisTibia = vtkSmartPointer<vtkLineSource>::New();
    mechAxisTibia->SetPoint1(t_anklecenterT.data());
    mechAxisTibia->SetPoint2(t_kneecenterT.data());
    mechAxisTibia->Update();

    auto mechAxisTibiaMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    mechAxisTibiaMap->SetInputData(mechAxisTibia->GetOutput());
    auto mechAxisTibiaActor = vtkSmartPointer<vtkActor>::New();
    mechAxisTibiaActor->SetMapper(mechAxisTibiaMap);
    mechAxisTibiaActor->GetProperty()->SetLineWidth(4);
    mechAxisTibiaActor->GetProperty()->SetColor(1,1,1);

    tibiaAxeses->AddPart(mechAxisTibiaActor);

    auto platAxisTibia = vtkSmartPointer<vtkLineSource>::New();
    platAxisTibia->SetPoint1(t_medPlatT.data());
    platAxisTibia->SetPoint2(t_latPlatT.data());
    platAxisTibia->Update();

    auto platAxisTibiaMap = vtkSmartPointer<vtkPolyDataMapper>::New();
    platAxisTibiaMap->SetInputData(platAxisTibia->GetOutput());
    auto platAxisTibiaActor = vtkSmartPointer<vtkActor>::New();
    platAxisTibiaActor->SetMapper(platAxisTibiaMap);
    platAxisTibiaActor->GetProperty()->SetLineWidth(4);
    platAxisTibiaActor->GetProperty()->SetColor(1,1,1);

    tibiaAxeses->AddPart(platAxisTibiaActor);

    auto mechAxisTibiaMap1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    mechAxisTibiaMap1->SetInputData(mechAxisTibia->GetOutput());
    auto mechAxisTibiaActor1 = vtkSmartPointer<vtkActor>::New();
    mechAxisTibiaActor1->SetMapper(mechAxisTibiaMap1);
    mechAxisTibiaActor1->GetProperty()->SetLineWidth(4);
    mechAxisTibiaActor1->GetProperty()->SetColor(1,1,1);

    tibiaAxeses1->AddPart(mechAxisTibiaActor1);

    auto platAxisTibiaMap1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    platAxisTibiaMap1->SetInputData(platAxisTibia->GetOutput());
    auto platAxisTibiaActor1 = vtkSmartPointer<vtkActor>::New();
    platAxisTibiaActor1->SetMapper(platAxisTibiaMap1);
    platAxisTibiaActor1->GetProperty()->SetLineWidth(4);
    platAxisTibiaActor1->GetProperty()->SetColor(1,1,1);

    tibiaAxeses1->AddPart(platAxisTibiaActor1);
}




void DynamicResection::readctValues( QVector<ImageLandmarkPoint> fem,  QVector<ImageLandmarkPoint> tib)
{
    SPDLOG_INFO("readctValues");
    qDebug()<<" ct vals ";
    for (const ImageLandmarkPoint &point : fem)
    {
        qDebug() << "Name:" << point.landmarkName;
        SPDLOG_INFO("Name: {}", point.landmarkName.toUtf8().constData());

        if (QString::compare(point.landmarkName.trimmed(), "hip centre", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched hip");
            qDebug()<<" matched hip ";
            hipCenter[0] = point.coordinates[0];
            hipCenter[1] = point.coordinates[1];
            hipCenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Knee Centre", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched Femoral Knee Centre");
            qDebug()<<" matched Femoral Knee Centre ";
            f_kneecenter[0] = point.coordinates[0];
            f_kneecenter[1] = point.coordinates[1];
            f_kneecenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Distal Condyle", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched f_medDistCond");
            qDebug()<<" matched f_medDistCond ";
            f_medDistCond[0] = point.coordinates[0];
            f_medDistCond[1] = point.coordinates[1];
            f_medDistCond[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Distal Condyle", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched f_latDistCond");
            qDebug()<<" matched f_latDistCond ";
            f_latDistCond[0] = point.coordinates[0];
            f_latDistCond[1] = point.coordinates[1];
            f_latDistCond[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Posterior Condyle", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched f_medPostCond");
            qDebug()<<" matched  f_medPostCond ";
            f_medPostCond[0] = point.coordinates[0];
            f_medPostCond[1] = point.coordinates[1];
            f_medPostCond[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Posterior Condyle", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched f_latPostCond");
            qDebug()<<" matched f_latPostCond ";
            f_latPostCond[0] = point.coordinates[0];
            f_latPostCond[1] = point.coordinates[1];
            f_latPostCond[2] = point.coordinates[2];
        }
    }
    for (const ImageLandmarkPoint &point : tib)
    {
        if (QString::compare(point.landmarkName.trimmed(), "Tibial Knee Centre", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched t_kneecenter");
            qDebug()<<" matched t_kneecenter ";
            t_kneecenter[0] = point.coordinates[0];
            t_kneecenter[1] = point.coordinates[1];
            t_kneecenter[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Malleolus", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched medmall ");
            qDebug()<<" matched medmall ";
            t_medMall[0] = point.coordinates[0];
            t_medMall[1] = point.coordinates[1];
            t_medMall[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Malleolus", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched t_latMall ");
            qDebug()<<" matched t_latMall ";
            t_latMall[0] = point.coordinates[0];
            t_latMall[1] = point.coordinates[1];
            t_latMall[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Plateau", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched t_medPlat ");
            qDebug()<<" matched t_medPlat ";
            t_medPlat[0] = point.coordinates[0];
            t_medPlat[1] = point.coordinates[1];
            t_medPlat[2] = point.coordinates[2];
        }
        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Plateau", Qt::CaseInsensitive) == 0)
        {
            SPDLOG_INFO("matched t_latPlat ");
            qDebug()<<" matched t_latPlat ";
            t_latPlat[0] = point.coordinates[0];
            t_latPlat[1] = point.coordinates[1];
            t_latPlat[2] = point.coordinates[2];
        }

    }
    t_anklecenter = {(t_latMall[0] + t_medMall[0]) / 2.0, (t_latMall[1] + t_medMall[1]) / 2.0,
                     (t_latMall[2] + t_medMall[2]) / 2.0};

    //    auto hipA = PlotLandmarksWithSpheres(hipCenter);
    //    auto fkneeA = PlotLandmarksWithSpheres(f_kneecenter);
    //    auto fmeddis = PlotLandmarksWithSpheres(f_medDistCond);
    //    auto flatdis = PlotLandmarksWithSpheres(f_latDistCond);


    //    testAssembly->AddPart(hipA);
    //    testAssembly->AddPart(fkneeA);
    //    testAssembly->AddPart(fmeddis);
    //    testAssembly->AddPart(flatdis);
}

void DynamicResection::setEnableRMSECalculation(bool enable)
{
    SPDLOG_INFO("setEnableRMSECalculation");
    m_enableRMSECalculation = enable;
    qDebug() << "RMSE flag now in rmse calculation=" << m_enableRMSECalculation;
    SPDLOG_INFO("RMSE flag now in rmse calculation = {}", m_enableRMSECalculation);

}

void DynamicResection::startRMSELoop(QString anatomy, int intervalMs, QString cut)
{

    SPDLOG_INFO("startRMSELoop");
    if (!m_rmseTimer) {
        m_rmseTimer = new QTimer(this);
    } else {
        // Disconnect previous connection
        m_rmseTimer->disconnect();
    }

    // Always connect with latest anatomy value
    connect(m_rmseTimer, &QTimer::timeout, this, [=]() {
        calculateRMSE(anatomy, cut);
    });

    if (!m_rmseTimer->isActive()) {
        m_rmseTimer->start(intervalMs);
        qDebug() << "RMSE resection loop started with anatomy:" << anatomy;
        SPDLOG_INFO("RMSE resection loop started with anatomy: {}", anatomy.toUtf8().constData());

    }
}

void DynamicResection::stopRMSELoop()
{
    SPDLOG_INFO("stopRMSELoop");
    if (m_rmseTimer && m_rmseTimer->isActive()) {
        m_rmseTimer->stop();
        qDebug() << "RMSE loop stopped";
    }
}


void DynamicResection::receiveTibiaToolPosition_checkpoint(Eigen::Vector4d point)
{
    SPDLOG_INFO("receiveTibiaToolPosition_checkpoint");
//    if (!m_enableRMSECalculation) {
//        return;
//    }
    emit Sendtoolpostocheckpoint_tibia(point);

}

void DynamicResection::receiveFemurToolPosition_checkpoint(Eigen::Vector4d point)
{
    SPDLOG_INFO("receiveFemurToolPosition_checkpoint");
//    if (!m_enableRMSECalculation) {
//        return;
//    }
    emit Sendtoolpostocheckpoint(point);


}



void DynamicResection::receiveTibiaToolPosition(QVector3D position)
{
//    if (!m_enableRMSECalculation) {
//        return;
//    }
    SPDLOG_INFO("receiveTibiaToolPosition");
    m_toolTibiaCoord = position;

}

void DynamicResection::receiveFemurToolPosition(QVector3D position)
{
//    if (!m_enableRMSECalculation) {
//        return;
//    }
  SPDLOG_INFO("receiveFemurToolPosition");
    m_toolFemurCoord = position;

}

void DynamicResection::calculateRMSE(QString anatomy, QString cut)
{
    SPDLOG_INFO("calculateRMSE");
    QVector3D toolCoord;
    vtkSmartPointer<vtkPlane> plane = vtkSmartPointer<vtkPlane>::New();

    if (anatomy == "Femur") {

        if (femurMarker_status_imageless_res || ToolMarker_status_imageless_res) {
            return;
        }

        if (cut == "Distal") {
            plane->SetNormal(distalPlaneT->GetNormal());
            plane->SetOrigin(distalPlaneT->GetOrigin());
        }
        else if (cut == "Posterior") {
            plane->SetNormal(posteriorPlaneT->GetNormal());
            plane->SetOrigin(posteriorPlaneT->GetOrigin());
        }

        toolCoord = m_toolFemurCoord;

    } else if (anatomy == "Tibia") {

        if (TibiaMarker_status_imageless_res || ToolMarker_status_imageless_res) {
            return;
        }

        plane->SetNormal(tibiaPlaneT->GetNormal());
        plane->SetOrigin(tibiaPlaneT->GetOrigin());

        toolCoord = m_toolTibiaCoord;

    } else {
        qWarning() << "Unknown anatomy type for RMSE calculation";
        SPDLOG_WARN("Unknown anatomy type for RMSE calculation");
        return;
    }

    // compute perpendicular distance: | (P - O) · N |
    double origin[3], normal[3];
    plane->GetOrigin(origin);
    plane->GetNormal(normal);

    QVector3D O(origin[0], origin[1], origin[2]);
    QVector3D N(normal[0], normal[1], normal[2]);
    N.normalize();

    double distance = std::abs(QVector3D::dotProduct(toolCoord - O, N));

    emit rmseCalculated(distance);
}


//void DynamicResection::calculateRMSE(QString anatomy, QString cut)
//{
//     SPDLOG_INFO("calculateRMSE");
//    vtkSmartPointer<vtkPolyData> polyData;
//    QVector3D toolCoord;

//    if (anatomy == "Femur") {

//        if(femurMarker_status_imageless_res == true || ToolMarker_status_imageless_res == true){
//            return;
//        }
//        if (cut =="Distal")
//           polyData = /*m_polyDataFemur*/distalPlaneT->GetOutput();
//        else if (cut == "Posterior")
//              polyData = /*m_polyDataFemur*/posteriorPlaneT->GetOutput();


//        toolCoord = m_toolFemurCoord;
//    } else if (anatomy == "Tibia") {

//        if(TibiaMarker_status_imageless_res == true || ToolMarker_status_imageless_res == true){
//            return;
//        }

//        polyData = /*m_polyDataTibia*/tibiaPlaneT->GetOutput();
//        toolCoord = m_toolTibiaCoord;
//    } else {
//        qWarning() << "Unknown anatomy type for RMSE calculation";
//        SPDLOG_WARN("Unknown anatomy type for RMSE calculation");
//        return;
//    }

//    if (!polyData || polyData->GetNumberOfPoints() == 0) {
//        //qWarning() << "Invalid or empty polyData for" << anatomy;
//        return;
//    }

//    double minSquaredDistance = std::numeric_limits<double>::max();
//    double sumSquaredError = 0.0;
//    vtkIdType numPoints = polyData->GetNumberOfPoints();
//    QVector3D closestPoint;

//    for (vtkIdType i = 0; i < numPoints; ++i) {
//        double pt[3];
//        polyData->GetPoint(i, pt);
//        QVector3D point(pt[0], pt[1], pt[2]);

//        double distanceSquared = (point - toolCoord).lengthSquared();
//        sumSquaredError += distanceSquared;

//        if (distanceSquared < minSquaredDistance) {
//            minSquaredDistance = distanceSquared;
//            closestPoint = point;
//        }
//    }

//    double rmse = std::sqrt(sumSquaredError / static_cast<double>(numPoints));
//    double minDistance = std::sqrt(minSquaredDistance);

//    emit rmseCalculated(minDistance);
//}


void DynamicResection::check_femurmarker_visiblity_imageless(bool status){
   // SPDLOG_INFO("check_femurmarker_visiblity_imageless RegImplementation");
    femurMarker_status_imageless_res = status;
}
void DynamicResection::check_Tibiamarker_visiblity_imageless(bool status){
    //SPDLOG_INFO("check_tibiamarker_visiblity_imageless RegImplementation");
    TibiaMarker_status_imageless_res = status;
}
void DynamicResection::check_Toolmarker_visiblity_imageless(bool status){
   // SPDLOG_INFO("check_toolmarker_visiblity_imageless RegImplementation");
    ToolMarker_status_imageless_res = status;
}

void DynamicResection::slotDistalCutPlaneData(double* normal)
{
    qDebug() << "slotDistalCutPlaneData";
    isDistalCutDone = true;
    distalCutPlaneNormal[0] = normal[0];
    distalCutPlaneNormal[1] = normal[1];
    distalCutPlaneNormal[2] = normal[2];
    vtkMath::Normalize(distalCutPlaneNormal);
}
