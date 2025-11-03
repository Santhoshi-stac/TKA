#include "landmarkpoints.h"


//---------divya added-----------
// Initialize the static variable
QHash<QString, QVector<double>> LandmarkPoints::m_PlanningPoints;
//------------------------------


LandmarkPoints::LandmarkPoints(QObject *parent):QObject(parent)
{

qDebug()<<"inside Landmarkpoints";

  // Set default values


    m_qsboneName = "Femur";
    m_intanatomyid = 1;
    m_qsanatomy = "Hip Centre";

    landmarkData.clear();


//    anatomyData.boneName = "Femur";
//    anatomyData.anatomyId = 101;
//    anatomyData.anatomy = "Upper leg";
//    anatomyData.x = 1.5;
//    anatomyData.y = 2.3;
//    anatomyData.z = 3.1;
//    hash.insert(1, anatomyData);


//    anatomyData.boneName = "Tibia";
//    anatomyData.anatomyId = 102;
//    anatomyData.anatomy = "Lower leg";
//    anatomyData.x = 1.5;
//    anatomyData.y = 2.3;
//    anatomyData.z = 3.1;

//    // Add data to the hash
//  //  hash.insert(1, AnatomyData("Femur", 101, "Upper leg", 1.5, 2.3, 3.1));
//  //  hash.insert(2, AnatomyData("Tibia", 102, "Lower leg", 4.0, 5.0, 6.0));

//    hash.insert(2, anatomyData);

//    // Retrieve and print the values
//    AnatomyData data = hash.value(1);
//    qDebug() << "Bone Name:" << data.boneName
//             << ", Anatomy ID:" << data.anatomyId
//             << ", Anatomy:" << data.anatomy
//             << ", Coordinates:" << data.x << data.y << data.z;


//    for (auto it = hash.begin(); it != hash.end(); ++it) {
//          if (it.value().anatomy == "Lower leg") {
//            AnatomyData data =it.value();  // Return the AnatomyData if boneName matches
//            qDebug() << "Bone Name:" << data.boneName
//                     << ", Anatomy ID:" << data.anatomyId
//                     << ", Anatomy:" << data.anatomy
//                     << ", Coordinates:" << data.x << data.y << data.z;
//          }
//      }

}



void LandmarkPoints::slotLandmarkPoint(std::array<double, 3> point)
{
    qDebug() << "slotLandmarkPoint in LandmarkPoints " << point[0] << point[1] << point[2];
    landmarkPoint[0] = point[0];
    landmarkPoint[1] = point[1];
    landmarkPoint[2] = point[2];

    writeLandmarkstoArray();

    //-----------Divya Added------------
    coordVec[0] = point[0];
    coordVec[1] = point[1];
    coordVec[2] = point[2];
    trimmed_anatomyname = m_qsanatomy.trimmed();
    LandmarkPoints::m_PlanningPoints.insert(trimmed_anatomyname, coordVec);

}


void LandmarkPoints::slotLandmarkFeatures(QString bone_name, int anatomyid, const QString &anatomy)
{
    qDebug() << "slotLandmarkFeatures in LandmarkPoints " << bone_name << anatomyid << anatomy;
    m_qsboneName = bone_name;
    m_intanatomyid = anatomyid;
    m_qsanatomy = anatomy;
}


void LandmarkPoints::writeLandmarkstoArray()
{
        currentKey++;
        AnatomyData data;
        int key;

                for (auto it = landmarkData.begin(); it != landmarkData.end(); ++it) {
                      if (it.value().anatomy == m_qsanatomy && it.value().anatomyId== m_intanatomyid) {
                         data =it.value();  // Return the AnatomyData if boneName matches

                          key = it.key();
                         dataexists = true;

                      }
                  }

        if (dataexists)
        {
             qDebug()<<"inside dataexists";
            data.boneName = m_qsboneName;
            data.anatomyId = m_intanatomyid;
            data.anatomy = m_qsanatomy;
            data.x = landmarkPoint[0];
            data.y = landmarkPoint[1];
            data.z = landmarkPoint[2];
            landmarkData[key]= data;


            dataexists= false;
        }
        else
        {
             qDebug()<<"inside else";
            anatomyData.boneName = m_qsboneName;
            anatomyData.anatomyId = m_intanatomyid;
            anatomyData.anatomy = m_qsanatomy;
            anatomyData.x = landmarkPoint[0];
            anatomyData.y = landmarkPoint[1];
            anatomyData.z = landmarkPoint[2];
            landmarkData.insert(currentKey, anatomyData);
        }


        noofannotations+=1;
        if (noofannotations==16)
        {

            emit landmarkDataSignal(landmarkData);
            qDebug()<<"slotLandmarkFeatures"<<noofannotations;
        }



//            for (auto it = landmarkData.begin(); it != landmarkData.end(); ++it) {

//                    AnatomyData data =it.value();  // Return the AnatomyData if boneName matches
//                    qDebug() << "Bone Name:" << data.boneName
//                             << ", Anatomy ID:" << data.anatomyId
//                             << ", Anatomy:" << data.anatomy
//                             << ", Coordinates:" << data.x << data.y << data.z;

//              }


}
