#ifndef BONESCALING_H
#define BONESCALING_H

#include <QObject>
#include <QWidget>
#include <vtkSmartPointer.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkNamedColors.h>
#include <vtkProperty.h>
#include <vtkSTLReader.h>
#include <vtkSTLWriter.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkMatrix4x4.h>
#include <vtkLineSource.h>
#include <vtkMath.h>
#include <QMap>
#include <QVector3D>
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <cmath>
#include <iostream>
#include <QFile>
#include <QDomDocument>
#include <QDebug>
#include <QString>
#include <QMap>
#include <QVector3D>
#include <QDir>
#include <AppCommon/fiducialstruct.h>
#include <iostream>
#include <array>
#include <cmath>
#include <string>
#include <vector>

class BoneScaling : public QObject
{
    Q_OBJECT
public:
    explicit BoneScaling(QObject *parent = nullptr);

    double ComputeLength(std::array<double, 3> p1, std::array<double, 3> p2) {
        return sqrt(vtkMath::Distance2BetweenPoints(p1.data(), p2.data()));
    }

    //santhoshi
//    std::vector<int> m_femurCaptured;
//    std::vector<int> m_tibiaCaptured;
    QVector<int> m_femurImagelessCaptured;
    QVector<int> m_tibiaImagelessCaptured;


//    vtkSmartPointer<vtkPolyData> ScaleBoneTib(vtkSmartPointer<vtkPolyData> sourceBone, vtkTransform* fin);
//    vtkSmartPointer<vtkPolyData> ScaleBoneFem(vtkSmartPointer<vtkPolyData> sourceBone, vtkTransform* fin);
//    void readDummyValuesFem( QVector<ImageLandmarkPoint> fem);
//    void readDummyValuesTib( QVector<ImageLandmarkPoint> fem);

    vtkSmartPointer<vtkActor> scaledactor =  vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> scaledactorTibia =  vtkSmartPointer<vtkActor>::New();

     QVector<WorldLandmarkPoint> worldlandmarkPointsFemur_imgless_init;
     QVector<WorldLandmarkPoint> worldlandmarkPointsTibia_imgless_init;
     QVector<WorldLandmarkPoint> worldlandmarkPointsFemur_imgless;
     QVector<WorldLandmarkPoint> worldlandmarkPointsTibia_imgless;
     QVector<ImageLandmarkPoint> imageLandmarkPointsFemur_imgless;
     QVector<ImageLandmarkPoint> imageLandmarkPointsTibia_imgless;

//     QVector3D GetSTLCenter(vtkSmartPointer<vtkPolyData> polyData);
     vtkSmartPointer<vtkPolyData> MoveModelToDummyCenter(
         vtkSmartPointer<vtkPolyData> scaledModel,
         const QVector3D& dummyCenter);

//     void readRegValuesFem( QVector<WorldLandmarkPoint> fem);
//     void readRegValuesTib( QVector<WorldLandmarkPoint> tib);

     void writeImageCoordinatesToStruct(int m_thumbnailID, QString landmarkName, QString m_anatomy, double pts[3]);
     void writeWorldCoordinatesToStruct(double pt[3], int m_thumbnailID, QString landmarkName,  QString m_anatomy);

    vtkSmartPointer<vtkTransform> scaleTransform_femur = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransform> scaleTransform_tibia = vtkSmartPointer<vtkTransform>::New();

//    std::array<double, 3> reg_hipCenter = {0,0,0};
//    std::array<double, 3> reg_f_kneecenter = {0,0,0};
//    std::array<double, 3> reg_f_medEpiCond = {0,0,0};
//    std::array<double, 3> reg_f_latEpiCond = {0,0,0};
//    std::array<double, 3> reg_f_meddist = {0,0,0};
//    std::array<double, 3> reg_f_latdist = {0,0,0};
//    std::array<double, 3> reg_f_medpost = {0,0,0};
//    std::array<double, 3> reg_f_latpost = {0,0,0};


//    std::array<double, 3> reg_t_kneecenter = {0,0,0};
//    std::array<double, 3> reg_t_medMall = {0,0,0};
//    std::array<double, 3> reg_t_latMall = {0,0,0};
//    std::array<double, 3> reg_t_medPlat = {0,0,0};
//    std::array<double, 3> reg_t_latPlat = {0,0,0};
//    std::array<double, 3> reg_t_tub = {0,0,0};
//    std::array<double, 3> reg_t_anklecenter = {0,0,0};
    void writeWorldCoordinatesToStruct_mostDistal(double pt[3], int m_thumbnailID, QString landmarkName, QString m_anatomy);

signals:

     void signalPointTransform(QVector<ImageLandmarkPoint> imageLandmarkPointsFemur,  QVector<WorldLandmarkPoint> worldlandmarkPointsFemur, QString m_anatomy);

public slots:


private:



//     std::array<double, 3> ct_hipCenter = {0,0,0};
//     std::array<double, 3> ct_f_kneecenter = {0,0,0};
//     std::array<double, 3> ct_f_medEpiCond = {0,0,0};
//     std::array<double, 3> ct_f_latEpiCond = {0,0,0};
//     std::array<double, 3> ct_t_kneecenter = {0,0,0};
//     std::array<double, 3> ct_t_medMall = {0,0,0};
//     std::array<double, 3> ct_t_latMall = {0,0,0};
//     std::array<double, 3> ct_t_medPlat = {0,0,0};
//     std::array<double, 3> ct_t_latPlat = {0,0,0};
//     std::array<double, 3> ct_t_tub = {0,0,0};
//     std::array<double, 3> ct_t_anklecenter = {0,0,0};
};

#endif // BONESCALING_H
