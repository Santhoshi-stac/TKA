#include "CrossHair.h"

CustomTrackballInteractorStyle::CustomTrackballInteractorStyle()
    : toolAssembly(nullptr), circleAssembly(nullptr),lineAssembly(nullptr), moveDistance(0.5)
{
}

CustomTrackballInteractorStyle::~CustomTrackballInteractorStyle() = default;

void CustomTrackballInteractorStyle::SetToolAssembly(vtkAssembly* tool) {
    this->toolAssembly = tool;
}



void CustomTrackballInteractorStyle::SetCircleAssembly(vtkAssembly* circle) {
    this->circleAssembly = circle;

}
void CustomTrackballInteractorStyle::SetLineAssembly(vtkAssembly* line) {
    this->lineAssembly = line;
}

void CustomTrackballInteractorStyle::SetMoveDistance(double distance) {
    this->moveDistance = distance;
}

void CustomTrackballInteractorStyle::SetRenderer(vtkRenderer* renderer) {
    this->rendererpoked = renderer;
}



void CustomTrackballInteractorStyle::OnLeftButtonDown(){

        int* clickPos = this->GetInteractor()->GetEventPosition();
        vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
        picker->Pick(clickPos[0], clickPos[1], 0, rendererpoked);
        vtkProp* pickedProp = picker->GetViewProp();

         qDebug()<<"pickedProp name"<<pickedProp->GetClassName();

        double moveDistance = 0.5;
        double moveVector[3] = {0.0, 0.0, 0.0};


        if (pickedProp == leftCone) {
            qDebug()<<"left";
            moveVector[0] = -moveDistance;  // Move left
        }
        else if (pickedProp == rightCone) {
            qDebug()<<"right";
            moveVector[0] = moveDistance;   // Move right
        }
        else if (pickedProp == topCone) {
            qDebug()<<"top";
            moveVector[1] = moveDistance;   // Move up
        }
        else if (pickedProp == bottomCone) {
            qDebug()<<"down";
            moveVector[1] = -moveDistance;  // Move down
        }
        else {

            moveDirection = 0;
            vtkInteractorStyleTrackballActor::OnLeftButtonDown();
            return;
        }


        double currentPosition[3];


        if (toolAssembly) {
              toolAssembly->GetPosition(currentPosition);
              toolAssembly->SetPosition(
                  currentPosition[0] + moveVector[0],
                  currentPosition[1] + moveVector[1],
                  currentPosition[2] + moveVector[2]
              );
          }
        if (circleAssembly) {
            qDebug()<<"Circle assmebly";
               circleAssembly->GetPosition(currentPosition);
               circleAssembly->SetPosition(
                   currentPosition[0] + moveVector[0],
                   currentPosition[1] + moveVector[1],
                   currentPosition[2] + moveVector[2]
               );
           }


        if (lineAssembly) {
              lineAssembly->GetPosition(currentPosition);
              lineAssembly->SetPosition(
                  currentPosition[0] + moveVector[0],
                  currentPosition[1] + moveVector[1],
                  currentPosition[2] + moveVector[2]
              );
          }


        // Move each actor in standaloneActors
        for (auto& actor : neededactors) {
            actor->GetPosition(currentPosition);
            actor->SetPosition(
                currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]
            );
        }


       rendererpoked->Render();


        vtkInteractorStyleTrackballActor::OnLeftButtonDown();


    }
void CustomTrackballInteractorStyle::OnMiddleButtonDown(){
    return;
}


bool ToolVisualizer::isPartOfCrossHair(vtkActor* actor)
{
    return (actor == externDot.Get());
}

void ToolVisualizer::translate(double x, double y, double z)
{
    circleAssembly->AddPosition(x, y, z);
}


void ToolVisualizer::shiftcrosshair(vtkActor* selectedactor,int clickPosX,int clickPosY)
{

    double moveDistance = 0.5;
    double moveVector[3] = {0.0, 0.0, 0.0};
     double nomoveVector[3] = {0.0, 0.0, 0.0};
    static double lastMousePosition[2] = {0.0, 0.0}; // Store the last mouse position
       double currentMousePosition[2] = {0.0, 0.0};
        double rotationAngle = 0.0;




            int mousePos[2];
           // interactor->GetEventPosition(mousePos);
            currentMousePosition[0] = mousePos[0];
            currentMousePosition[1] = mousePos[1];



    if (selectedactor == leftCone)
    {


        moveVector[0] = -moveDistance;  // Move left
    }else if  (selectedactor == rightCone)
    {
        qDebug()<<"rightCone";

        moveVector[0] = moveDistance; // Move right
    }
    else if  (selectedactor == topCone)
    {


        moveVector[1] = moveDistance; // Move up
    }
    else if  (selectedactor == bottomCone)
    {


        moveVector[1] = -moveDistance; // Move down
    }



    double currentPosition[3];


    if (selectedactor ==topCone || selectedactor == bottomCone)
    {




        leftCone->GetPosition(currentPosition);
        leftCone->SetPosition(currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]);

        rightCone->GetPosition(currentPosition);
        rightCone->SetPosition(currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]);

        dot3->GetPosition(currentPosition);
        dot3->SetPosition(currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]);

        dot4->GetPosition(currentPosition);
        dot4->SetPosition(currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]);

        toolAssembly->GetPosition(currentPosition);
        toolAssembly->SetPosition(
                    currentPosition[0] + (moveVector[0]),
                currentPosition[1] + (moveVector[1]),
                currentPosition[2] +(moveVector[2])
                );
        toolAssemblyvertical->GetPosition(currentPosition);
        toolAssemblyvertical->SetPosition(
                    currentPosition[0] + (moveVector[0]),
                currentPosition[1] +(moveVector[1]),
                currentPosition[2] + (moveVector[2])
                );
        incircle->GetPosition(currentPosition);
        incircle->SetPosition(currentPosition[0] + moveVector[0],
                currentPosition[1] + (moveVector[1]),
                currentPosition[2] + (moveVector[2]));




            circleAssembly->GetPosition(currentPosition);
            circleAssembly->SetPosition(
                        currentPosition[0] + moveVector[0],
                    currentPosition[1] + moveVector[1],
                    currentPosition[2] + moveVector[2]
                    );



            lineAssembly->GetPosition(currentPosition);
            lineAssembly->SetPosition(
                        currentPosition[0] + moveVector[0],
                    currentPosition[1] + moveVector[1],
                    currentPosition[2] + moveVector[2]
                    );




    }else if ( selectedactor == leftCone || selectedactor == rightCone)
    {

        topCone->GetPosition(currentPosition);
        topCone->SetPosition(currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]);

        bottomCone->GetPosition(currentPosition);
        bottomCone->SetPosition(currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]);

        dot1->GetPosition(currentPosition);
        dot1->SetPosition(currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]);

        dot2->GetPosition(currentPosition);
        dot2->SetPosition(currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]);
        toolAssemblyvertical->GetPosition(currentPosition);
        toolAssemblyvertical->SetPosition(
                    currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]
                );
        toolAssembly->GetPosition(currentPosition);
        toolAssembly->SetPosition(
                    currentPosition[0] + moveVector[0],
                currentPosition[1] + moveVector[1],
                currentPosition[2] + moveVector[2]
                );





            circleAssembly->GetPosition(currentPosition);
            circleAssembly->SetPosition(
                        currentPosition[0] + moveVector[0],
                    currentPosition[1] + moveVector[1],
                    currentPosition[2] + moveVector[2]
                    );




            lineAssembly->GetPosition(currentPosition);
            lineAssembly->SetPosition(
                        currentPosition[0] + moveVector[0],
                    currentPosition[1] + moveVector[1],
                    currentPosition[2] + moveVector[2]
                    );





                incircle->GetPosition(currentPosition);
                incircle->SetPosition(currentPosition[0] + moveVector[0],
                        currentPosition[1] + moveVector[1],
                        currentPosition[2] + moveVector[2]);

    }




}




void ToolVisualizer::shiftcircleassembly(vtkImageActor* selectedactor,int clickPosX,int clickPosY)
{


    double moveDistance = 0.5;
    double moveVector[3] = {0.0, 0.0, 0.0};



            double currentPosition[3];

    circleAssembly->GetPosition(currentPosition);
    circleAssembly->SetPosition(
                currentPosition[0] + moveVector[0],
            currentPosition[1] + moveVector[1],
            currentPosition[2] + moveVector[2]
            );

}



// Rotate the entire tool assembly around the center of the crosshair
void ToolVisualizer::rotateCrosshair(double angle) {
    vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
    transform->RotateZ(angle);  // Rotate around the Z-axis

    // Apply the transformation to all components of the crosshair
    toolAssembly->SetUserTransform(transform);
    circleAssembly->SetUserTransform(transform);
    lineAssembly->SetUserTransform(transform);

    for (auto& actor : neededactors) {
        actor->SetUserTransform(transform);
    }

    // Refresh or update the renderer to reflect the changes
  //  renderer->Render();
}




void CustomTrackballInteractorStyle::OnRightButtonDown()
{
    int* clickPos = this->GetInteractor()->GetEventPosition();



    vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
    picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer());

    vtkProp* pickedProp = picker->GetViewProp();
    if (pickedProp == this->SphereActor)
    {
        qDebug()<<"pickedProp is sphere";
        this->IsDragging = true;
        this->LastMouseX = clickPos[0];
    }

    // Call parent implementation
    vtkInteractorStyleTrackballActor::OnRightButtonDown();
}

void CustomTrackballInteractorStyle::OnMouseMove()
{
    if (this->IsDragging)
    {
        int* pos = this->GetInteractor()->GetEventPosition();
        int dx = pos[0] - this->LastMouseX;
        this->LastMouseX = pos[0];

        double scaleFactor = 1.0 + dx * 0.01; // Adjust sensitivity

        double currentScale[3];
        this->CircleActor->GetScale(currentScale);
        this->CircleActor->SetScale(currentScale[0] * scaleFactor,
                                     currentScale[1] * scaleFactor,
                                     currentScale[2] * scaleFactor);

        this->GetInteractor()->GetRenderWindow()->Render();
    }

    vtkInteractorStyleTrackballActor::OnMouseMove();
}

void CustomTrackballInteractorStyle::OnRightButtonUp()
{
    this->IsDragging = false;
    vtkInteractorStyleTrackballActor::OnRightButtonUp();
}

//void CustomTrackballInteractorStyle::SetTargetActors(vtkActor *sphereActor, vtkActor *circleActor)
//{

//    vtkPropCollection* parts = circleAssembly->GetParts();
//    parts->InitTraversal();

//    vtkProp* prop = parts->GetNextProp();

//      vtkActor* actor = vtkActor::SafeDownCast(prop);
//      if (actor == externDot.Get())
//      {
//          // This is an actor — you can now do something with it
//          std::cout << "Found actor: " << actor->GetClassName() << std::endl;
//      }
//}
