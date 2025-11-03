#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <QObject>
#include <iostream>
#include <array>
#include <cmath>
#include <string>
#include <vector>
#include <Eigen/Dense>
#include <AppCommon/vtkincludes.h>
#include <vtkCellLocator.h>
#include <vtkOBBTree.h>
#include <vtkBox.h>
#include <qthread.h>
#include <qdebug.h>
#include <QVector3D>
#include <QVector2D>


struct IntersectionResult {
    double distance;
    double point[3];
};



class Calculations : public QObject
{
    Q_OBJECT
public:
    explicit Calculations(QObject *parent = nullptr);

    void calculateVarusKneeAngle(std::array<double, 3> a, std::array<double, 3> b, std::array<double, 3> c,std::array<double, 3> d, std::array<double, 3> e, std::array<double, 3> f);
    void calculateLaxity(std::array<double, 3> a, std::array<double, 3> b, std::array<double, 3> c, std::array<double, 3> d, double e[3]);
    void calculateFlexionAngle(std::array<double, 3> a, std::array<double, 3> b, std::array<double, 3> c, std::array<double, 3> d);

    QString kneeSide = "L";

signals:

    void signalFlexionAngle(double angleDeg);
    void signalHyperextensionDetected();
    void signalVarusValgusAngle(double angle, std::string type);
    void signalLaxity(double med, double lat);
    void signalIntersection(double medial_start[3], double medial_point[3], double lateral_start[3], double lateral_point[3]);
       void signalFemPlaneNormal(QVector3D planeNormal);
       void signalLines(vtkLineSource* a, vtkLineSource *b);

public slots:

    void slotFemurPolydata(vtkPolyData * fem);

private:

    double m_angleVV = 0.0;
    std::string m_typeVV;
    QVector3D closestMedialPoint;
    QVector3D closestLateralPoint;
    vtkSmartPointer<vtkLineSource> medialLineSource = vtkSmartPointer<vtkLineSource>::New();
    vtkSmartPointer<vtkLineSource> lateralLineSource = vtkSmartPointer<vtkLineSource>::New();

    vtkSmartPointer<vtkPolyData> femPolyData =  vtkSmartPointer<vtkPolyData>::New();
    vtkSmartPointer<vtkOBBTree> obbTree = vtkSmartPointer<vtkOBBTree>::New();
    vtkSmartPointer<vtkCellLocator> cellLocator = vtkSmartPointer<vtkCellLocator>::New();
    QVector3D projectOntoPlane(const QVector3D& vec, const QVector3D& normal);
};

#endif // CALCULATIONS_H
