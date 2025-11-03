#ifndef GAPBALVISUALISATION_H
#define GAPBALVISUALISATION_H

#include <QObject>
#include <QVTKOpenGLNativeWidget.h>
#include <QWidget>
#include <QDebug>
#include <QDir>



//#include <vtkActor.h>
//#include <qcheckbox.h>
//#include <qdir.h>
//#include <qgroupbox.h>
//#include <vtkAxesActor.h>
//#include <vtkCamera.h>
//#include <vtkMarchingCubes.h>
//#include <vtkProperty.h>
//#include <vtkRenderWindow.h>
//#include <vtkRenderer.h>
//#include <vtkSTLReader.h>
//#include <vtkPolyDataMapper.h>
//#include <vtkActor.h>
//#include <vtkLine.h>
//#include <QHBoxLayout>
//#include <QVBoxLayout>
//#include <QPushButton>
//#include <QLabel>
//#include <QComboBox>
//#include <QSpinBox>
//#include <vtkSphereSource.h>
//#include <vtkTransform.h>
//#include <vtkPointSource.h>
//#include <vtkTransformPolyDataFilter.h>
//#include <vtkVoxelModeller.h>
//#include <vtkImplicitModeller.h>
//#include <vtkTransformFilter.h>
//#include <vtkBooleanOperationPolyDataFilter.h>
//#include <vtkSurfaceReconstructionFilter.h>
//#include <vtkCenterOfMass.h>
//#include <vtkLineSource.h>
//#include <vtkTriangleFilter.h>
//#include <vtkCleanPolyData.h>
//#include <vtkFillHolesFilter.h>
//#include <vtkPolyDataMapper2D.h>
//#include <vtkSmoothPolyDataFilter.h>
//#include <vtkPoints.h>
//#include <vtkCellArray.h>
//#include <vtkPolyLine.h>
//#include <vtkPolyData.h>
//#include <vtkActor2D.h>
//#include <vtkProperty2D.h>
//#include <vtkCoordinate.h>
//#include <qtemporaryfile.h>
//#include <vtkPlaneSource.h>
//#include <QComboBox>
//#include <QWidget>
//#include <vtkCleanPolyData.h>
//#include <vtkFillHolesFilter.h>
//#include <vtkLineSource.h>
//#include <vtkPlaneSource.h>
//#include <vtkSmartPointer.h>
//#include <vtkSTLReader.h>
//#include <vtkActor.h>
//#include <QPushButton>
//#include <QLabel>
//#include <vtkTransformPolyDataFilter.h>
//#include <vtkTriangleFilter.h>
//#include <vtkPlane.h>
//#include <vtkClipPolyData.h>
//#include <vtkPolyDataNormals.h>
//#include <vtkMatrix4x4.h>
//#include <QDebug>
//#include "configmanager.h"
//#include <vtkAssembly.h>
//#include <vector>
//#include <vtkErrorCode.h>
//#include <vtkCutter.h>
//#include <vtkImplicitBoolean.h>
//#include <vtkClipPolyData.h>
//#include <vtkFeatureEdges.h>
//#include <vtkPlane.h>
//#include <vtkTransformPolyDataFilter.h>
//#include <vtkPlaneSource.h>
//#include <vtkMath.h>
//#include <QFile>
//#include <vtkCallbackCommand.h>
//#include <vtkNamedColors.h>
////Femur_Planes_Santhoshi
//#include <vtkPoints.h>
//#include <vtkCellArray.h>
//#include <vtkPolyData.h>
//#include <vtkLinearExtrusionFilter.h>
//#include <vtkPolyDataMapper.h>
//#include <vtkProperty.h>
//#include <vtkCubeSource.h>
//#include <vtkLineSource.h>
//#include <vtkCleanPolyData.h>
//#include <vtkSTLReader.h>
//#include <vtkFillHolesFilter.h>
//#include <vtkTransform.h>
//#include <vtkGenericOpenGLRenderWindow.h>
//#include <vtkMath.h>
//#include <vtkSphereSource.h>
//#include <vtkActor.h>
//#include <vtkRenderer.h>
//#include <vtkBooleanOperationPolyDataFilter.h>
//#include <vtkAppendPolyData.h>
//#include <vtkPropCollection.h>
//#include <vtkProp3DCollection.h>
//#include <qdebug.h>



#include <vtkSTLReader.h>
#include <vtkNamedColors.h>
#include <vtkPolyDataMapper.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkCamera.h>
#include <vtkProperty.h>
#include <vtkTransform.h>
#include <vtkAxesActor.h>
#include <vector>
#include <array>
#include "spdlog.h"

class GapBalVisualisation : public QWidget
{
    Q_OBJECT
public:
    explicit GapBalVisualisation(QWidget *parent = nullptr);





    bool m_bpatientfirsttime;
    bool imagelessregdone;
    int gapbalclickcount=0;

    void loadstl();


    void setActors(vtkActor* actor1, vtkActor* actor2,
                   vtkActor* actor3, vtkActor* actor4,
                   vtkActor* actor5, vtkActor* actor6);


    void setRenderers(vtkRenderer* ren1, vtkRenderer* ren2,
                   vtkRenderer* ren3);

//    QString femur_imageless_stl;
//    QString tibia_imageless_stl;
//    QString femur_imagebased_stl;
//    QString tibia_imagebased_stl;

    vtkSmartPointer<vtkRenderer> m_pvtkRenderer1 = vtkSmartPointer<vtkRenderer>::New();
    vtkSmartPointer<vtkRenderer> m_pvtkRenderer2 = vtkSmartPointer<vtkRenderer>::New();
    vtkSmartPointer<vtkRenderer> m_pvtkRenderer3 = vtkSmartPointer<vtkRenderer>::New();

    vtkSmartPointer<vtkActor> m_pvtkActor1 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_pvtkActor2 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_pvtkActor3 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_pvtkActor4 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_pvtkActor5 = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> m_pvtkActor6 = vtkSmartPointer<vtkActor>::New();





public slots:
    void slotpatientfirsttime(bool firsttime);
    void slotimagelessreg(bool firsttime);

private:

    vtkSmartPointer<vtkNamedColors> colors = vtkSmartPointer<vtkNamedColors>::New();



    vtkSmartPointer<vtkPolyDataMapper> mapper1 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper2 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper3 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper4 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper5 = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkPolyDataMapper> mapper6 = vtkSmartPointer<vtkPolyDataMapper>::New();

    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFilter1 = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFilter2 = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFilter3 = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFilter4 = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFilter5 = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
    vtkSmartPointer<vtkSmoothPolyDataFilter> smoothFilter6 = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();





};

#endif // GAPBALVISUALISATION_H
