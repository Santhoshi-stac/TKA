#ifndef BONESIZECALCULATION_H
#define BONESIZECALCULATION_H

#include <QObject>
#include <QMap>
#include <QVector3D>
#include <vtkSmartPointer.h>
#include <vtkPolyData.h>
#include <QObject>
#include <QWidget>
#include <QDebug>
#include "DataStorage/landmarkpoints.h"
#include <QHash>
#include <QLine>
#include <QPainter>
#include <QPaintDevice>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkActor.h>
#include <vtkSmartPointer.h>
#include <vtkSTLReader.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkPolyDataMapper.h>
#include <vtkNamedColors.h>
#include <vtkProperty.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <QVTKOpenGLWidget.h>
#include <vtkLineSource.h>
#include <vtkOutlineFilter.h>
#include <vtkBox.h>
#include <vtkClipPolyData.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkLocator.h>
#include <vtkOBBTree.h>
#include <vtkPoints.h>
#include <vtkCamera.h>
#include <vtkCellLocator.h>
#include <vtkIdList.h>
#include <vtkExtractCells.h>
#include <vtkDataSetMapper.h>
#include <vtkLine.h>
#include <vtkPlane.h>
#include <vtkClipPolyData.h>
#include "bonescaling.h"
#include <vtkImplicitBoolean.h>
#include <vtkSphereSource.h>

//class BoneScaling;
class boneSizeCalculation : public QObject {
    Q_OBJECT
public:
    explicit boneSizeCalculation(QObject *parent = nullptr);
   double x1,y1,z1;
    double x2,y2,z2;
    double x3, y3, z3;
    double x4, y4, z4;
    double x5, y5, z5;
    double x8, y8, z8;
    double x9, y9, z9;
    double x10, y10, z10;
    double x11, y11, z11;
    double xP, yP, zP;
    double xP1, yP1, zP1;
    double xP2, yP2, zP2;
    bool pointsSet = false;
    bool perpendicularSet = false;

    double length;
    double width;
    double length2;
    double width2;

public:

    void landmarkDataSlotFromWorldCoordinatesFemur();
    void landmarkDataSlotFromWorldCoordinatesTibia();
    void setFemurLandmarks(const QVector<WorldLandmarkPoint>& landmarks);
    void setTibiaLandmarks(const QVector<WorldLandmarkPoint>& landmarks);



signals:
    void femurDimensionsCalculated(double length, double width, double height);
    void tibiaDimensionsCalculated(double length, double width, double height);

private:
    QVTKOpenGLWidget *vtkWidget;
    vtkSmartPointer<vtkRenderer> renderer_tka =  vtkSmartPointer<vtkRenderer> ::New();
    vtkSmartPointer<vtkRenderWindow> renderWindow_tka =vtkSmartPointer<vtkRenderWindow>::New();
    vtkSmartPointer<vtkActor> boxActor = vtkSmartPointer<vtkActor>::New();
    //BoneScaling* boneScalingInstance = nullptr;
    QVector<WorldLandmarkPoint> m_femurLandmarks;
     QVector<WorldLandmarkPoint> m_tibiaLandmarks;
};

#endif // BONESIZECALCULATION_H
