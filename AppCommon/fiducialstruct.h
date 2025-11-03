#ifndef FIDUCIALSTRUCT_H
#define FIDUCIALSTRUCT_H



#include <QString>
#include <QMap>
#include <vtkSmartPointer.h>
#include <vtkPolyData.h>


/// defining thumbnail names
#define F_HIPCENTER 1
#define F_KNEECENTER 2
#define F_MED_EPI 3
#define F_LAT_EPI 4
#define F_MED_DIST 5
#define F_LAT_DIST 6
#define F_MED_POST 7
#define F_LAT_POST 8
#define F_ANT_CORTEX 9
#define F_WHITESIDE_LINE 10

#define T_KNEECENTER 1
#define T_MED_MALL 4
#define T_LAT_MALL 5
#define T_MED_PLAT 2
#define T_LAT_PLAT 3
#define T_TUB 6
#define T_PCL 7
#define T_AP_AXIS 8




enum F_SURFACE_REG {
    F_SURF_REG_1 = 11,
    F_SURF_REG_2,
    F_SURF_REG_3,
    F_SURF_REG_4,
    F_SURF_REG_5
};


enum T_SURFACE_REG {
    T_SURF_REG_1 = 9,
    T_SURF_REG_2,
    T_SURF_REG_3,
};




struct Point {
    double x;
    double y;
    double z;
};

struct Fiducial {
    Point point;
    bool status;
    double radius;
};



struct WorldLandmarkPoint {
    QString landmarkName;
    int thumbnailID;
    double coordinates[3];
};

struct ImageLandmarkPoint {
    QString landmarkName;
    int thumbnailID;
    double coordinates[3];
};

struct Point3D {
    double x, y, z;
};


struct LandmarkData {
    double direction[3];
    double anglex, angley, anglez;
};

struct AnatomyLandmarks {
    QMap<QString, LandmarkData> femurLandmarks;
    QMap<QString, LandmarkData> tibiaLandmarks;
};

struct PointData {
    QString boneName;
    int anatomyID;
    QString anatomy;
    double x, y, z;
};



struct FemurPlanes {
    vtkSmartPointer<vtkPolyData> distal;
    vtkSmartPointer<vtkPolyData> posterior;
    vtkSmartPointer<vtkPolyData> posteriorChamfer;
    vtkSmartPointer<vtkPolyData> anterior;
    vtkSmartPointer<vtkPolyData> anteriorChamfer;
};



////// For the points getting tracked
//static constexpr int minimumRequiredFrames = 200;
//static constexpr int maximumHipPoints =1000;
//static constexpr double minimumHipError=0.1;
//static constexpr double distanceThreshold=0.5 ;



#endif // FIDUCIALSTRUCT_H
