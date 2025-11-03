#ifndef BONERESECTION_H
#define BONERESECTION_H


#include <AppCommon/vtkincludes.h>
#include <vtkClipClosedSurface.h>
#include <qvector3d.h>
#include <vtkPlanes.h>
#include <vtkDoubleArray.h>
#include <QDebug>
#include <vtkPLinearExtrusionFilter.h>
#include <vtkImplicitPolyDataDistance.h>
#include <vtkImplicitBoolean.h>
#include <vtkCleanPolyData.h>
#include <vtkPlaneCollection.h>
#include <vtkProp3DCollection.h>

class BoneResection
{
public:
    BoneResection();


    std::vector<vtkSmartPointer<vtkActor>> ImplantActors;
    std::vector<vtkSmartPointer<vtkAssembly>> ImplantPlaneActors;
    vtkSmartPointer<vtkAssembly> FemurPlanes;
    vtkSmartPointer<vtkAssembly> TibiaPlanes;
    vtkSmartPointer<vtkTransform> femurPlaneTransform;
    vtkSmartPointer<vtkTransform> tibiaPlaneTransform;
    vtkSmartPointer<vtkActor> clipBoneWithPlane(vtkSmartPointer<vtkPolyDataAlgorithm> reader,
                                                const QVector3D& planeCenter,
                                                const QVector3D& planeNormal
                                                );

    vtkSmartPointer<vtkPlane> femurClipPlane = vtkSmartPointer<vtkPlane>::New();
    vtkSmartPointer<vtkClipClosedSurface> femurClipper = vtkSmartPointer<vtkClipClosedSurface>::New();

    std::vector<vtkVector3d> GetCentersOfPlanesInAssembly(vtkAssembly* assembly);

    vtkSmartPointer<vtkActor> clipFemurWithPlanes( const std::vector<vtkSmartPointer<vtkPlaneSource>>& planeSources, vtkPolyData* femurpolydata);
    //void UpdatePlaneSourcesTransform(vtkAssembly* fem_ant_Imp_ActorAssem);
    QVector3D femurPlaneCenter;
    QVector3D tibiaPlaneCenter;



};

#endif // BONERESECTION_H
