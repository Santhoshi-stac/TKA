#ifndef HIPCENTERUI_IMGLESS_H
#define HIPCENTERUI_IMGLESS_H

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
#include <vtkGlyph3DMapper.h>
#include <vtkTransform.h>
#include <vtkAxesActor.h>
#include <AppCommon/fiducialstruct.h>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <vtkCornerAnnotation.h>
#include "spdlog.h"
#include <AppCommon/fiducialstruct.h>

class HipCenterUI_imgless : public QWidget
{
    Q_OBJECT
public:
    explicit HipCenterUI_imgless(QWidget *parent = nullptr);

    QString serverIP;
    int serverPort;
double hipPt[3];
int m_collectedPts = 0;
double distanceThreshold;

    QVTKOpenGLNativeWidget *m_hipvtkWidget;
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_openGlRenWin = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    vtkNew<vtkRenderer> m_hipvtkRenderer;

    QString m_hipConnectStat;

    void drawHipCenterUI();
    void colorHipCenterpoint(double x, double y, double z);
    void clearHipCenterScene();

    vtkSmartPointer<vtkTextActor> hipCenterMLabel = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> hipCenterLLabel = vtkSmartPointer<vtkTextActor>::New();
 vtkSmartPointer<vtkTextActor> hipCenterALabel = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor>hipCenterPLabel = vtkSmartPointer<vtkTextActor>::New();    
	int numberofCollectedPtsHip = 0;
    QString kneeSide = "L";

    vtkNew<vtkCornerAnnotation> txtL;
    vtkNew<vtkCornerAnnotation> txtM;



signals:
    void signalNumHipPtsCollected(int no, bool isdone );
    void sendWorldCoordinates(double pt[3], int m_thumbnailID, QString landmrkNme, QString anatomy);
    void hipcenterSignalDone(int windowID, int landmarkID, QString anatomy, bool status);
void signalClearProgress();

public slots:
//    void slotErrorHip(double error);
    void slotMarkerPositionHip(const QList<double> &markerPosition);
    void slotHipCenterDone( QList<double> hipcenter);
    void slotConnectionStatus(QString c);
    void slotSelKnee(const QString qstrSelKnee);

   void slotPlotFilteredPts(Eigen::MatrixXd mat);



private:
   QList<double> m_prevPositionHip;

    bool once = false;
    int maxPtCount = 10;
    const int numSegments = 16;
    const int radius = 150;
    int m_landmarkIndex = 1;
    QString m_regUiLandmarkName = "Hip Centre";
    bool m_isFirstValueReceived = false;
    QMap<int, int> selectedCellsHip;
    QList<double> m_firstPositionHip;

    double m_hipError; // hip center error value
    double m_hipMarkerPos[3]; // hip center marker position;
    double m_hipMarkerPosTst[3]; // hip center marker position;

    vtkNew<vtkDoubleArray> cellValues;
    vtkSmartPointer<vtkCellLocator> cellLocator = vtkSmartPointer<vtkCellLocator>::New();
    vtkNew<vtkLookupTable> lut;

    vtkSmartPointer <vtkActor> m_hipMarkerActor2 =  vtkSmartPointer <vtkActor>::New();
//    vtkSmartPointer<vtkTextActor> hipErrorTextActor = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> textActorhip = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkActor> greenCircle = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> fillActor = vtkSmartPointer<vtkActor>::New();

    vtkSmartPointer<vtkPolyData>   ptpoly ;
    vtkSmartPointer<vtkPoints>  pt ;

    vtkSmartPointer<vtkPolyData>   ptpoly1 ;
    vtkSmartPointer<vtkPoints>  pt1 ;


void saveHipMarkerPoint(const QList<double> &point)
{
    QFile file("hip_marker_points.txt"); // or use an absolute path

    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << point[0] << " " << point[1] << " " << point[2] << "\n";
        file.close();
    }
}


};

#endif // HIPCENTERUI_IMGLESS_H
