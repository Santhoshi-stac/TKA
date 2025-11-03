#include "cameradata.h"

cameraData::cameraData()
{

}

QString cameraData::getQueryType() const
{
    return queryType;
}

void cameraData::setQueryType(const QString &value)
{
    queryType = value;
}

QString cameraData::getVersion() const
{
    return version;
}

void cameraData::setVersion(const QString &value)
{
    version = value;
}

bool cameraData::getIsCameraDataObtained() const
{
    return isCameraDataObtained;
}

void cameraData::setIsCameraDataObtained(bool value)
{
    isCameraDataObtained = value;
}

int cameraData::getConnectionStatusFromcam() const
{
    return connectionStatusFromcam;
}

void cameraData::setConnectionStatusFromcam(int value)
{
    connectionStatusFromcam = value;
}

bool cameraData::getIsShockObtained() const
{
    return isShockObtained;
}

void cameraData::setIsShockObtained(bool value)
{
    isShockObtained = value;
}

float cameraData::getCameraTilt() const
{
    return cameraTilt;
}

void cameraData::setCameraTilt(float value)
{
    cameraTilt = value;
}

float cameraData::getTimeStamp() const
{
    return timeStamp;
}

void cameraData::setTimeStamp(float value)
{
    timeStamp = value;
}

float cameraData::getTotalTimeElapsed() const
{
    return TotalTimeElapsed;
}

void cameraData::setTotalTimeElapsed(float value)
{
    TotalTimeElapsed = value;
}

int cameraData::getInitialisationStatus() const
{
    return InitialisationStatus;
}

void cameraData::setInitialisationStatus(int value)
{
    InitialisationStatus = value;
}


QList<QVariantMap> cameraData::findFiducials(  QJsonObject markerObj)
{
    QList<QVariantMap> fiducialsData;
    QJsonArray fiducialArray = markerObj["FiducialList"].toArray();

    for (const QJsonValue& fiducialValue : fiducialArray) {
        if (fiducialValue.isObject()) {
            QJsonObject fiducialObj = fiducialValue.toObject();
            QVariantMap fiducialData;

            if (fiducialObj.contains("point") && fiducialObj["point"].isObject()) {

                QJsonObject pointObj = fiducialObj["point"].toObject();
                fiducialData["x"] = pointObj["x"].toDouble();
                fiducialData["y"] = pointObj["y"].toDouble();
                fiducialData["z"] = pointObj["z"].toDouble();
            }
            fiducialData["status"] = fiducialObj["Status"].toBool();
            fiducialData["radius"] = fiducialObj["Radius"].toDouble();

            fiducialsData.append(fiducialData);
        }
    }
    return  fiducialsData;
}

void cameraData::checkMissingTools(QSet<QString> foundMarkers)
{

    // Check for missing markers and emit "not found" signals
    if (!foundMarkers.contains(QString::number(toolID))) {
        emit signalToolNotFound(true);
    }
    else {
        emit signalToolNotFound(false);
    }

    if (!foundMarkers.contains(QString::number(femurRef))) {
        emit signalFemurRefNotFound(true);
    }
    else {
        emit signalFemurRefNotFound(false);

    }

    if (!foundMarkers.contains(QString::number(tibiaRef))) {
        emit signalTibiaRefNotFound(true);
    }
    else {
        emit signalTibiaRefNotFound(false);
    }

}


void cameraData::slotAnatomy(QString a){
    m_qstrAnatomy = a;
}


void cameraData::fromJson(const QJsonObject &jsonObj)
{



    //    RegisteredMarkersList registeredMarkersList;
    // Parsing the JSON data
    queryType = jsonObj["QueryType"].toString();
    version = jsonObj["Version"].toString();
    isCameraDataObtained = jsonObj["IsCameraDataObtained"].toBool();
    isShockObtained = jsonObj["ShockObtained"].toBool();
    cameraTilt = jsonObj["CameraTilt"].toDouble();
    timeStamp = jsonObj["TimeStamp"].toDouble();
    connectionStatusFromcam = jsonObj["ConnectionStatus"].toInt();
    InitialisationStatus = jsonObj["InitialisationStatus"].toInt();



    double femurZ = 0;
    double tibiaZ = 0;
    double toolZ = 0;

    if (jsonObj.contains("RegisteredMarkersList") && jsonObj["RegisteredMarkersList"].isArray())
    {
        QJsonArray markersArray = jsonObj["RegisteredMarkersList"].toArray();
        // Iterate over the array of markers
        for (const QJsonValue& value : markersArray) {
            if (value.isObject()) {
                QJsonObject markerObj = value.toObject();

                foundMarkers.insert(markerObj["MarkerName"].toString());
                markerNames = markerObj["MarkerName"].toString();

                if(markerNames==QString::number(toolID))
                {
                    //                    ()<<" tool 0";
                    if (markerObj.contains("FiducialList") && markerObj["FiducialList"].isArray()) {

                        QJsonArray fiducialArray = markerObj["FiducialList"].toArray();

                        for (const QJsonValue& fiducialValue : fiducialArray) {
                            if (fiducialValue.isObject()) {
                                QJsonObject fiducialObj = fiducialValue.toObject();
                                QVariantMap fiducialData;

                                if (fiducialObj.contains("point") && fiducialObj["point"].isObject()) {

                                    QJsonObject pointObj = fiducialObj["point"].toObject();
                                    fiducialData["x"] = pointObj["x"].toDouble();
                                    fiducialData["y"] = pointObj["y"].toDouble();
                                    fiducialData["z"] = pointObj["z"].toDouble();
                                }
                                fiducialData["status"] = fiducialObj["Status"].toBool();
                                fiducialData["radius"] = fiducialObj["Radius"].toDouble();

                                fiducialsDataTool.append(fiducialData);
                            }
                        }
                    }
                }

                if(markerNames==QString::number(femurRef))
                {
                    if (markerObj.contains("FiducialList") && markerObj["FiducialList"].isArray()) {

                        QJsonArray fiducialArray = markerObj["FiducialList"].toArray();

                        for (const QJsonValue& fiducialValue : fiducialArray) {
                            if (fiducialValue.isObject()) {
                                QJsonObject fiducialObj = fiducialValue.toObject();
                                QVariantMap fiducialData;

                                if (fiducialObj.contains("point") && fiducialObj["point"].isObject()) {

                                    QJsonObject pointObj = fiducialObj["point"].toObject();
                                    fiducialData["x"] = pointObj["x"].toDouble();
                                    fiducialData["y"] = pointObj["y"].toDouble();
                                    fiducialData["z"] = pointObj["z"].toDouble();
                                }
                                fiducialData["status"] = fiducialObj["Status"].toBool();
                                fiducialData["radius"] = fiducialObj["Radius"].toDouble();

                                fiducialsDataFemur.append(fiducialData);
                            }
                        }
                    }

                    Marker markerF = {};

                    // Access "Top" and "Bottom" objects
                    if (markerObj.contains("Top") && markerObj["Top"].isObject())
                    {
                        QJsonObject topObj = markerObj["Top"].toObject();

                        // Fill the Top struct
                        markerF.Top.point.x = topObj["point"].toObject()["x"].toDouble();
                        markerF.Top.point.y = topObj["point"].toObject()["y"].toDouble();
                        markerF.Top.point.z = topObj["point"].toObject()["z"].toDouble();

                        femurZ = markerF.Top.point.z;
                        emit signalFRefZ(femurZ);

                        markerF.Top.rotation.x = topObj["rotation"].toObject()["x"].toDouble();
                        markerF.Top.rotation.y = topObj["rotation"].toObject()["y"].toDouble();
                        markerF.Top.rotation.z = topObj["rotation"].toObject()["z"].toDouble();
                        markerF.Top.rotation.w = topObj["rotation"].toObject()["w"].toDouble();

                        markerF.Top.angle.ang = topObj["Angle"].toObject()["ang"].toDouble();

                        Eigen::Quaterniond quartenion_bone( markerF.Top.rotation.w, markerF.Top.rotation.x,  markerF.Top.rotation.y,  markerF.Top.rotation.z );
                        quartenion_bone.normalize();


                        // Convert the quaternion to a rotation matrix
                        rotationMatrix_bone = quartenion_bone.toRotationMatrix();
                        Eigen::Vector3d translation_bone(markerF.Top.point.x, markerF.Top.point.y, markerF.Top.point.z);

                        cam2ref_tf_fem = getCameraToReferenceTransform(rotationMatrix_bone, translation_bone);
//                        qDebug()<<"Sending data to Hip center Signal :"<<markerF.Top.point.x<<","<< markerF.Top.point.y<<","<<markerF.Top.point.z;
                        emit signalHipdata(markerF.Top.point.x, markerF.Top.point.y, markerF.Top.point.z, quartenion_bone);

                        QList<double> markerPosition;
                        markerPosition << markerF.Top.point.x << markerF.Top.point.y << markerF.Top.point.z;
                        emit signalMarkerPositionHip(markerPosition);
                    }

                }
                if(markerNames==QString::number(tibiaRef))
                {
                    if (markerObj.contains("FiducialList") && markerObj["FiducialList"].isArray()) {

                        QJsonArray fiducialArray = markerObj["FiducialList"].toArray();

                        for (const QJsonValue& fiducialValue : fiducialArray) {
                            if (fiducialValue.isObject()) {
                                QJsonObject fiducialObj = fiducialValue.toObject();
                                QVariantMap fiducialData;

                                if (fiducialObj.contains("point") && fiducialObj["point"].isObject()) {

                                    QJsonObject pointObj = fiducialObj["point"].toObject();
                                    fiducialData["x"] = pointObj["x"].toDouble();
                                    fiducialData["y"] = pointObj["y"].toDouble();
                                    fiducialData["z"] = pointObj["z"].toDouble();
                                }
                                fiducialData["status"] = fiducialObj["Status"].toBool();
                                fiducialData["radius"] = fiducialObj["Radius"].toDouble();

                                fiducialsDataTibia.append(fiducialData);
                            }
                        }
                    }

                    Marker markerT = {};

                    // Access "Top" and "Bottom" objects
                    if (markerObj.contains("Top") && markerObj["Top"].isObject())
                    {

                        QJsonObject topObj = markerObj["Top"].toObject();

                        // Fill the Top struct
                        markerT.Top.point.x = topObj["point"].toObject()["x"].toDouble();
                        markerT.Top.point.y = topObj["point"].toObject()["y"].toDouble();
                        markerT.Top.point.z = topObj["point"].toObject()["z"].toDouble();

                        tibiaZ = markerT.Top.point.z;
                        emit signalTRefZ(tibiaZ);

                        markerT.Top.rotation.x = topObj["rotation"].toObject()["x"].toDouble();
                        markerT.Top.rotation.y = topObj["rotation"].toObject()["y"].toDouble();
                        markerT.Top.rotation.z = topObj["rotation"].toObject()["z"].toDouble();
                        markerT.Top.rotation.w = topObj["rotation"].toObject()["w"].toDouble();

                        markerT.Top.angle.ang = topObj["Angle"].toObject()["ang"].toDouble();

                        Eigen::Quaterniond quartenion_bone( markerT.Top.rotation.w, markerT.Top.rotation.x,  markerT.Top.rotation.y,  markerT.Top.rotation.z );

                        quartenion_bone.normalize();

                        // Convert the quaternion to a rotation matrix
                        rotationMatrix_bone = quartenion_bone.toRotationMatrix();
                        Eigen::Vector3d translation(markerT.Top.point.x, markerT.Top.point.y, markerT.Top.point.z);

                        cam2ref_tf_tib = getCameraToReferenceTransform(rotationMatrix_bone, translation);
                    }
                }

                if(m_qstrAnatomy=="Femur")
                {
                    if(markerObj["MarkerName"].toString()== QString::number(toolID))
                    {
                        Marker markerTool = {};

                        // Access "Top" and "Bottom" objects
                        if (markerObj.contains("Top") && markerObj["Top"].isObject())
                        {
                            QJsonObject topObj = markerObj["Top"].toObject();

                            // Fill the Top struct
                            markerTool.Top.point.x = topObj["point"].toObject()["x"].toDouble();
                            markerTool.Top.point.y = topObj["point"].toObject()["y"].toDouble();
                            markerTool.Top.point.z = topObj["point"].toObject()["z"].toDouble();

                            toolZ = markerTool.Top.point.z;

                            markerTool.Top.rotation.x = topObj["rotation"].toObject()["x"].toDouble();
                            markerTool.Top.rotation.y = topObj["rotation"].toObject()["y"].toDouble();
                            markerTool.Top.rotation.z = topObj["rotation"].toObject()["z"].toDouble();
                            markerTool.Top.rotation.w = topObj["rotation"].toObject()["w"].toDouble();

                            Eigen::Quaterniond quaternion_tool( markerTool.Top.rotation.w, markerTool.Top.rotation.x,  markerTool.Top.rotation.y,  markerTool.Top.rotation.z );
                            quaternion_tool.normalize();
                            Eigen::Vector3d point_cam_space(markerTool.Top.point.x, markerTool.Top.point.y, markerTool.Top.point.z);

                            Eigen::Matrix3d rotationMatrix_tool = quaternion_tool.toRotationMatrix();  // Convert to 3x3 rotation matrix
                            Eigen::Matrix4d tool2cam_tf_fem = Eigen::Matrix4d::Identity();

                            tool2cam_tf_fem.block<3, 3>(0, 0) = rotationMatrix_tool;
                            tool2cam_tf_fem.block<3, 1>(0, 3) = point_cam_space;

                            if(!cam2ref_tf_fem.isApprox(Eigen::Matrix4d::Identity()))
                            {
                                Eigen::Matrix4d tool2ref_tf_fem = cam2ref_tf_fem * tool2cam_tf_fem;

                                Eigen::Vector4d point_cam_homogeneous;
                                point_cam_homogeneous << point_cam_space(0), point_cam_space(1), point_cam_space(2), 1.0;
                                Eigen::Vector4d point_ref_spaceFmr = cam2ref_tf_fem * point_cam_homogeneous;

                                divotF[0] = topObj["divot1"].toObject()["x"].toDouble();
                                divotF[1] = topObj["divot1"].toObject()["y"].toDouble();
                                divotF[2] = topObj["divot1"].toObject()["z"].toDouble();
                                Eigen::Vector3d divot_cam_space(divotF);

                                Eigen::Matrix4d tool2camDivot_tf_fem = Eigen::Matrix4d::Identity();
                                tool2camDivot_tf_fem.block<3, 3>(0, 0) = rotationMatrix_tool;
                                tool2camDivot_tf_fem.block<3, 1>(0, 3) = divot_cam_space;

                                Eigen::Matrix4d tool2ref_tf_femDiv = cam2ref_tf_fem * tool2camDivot_tf_fem;

                                Eigen::Vector4d plane_cam_homogeneous;
                                plane_cam_homogeneous << divotF[0], divotF[1], divotF[2], 1.0;
                                Eigen::Vector4d plane_ref_spaceFmr = cam2ref_tf_fem * plane_cam_homogeneous;

                                emit signalTrackToolF(tool2ref_tf_fem, point_ref_spaceFmr);
                                emit signalDivotFemur(plane_ref_spaceFmr, tool2ref_tf_femDiv);
                                emit signalToolZ(toolZ);

                                cam2ref_tf_fem =  Eigen::Matrix4d::Identity();
                            }
                        }
                    }
                }
                else if(m_qstrAnatomy=="Tibia")
                {
                    if(markerObj["MarkerName"].toString()== QString::number(toolID))
                    {
                        //                        qDebug()<<" tool 2";

                        Marker markerTool;

                        // Access "Top" and "Bottom" objects
                        if (markerObj.contains("Top") && markerObj["Top"].isObject())
                        {

                            QJsonObject topObj = markerObj["Top"].toObject();

                            // Fill the Top struct
                            markerTool.Top.point.x = topObj["point"].toObject()["x"].toDouble();
                            markerTool.Top.point.y = topObj["point"].toObject()["y"].toDouble();
                            markerTool.Top.point.z = topObj["point"].toObject()["z"].toDouble();

                            toolZ = markerTool.Top.point.z;

                            markerTool.Top.rotation.x = topObj["rotation"].toObject()["x"].toDouble();
                            markerTool.Top.rotation.y = topObj["rotation"].toObject()["y"].toDouble();
                            markerTool.Top.rotation.z = topObj["rotation"].toObject()["z"].toDouble();
                            markerTool.Top.rotation.w = topObj["rotation"].toObject()["w"].toDouble();

                            Eigen::Quaterniond quaternion_tool( markerTool.Top.rotation.w, markerTool.Top.rotation.x,  markerTool.Top.rotation.y,  markerTool.Top.rotation.z );
                            quaternion_tool.normalize();
                            Eigen::Vector3d point_cam_space(markerTool.Top.point.x, markerTool.Top.point.y, markerTool.Top.point.z);

                            Eigen::Matrix3d rotationMatrix_tool = quaternion_tool.toRotationMatrix();  // Convert to 3x3 rotation matrix
                            Eigen::Matrix4d tool2cam_tf_tib = Eigen::Matrix4d::Identity();

                            tool2cam_tf_tib.block<3, 3>(0, 0) = rotationMatrix_tool;
                            tool2cam_tf_tib.block<3, 1>(0, 3) = point_cam_space;

                            if(!cam2ref_tf_tib.isApprox(Eigen::Matrix4d::Identity()))
                            {
                                Eigen::Matrix4d tool2ref_tf_tib = cam2ref_tf_tib * tool2cam_tf_tib;
                                Eigen::Vector4d point_cam_homogeneous;
                                point_cam_homogeneous << point_cam_space(0), point_cam_space(1), point_cam_space(2), 1.0;
                                Eigen::Vector4d point_ref_spaceTib = cam2ref_tf_tib * point_cam_homogeneous;

                                divotT[0] = topObj["divot1"].toObject()["x"].toDouble();
                                divotT[1] = topObj["divot1"].toObject()["y"].toDouble();
                                divotT[2] = topObj["divot1"].toObject()["z"].toDouble();
                                Eigen::Vector3d divot_cam_space(divotT);

                                Eigen::Matrix4d tool2camDivot_tf_tib = Eigen::Matrix4d::Identity();
                                tool2camDivot_tf_tib.block<3, 3>(0, 0) = rotationMatrix_tool;
                                tool2camDivot_tf_tib.block<3, 1>(0, 3) = divot_cam_space;

                                Eigen::Matrix4d tool2ref_tf_tibDiv = cam2ref_tf_tib * tool2camDivot_tf_tib;

                                Eigen::Vector4d plane_cam_homogeneous;
                                plane_cam_homogeneous << divotT[0], divotT[1], divotT[2], 1.0;
                                Eigen::Vector4d plane_ref_spaceTib = cam2ref_tf_tib * plane_cam_homogeneous;

                                emit signalTrackToolT(tool2ref_tf_tib, point_ref_spaceTib);
                                emit signalDivotTibia(plane_ref_spaceTib, tool2ref_tf_tibDiv);
                                emit signalToolZ(toolZ);
                                cam2ref_tf_tib =  Eigen::Matrix4d::Identity();
                            }
                        }
                    }
                }
            }
        }
    }

    emit signalFiducials(fiducialsDataFemur, fiducialsDataTibia, fiducialsDataTool);

    fiducialsDataFemur.clear();
    fiducialsDataTool.clear();
    fiducialsDataTibia.clear();

    checkMissingTools(foundMarkers);
    foundMarkers.clear();
    markerNames.clear();


}


Eigen::Matrix4d cameraData::getCameraToReferenceTransform(Eigen::Matrix3d &rotationMatrix, const Eigen::Vector3d &translation)
{
    Eigen::Matrix4d transformationMatrix = Eigen::Matrix4d::Identity();
    transformationMatrix.block<3, 3>(0, 0) = rotationMatrix;

    transformationMatrix.block<3, 1>(0, 3) = translation;

    Eigen::Matrix4d inverseTransformationMatrixcamref = transformationMatrix.inverse();

    return inverseTransformationMatrixcamref;

}



Eigen::Matrix4d cameraData::qMatrix4x4ToEigen(const QMatrix4x4& qMatrix)
{
    Eigen::Matrix4d eMatrix;

    // Fill the Eigen matrix with values from QMatrix4x4
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            eMatrix(row, col) = qMatrix(row, col);
        }
    }

    return eMatrix;
}

void cameraData::initBoneTracking(const QJsonObject &jsonObj)
{

    if (jsonObj.contains("RegisteredMarkersList") && jsonObj["RegisteredMarkersList"].isArray())
    {
        QJsonArray markersArray = jsonObj["RegisteredMarkersList"].toArray();
        // Iterate over the array of markers
        for (const QJsonValue& value : markersArray) {
            if (value.isObject())
            {
                QJsonObject markerObj = value.toObject();
                markerNames = markerObj["MarkerName"].toString();

                if(markerNames==QString::number(femurRef))
                {
                    Marker markerF;

                    // Access "Top" and "Bottom" objects
                    if (markerObj.contains("Top") && markerObj["Top"].isObject())
                    {
                        QJsonObject topObj = markerObj["Top"].toObject();

                        // Fill the Top struct
                        markerF.Top.point.x = topObj["point"].toObject()["x"].toDouble();
                        markerF.Top.point.y = topObj["point"].toObject()["y"].toDouble();
                        markerF.Top.point.z = topObj["point"].toObject()["z"].toDouble();

                        markerF.Top.rotation.x = topObj["rotation"].toObject()["x"].toDouble();
                        markerF.Top.rotation.y = topObj["rotation"].toObject()["y"].toDouble();
                        markerF.Top.rotation.z = topObj["rotation"].toObject()["z"].toDouble();
                        markerF.Top.rotation.w = topObj["rotation"].toObject()["w"].toDouble();

                        markerF.Top.angle.ang = topObj["Angle"].toObject()["ang"].toDouble();

                        Eigen::Quaterniond quartenion_bone( markerF.Top.rotation.w, markerF.Top.rotation.x,  markerF.Top.rotation.y,  markerF.Top.rotation.z );

                        Eigen::Vector3d translation_fem(markerF.Top.point.x, markerF.Top.point.y, markerF.Top.point.z);

                        femRefSpace = getTransform(translation_fem, quartenion_bone);

                    }
                }
                if(markerNames==QString::number(tibiaRef))
                {
                    Marker markerT;

                    // Access "Top" and "Bottom" objects
                    if (markerObj.contains("Top") && markerObj["Top"].isObject())
                    {

                        QJsonObject topObj = markerObj["Top"].toObject();

                        // Fill the Top struct
                        markerT.Top.point.x = topObj["point"].toObject()["x"].toDouble();
                        markerT.Top.point.y = topObj["point"].toObject()["y"].toDouble();
                        markerT.Top.point.z = topObj["point"].toObject()["z"].toDouble();

                        markerT.Top.rotation.x = topObj["rotation"].toObject()["x"].toDouble();
                        markerT.Top.rotation.y = topObj["rotation"].toObject()["y"].toDouble();
                        markerT.Top.rotation.z = topObj["rotation"].toObject()["z"].toDouble();
                        markerT.Top.rotation.w = topObj["rotation"].toObject()["w"].toDouble();

                        markerT.Top.angle.ang = topObj["Angle"].toObject()["ang"].toDouble();

                        Eigen::Quaterniond quartenion_bone( markerT.Top.rotation.w, markerT.Top.rotation.x,  markerT.Top.rotation.y,  markerT.Top.rotation.z );

                        Eigen::Vector3d translation(markerT.Top.point.x, markerT.Top.point.y, markerT.Top.point.z);

                        Eigen::Matrix4d tibRefSpace = getTransform(translation, quartenion_bone);

                        Eigen::Matrix4d femRefSpaceInverse = femRefSpace.inverse();

                        tibia2FemurMat = femRefSpaceInverse * tibRefSpace;
                    }
                }

                if(markerNames==QString::number(femurRef))
                {
                    // emit only if femur is visible
                    emit signalTrackTibiaBone(tibia2FemurMat);
                }
            }
        }
        markerNames.clear();
    }
}



Eigen::MatrixXd cameraData::getTransform(const Eigen::Vector3d &position, const Eigen::Quaterniond &rotation)
{
    // Normalize quaternion to ensure valid rotation matrix
    Eigen::Matrix3d tool2cam_rot = rotation.normalized().toRotationMatrix();

    // Prepare the homogeneous transformation matrix
    Eigen::MatrixXd transformation_matrix = Eigen::MatrixXd::Identity(4, 4);
    transformation_matrix.block<3, 3>(0, 0) = tool2cam_rot;
    transformation_matrix.block<3, 1>(0, 3) = position;
    return transformation_matrix;
}

QMatrix4x4 cameraData::readTransMatFromFile(const QString &filePath)
{
    QFile file(filePath);
    QMatrix4x4 transformationMatrix;

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        float matrixValues[16];
        int index = 0;

        while (!in.atEnd()) {
            QString line = in.readLine();
            QStringList values = line.split(' ', QString::SkipEmptyParts);

            for (const QString& value : values) {
                matrixValues[index++] = value.toFloat();
            }
        }
        file.close();

        // Assign the matrix values to QMatrix4x4
        transformationMatrix = QMatrix4x4(matrixValues);
    }
    return transformationMatrix;
}
void cameraData::printData() const
{

}
