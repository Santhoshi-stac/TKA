#ifndef CAMERADATA_H
#define CAMERADATA_H

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QList>
#include <QMap>
#include <QVariant>
#include <QDebug>
#include <string>
#include <vector>
#include <Eigen/Dense>
#include <QMatrix4x4>
#include "AppCommon/fiducialstruct.h"
#include <QDir>
#include <iostream>
#include <QElapsedTimer>
#include <QMessageBox>

#include <QTime>


class cameraData: public QObject
{
    Q_OBJECT
public:
    cameraData();
public:
    QString queryType;
    QString version;
    bool isCameraDataObtained;
    int connectionStatusFromcam;
    bool isShockObtained;
    int InitialisationStatus;
    float cameraTilt;
    float timeStamp;
    float TotalTimeElapsed;

    QMatrix4x4 transformMatF;
    QMatrix4x4 transformMatT;

    QVector4D transformedPoint;

//    struct Point {
//        double x;
//        double y;
//        double z;
//    };


//    // Rotation Struct to represent quaternion (x, y, z, w)
//    struct Rotation {
//        double x;
//        double y;
//        double z;
//        double w;
//    };

//    // Angle Struct to represent angle value
//    struct Angle {
//        double ang;
//    };

//    // Top and Bottom Structs to represent the top and bottom parts of the markers
//    struct TopBottom {
//        Point point;
//        Point point1;
//        Point point2;
//        Point point3;
//        Point point4;
//        Point point5;
//        Point point6;
//        Point scale;
//        Rotation rotation;
//        Angle angle;
//    };

//    // Fiducial Struct to represent each fiducial in the FiducialList


//    // Marker Struct to represent each marker in the RegisteredMarkersList
//    struct Marker {
//        QString MarkerName;
//        QString ErrorStatus;
//        double ErrorValue;
//        TopBottom Top;
//        TopBottom Bottom;
//        std::vector<Fiducial> FiducialList;
//        std::vector<Point> MarkerBallsList;
//    };


    struct Point {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
    };

    struct Rotation {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
        double w = 1.0;  // Often default to unit quaternion
    };

    struct Angle {
        double ang = 0.0;
    };

    struct TopBottom {
        Point point = {};
        Point point1 = {};
        Point point2 = {};
        Point point3 = {};
        Point point4 = {};
        Point point5 = {};
        Point point6 = {};
        Point scale = {};
        Rotation rotation = {};
        Angle angle = {};
    };

    struct Fiducial {
        Point position = {};
    };

    struct Marker {
        QString MarkerName;
        QString ErrorStatus;
        double ErrorValue = 0.0;
        TopBottom Top = {};
        TopBottom Bottom = {};
        std::vector<Fiducial> FiducialList = {};
        std::vector<Point> MarkerBallsList = {};
    };


    // RegisteredMarkersList Struct to represent the whole list of markers
    struct RegisteredMarkersList {
        std::vector<Marker> markers;
    };





    Eigen::Matrix4d cam2ref_tf_fem; /*=  Eigen::Matrix4d::Identity();*/
    Eigen::Matrix4d cam2ref_tf_tib;/* =  Eigen::Matrix4d::Identity();*/
    QString m_qstrAnatomy = "Femur";

    QList<QMap<QString, float>> registeredMarkerData; // List of dictionaries
    QList<QMap<QString, QVariant>> fiducialList;      // List of dictionaries for fiducial data
    //    QList<float> fiducialDataList;
    QList<QList<double> > fiducialDataList;
    // Function to parse JSON and populate member variables
    void fromJson(const QJsonObject &jsonObj);

    // Function to print or debug the data (optional)
    void printData() const;// List of floats
    int getInitialisationStatus() const;
    void setInitialisationStatus(int value);
    float getTotalTimeElapsed() const;
    void setTotalTimeElapsed(float value);
    float getTimeStamp() const;
    void setTimeStamp(float value);
    float getCameraTilt() const;
    void setCameraTilt(float value);
    bool getIsShockObtained() const;
    void setIsShockObtained(bool value);
    int getConnectionStatusFromcam() const;
    void setConnectionStatusFromcam(int value);
    bool getIsCameraDataObtained() const;
    void setIsCameraDataObtained(bool value);
    QString getVersion() const;
    void setVersion(const QString &value);
    QString getQueryType() const;
    void setQueryType(const QString &value);
    bool markerOnceTaken=false;
    QMatrix4x4 readTransMatFromFile(const QString &filePath);
    Eigen::Matrix4d qMatrix4x4ToEigen(const QMatrix4x4& qMatrix);


    int femurRef;
    int tibiaRef;
    int toolID;

    void initBoneTracking(const QJsonObject &jsonObj);
    void setAnatomy(const QString& anatomy);
    //void checkslot();
 // In cameraData.cpp


signals:
    void trackCoordinateRefSpace(Eigen::Vector4d);

    void signalTrackToolF(Eigen::Matrix4d m, Eigen::Vector4d point);
    void signalTrackToolT(Eigen::Matrix4d m, Eigen::Vector4d point);
    void signalTrackTibiaBone(Eigen::Matrix4d m);
    void signalHipdata(double, double, double, Eigen::Quaterniond quartenion_bone);
    void signalMarkerPositionHip(const QList<double> &markerPosition);

    void refmarkerCoordMat(Eigen::Matrix4d);
    void signalFiducialsFemurRef(const QList<QVariantMap>& fiducialsData);
    void signalFiducialsTibiaRef(const QList<QVariantMap>& fiducialsData);
    void signalFiducialsTool(const QList<QVariantMap>& fiducialsData);

    void signalToolNotFound(bool);
    void signalFemurRefNotFound(bool);
    void signalTibiaRefNotFound(bool);

    void signalFRefZ(double);
    void signalTRefZ(double);
    void signalToolZ(double);

    void signalFiducials(const QList<QVariantMap>& a, const QList<QVariantMap>& b, const QList<QVariantMap>& c);
    void signalSliderPos(double, double, double);

    void signalDivotFemur(Eigen::Vector4d point, Eigen::Matrix4d d);
    void signalDivotTibia(Eigen::Vector4d point, Eigen::Matrix4d d);


public slots:
    void slotAnatomy(QString a);


private:
    double divotF[3];
    double divotT[3];

    Eigen::Matrix4d getCameraToReferenceTransform(Eigen::Matrix3d &rotationMatrix, const Eigen::Vector3d &translation);
    QList<QVariantMap> findFiducials( QJsonObject markerObj);
    void checkMissingTools(QSet<QString> foundMarkers);
    QString markerNames;
    Eigen::MatrixXd getTransform(const Eigen::Vector3d &position, const Eigen::Quaterniond &rotation);

     // declaring eigen matrices here to optimise code

     Eigen::Matrix3d rotationMatrix_bone = Eigen::Matrix3d::Identity();
     QSet<QString> foundMarkers;
     QList<QVariantMap>  fiducialsDataTool;
     QList<QVariantMap>  fiducialsDataFemur;
     QList<QVariantMap>  fiducialsDataTibia;

    Eigen::Matrix4d femRefSpace= Eigen::Matrix4d::Identity();
Eigen::Matrix4d tibia2FemurMat = Eigen::Matrix4d::Identity();

};

#endif // CAMERADATA_H
