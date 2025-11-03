/*
 * File Name : ImplantTransformations.cpp
 * Version Number: 1
 * Project Code : HTG060D
 * Description of the contents of the file : To do transformations of the implant like rotate,Pan, size adjustment
 * Developer :Divya N S
 * Revision History : 06-09-2024
*/
#include "implanttransformations.h"
#include <QDebug>

ImplantTransformations::ImplantTransformations(QWidget *parent)
    : QWidget{parent}
{

}

//******************Femoral Component************************************
//Anterior Femur rotation and translations
void ImplantTransformations::SlotOfFemurimplantTransformationsFA(QString m_Btnname,vtkAssembly* fem_ant_Imp_ActorAssem, vtkActor* actor)
{
    //qDebug()<<"btnme"<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = fem_ant_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_ant_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_ant_Imp_ActorAssem->GetCenter()[2];


    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_FAleftdown")
    {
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
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.0,-0.5);//Setup the transform for proximal panning(0.5mm)
        Transform_Fem->Update();

    }
    else if(m_Btnname =="pushButton_FAright")
    {
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.5,0.0,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FAdown")
    {
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.0,0.5);//Setup the transform for distal panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FAleft")
    {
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

//Distal Femur rotation and translations
void ImplantTransformations::SlotOfFemurimplantTransformationsFD(QString m_Btnname,vtkAssembly* fem_dist_Imp_ActorAssem, vtkActor* actor)
{
    //qDebug()<<"btnme"<<m_Btnname;

    double implantCenter[3];
    implantCenter[0] = fem_dist_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_dist_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_dist_Imp_ActorAssem->GetCenter()[2];

    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_FDleftdown")
    {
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
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.5,0.0);//Setup the transform for proximal panning (0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FDright")
    {
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.5,0.0,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FDdown")
    {
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,-0.5,0.0);//Setup the transform for distal panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FDleft")
    {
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
void ImplantTransformations::SlotOfFemurimplantTransformationsFL(QString m_Btnname,vtkAssembly* fem_late_Imp_ActorAssem, vtkActor* actor)
{
    //qDebug()<<"btnme"<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = fem_late_Imp_ActorAssem->GetCenter()[0];
    implantCenter[1] = fem_late_Imp_ActorAssem->GetCenter()[1];
    implantCenter[2] = fem_late_Imp_ActorAssem->GetCenter()[2];
    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_FLleftdown")
    {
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
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->PostMultiply();
        Transform_Fem->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Fem->RotateX(-0.5);
        Transform_Fem->Translate(implantCenter[0], implantCenter[1], implantCenter[2]); // implantCente
        Transform_Fem->Update();

    }
    else if(m_Btnname =="pushButton_FLup")
    {
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.0,-0.5);//Setup the transform for proximal panning (0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FLright")
    {
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,-0.5,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FLdown")
    {
        Transform_Fem->RemoveAllObservers();
        Transform_Fem->Translate(0.0,0.0,0.5);//Setup the transform for distal panning(0.5mm)
        Transform_Fem->Update();
    }
    else if(m_Btnname =="pushButton_FLleft")
    {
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
void ImplantTransformations::SlotOfFemurimplantTransformationsTA(QString m_Btnname,vtkAssembly* tib_ant_Imp_ActorAsse, vtkActor* actor)
{
    //qDebug()<<"btnme tibia="<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = tib_ant_Imp_ActorAsse->GetCenter()[0];
    implantCenter[1] = tib_ant_Imp_ActorAsse->GetCenter()[1];
    implantCenter[2] = tib_ant_Imp_ActorAsse->GetCenter()[2];


    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_TAleftdown")
    {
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
        //Modified on 8-1-2025
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->PostMultiply();
        Transform_Tib->Translate(-implantCenter[0], -implantCenter[1], -implantCenter[2]);
        Transform_Tib->RotateY(0.5);
        Transform_Tib->Translate(implantCenter[0], implantCenter[1], implantCenter[2]);
        Transform_Tib->Update();

    }

    else if(m_Btnname =="pushButton_TAup")
    {
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.0,-0.5);//Setup the transform for proximal panning (0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TAright")
    {
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.5,0.0,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TAdown")
    {
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.0,0.5);//Setup the transform for distal panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TAleft")
    {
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

//DISTAL Tibial Rotations and tranlslations
void ImplantTransformations::SlotOfFemurimplantTransformationsTD(QString m_Btnname,vtkAssembly* tib_dist_Imp_ActorAsse, vtkActor* actor)
{
    //qDebug()<<"btnme="<<m_Btnname;
    double implantCenter[3];
    implantCenter[0] = tib_dist_Imp_ActorAsse->GetCenter()[0];
    implantCenter[1] = tib_dist_Imp_ActorAsse->GetCenter()[1];
    implantCenter[2] = tib_dist_Imp_ActorAsse->GetCenter()[2];

    // Check Which button is pressed and apply translation / rotation based on that
    if(m_Btnname == "pushButton_TDleftdown")
    {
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
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,-0.5,0.0);//Setup the transform for proximal panning (0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TDright")
    {
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.5,0.0,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TDdown")
    {
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.5,0.0);//Setup the transform for distal panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TDleft")
    {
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
void ImplantTransformations::SlotOfFemurimplantTransformationsTL(QString m_Btnname,vtkAssembly* tib_lat_Imp_ActorAsse, vtkActor* actor)
{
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
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.0,-0.5);//Setup the transform for proximal panning (0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TLright")
    {
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,-0.5,0.0);//Setup the transform for Medial panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TLdown")
    {
        Transform_Tib->RemoveAllObservers();
        Transform_Tib->Translate(0.0,0.0,0.5);//Setup the transform for distal panning(0.5mm)
        Transform_Tib->Update();
    }
    else if(m_Btnname =="pushButton_TLleft")
    {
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
