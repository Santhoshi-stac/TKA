#ifndef HIPCENTERUI_H
#define HIPCENTERUI_H

#include <QObject>
#include <QWidget>

#include <QVTKOpenGLWidget.h>
#include <QVTKOpenGLNativeWidget.h>
#include <QVector3D>
#include <QMatrix4x4>
#include <QHBoxLayout>
#include <QFile>
#include <QDebug>
#include <QDomDocument>
#include <iostream>
#include <vector>
#include <QTimer>

#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkSmartPointer.h>
#include <vtkDICOMImageReader.h>
#include <vtkMarchingCubes.h>
#include <vtkActor.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkProperty.h>
#include <vtkStripper.h>
#include <vtkDataSetMapper.h>
#include <vtkPolyDataConnectivityFilter.h>
#include <vtkLookupTable.h>
#include <vtkNamedColors.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkSphereSource.h>
#include <vtkLandmarkTransform.h>

#include <vtkCoordinate.h>
#include <vtkOrientationMarkerWidget.h>
#include <vtkOBJReader.h>
#include <vtkCellArray.h>
#include <vtkPolyLine.h>
#include <vtkPolyDataMapper2D.h>

#include <vtkCommand.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkAssembly.h>
#include <vtkPropPicker.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkSTLReader.h>
#include <vtkXMLDataElement.h>
#include <vtkXMLUtilities.h>

#include <vtkTriangleFilter.h>
#include <vtkCleanPolyData.h>
#include <vtkFillHolesFilter.h>
#include <vtkAssembly.h>
#include <vtkTransformPolyDataFilter.h>

#include <vtkStructuredGridGeometryFilter.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkLine.h>
#include <vtkStructuredGrid.h>

#include <vtkGlyph3D.h>
#include <vtkSphereSource.h>
#include <QMatrix4x4>

#include <vtkRegularPolygonSource.h>
#include <vtkLineSource.h>
#include <vtkIterativeClosestPointTransform.h>

//deepak
#include <vtkBoundingBox.h>
#include <vtkCubeSource.h>
#include <vtkBoxWidget2.h>
#include <vtkBoxRepresentation.h>

#include <vtkExtractGeometry.h>
#include <vtkBox.h>
#include <vtkGeometryFilter.h>
#include <vtkClipPolyData.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkAppendPolyData.h>
#include <vtkPointLocator.h>
#include <vtkCleanPolyData.h>
#include <vtkImplicitBoolean.h>
#include <vtkCamera.h>

#include <vtkDoubleArray.h>
#include <vtkCellData.h>
#include <vtkPointData.h>
#include <vtkCellLocator.h>
#include <vtkCellLocator.h>
#include <vtkOpenGLPolyDataMapper.h>
#include "vtkPolyDataNormals.h"

#include "vtkTextActor3D.h"
#include "vtkAnnotatedCubeActor.h"

#include <Eigen/Dense>

#include "Registration/hipcenterapi.h"

class HipCenterUI : public QWidget
{
    Q_OBJECT
public:
    explicit HipCenterUI(QWidget *parent = nullptr);

    hipcenterapi* m_objHipCenterApi;

    QString serverIP;
    int serverPort;

    QVTKOpenGLNativeWidget *m_hipvtkWidget;
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_openGlRenWin = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    vtkNew<vtkRenderer> m_hipvtkRenderer;

    QString m_hipConnectStat;
    QTimer* timerHip;

    void drawHipCenterUI();
    void executeHipCollection();
    void colorHipCenterpoint(double x, double y, double z);
    void clearHipCenterScene();

signals:
    void signalNumHipPtsCollected(int );
    void sendWorldCoordinates(double pt[3], int m_thumbnailID, QString landmrkNme, QString anatomy);


public slots:
    void slotErrorHip(double error);
    void slotMarkerPositionHip(const QList<double> &markerPosition);
    void slotHipCenterDone(QList<double> hipcenter);
    void slotConnectionStatus(QString c);

private:

    const int numSegments = 16;
    const int radius = 200;

    int m_landmarkIndex = 1;
    QString m_regUiLandmarkName = "Hip Centre";
    bool m_isFirstValueReceived = false;
    QMap<int, int> selectedCellsHip;
    int numberofCollectedPtsHip = 0;
    QList<double> m_firstPositionHip;

    double m_hipError; // hip center error value
    double m_hipMarkerPos[3]; // hip center marker position;

    std::vector<vtkSmartPointer<vtkPoints>> markerPtsFromHipApi;

    vtkNew<vtkDoubleArray> cellValues;
    vtkSmartPointer<vtkCellLocator> cellLocator = vtkSmartPointer<vtkCellLocator>::New();
    vtkNew<vtkLookupTable> lut;

    vtkSmartPointer <vtkActor> m_hipMarkerActor2 =  vtkSmartPointer <vtkActor>::New();
    vtkSmartPointer<vtkTextActor> hipErrorTextActor = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> textActorhip = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkActor> greenCircle = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> fillActor = vtkSmartPointer<vtkActor>::New();
};

#endif // HIPCENTERUI_H
