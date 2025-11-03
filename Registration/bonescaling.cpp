#include "bonescaling.h"

BoneScaling::BoneScaling(QObject *parent) : QObject(parent)
{

}

void BoneScaling::writeWorldCoordinatesToStruct(double pt[3], int m_thumbnailID, QString landmarkName, QString m_anatomy)
{

    qDebug() << "Storing camera coordinates" << pt[0] << pt[1] << pt[2]
             << "for thumbnail ID:" << m_thumbnailID;

    if (m_anatomy == "Femur")
    {


        if (!m_femurImagelessCaptured.contains(m_thumbnailID)) {
            m_femurImagelessCaptured.push_back(m_thumbnailID);
        }


        std::sort(worldlandmarkPointsFemur_imgless_init.begin(), worldlandmarkPointsFemur_imgless_init.end(),
                  [](const WorldLandmarkPoint &a, const WorldLandmarkPoint &b) {
            return a.thumbnailID < b.thumbnailID;
        });

        // Check if the thumbnail ID already exists in the vector
        for (WorldLandmarkPoint &landmark : worldlandmarkPointsFemur_imgless_init) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pt[0];
                landmark.coordinates[1] = pt[1];
                landmark.coordinates[2] = pt[2];
                return;
            }
        }

        for (WorldLandmarkPoint &landmark : worldlandmarkPointsFemur_imgless) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pt[0];
                landmark.coordinates[1] = pt[1];
                landmark.coordinates[2] = pt[2];
                return;
            }
        }

        // If not found, create a new entry
        WorldLandmarkPoint newLandmark;
        newLandmark.thumbnailID = m_thumbnailID;
        newLandmark.landmarkName = landmarkName;
        newLandmark.coordinates[0] = pt[0];
        newLandmark.coordinates[1] = pt[1];
        newLandmark.coordinates[2] = pt[2];
        worldlandmarkPointsFemur_imgless_init.append(newLandmark);
        worldlandmarkPointsFemur_imgless.append(newLandmark);



        std::sort(worldlandmarkPointsFemur_imgless_init.begin(), worldlandmarkPointsFemur_imgless_init.end(),
                  [](const WorldLandmarkPoint &a, const WorldLandmarkPoint &b) {
            return a.thumbnailID < b.thumbnailID;
        });
    }



    else
    {

        if (!m_tibiaImagelessCaptured.contains(m_thumbnailID)) {
            m_tibiaImagelessCaptured.push_back(m_thumbnailID);
        }


        std::sort(worldlandmarkPointsTibia_imgless_init.begin(), worldlandmarkPointsTibia_imgless_init.end(),
                  [](const WorldLandmarkPoint &a, const WorldLandmarkPoint &b) {
            return a.thumbnailID < b.thumbnailID;
        });


        for (WorldLandmarkPoint &landmark : worldlandmarkPointsTibia_imgless_init) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pt[0];
                landmark.coordinates[1] = pt[1];
                landmark.coordinates[2] = pt[2];
                return;
            }
        }

        for (WorldLandmarkPoint &landmark : worldlandmarkPointsTibia_imgless) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pt[0];
                landmark.coordinates[1] = pt[1];
                landmark.coordinates[2] = pt[2];
                return;
            }
        }

        // If not found, create a new entry
        WorldLandmarkPoint newLandmark;
        newLandmark.thumbnailID = m_thumbnailID;
        newLandmark.landmarkName = landmarkName;
        newLandmark.coordinates[0] = pt[0];
        newLandmark.coordinates[1] = pt[1];
        newLandmark.coordinates[2] = pt[2];
        worldlandmarkPointsTibia_imgless.append(newLandmark);
        worldlandmarkPointsTibia_imgless_init.append(newLandmark);



        std::sort(worldlandmarkPointsTibia_imgless_init.begin(), worldlandmarkPointsTibia_imgless_init.end(),
                  [](const WorldLandmarkPoint &a, const WorldLandmarkPoint &b) {
            return a.thumbnailID < b.thumbnailID;
        });



    }
    for (const WorldLandmarkPoint &landmark : worldlandmarkPointsFemur_imgless_init) {
        qDebug() << "CAMREA POINTS --- Femur :: Thumbnail ID:"
                 << landmark.thumbnailID
                 << "Coordinates:"
                 << landmark.coordinates[0] << landmark.coordinates[1] << landmark.coordinates[2]
                 << " landmarkname: "<<landmark.landmarkName;
    }
    for (const WorldLandmarkPoint &landmark : worldlandmarkPointsTibia_imgless_init) {
        qDebug() << " CAMREA POINTS --- Tibia :: Thumbnail ID:" << landmark.thumbnailID
                 << "Coordinates:" << landmark.coordinates[0]
                 << landmark.coordinates[1] << landmark.coordinates[2]<< " landmarkname: "<<landmark.landmarkName;
    }




    //for logging the registered points to a file
    QFile file(QDir::currentPath() + "/LandmarkLog.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (const WorldLandmarkPoint &landmark : worldlandmarkPointsFemur_imgless_init) {
            out << "Thumbnail ID: " << landmark.thumbnailID
                << " | Coordinates: "
                << landmark.coordinates[0] << ", "
                << landmark.coordinates[1] << ", "
                << landmark.coordinates[2]
                << " | Landmark Name: " << landmark.landmarkName << "\n";
        }
        for (const WorldLandmarkPoint &landmark : worldlandmarkPointsTibia_imgless_init) {
            out << "Thumbnail ID: " << landmark.thumbnailID
                << " | Coordinates: "
                << landmark.coordinates[0] << ", "
                << landmark.coordinates[1] << ", "
                << landmark.coordinates[2]
                << " | Landmark Name: " << landmark.landmarkName << "\n";
        }
        file.close();
    } else {
        qWarning() << "Failed to open file for writing.";
    }

}




void BoneScaling::writeWorldCoordinatesToStruct_mostDistal(double pt[3], int m_thumbnailID, QString landmarkName, QString m_anatomy)
{

    qDebug() << "Storing camera coordinates" << pt[0] << pt[1] << pt[2]
             << "for thumbnail ID:" << m_thumbnailID;

    if (m_anatomy == "Femur")
    {



        for (WorldLandmarkPoint &landmark : worldlandmarkPointsFemur_imgless) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pt[0];
                landmark.coordinates[1] = pt[1];
                landmark.coordinates[2] = pt[2];
                return;
            }
        }

    }
    for (const WorldLandmarkPoint &landmark : worldlandmarkPointsFemur_imgless_init) {
        qDebug() << "CAMREA POINTS --- Femur :: Thumbnail ID:"
                 << landmark.thumbnailID
                 << "Coordinates:"
                 << landmark.coordinates[0] << landmark.coordinates[1] << landmark.coordinates[2]
                 << " landmarkname: "<<landmark.landmarkName;
    }



}


void BoneScaling::writeImageCoordinatesToStruct(int m_thumbnailID, QString landmarkName, QString m_anatomy, double pts[3])
{
    qDebug() << "Storing image coordinates for thumbnail ID:" << m_thumbnailID;

    if(m_anatomy == "Femur"){
//        qDebug()<<" saving femur points CT ";

        std::sort(imageLandmarkPointsFemur_imgless.begin(), imageLandmarkPointsFemur_imgless.end(),
                  [](const ImageLandmarkPoint &a, const ImageLandmarkPoint &b) {
            return a.thumbnailID < b.thumbnailID;
        });

        for (ImageLandmarkPoint &landmark : imageLandmarkPointsFemur_imgless) {
//            qDebug()<<" saving femur points CT  00 ";

            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pts[0];
                landmark.coordinates[1] = pts[1];
                landmark.coordinates[2] = pts[2];
                return;
            }
        }

        ImageLandmarkPoint newLandmark;
        newLandmark.thumbnailID = m_thumbnailID;
        newLandmark.landmarkName = landmarkName;
        newLandmark.coordinates[0] = pts[0];
        newLandmark.coordinates[1] = pts[1];
        newLandmark.coordinates[2] = pts[2];
        imageLandmarkPointsFemur_imgless.append(newLandmark);

        std::sort(imageLandmarkPointsFemur_imgless.begin(), imageLandmarkPointsFemur_imgless.end(),
                  [](const ImageLandmarkPoint &a, const ImageLandmarkPoint &b) {
            return a.thumbnailID < b.thumbnailID;
        });

    }
    else {
        std::sort(imageLandmarkPointsTibia_imgless.begin(), imageLandmarkPointsTibia_imgless.end(),
                  [](const ImageLandmarkPoint &a, const ImageLandmarkPoint &b) {
            return a.thumbnailID < b.thumbnailID;
        });

        for (ImageLandmarkPoint &landmark : imageLandmarkPointsTibia_imgless) {
            if (landmark.thumbnailID == m_thumbnailID) {
                landmark.coordinates[0] = pts[0];
                landmark.coordinates[1] = pts[1];
                landmark.coordinates[2] = pts[2];
                return;
            }
        }

        ImageLandmarkPoint newLandmark;
        newLandmark.thumbnailID = m_thumbnailID;
        newLandmark.landmarkName = landmarkName;
        newLandmark.coordinates[0] = pts[0];
        newLandmark.coordinates[1] = pts[1];
        newLandmark.coordinates[2] = pts[2];
        imageLandmarkPointsTibia_imgless.append(newLandmark);

        std::sort(imageLandmarkPointsTibia_imgless.begin(), imageLandmarkPointsTibia_imgless.end(),
                  [](const ImageLandmarkPoint &a, const ImageLandmarkPoint &b) {
            return a.thumbnailID < b.thumbnailID;
        });
    }


//    for (const ImageLandmarkPoint &landmark : imageLandmarkPointsFemur_imgless) {
//        qDebug() << "image POINTS --- Femur :: Thumbnail ID:"
//                 << landmark.thumbnailID
//                 << "Coordinates:"
//                 << landmark.coordinates[0] << landmark.coordinates[1] << landmark.coordinates[2]
//                 << " landmarkname: "<<landmark.landmarkName;
//    }
//    for (const ImageLandmarkPoint &landmark : imageLandmarkPointsTibia_imgless) {
//        qDebug() << " image POINTS --- Tibia :: Thumbnail ID:" << landmark.thumbnailID
//                 << "Coordinates:" << landmark.coordinates[0]
//                 << landmark.coordinates[1] << landmark.coordinates[2]<< " landmarkname: "<<landmark.landmarkName;
//    }

//    readDummyValuesTib(imageLandmarkPointsTibia_imgless);
//    readDummyValuesFem(imageLandmarkPointsFemur_imgless);
}

//void BoneScaling::readRegValuesFem( QVector<WorldLandmarkPoint> fem)
//{

//    qDebug()<<"Reading Registered Femur Values.....";

//    for (const WorldLandmarkPoint &point : fem)
//    {
//        if (QString::compare(point.landmarkName.trimmed(), "hip centre", Qt::CaseInsensitive) == 0)
//        {
//            reg_hipCenter[0] = point.coordinates[0];
//            reg_hipCenter[1] = point.coordinates[1];
//            reg_hipCenter[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Knee Centre", Qt::CaseInsensitive) == 0)
//        {
//            reg_f_kneecenter[0] = point.coordinates[0];
//            reg_f_kneecenter[1] = point.coordinates[1];
//            reg_f_kneecenter[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Epicondyle", Qt::CaseInsensitive) == 0)
//        {
//            reg_f_medEpiCond[0] = point.coordinates[0];
//            reg_f_medEpiCond[1] = point.coordinates[1];
//            reg_f_medEpiCond[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Epicondyle", Qt::CaseInsensitive) == 0)
//        {
//            reg_f_latEpiCond[0] = point.coordinates[0];
//            reg_f_latEpiCond[1] = point.coordinates[1];
//            reg_f_latEpiCond[2] = point.coordinates[2];
//        }

//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Distal Condyle", Qt::CaseInsensitive) == 0)
//        {
//            qDebug() << "Name:" << point.landmarkName;

//            reg_f_meddist[0] = point.coordinates[0];
//            reg_f_meddist[1] = point.coordinates[1];
//            reg_f_meddist[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Distal Condyle", Qt::CaseInsensitive) == 0)
//        {
//            qDebug() << "Name:" << point.landmarkName;

//            reg_f_latdist[0] = point.coordinates[0];
//            reg_f_latdist[1] = point.coordinates[1];
//            reg_f_latdist[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Posterior Condyle", Qt::CaseInsensitive) == 0)
//        {
//            qDebug() << "Name:" << point.landmarkName;

//            reg_f_medpost[0] = point.coordinates[0];
//            reg_f_medpost[1] = point.coordinates[1];
//            reg_f_medpost[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Posterior Condyle", Qt::CaseInsensitive) == 0)
//        {
//            qDebug() << "Name:" << point.landmarkName;

//            reg_f_latpost[0] = point.coordinates[0];
//            reg_f_latpost[1] = point.coordinates[1];
//            reg_f_latpost[2] = point.coordinates[2];
//        }

//    }
//}

//void BoneScaling::readRegValuesTib(QVector<WorldLandmarkPoint> tib)
//{
//    qDebug()<<"Reading Registered Values Tibia.....";

//    for (const WorldLandmarkPoint &point : tib)
//    {
//        if (QString::compare(point.landmarkName.trimmed(), "Tibial Knee Centre", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_kneecenter ";
//            reg_t_kneecenter[0] = point.coordinates[0];
//            reg_t_kneecenter[1] = point.coordinates[1];
//            reg_t_kneecenter[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Malleolus", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched medmall ";
//            reg_t_medMall[0] = point.coordinates[0];
//            reg_t_medMall[1] = point.coordinates[1];
//            reg_t_medMall[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Malleolus", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_latMall ";
//            reg_t_latMall[0] = point.coordinates[0];
//            reg_t_latMall[1] = point.coordinates[1];
//            reg_t_latMall[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Plateau", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_medPlat ";
//            reg_t_medPlat[0] = point.coordinates[0];
//            reg_t_medPlat[1] = point.coordinates[1];
//            reg_t_medPlat[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Plateau", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_latPlat ";
//            reg_t_latPlat[0] = point.coordinates[0];
//            reg_t_latPlat[1] = point.coordinates[1];
//            reg_t_latPlat[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibia Tuberosity", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_latPlat ";
//            reg_t_tub[0] = point.coordinates[0];
//            reg_t_tub[1] = point.coordinates[1];
//            reg_t_tub[2] = point.coordinates[2];
//        }

//    }
//    reg_t_anklecenter = {(reg_t_latMall[0] + reg_t_medMall[0]) / 2.0, (reg_t_latMall[1] + reg_t_medMall[1]) / 2.0,
//                         (reg_t_latMall[2] + reg_t_medMall[2]) / 2.0};
//}


//void BoneScaling::readDummyValuesFem( QVector<ImageLandmarkPoint> fem)
//{

//    qDebug()<<"Reading Dummy Fenur Values.....";
//    for (const ImageLandmarkPoint &point : fem)
//    {
//        qDebug() << "Name:" << point.landmarkName;

//        if (QString::compare(point.landmarkName.trimmed(), "hip centre", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched hip ";
//            ct_hipCenter[0] = point.coordinates[0];
//            ct_hipCenter[1] = point.coordinates[1];
//            ct_hipCenter[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Knee Centre", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched Femoral Knee Centre ";
//            ct_f_kneecenter[0] = point.coordinates[0];
//            ct_f_kneecenter[1] = point.coordinates[1];
//            ct_f_kneecenter[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Medial Epicondyle", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched f_medEpiCond ";
//            ct_f_medEpiCond[0] = point.coordinates[0];
//            ct_f_medEpiCond[1] = point.coordinates[1];
//            ct_f_medEpiCond[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Femoral Lateral Epicondyle", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched f_latEpiCond ";
//            ct_f_latEpiCond[0] = point.coordinates[0];
//            ct_f_latEpiCond[1] = point.coordinates[1];
//            ct_f_latEpiCond[2] = point.coordinates[2];
//        }
//    }

//}

//void BoneScaling::readDummyValuesTib(QVector<ImageLandmarkPoint> tib)
//{
//    qDebug()<<"Reading Dummy Tibia Values.....";

//    for (const ImageLandmarkPoint &point : tib)
//    {
//        if (QString::compare(point.landmarkName.trimmed(), "Tibial Knee Centre", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_kneecenter ";
//            ct_t_kneecenter[0] = point.coordinates[0];
//            ct_t_kneecenter[1] = point.coordinates[1];
//            ct_t_kneecenter[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Malleolus", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched medmall ";
//            ct_t_medMall[0] = point.coordinates[0];
//            ct_t_medMall[1] = point.coordinates[1];
//            ct_t_medMall[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Malleolus", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_latMall ";
//            ct_t_latMall[0] = point.coordinates[0];
//            ct_t_latMall[1] = point.coordinates[1];
//            ct_t_latMall[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Medial Plateau", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_medPlat ";
//            ct_t_medPlat[0] = point.coordinates[0];
//            ct_t_medPlat[1] = point.coordinates[1];
//            ct_t_medPlat[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibial Lateral Plateau", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_latPlat ";
//            ct_t_latPlat[0] = point.coordinates[0];
//            ct_t_latPlat[1] = point.coordinates[1];
//            ct_t_latPlat[2] = point.coordinates[2];
//        }
//        else if (QString::compare(point.landmarkName.trimmed(), "Tibia Tuberosity", Qt::CaseInsensitive) == 0)
//        {
//            //            qDebug()<<" matched t_latPlat ";
//            ct_t_tub[0] = point.coordinates[0];
//            ct_t_tub[1] = point.coordinates[1];
//            ct_t_tub[2] = point.coordinates[2];
//        }

//    }
//    ct_t_anklecenter = {(ct_t_latMall[0] + ct_t_medMall[0]) / 2.0, (ct_t_latMall[1] + ct_t_medMall[1]) / 2.0,
//                        (ct_t_latMall[2] + ct_t_medMall[2]) / 2.0};
//}





////        auto tibiaScaled = ScaleBone(ankleSource,tknee, medPlateau, latPlateau,
////                                     ankleTarget,tkneeTarget, medPlateauTarget, latPlateauTarget,
////                                     tibiaReader->GetOutput(), tibiaScales);
//QVector3D BoneScaling::GetSTLCenter(vtkSmartPointer<vtkPolyData> polyData) {
//    double bounds[6];
//    polyData->GetBounds(bounds);

//    double center[3];
//    center[0] = (bounds[0] + bounds[1]) / 2.0;
//    center[1] = (bounds[2] + bounds[3]) / 2.0;
//    center[2] = (bounds[4] + bounds[5]) / 2.0;

//    qDebug()<<" GET STL CENTER "<<center[0]<< center[1]<< center[2];
//    return QVector3D(center[0], center[1], center[2]);
//}

//vtkSmartPointer<vtkPolyData> BoneScaling::MoveModelToDummyCenter(
//        vtkSmartPointer<vtkPolyData> scaledModel,
//        const QVector3D& dummyCenter)
//{
//    double bounds[6];
//    scaledModel->GetBounds(bounds);
//    double scaledCenter[3] = {
//        (bounds[0] + bounds[1]) / 2.0,
//        (bounds[2] + bounds[3]) / 2.0,
//        (bounds[4] + bounds[5]) / 2.0
//    };

//    double translation[3] = {
//        dummyCenter.x() - scaledCenter[0],
//        dummyCenter.y() - scaledCenter[1],
//        dummyCenter.z() - scaledCenter[2]
//    };

//    auto translationTransform = vtkSmartPointer<vtkTransform>::New();
//    translationTransform->Translate(translation);

//    auto transformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//    transformFilter->SetInputData(scaledModel);
//    transformFilter->SetTransform(translationTransform);
//    transformFilter->Update();

//    return transformFilter->GetOutput();
//}


//vtkSmartPointer<vtkPolyData> BoneScaling::ScaleBoneTib(vtkSmartPointer<vtkPolyData> sourceBone, vtkTransform* fin)
//{
//    qDebug()<<" scaling tibia ";

//    double sourceMechLength = ComputeLength(ct_t_anklecenter, ct_t_kneecenter);
//    double targetMechLength = ComputeLength(reg_t_anklecenter, reg_t_kneecenter);

//    double sourceHorizLength = ComputeLength(ct_t_medPlat, ct_t_latPlat);
//    double targetHorizLength = ComputeLength(reg_t_medPlat, reg_t_latPlat);

//    double scaleVertical = targetMechLength / sourceMechLength;
//    double scaleHorizontal = targetHorizLength / sourceHorizLength;
//    double scaleAnteriorPosterior = (scaleVertical + scaleHorizontal) / 2.0;

//    std::cout << "Source Vertical Length=" << sourceMechLength
//              <<", Target Vertical Length=" << targetMechLength
//             << ", Vertical Scaling Factor=" << scaleVertical<< std::endl
//             << "Source Horizontal Length=" << sourceHorizLength
//             << ", Target Horizontal Length=" << targetHorizLength
//             << ", Horizontal Scaling Factor=" << scaleHorizontal<< std::endl << std::endl;

//    // Create local coordinate system
//    double mechAxis[3], horizAxis[3], antPostAxis[3];
//    vtkMath::Subtract(ct_t_anklecenter.data(), ct_t_kneecenter.data(), mechAxis);
//    vtkMath::Normalize(mechAxis);

//    vtkMath::Subtract(ct_t_medPlat.data(), ct_t_medPlat.data(), horizAxis);
//    vtkMath::Normalize(horizAxis);

//    vtkMath::Cross(mechAxis, horizAxis, antPostAxis);
//    vtkMath::Normalize(antPostAxis);

//    auto matrixLocal = vtkSmartPointer<vtkMatrix4x4>::New();
//    matrixLocal->Identity();
//    for (int i = 0; i < 3; ++i) {
//        matrixLocal->SetElement(i, 0, horizAxis[i]);
//        matrixLocal->SetElement(i, 1, antPostAxis[i]);
//        matrixLocal->SetElement(i, 2, mechAxis[i]);
//    }
//    matrixLocal->SetElement(0, 3, -ct_t_anklecenter[0]);
//    matrixLocal->SetElement(1, 3, -ct_t_anklecenter[1]);
//    matrixLocal->SetElement(2, 3, -ct_t_anklecenter[2]);


//    auto finalTransform = vtkSmartPointer<vtkTransform>::New();
//    finalTransform->PostMultiply();
//    finalTransform->Translate(-ct_t_kneecenter[0], -ct_t_kneecenter[1], -ct_t_kneecenter[2]);
//    finalTransform->Scale(scaleHorizontal, scaleAnteriorPosterior, scaleVertical);
//    finalTransform->Translate(ct_t_kneecenter[0], ct_t_kneecenter[1], ct_t_kneecenter[2]);

//    fin->DeepCopy(finalTransform);


//    auto transformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//    transformFilter->SetInputData(sourceBone);
//    transformFilter->SetTransform(finalTransform);
//    transformFilter->Update();

//    return transformFilter->GetOutput();
//}


////        auto femurScaled = ScaleBone(hip, fknee, med, lat,
////                                     hipTarget, fkneeTarget, medTarget, latTarget,
////                                     femurReader->GetOutput(), femurScales);
//vtkSmartPointer<vtkPolyData> BoneScaling::ScaleBoneFem(vtkSmartPointer<vtkPolyData> sourceBone, vtkTransform* fin)
//{
//    qDebug()<<" scaling femur ";
//    double sourceMechLength = ComputeLength(ct_hipCenter, ct_f_kneecenter);
//    double targetMechLength = ComputeLength(reg_hipCenter, reg_f_kneecenter);

//    double sourceHorizLength = ComputeLength(ct_f_medEpiCond, ct_f_latEpiCond);
//    double targetHorizLength = ComputeLength(reg_f_medEpiCond, reg_f_latEpiCond);

//    double scaleVertical = targetMechLength / sourceMechLength;
//    double scaleHorizontal = targetHorizLength / sourceHorizLength;
//    double scaleAnteriorPosterior = (scaleVertical + scaleHorizontal) / 2.0;

//    std::cout << "Source Vertical Length=" << sourceMechLength
//              <<", Target Vertical Length=" << targetMechLength
//             << ", Vertical Scaling Factor=" << scaleVertical<< std::endl
//             << "Source Horizontal Length=" << sourceHorizLength
//             << ", Target Horizontal Length=" << targetHorizLength
//             << ", Horizontal Scaling Factor=" << scaleHorizontal<< std::endl << std::endl;

//    // Create local coordinate system
//    double mechAxis[3], horizAxis[3], antPostAxis[3];
//    vtkMath::Subtract(ct_hipCenter.data(), ct_f_kneecenter.data(), mechAxis);
//    vtkMath::Normalize(mechAxis);

//    vtkMath::Subtract(ct_f_medEpiCond.data(), ct_f_latEpiCond.data(), horizAxis);
//    vtkMath::Normalize(horizAxis);

//    vtkMath::Cross(mechAxis, horizAxis, antPostAxis);
//    vtkMath::Normalize(antPostAxis);

//    auto matrixLocal = vtkSmartPointer<vtkMatrix4x4>::New();
//    matrixLocal->Identity();
//    for (int i = 0; i < 3; ++i) {
//        matrixLocal->SetElement(i, 0, horizAxis[i]);
//        matrixLocal->SetElement(i, 1, antPostAxis[i]);
//        matrixLocal->SetElement(i, 2, mechAxis[i]);
//    }
//    matrixLocal->SetElement(0, 3, -ct_hipCenter[0]);
//    matrixLocal->SetElement(1, 3, -ct_hipCenter[1]);
//    matrixLocal->SetElement(2, 3, -ct_hipCenter[2]);


//    auto finalTransform = vtkSmartPointer<vtkTransform>::New();
//    finalTransform->PostMultiply();
//    finalTransform->Translate(-reg_f_kneecenter[0], -reg_f_kneecenter[1], -reg_f_kneecenter[2]);
//    finalTransform->Scale(scaleHorizontal, scaleAnteriorPosterior, scaleVertical);
//    finalTransform->Translate(reg_f_kneecenter[0], reg_f_kneecenter[1], reg_f_kneecenter[2]);

//    fin->DeepCopy(finalTransform);

//    auto transformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//    transformFilter->SetInputData(sourceBone);
//    transformFilter->SetTransform(finalTransform);
//    transformFilter->Update();

//    return transformFilter->GetOutput();
//}




