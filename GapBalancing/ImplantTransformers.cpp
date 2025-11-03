
#include "ImplantTransformers.h"
#include <vtkSmartPointer.h>
#include <vtkSTLReader.h>
#include <vtkPlaneSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkMath.h>
#include <vtkAxesActor.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <qjsonobject.h>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <vtkCutter.h>
#include <vtkOutlineSource.h>
#include <vtkNamedColors.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkMatrix4x4.h>
#include <vtkplane.h>
#include <QDebug>
#include <vtkProperty.h>
#include <vtkFeatureEdges.h>
#include <QObject>
#include <QWidget>
#include <qdebug.h>
#include <qdir.h>
#include <iostream>
#include <array>
#include "vtkAxesActor.h"
#include <vtkSmartPointer.h>
#include <vtkSTLReader.h>
#include <vtkPlaneSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkMath.h>
#include <vtkAxesActor.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <qjsonobject.h>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <vtkCutter.h>
#include <vtkOutlineSource.h>
#include <vtkNamedColors.h>
#include <vtkTextActor.h>
#include <vtkTextProperty.h>
#include <vtkMatrix4x4.h>
#include <vtkplane.h>

#include <vtkAssembly.h>
#include <vtkAbstractPropPicker.h>  // Or any other relevant VTK headers
#include <vtkTransformPolyDataFilter.h>
#include <vtkCubeSource.h>

#include "vtkClipPolyData.h"
#include "ImplantPlanesLoader.h"

ImplantTransformers::ImplantTransformers(QWidget *parent)
    : QWidget{parent}
{
    SPDLOG_INFO("ImplantTransformers ");
    m_objload = new ImplantPlanesLoader();

}

//******************Femoral Component************************************
//Anterior Femur rotation and translations
void ImplantTransformers::SlotOfFemurimplantTransformationsFA(QString m_Btnname,vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor)
{
      SPDLOG_INFO("SlotOfFemurimplantTransformationsFA ");
    //qDebug()<<"btnme"<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = fem_ant_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_ant_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_ant_Imp_ActorAssem->GetCenter()[2];


    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_FAleftdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFA pushButton_FAleftdown");
        //modified on 8-1-25
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->PostMultiply();
        Transform_Fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem->RotateY(0.5);
        Transform_Fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCente
        Transform_Fem->Update();

    }
    else if(m_Btnname == "pushButton_FArightdown")
    {
           SPDLOG_INFO("SlotOfFemurimplantTransformationsFA pushButton_FArightdown");
        //modified on 8-1-25
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->PostMultiply();
        Transform_Fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem->RotateY(-0.5);
        Transform_Fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCente
        Transform_Fem->Update();

    }
    else if(m_Btnname =="pushButton_FAup")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsFA pushButton_FAup");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.0,-0.5);//Setup the transform for proximal panning(0.5mm)
        Transform_Fem->Update();

    }
    else if(m_Btnname =="pushButton_FAright")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsFA pushButton_FAright");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.5,0.0,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FAdown")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsFA pushButton_FAdown");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.0,0.5);//Setup the transform for distal panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FAleft")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsFA pushButton_FAleft");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(-0.5,0.0,0.0);//Setup the transform for Lateral panning(0.5mm)
        Transform_Fem->Update();
    }

    // Apply the rotation/Panning to the knee implant
    if(firstLoadFA == false)
    {
        fem_ant_Imp_ActorAssem->SetUserTransform(Transform_Fem); //added on 17-1-2025
//        actor->SetUserTransform(Transform_Fem);

        firstLoadFA = true;
    }

    //Update the Actor
    fem_ant_Imp_ActorAssem->Modified();
//    actor->Modified();

}


void ImplantTransformers::SlotOfFemurimplantTransformationsFA_flexion(QString m_Btnname,vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor)
{
     SPDLOG_INFO("SlotOfFemurimplantTransformationsFA_flexion ");
    //qDebug()<<"btnme"<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = fem_ant_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_ant_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_ant_Imp_ActorAssem->GetCenter()[2];


    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_FAleftdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFA_flexion pushButton_FAleftdown ");
        //modified on 8-1-25
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->PostMultiply();
        Transform_Fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem->RotateZ(+0.5);
        Transform_Fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCente
        Transform_Fem->Update();

    }
    else if(m_Btnname == "pushButton_FArightdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFA_flexion pushButton_FArightdown ");
        //modified on 8-1-25
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->PostMultiply();
        Transform_Fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem->RotateZ(-0.5);
        Transform_Fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCente
        Transform_Fem->Update();

    }
    else if(m_Btnname =="pushButton_FAup")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFA_flexion pushButton_FAup ");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.5,0.0);//Setup the transform for proximal panning(0.5mm)
        Transform_Fem->Update();

    }
    else if(m_Btnname =="pushButton_FAright")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFA_flexion pushButton_FAright ");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.5,0.0,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FAdown")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsFA_flexion pushButton_FAright ");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,-0.5,0.0);//Setup the transform for distal panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FAleft")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsFA_flexion pushButton_FAleft ");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(-0.5,0.0,0.0);//Setup the transform for Lateral panning(0.5mm)
        Transform_Fem->Update();
    }

    // Apply the rotation/Panning to the knee implant
    if(firstLoadFA == false)
    {
        fem_ant_Imp_ActorAssem->SetUserTransform(Transform_Fem); //added on 17-1-2025
//        actor->SetUserTransform(Transform_Fem);

        firstLoadFA = true;
    }

    //Update the Actor
    fem_ant_Imp_ActorAssem->Modified();
//    actor->Modified();

}

void ImplantTransformers::SlotOfFemurPlaneTransformationsFA(QString m_Btnname, vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor)
{
    SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA ");
    double implantCenter[3];
    implantCenter[0] = fem_ant_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_ant_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_ant_Imp_ActorAssem->GetCenter()[2];

    // Reset the transformation matrix to avoid accumulating transformations
    Transform_Fem_plane->Identity();
    Transform_Fem_plane->RemoveAllObservers();
    Transform_Fem_plane->PostMultiply(); // This could be omitted if not needed

    // Check Which button is pressed and apply translation/rotation based on that
    if (m_Btnname == "pushButton_FAleftdown") {
          SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA  pushButton_FAleftdown");
        Transform_Fem_plane->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem_plane->RotateY(0.5); // Adjust rotation
        Transform_Fem_plane->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
    }
    else if (m_Btnname == "pushButton_FArightdown") {
          SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA  pushButton_FArightdown");
        Transform_Fem_plane->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem_plane->RotateY(-0.5); // Adjust rotation
        Transform_Fem_plane->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
    }
    else if (m_Btnname == "pushButton_FAup") {
          SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA  pushButton_FAup");
        // Apply translation for proximal panning (0.5mm)
        Transform_Fem_plane->Translate(0.0, 0.0, -0.5); // Ensure this is 0.5mm
    }
    else if (m_Btnname == "pushButton_FAright") {
          SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA  pushButton_FAright");
        // Apply translation for medial panning (0.5mm)
        Transform_Fem_plane->Translate(0.5, 0.0, 0.0);
    }
    else if (m_Btnname == "pushButton_FAdown") {
           SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA  pushButton_FAdown");
        // Apply translation for distal panning (0.5mm)
        Transform_Fem_plane->Translate(0.0, 0.0, 0.5);
    }
    else if (m_Btnname == "pushButton_FAleft") {
           SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA  pushButton_FAleft");
        // Apply translation for lateral panning (0.5mm)
        Transform_Fem_plane->Translate(-0.5, 0.0, 0.0);
    }

    // Apply the transformation to the femur implant assembly
    if (!firstLoadFA_plane) {
        fem_ant_Imp_ActorAssem->SetUserTransform(Transform_Fem_plane);
        firstLoadFA_plane = true;
    }

    // Update the actor
    fem_ant_Imp_ActorAssem->Modified();
    actor->Modified();
}



void ImplantTransformers::SlotOfFemurPlaneTransformationsFA_flexion(QString m_Btnname, vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor)
{
       SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA_flexion");
    double implantCenter[3];
    implantCenter[0] = fem_ant_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_ant_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_ant_Imp_ActorAssem->GetCenter()[2];

    // Reset the transformation matrix to avoid accumulating transformations
    Transform_Fem_plane->Identity();
    Transform_Fem_plane->RemoveAllObservers();
    Transform_Fem_plane->PostMultiply(); // This could be omitted if not needed

    // Check Which button is pressed and apply translation/rotation based on that
    if (m_Btnname == "pushButton_FAleftdown") {
           SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA_flexion pushButton_FAleftdown");
        Transform_Fem_plane->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem_plane->RotateZ(0.5); // Adjust rotation
        Transform_Fem_plane->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
    }
    else if (m_Btnname == "pushButton_FArightdown") {
          SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA_flexion pushButton_FArightdown");
        Transform_Fem_plane->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem_plane->RotateZ(-0.5); // Adjust rotation
        Transform_Fem_plane->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
    }
    else if (m_Btnname == "pushButton_FAup") {
          SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA_flexion pushButton_FAup");
        // Apply translation for proximal panning (0.5mm)
        Transform_Fem_plane->Translate(0.0, 0.5, 0.0); // Ensure this is 0.5mm
    }
    else if (m_Btnname == "pushButton_FAright") {
          SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA_flexion pushButton_FAright");
        // Apply translation for medial panning (0.5mm)
        Transform_Fem_plane->Translate(0.5, 0.0, 0.0);
    }
    else if (m_Btnname == "pushButton_FAdown") {
          SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA_flexion pushButton_FAdown");
        // Apply translation for distal panning (0.5mm)
        Transform_Fem_plane->Translate(0.0, -0.5, 0.0);
    }
    else if (m_Btnname == "pushButton_FAleft") {
          SPDLOG_INFO("SlotOfFemurPlaneTransformationsFA_flexion pushButton_FAleft");
        // Apply translation for lateral panning (0.5mm)
        Transform_Fem_plane->Translate(-0.5, 0.0, 0.0);
    }

    // Apply the transformation to the femur implant assembly
    if (!firstLoadFA_plane) {
        fem_ant_Imp_ActorAssem->SetUserTransform(Transform_Fem_plane);
        firstLoadFA_plane = true;
    }

    // Update the actor
    fem_ant_Imp_ActorAssem->Modified();
    actor->Modified();
}




void ImplantTransformers::SlotOfFemurimplantTransformationsTA(QString m_Btnname,vtkAssembly* tib_ant_Imp_ActorAsse, vtkActor* actor)
{
           SPDLOG_INFO("SlotOfFemurimplantTransformationsTA ");
    //qDebug()<<"btnme tibia="<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = tib_ant_Imp_ActorAsse->GetCenter()[0];
    implantCenter[1] = tib_ant_Imp_ActorAsse->GetCenter()[1];
    implantCenter[2] = tib_ant_Imp_ActorAsse->GetCenter()[2];


    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_TAleftdown")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTA pushButton_TAleftdown");
        //Modified on 8-1-2025
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->PostMultiply();
        Transform_Tib->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Tib->RotateY(-0.5);
        Transform_Tib->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
        Transform_Tib->Update();
    }
    else if(m_Btnname == "pushButton_TArightdown")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTA pushButton_TArightdown");
        //Modified on 8-1-2025
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->PostMultiply();
        Transform_Tib->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Tib->RotateY(+0.5);
        Transform_Tib->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
        Transform_Tib->Update();

    }

    else if(m_Btnname =="pushButton_TAup")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTA pushButton_TAup");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.0,-0.5);//Setup the transform for proximal panning (0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TAright")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTA pushButton_TAright");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.5,0.0,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TAdown")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTA pushButton_TAdown");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.0,0.5);//Setup the transform for distal panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TAleft")
    {
        SPDLOG_INFO("SlotOfFemurimplantTransformationsTA pushButton_TAleft");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(-0.5,0.0,0.0);//Setup the transform for Lateral panning(0.5mm)
        Transform_Tib->Update();
    }

    // Apply the rotation/Panning to the knee implant
    if(firstLoadTA == false)
    {
        tib_ant_Imp_ActorAsse->SetUserTransform(Transform_Tib);
//        actor->SetUserTransform(Transform_Tib);

        firstLoadTA = true;
    }

    //Update the Actor
    tib_ant_Imp_ActorAsse->Modified();
//    actor->Modified();
}








void ImplantTransformers::SlotOfFemurimplantTransformationsTA_flexion(QString m_Btnname, vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor)
{

        SPDLOG_INFO("SlotOfFemurimplantTransformationsTA_flexion");
        double implantCenter[3];
        implantCenter[0] = fem_ant_Imp_ActorAssem->GetCenter()[0];
        implantCenter[1] = fem_ant_Imp_ActorAssem->GetCenter()[1];
        implantCenter[2] = fem_ant_Imp_ActorAssem->GetCenter()[2];

        // Retrieve the current user transform of the actor assembly
        vtkSmartPointer<vtkTransform> currentTransform = vtkSmartPointer<vtkTransform>::New();
        currentTransform->SetMatrix(fem_ant_Imp_ActorAssem->GetUserMatrix());

        // Apply the translation on top of the existing transformation
        if (m_Btnname == "pushButton_TAup") {
              SPDLOG_INFO("SlotOfFemurimplantTransformationsTA_flexion pushButton_TAup");
            // Apply translation for proximal panning (0.5mm up) in the Z direction
            currentTransform->Translate(0.0, 0.0, -0.5); // Move up by 0.5mm
        }
        else if (m_Btnname == "pushButton_TAleftdown") {
             SPDLOG_INFO("SlotOfFemurimplantTransformationsTA_flexion pushButton_TAleftdown");
            currentTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
            currentTransform->RotateY(-0.5); // Adjust rotation
            currentTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
        }
        else if (m_Btnname == "pushButton_TArightdown") {
             SPDLOG_INFO("SlotOfFemurimplantTransformationsTA_flexion pushButton_TArightdown");
            currentTransform->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
            currentTransform->RotateY(+0.5); // Adjust rotation
            currentTransform->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
        }
        else if (m_Btnname == "pushButton_TAright") {
             SPDLOG_INFO("SlotOfFemurimplantTransformationsTA_flexion pushButton_TAright");
            currentTransform->Translate(0.5, 0.0, 0.0);
        }
        else if (m_Btnname == "pushButton_TAdown") {
             SPDLOG_INFO("SlotOfFemurimplantTransformationsTA_flexion pushButton_TAdown");
            currentTransform->Translate(0.0, 0.0, 0.5);
        }
        else if (m_Btnname == "pushButton_TAleft") {
             SPDLOG_INFO("SlotOfFemurimplantTransformationsTA_flexion pushButton_TAleft");
            currentTransform->Translate(-0.5, 0.0, 0.0);
        }

        // Apply the updated transformation matrix to the actor assembly
        fem_ant_Imp_ActorAssem->SetUserTransform(currentTransform);

        // Update the actor to reflect changes
        fem_ant_Imp_ActorAssem->Modified();





}

void ImplantTransformers::SlotOfTibiaPlaneTransformationsTA_flexion(QString m_Btnname, vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor)
{

         SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA_flexion");
        vtkSmartPointer<vtkTransform> previousTransform = vtkTransform::SafeDownCast(fem_ant_Imp_ActorAssem->GetUserTransform());
        if (!previousTransform)
            previousTransform = vtkSmartPointer<vtkTransform>::New(); // Identity if none yet

        vtkSmartPointer<vtkTransform> incrementalTransform = vtkSmartPointer<vtkTransform>::New();
        incrementalTransform->PostMultiply(); // Apply relative to existing

        double center[3];
        center[0] = fem_ant_Imp_ActorAssem->GetCenter()[0];
        center[1] = fem_ant_Imp_ActorAssem->GetCenter()[1];
        center[2] = fem_ant_Imp_ActorAssem->GetCenter()[2];

        if (m_Btnname == "pushButton_TAleftdown") {
             SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA_flexion pushButton_TAleftdown");
            incrementalTransform->Translate(-center[0], -center[1], -center[2]);
            incrementalTransform->RotateZ(0.5);
            incrementalTransform->Translate(center[0], center[1], center[2]);
        }
        else if (m_Btnname == "pushButton_TArightdown") {
             SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA_flexion pushButton_TArightdown");
            incrementalTransform->Translate(-center[0], -center[1], -center[2]);
            incrementalTransform->RotateZ(-0.5);
            incrementalTransform->Translate(center[0], center[1], center[2]);
        }
        else if (m_Btnname == "pushButton_TAup") {
             SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA_flexion pushButton_TAup");
            incrementalTransform->Translate(0.0, 0.0, -0.5);
        }
        else if (m_Btnname == "pushButton_TAdown") {
             SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA_flexion pushButton_TAdown");
            incrementalTransform->Translate(0.0, -0.5, 0.0);
        }
        else if (m_Btnname == "pushButton_TAleft") {
              SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA_flexion pushButton_TAleft");
            incrementalTransform->Translate(-0.5, 0.0, 0.0);
        }
        else if (m_Btnname == "pushButton_TAright") {
              SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA_flexion pushButton_TAright");
            incrementalTransform->Translate(0.5, 0.0, 0.0);
        }

        // Combine previous transform with the new incremental one
        vtkSmartPointer<vtkTransform> newTransform = vtkSmartPointer<vtkTransform>::New();
        newTransform->DeepCopy(previousTransform);
        newTransform->Concatenate(incrementalTransform);

        // Apply the final transform
        fem_ant_Imp_ActorAssem->SetUserTransform(newTransform);

        // Update the actor and renderer
        fem_ant_Imp_ActorAssem->Modified();
        actor->Modified();

    }






void ImplantTransformers::SlotOfTibiaPlaneTransformationsTA(QString m_Btnname,vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor)
{
          SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA ");
    // Get the implant center for transformation
    double implantCenter[3];
    implantCenter[0] = fem_ant_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_ant_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_ant_Imp_ActorAssem->GetCenter()[2];

    // Reset the transformation matrix to avoid accumulating transformations
    Transform_Tib_plane->Identity();
    Transform_Tib_plane->RemoveAllObservers();
    Transform_Tib_plane->PostMultiply(); // This could be omitted if not needed

    // Check Which button is pressed and apply translation/rotation based on that
    if (m_Btnname == "pushButton_TAleftdown") {
           SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA pushButton_TAleftdown");
        Transform_Tib_plane->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Tib_plane->RotateY(-0.5); // Adjust rotation
        Transform_Tib_plane->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
    }
    else if (m_Btnname == "pushButton_TArightdown") {
           SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA pushButton_TArightdown");
        Transform_Tib_plane->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Tib_plane->RotateY(+0.5); // Adjust rotation
        Transform_Tib_plane->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
    }
    else if (m_Btnname == "pushButton_TAup") {
           SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA pushButton_TAup");
        // Apply translation for proximal panning (0.5mm)
        Transform_Tib_plane->Translate(0.0, 0.0, -0.5); // Ensure this is 0.5mm
    }
    else if (m_Btnname == "pushButton_TAright") {
           SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA pushButton_TAright ");
        // Apply translation for medial panning (0.5mm)
        Transform_Tib_plane->Translate(0.5, 0.0, 0.0);
    }
    else if (m_Btnname == "pushButton_TAdown") {
           SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA pushButton_TAdown");
        // Apply translation for distal panning (0.5mm)
        Transform_Tib_plane->Translate(0.0, 0.0, 0.5);
    }
    else if (m_Btnname == "pushButton_TAleft") {
         SPDLOG_INFO("SlotOfTibiaPlaneTransformationsTA pushButton_TAleft");
        // Apply translation for lateral panning (0.5mm)
        Transform_Tib_plane->Translate(-0.5, 0.0, 0.0);
    }

    // Apply the transformation to the femur implant assembly
    if (!firstLoadTA_plane) {
        fem_ant_Imp_ActorAssem->SetUserTransform(Transform_Tib_plane);
        firstLoadTA_plane = true;
    }

    // Update the actor
    fem_ant_Imp_ActorAssem->Modified();
    actor->Modified();

}

//Distal Femur rotation and translations
void ImplantTransformers::SlotOfFemurimplantTransformationsFD(QString m_Btnname,vtkAssembly* fem_dist_Imp_ActorAssem, vtkActor* actor)
{
       SPDLOG_INFO("SlotOfFemurimplantTransformationsFD ");
    //qDebug()<<"btnme"<<m_Btnname;

    double implantCenter[3];
    implantCenter[0] = fem_dist_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_dist_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_dist_Imp_ActorAssem->GetCenter()[2];

    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_FDleftdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFD pushButton_FDleftdown");
        Transform_Fem->RemoveAllObservers();
        //modified on 8-1-25
        Transform_Fem->PostMultiply();
        Transform_Fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem->RotateZ(0.5);
        Transform_Fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCente
        Transform_Fem->Update();
    }
    else if(m_Btnname == "pushButton_FDrightdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFD pushButton_FDrightdown");
        Transform_Fem->RemoveAllObservers();
        //modified on 8-1-25
        Transform_Fem->PostMultiply();
        Transform_Fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem->RotateZ(-0.5);
        Transform_Fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCente
        Transform_Fem->Update();

    }
    else if(m_Btnname =="pushButton_FDup")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFD pushButton_FDup ");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.5,0.0);//Setup the transform for proximal panning (0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FDright")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFD pushButton_FDright");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.5,0.0,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FDdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFD pushButton_FDdown");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,-0.5,0.0);//Setup the transform for distal panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FDleft")
    {
           SPDLOG_INFO("SlotOfFemurimplantTransformationsFD pushButton_FDleft");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(-0.5,0.0,0.0);//Setup the transform for Lateral panning(0.5mm)
        Transform_Fem->Update();
    }

    // Apply the rotation/Panning to the knee implant
    if(firstLoadFD == false)
    {
        fem_dist_Imp_ActorAssem->SetUserTransform(Transform_Fem); //added on 20-1-2025
//        actor->SetUserTransform(Transform_Fem);
        firstLoadFD = true;
    }

    //Update the Actor
    fem_dist_Imp_ActorAssem->Modified();
//    actor->Modified();
}

//Lateral Femoral Rotations and tranlslations
void ImplantTransformers::SlotOfFemurimplantTransformationsFL(QString m_Btnname,vtkAssembly* fem_late_Imp_ActorAssem, vtkActor* actor)
{

    SPDLOG_INFO("SlotOfFemurimplantTransformationsFL ");
    //qDebug()<<"btnme"<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = fem_late_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_late_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_late_Imp_ActorAssem->GetCenter()[2];
    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_FLleftdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFL pushButton_FLleftdown");
        Transform_Fem->RemoveAllObservers();
        //modified on 8-1-25
        Transform_Fem->PostMultiply();
        Transform_Fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem->RotateX(0.5);
        Transform_Fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCente
        Transform_Fem->Update();
    }
    else if(m_Btnname == "pushButton_FLrightdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFL pushButton_FLrightdown");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->PostMultiply();
        Transform_Fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem->RotateX(-0.5);
        Transform_Fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCente
        Transform_Fem->Update();

    }
    else if(m_Btnname =="pushButton_FLup")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFL pushButton_FLup");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.0,-0.5);//Setup the transform for proximal panning (0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FLright")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsFL pushButton_FLright");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,-0.5,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FLdown")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsFL pushButton_FLdown");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.0,0.5);//Setup the transform for distal panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FLleft")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsFL pushButton_FLleft");
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.5,0.0);//Setup the transform for Lateral panning(0.5mm)
        Transform_Fem->Update();
    }

    // Apply the rotation/Panning to the knee implant
    if(firstLoadFL == false)
    {
        fem_late_Imp_ActorAssem->SetUserTransform(Transform_Fem); //added on 20-1-2025
//        actor->SetUserTransform(Transform_Fem);

        firstLoadFL = true;
    }

    //Update the Actor
    fem_late_Imp_ActorAssem->Modified();
//    actor->Modified();
}

//********************Tibial component*************************
//Anterior Tibial Rotations and tranlslations


//DISTAL Tibial Rotations and tranlslations
void ImplantTransformers::SlotOfFemurimplantTransformationsTD(QString m_Btnname,vtkAssembly* tib_dist_Imp_ActorAsse, vtkActor* actor)
{
     SPDLOG_INFO("SlotOfFemurimplantTransformationsTD");
    //qDebug()<<"btnme="<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = tib_dist_Imp_ActorAsse->GetCenter()[0];
    implantCenter[1] = tib_dist_Imp_ActorAsse->GetCenter()[1];
    implantCenter[2] = tib_dist_Imp_ActorAsse->GetCenter()[2];

    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_TDleftdown")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTD pushButton_TDleftdown");
        Transform_Tib->RemoveAllObservers();
        //Modified on 8-1-2025
        Transform_Tib->PostMultiply();
        Transform_Tib->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Tib->RotateZ(0.5);
        Transform_Tib->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
        Transform_Tib->Update();
    }
    else if(m_Btnname == "pushButton_TDrightdown")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTD pushButton_TDrightdown");
        Transform_Tib->RemoveAllObservers();
        //Modified on 8-1-2025
        Transform_Tib->PostMultiply();
        Transform_Tib->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Tib->RotateZ(-0.5);
        Transform_Tib->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
        Transform_Tib->Update();

    }
    else if(m_Btnname =="pushButton_TDup")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTD pushButton_TDup");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,-0.5,0.0);//Setup the transform for proximal panning (0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TDright")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTD pushButton_TDright");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.5,0.0,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TDdown")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTD pushButton_TDdown");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.5,0.0);//Setup the transform for distal panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TDleft")
    {
         SPDLOG_INFO("SlotOfFemurimplantTransformationsTD pushButton_TDleft");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(-0.5,0.0,0.0);//Setup the transform for Lateral panning(0.5mm)
        Transform_Tib->Update();
    }

    // Apply the rotation/Panning to the knee implant
    if(firstLoadTD == false)
    {
        tib_dist_Imp_ActorAsse->SetUserTransform(Transform_Tib);
//        actor->SetUserTransform(Transform_Tib);

        firstLoadTD = true;
    }

    //Update the Actor
    tib_dist_Imp_ActorAsse->Modified();
//    actor->Modified();
}

//Lateral Tibial Rotations and tranlslations
void ImplantTransformers::SlotOfFemurimplantTransformationsTL(QString m_Btnname,vtkAssembly* tib_lat_Imp_ActorAsse, vtkActor* actor)
{
       SPDLOG_INFO("SlotOfFemurimplantTransformationsTL ");
    //qDebug()<<"btnme="<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = tib_lat_Imp_ActorAsse->GetCenter()[0];
    implantCenter[1] = tib_lat_Imp_ActorAsse->GetCenter()[1];
    implantCenter[2] = tib_lat_Imp_ActorAsse->GetCenter()[2];

    qDebug()<<" assembly center  "<<implantCenter[0]<<implantCenter[1]<<implantCenter[2];
    qDebug()<<" implant center "<<actor->GetCenter()[0]<<actor->GetCenter()[1]<<actor->GetCenter()[2];

    double pos[3];
    actor->GetPosition(pos);
    qDebug()<<" position of stl actor "<<pos[0]<<pos[1]<<pos[2];
    qDebug()<<" position of implant "<<tib_lat_Imp_ActorAsse->GetPosition()[0]<<tib_lat_Imp_ActorAsse->GetPosition()[1]<<tib_lat_Imp_ActorAsse->GetPosition()[2];


    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_TLleftdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsTL pushButton_TLleftdown");
        //Modified on 8-1-2025
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->PostMultiply();
        Transform_Tib->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Tib->RotateX(-0.5);
        Transform_Tib->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
        Transform_Tib->Update();
    }
    else if(m_Btnname == "pushButton_TLrightdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsTL pushButton_TLrightdown");
        //Modified on 8-1-2025
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->PostMultiply();
        Transform_Tib->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Tib->RotateX(0.5);
        Transform_Tib->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
        Transform_Tib->Update();

    }
    else if(m_Btnname =="pushButton_TLup")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsTL pushButton_TLup");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.0,-0.5);//Setup the transform for proximal panning (0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TLright")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsTL pushButton_TLright");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,-0.5,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TLdown")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsTL pushButton_TLdown");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.0,0.5);//Setup the transform for distal panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TLleft")
    {
          SPDLOG_INFO("SlotOfFemurimplantTransformationsTL pushButton_TLleft");
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.5,0.0);//Setup the transform for Lateral panning(0.5mm)
        Transform_Tib->Update();
    }

    // Apply the rotation/Panning to the knee implant
    if(firstLoadTL == false)
    {
        tib_lat_Imp_ActorAsse->SetUserTransform(Transform_Tib);
//        actor->SetUserTransform(Transform_Tib);

        firstLoadTL = true;
    }

    //Update the Actor
    tib_lat_Imp_ActorAsse->Modified();
//    actor->Modified();
}
