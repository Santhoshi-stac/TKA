#ifndef IMPLANTTRANSFORMERS_H
#define IMPLANTTRANSFORMERS_H

#include <QObject>
#include <QWidget>
// VTK headers
#include <vtkSmartPointer.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkAssembly.h>
#include <vtkActor.h>
#include "ImplantPlanesLoader.h"
#include "spdlog.h"

class ImplantTransformers : public QWidget
{
    Q_OBJECT
public:
    explicit ImplantTransformers(QWidget *parent = nullptr);


    ImplantPlanesLoader *m_objload = nullptr;
    //Variables
    vtkSmartPointer<vtkTransform> Transform_Fem = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransformPolyDataFilter> TransformFilter_Fem = vtkSmartPointer<vtkTransformPolyDataFilter>::New();

    vtkSmartPointer<vtkTransform> Transform_Tib = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransformPolyDataFilter> TransformFilter_Tib = vtkSmartPointer<vtkTransformPolyDataFilter>::New();

    vtkSmartPointer<vtkTransform> Transform_SpacerTib = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransformPolyDataFilter> TransformFilterSpacer_Tib = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
//planes
    vtkSmartPointer<vtkTransform> Transform_Fem_plane = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransformPolyDataFilter> TransformFilter_Fem_plane = vtkSmartPointer<vtkTransformPolyDataFilter>::New();

    vtkSmartPointer<vtkTransform> Transform_Tib_plane = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransformPolyDataFilter> TransformFilter_Tib_plane = vtkSmartPointer<vtkTransformPolyDataFilter>::New();

    vtkSmartPointer<vtkTransform> Transform_Tib_plane_flex = vtkSmartPointer<vtkTransform>::New();
    vtkSmartPointer<vtkTransformPolyDataFilter> TransformFilter_Tib_plane_flex = vtkSmartPointer<vtkTransformPolyDataFilter>::New();


    bool firstLoadFA = false;
    bool firstLoadFD = false;
    bool firstLoadFL = false;

    bool firstLoadTA = false;
    bool firstLoadTD = false;
    bool firstLoadTL = false;

    bool firstLoadTSA = false;
    bool firstLoadTSD = false;
    bool firstLoadTSL = false;

    bool firstLoadFA_plane = false;
    bool firstLoadTA_plane = false;

    bool firstloadedflextib = false;

signals:

public slots:
    //Femur
    void SlotOfFemurimplantTransformationsFA(QString, vtkAssembly*, vtkActor*);//modified on 17-1-25
    void SlotOfFemurimplantTransformationsFA_flexion(QString m_Btnname,vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor);

    void SlotOfFemurimplantTransformationsFD(QString, vtkAssembly*, vtkActor*);
    void SlotOfFemurimplantTransformationsFL(QString, vtkAssembly*, vtkActor*);
    //Tibia
    void SlotOfFemurimplantTransformationsTA(QString, vtkAssembly*, vtkActor*); //modified on 13-1-25
    void SlotOfFemurimplantTransformationsTA_flexion(QString m_Btnname,vtkAssembly* tib_ant_Imp_ActorAsse, vtkActor* actor);

    void SlotOfFemurimplantTransformationsTD(QString, vtkAssembly*, vtkActor*);//modified on 17-1-25
    void SlotOfFemurimplantTransformationsTL(QString, vtkAssembly*, vtkActor*);//modified on 17-1-25

    //Tibia
    //    void SlotOfFemurimplantTransformationsTSpacerA(QString,vtkActor*);
    //    void SlotOfFemurimplantTransformationsTSpacerD(QString,vtkActor*);
    //    void SlotOfFemurimplantTransformationsTSpacerL(QString,vtkActor*);

    //femur plane
    void SlotOfFemurPlaneTransformationsFA(QString m_Btnname,vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor);
    void SlotOfFemurPlaneTransformationsFA_flexion(QString m_Btnname, vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor);


    void SlotOfTibiaPlaneTransformationsTA(QString m_Btnname,vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor);
    void SlotOfTibiaPlaneTransformationsTA_flexion(QString m_Btnname,vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor);



};

#endif // IMPLANTTRANSFORMERS_H
