#ifndef VISALISEAXIS_H
#define VISALISEAXIS_H

#include <QWidget>
#include <vtkLineSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkSmartPointer.h>
#include <vtkProperty.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkPlaneSource.h>
#include <qdebug.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkPolygon.h>
#include <iostream>
#include <array>
#include <vtkSphereSource.h>

class VisaliseAxis : public QWidget
{
    Q_OBJECT
public:
    explicit VisaliseAxis(QWidget *parent = nullptr);

    vtkSmartPointer<vtkActor> DrawLine( double point1[3],
                                        double point2[3],
                                        double color[3]);

    vtkSmartPointer<vtkActor> DrawPerpendicularLineToPlane(vtkSmartPointer<vtkPlaneSource> planeSource,
                                                         double point[3]);

    vtkSmartPointer<vtkActor> DrawParallelLineToPlane(double inputPoints[3],
                                                      double mainLineP1[3], double mainLineP2[3],
                                                      vtkSmartPointer<vtkPlaneSource> plane);

    vtkSmartPointer<vtkActor> CreatePlaneActor( double point1[3],  double point2[3], double width);

    vtkSmartPointer<vtkPlaneSource> drawAnteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1,
                                                                   vtkSmartPointer<vtkPlaneSource> plane2,
                                                                   double implantXlength, double implantYlength,
                                                                   vtkRenderer* renderer);

    vtkSmartPointer<vtkPlaneSource> drawPosteriorDistalChamferPlane(vtkSmartPointer<vtkPlaneSource> plane1,
                                                                    vtkSmartPointer<vtkPlaneSource> plane2);

    void plotActor(vtkPolyData* data, vtkRenderer* ren,  int color[3]);

    std::array<double, 3> CalculatePoint(double point1[3], double point2[3], double distance);

    double calulateRotAngle(double p1[3], double p2[3]);

signals:

public slots:


private:

    double impThick_ant = -8.1; // 10.1
    double impThick_antCham = -10.7;
    double impThick_dist = -9.9;
    double impThick_postCham = -10.7;
    double impThick_post = -11.1;

    double impLength_ant = 30;
    double impLength_antCham = 17.6; // 25/root2
    double impLength_dist = 21;
    double impLength_postCham = 8.48; // 12/root2
    double impLength_post = 23;

    double impAngle_ant = 45;
    double impAngle_dist = 45;

    int red[3] = {1,0,0};
    int green[3] = {0,1,0};
    int blue[3] = {0,0,1};

};

#endif // VISALISEAXIS_H
