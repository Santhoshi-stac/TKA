#ifndef CROSSHAIR_H
#define CROSSHAIR_H

#include <QWidget>
#include <vtkSmartPointer.h>
#include <vtkSphereSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkAutoInit.h>

#include <vtkLineSource.h>
#include <vtkRegularPolygonSource.h>
#include <vtkProperty.h>

#include <vtkActor.h>
#include <vtkArrowSource.h>
#include <vtkGlyph3D.h>
#include <vtkLineSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkSphereSource.h>
#include <vtkTransform.h>
#include <vtkRegularPolygonSource.h>

#include <vtkSmartPointer.h>
#include <vtkProperty.h>
#include <vtkArrowSource.h>
#include <vtkInteractorStyleTrackballActor.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkConeSource.h>
#include <vtkPropPicker.h>
#include <vtkDiskSource.h>

#include <vtkFeatureEdges.h>
#include <vtkAssembly.h>
#include <vtkProp3DCollection.h>
#include <vtkPropCollection.h>



#include <vtkInteractorStyleTrackballActor.h>
#include <vtkSmartPointer.h>
#include <vtkActor.h>
#include <vtkAssembly.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkCellPicker.h>
#include <QDebug>
#include <vtkTimerLog.h>
#include <vtkImageActor.h>





class CustomTrackballInteractorStyle : public vtkInteractorStyleTrackballActor
{
public:
    static CustomTrackballInteractorStyle* New()
    {
        return new CustomTrackballInteractorStyle;
    }

    // Setter for assemblies and distance
    void SetToolAssembly(vtkAssembly* toolAssembly);
    void SetCircleAssembly(vtkAssembly* circleAssembly);
    void SetLineAssembly(vtkAssembly* lineAssembly);
    void SetMoveDistance(double distance);
    void SetRenderer(vtkRenderer* renderer);

    // Override the left button press event
    virtual void OnLeftButtonDown() override;
    virtual void OnMiddleButtonDown() override;
    virtual void OnRightButtonDown() override;
    virtual void OnMouseMove() override;
    virtual void OnRightButtonUp() override;

    void SetTargetActors(vtkActor* sphereActor, vtkActor* circleActor);

     void SetSphereActor(vtkActor* actor) { this->SphereActor = actor; }




    void SetLeftConeActor(vtkActor* actor) { leftCone = actor; }
    void SetRightConeActor(vtkActor* actor) { rightCone = actor; }
    void SetTopConeActor(vtkActor* actor) { topCone = actor; }
    void SetBottomConeActor(vtkActor* actor) { bottomCone = actor; }

    void SetStandaloneActors(const std::vector<vtkSmartPointer<vtkActor>>& actors) {
        neededactors = actors;}
    void SetConeActors(vtkSmartPointer<vtkActor> leftCone, vtkSmartPointer<vtkActor> rightCone, vtkSmartPointer<vtkActor> topCone, vtkSmartPointer<vtkActor> bottomCone) {
//        leftCone = leftCone;
//        rightCone = rightCone;
//        topCone = topCone;
//        bottomCone = bottomCone;
    }

       vtkSmartPointer <vtkRenderer>  rendererpoked =vtkSmartPointer <vtkRenderer>::New();
    //protected:
        vtkActor* leftCone = nullptr;
        vtkActor* rightCone = nullptr;
        vtkActor* topCone = nullptr;
        vtkActor* bottomCone= nullptr;




          std::vector<vtkSmartPointer<vtkActor>> neededactors;

protected:
    CustomTrackballInteractorStyle();
    ~CustomTrackballInteractorStyle() override;

        int moveDirection =0;
private:
    vtkAssembly* toolAssembly;
    vtkAssembly* circleAssembly;
    vtkAssembly* lineAssembly;
    double moveDistance;

    vtkActor* SphereActor;
     vtkActor* CircleActor;

     bool IsDragging = false;
     int LastMouseX = 0;



//    vtkSmartPointer<vtkActor> leftCone;
//       vtkSmartPointer<vtkActor> rightCone;
//       vtkSmartPointer<vtkActor> topCone;
//       vtkSmartPointer<vtkActor> bottomCone;


    bool isConeActor(vtkActor* actor);
    void moveAssemblies(int );

};


//class CrossHair : public vtkInteractorStyleTrackballActor
//{
//  public:
//         static CrossHair* New()
//         {
//             return new  CrossHair;
//         }

//         vtkAssembly* tool;
//         vtkAssembly* circle_assembly;
//         vtkActor* topCone;
//         vtkActor* rightCone;
//         vtkActor* bottomCone;
//         vtkActor* leftCone;

//           // Override to capture cone clicks
//           virtual void OnLeftButtonDown() override
//           {
//               // Get the actor under the mouse
//               int* clickPos = this->GetInteractor()->GetEventPosition();
//               this->FindPokedRenderer(clickPos[0], clickPos[1]);
//               vtkPropPicker* picker = vtkPropPicker::New();
//               picker->Pick(clickPos[0], clickPos[1], 0, this->GetInteractor()->GetRenderWindow()->GetRenderers()->GetFirstRenderer());
//               vtkActor* pickedActor = picker->GetActor();

//               vtkActor* rightConeActor = GetActorFromAssembly(tool, "rightCone");
//                      vtkActor* leftConeActor = GetActorFromAssembly(tool, "leftCone");
//                      vtkActor* topConeActor = GetActorFromAssembly(tool, "topCone");
//                      vtkActor* bottomConeActor = GetActorFromAssembly(tool, "bottomCone");

//                      // Check if the picked actor matches one of the cones
//                      if (pickedActor == rightConeActor)
//                      {
//                          TranslateAssemblies(0.5, 0, 0); // Move right
//                      }
//                      else if (pickedActor == leftConeActor)
//                      {
//                          TranslateAssemblies(-0.5, 0, 0); // Move left
//                      }
//                      else if (pickedActor == topConeActor)
//                      {
//                          TranslateAssemblies(0, 0.5, 0); // Move up
//                      }
//                      else if (pickedActor == bottomConeActor)
//                      {
//                          TranslateAssemblies(0, -0.5, 0); // Move down
//                      }
//               // Call parent class to handle default interactions
//               vtkInteractorStyleTrackballActor::OnLeftButtonDown();
//           }

//         void TranslateAssemblies(double x, double y, double z)
//            {
//                vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
//                transform->Translate(x, y, z);

//                // Apply the transform to both assemblies
//                tool->SetUserTransform(transform);
//                circle_assembly->SetUserTransform(transform);

//                // Update the render window
//                this->GetInteractor()->GetRenderWindow()->Render();
//            }
//         vtkSmartPointer<vtkActor> GetActorFromAssembly(vtkAssembly* assembly, const std::string& actorName)
//             {
//                 vtkSmartPointer<vtkPropCollection> parts = assembly->GetParts();
//                 vtkCollectionSimpleIterator it;
//                 parts->InitTraversal(it);

//                 vtkProp* prop;
//                 while ((prop = parts->GetNextProp(it)))
//                 {
//                     vtkActor* actor = vtkActor::SafeDownCast(prop);  // Ensure it's an actor
//                     if (actor && actor->GetClassName() == actorName)
//                     {
//                         return actor;  // Return actor if name matches
//                     }
//                 }
//                 return nullptr;  // Actor not found
//             }
// protected:
//     CrossHair() : tool(nullptr), circle_assembly(nullptr) {}
//     ~CrossHair() override = default;
//  } ;





class ToolVisualizer {
public:
    vtkSmartPointer<vtkAssembly> toolAssembly;
    vtkSmartPointer<vtkAssembly> toolAssemblyvertical;
    vtkSmartPointer<vtkAssembly> circleAssembly;
    vtkSmartPointer<vtkAssembly> lineAssembly;
    std::vector<vtkSmartPointer<vtkActor>> neededactors;

    bool isPartOfCrossHair(vtkActor* actor);
    //bool isDragging;
    double lastAngle = 0.0;
    void translate(double x, double y, double z);

    void shiftcrosshair(vtkActor* actor,int X, int Y);
    void rotateCrosshair(double angle);
    void shiftcircleassembly(vtkImageActor* selectedactor,int clickPosX,int clickPosY);

    double getMouseXPosition();
    double getMouseYPosition();


    CustomTrackballInteractorStyle* style = CustomTrackballInteractorStyle::New();

    ToolVisualizer() {
        createTool();
        createCircleAssembly();

    }

    void addToRenderer(vtkSmartPointer<vtkRenderer> renderer) {
       // renderer->AddActor(toolAssembly);
       // renderer->AddActor(toolAssemblyvertical);
        renderer->AddActor(circleAssembly);
        // renderer->AddActor(lineAssembly);

        for (const auto& actor : neededactors) {
                //   renderer->AddActor(actor);
               }


//        renderer->AddActor(leftCone);
//        renderer->AddActor(rightCone);
//        renderer->AddActor(topCone);
//        renderer->AddActor(bottomCone);
//        renderer->AddActor(dot1);
//        renderer->AddActor(dot2);
//        renderer->AddActor(dot3);
//        renderer->AddActor(dot4);

        //renderer->AddActor(dashline1);
       // renderer->AddActor(dashline2);
       // renderer->AddActor(dashline3);
       // renderer->AddActor(dashline4);
       // renderer->AddActor(incircle);
       // renderer->AddActor(line1);
        //renderer->AddActor(line2);









    }

    vtkSmartPointer<vtkActor> topCone;
    vtkSmartPointer<vtkActor> rightCone;
    vtkSmartPointer<vtkActor> bottomCone;
    vtkSmartPointer<vtkActor> leftCone;

    vtkSmartPointer<vtkActor> incircle;
     vtkSmartPointer<vtkActor> dashline1 ;
     vtkSmartPointer<vtkActor> dashline2;
     vtkSmartPointer<vtkActor> dashline3;
     vtkSmartPointer<vtkActor> dashline4;
      vtkSmartPointer<vtkActor> line1;
       vtkSmartPointer<vtkActor> line2;
       vtkSmartPointer<vtkActor> dot1;
       vtkSmartPointer<vtkActor> dot2;
       vtkSmartPointer<vtkActor> dot3;
       vtkSmartPointer<vtkActor> dot4;


        vtkSmartPointer<vtkActor> externDot;




        vtkSmartPointer<vtkActor> outcircle;
        vtkSmartPointer<vtkActor> midcircle ;



//private:
    void createTool() {

        // Your tool creation code
        /*vtkSmartPointer<vtkActor>*/ incircle = createCircle(15, 0, 0, 1.0, 0.0, 0.0);
       /* vtkSmartPointer<vtkActor> */dashline1 = createDashedLine(0, 25, 0, 512, 20, 1.0, 1.0, 0.0);
        /*vtkSmartPointer<vtkActor>*/ dashline2 = createDashedLine(25, 0, 512, 0, 20, 1.0, 0.5, 0.0);
       /* vtkSmartPointer<vtkActor>*/ dashline3 = createDashedLine(0, -25, 0, -512, 20, 1.0, 1.0, 0.0);
       /* vtkSmartPointer<vtkActor>*/ dashline4 = createDashedLine(-25, 0, -512, 0, 20, 1.0, 0.5, 0.0);
       /* vtkSmartPointer<vtkActor> */topCone = createCone(0, 240, 0, 90, 1.0, 1.0, 0.0);
       /* vtkSmartPointer<vtkActor> */rightCone = createCone(480, 0, 0, 0, 1.0, 0.5, 0.0);
      /*  vtkSmartPointer<vtkActor>*/ bottomCone = createCone(0, -240, 0, -90, 1.0, 1.0, 0.0);
       /* vtkSmartPointer<vtkActor>*/ leftCone = createCone(-480, 0, 0, 180, 1.0, 0.5, 0.0);
        /*vtkSmartPointer<vtkActor>*/ line1 = createLine(-10, 0, 10, 0, false, 1.0, 0.0, 0.0);
        /*vtkSmartPointer<vtkActor>*/ line2 = createLine(0, -10, 0, 10, false, 1.0, 0.0, 0.0);
      /*  vtkSmartPointer<vtkActor>*/ dot1 = createDot(0, 100, 1.0, 1.0, 0.0);
       /* vtkSmartPointer<vtkActor>*/ dot2 = createDot(0, -100, 1.0, 1.0, 0.0);
       /* vtkSmartPointer<vtkActor> */dot3 = createDot(100, 0, 1.0, 0.5, 0.0);
       /* vtkSmartPointer<vtkActor>*/ dot4 = createDot(-100, 0, 1.0, 0.5, 0.0);

//        /*vtkSmartPointer<vtkActor>*/ incircle = createCircle(25, 0, 0, 1.0, 0.0, 0.0);
//       /* vtkSmartPointer<vtkActor> */dashline1 = createDashedLine(0, 25, 0, 200, 20, 1.0, 1.0, 0.0);
//        /*vtkSmartPointer<vtkActor>*/ dashline2 = createDashedLine(25, 0, 200, 0, 20, 1.0, 0.5, 0.0);
//       /* vtkSmartPointer<vtkActor>*/ dashline3 = createDashedLine(0, -25, 0, -200, 20, 1.0, 1.0, 0.0);
//       /* vtkSmartPointer<vtkActor>*/ dashline4 = createDashedLine(-25, 0, -200, 0, 20, 1.0, 0.5, 0.0);
//       /* vtkSmartPointer<vtkActor> */topCone = createCone(0, 200, 0, 90, 1.0, 1.0, 0.0);
//       /* vtkSmartPointer<vtkActor> */rightCone = createCone(200, 0, 0, 0, 1.0, 0.5, 0.0);
//      /*  vtkSmartPointer<vtkActor>*/ bottomCone = createCone(0, -200, 0, -90, 1.0, 1.0, 0.0);
//       /* vtkSmartPointer<vtkActor>*/ leftCone = createCone(-200, 0, 0, 180, 1.0, 0.5, 0.0);
//        /*vtkSmartPointer<vtkActor>*/ line1 = createLine(-10, 0, 10, 0, false, 1.0, 0.0, 0.0);
//        /*vtkSmartPointer<vtkActor>*/ line2 = createLine(0, -10, 0, 10, false, 1.0, 0.0, 0.0);
//      /*  vtkSmartPointer<vtkActor>*/ dot1 = createDot(0, 150, 1.0, 1.0, 0.0);
//       /* vtkSmartPointer<vtkActor>*/ dot2 = createDot(0, -150, 1.0, 1.0, 0.0);
//       /* vtkSmartPointer<vtkActor> */dot3 = createDot(150, 0, 1.0, 0.5, 0.0);
//       /* vtkSmartPointer<vtkActor>*/ dot4 = createDot(-150, 0, 1.0, 0.5, 0.0);




        toolAssembly = vtkSmartPointer<vtkAssembly>::New();
       // toolAssembly->AddPart(incircle);
        toolAssembly->AddPart(dashline2);
        toolAssembly->AddPart(dashline4);
//        toolAssembly->AddPart(line1);
//        toolAssembly->AddPart(line2);

        toolAssemblyvertical= vtkSmartPointer<vtkAssembly>::New();
         toolAssemblyvertical->AddPart(dashline1);
         toolAssemblyvertical->AddPart(dashline3);

        lineAssembly = vtkSmartPointer<vtkAssembly>::New();
        lineAssembly->AddPart(line1);
        lineAssembly->AddPart(line2);

                        neededactors.push_back(topCone);
                        neededactors.push_back(rightCone);
                        neededactors.push_back(bottomCone);
                        neededactors.push_back(leftCone);
                        neededactors.push_back(dot1);
                        neededactors.push_back(dot2);
                        neededactors.push_back(dot3);
                        neededactors.push_back(dot4);
                         neededactors.push_back(incircle);

////        toolAssembly->AddPart(topCone);
////        toolAssembly->AddPart(rightCone);
////        toolAssembly->AddPart(bottomCone);
////        toolAssembly->AddPart(leftCone);

////        toolAssembly->AddPart(dot1);
////        toolAssembly->AddPart(dot2);
////        toolAssembly->AddPart(dot3);
////        toolAssembly->AddPart(dot4);
    }

    void createCircleAssembly() {
       /* vtkSmartPointer<vtkActor>*/ outcircle = createCircle(40, 0, 0, 1, 1, 0);
       /* vtkSmartPointer<vtkActor>*/ midcircle = createCircle(30, 0, 0, 0.3, 0.3, 0.1);
        /*vtkSmartPointer<vtkActor>*/ externDot = createDot(30, -25, 1, 1, 0.0);

        circleAssembly = vtkSmartPointer<vtkAssembly>::New();
        circleAssembly->AddPart(outcircle);
       // circleAssembly->AddPart(midcircle);
        circleAssembly->AddPart(externDot);
        style->SetSphereActor(externDot);







    }
    vtkSmartPointer<vtkActor> createCone(double x, double y, double z, double angle, double r, double g, double b) {

        vtkSmartPointer<vtkConeSource> coneSource = vtkSmartPointer<vtkConeSource>::New();
        coneSource->SetHeight(40.0); // Adjust cone height
        coneSource->SetRadius(10.0); // Adjust cone radius
        coneSource->SetResolution(50);

        // Transform the cone to position and rotate it
        vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
        transform->Translate(x, y, z);  // Set position
        transform->RotateZ(angle);      // Rotate the cone around the Z-axis

        vtkSmartPointer<vtkTransformPolyDataFilter> transformFilter = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
        transformFilter->SetInputConnection(coneSource->GetOutputPort());
        transformFilter->SetTransform(transform);
        transformFilter->Update();

        // Map the transformed cone geometry to an actor
        vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper->SetInputConnection(transformFilter->GetOutputPort());


        // Create an actor to represent the cone
        vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
        actor->SetMapper(mapper);
        actor->GetProperty()->SetColor(r, g, b);  // Set color

        return actor;

    }

    vtkSmartPointer<vtkActor> createCircle(double radius, double centerX, double centerY, double r, double g, double b)
    {

                vtkSmartPointer<vtkRegularPolygonSource> circle = vtkSmartPointer<vtkRegularPolygonSource>::New();
                circle->GeneratePolygonOff();
                circle->SetNumberOfSides(700);
                circle->SetRadius(radius);
                circle->SetCenter(centerX, centerY, 0);



                vtkSmartPointer<vtkPolyDataMapper> circleMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
                circleMapper->SetInputConnection(circle->GetOutputPort());

                vtkSmartPointer<vtkActor> circleActor = vtkSmartPointer<vtkActor>::New();
                circleActor->SetMapper(circleMapper);
                circleActor->GetProperty()->SetColor(r, g, b);
                circleActor->GetProperty()->SetLineWidth(1.5);

                return circleActor;

    }
    vtkSmartPointer<vtkActor> createLine(double x1, double y1, double x2, double y2, bool dashed, double r, double g, double b)
    {
        vtkSmartPointer<vtkLineSource> line = vtkSmartPointer<vtkLineSource>::New();
        line->SetPoint1(x1, y1, 0);
        line->SetPoint2(x2, y2, 0);

        vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        lineMapper->SetInputConnection(line->GetOutputPort());

        vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
        lineActor->SetMapper(lineMapper);
        lineActor->GetProperty()->SetColor(r, g, b);
        lineActor->GetProperty()->SetLineWidth(2);

        return lineActor;
    }

      vtkSmartPointer<vtkActor> createDashedLine(double x1, double y1, double x2, double y2, int dashCount, double r, double g, double b) {
        vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
        vtkSmartPointer<vtkCellArray> lines = vtkSmartPointer<vtkCellArray>::New();
        vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();

        // Calculate the length of each dash and the step between dashes
        double dx = (x2 - x1) / dashCount;
        double dy = (y2 - y1) / dashCount;

        for (int i = 0; i < dashCount; i += 2) {
            vtkIdType ids[2];

            // First point of the dash
            ids[0] = points->InsertNextPoint(x1 + i * dx, y1 + i * dy, 0);

            // Second point of the dash
            ids[1] = points->InsertNextPoint(x1 + (i + 1) * dx, y1 + (i + 1) * dy, 0);

            lines->InsertNextCell(2, ids);
        }

        polyData->SetPoints(points);

        polyData->SetLines(lines);

        vtkSmartPointer<vtkPolyDataMapper> lineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        lineMapper->SetInputData(polyData);

        vtkSmartPointer<vtkActor> lineActor = vtkSmartPointer<vtkActor>::New();
        lineActor->SetMapper(lineMapper);
        lineActor->GetProperty()->SetColor(r, g, b);
        lineActor->GetProperty()->SetLineWidth(0.5);

        return lineActor;
    }
    vtkSmartPointer<vtkActor> createDot(double x, double y, double r, double g, double b)
    {
        vtkSmartPointer<vtkSphereSource> sphere = vtkSmartPointer<vtkSphereSource>::New();
        sphere->SetCenter(x, y, 0);
        sphere->SetRadius(6);
        sphere->SetThetaResolution(100);
        sphere->SetPhiResolution(100);

        vtkSmartPointer<vtkPolyDataMapper> sphereMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        sphereMapper->SetInputConnection(sphere->GetOutputPort());

        vtkSmartPointer<vtkActor> sphereActor = vtkSmartPointer<vtkActor>::New();
        sphereActor->SetMapper(sphereMapper);
        sphereActor->GetProperty()->SetColor(r, g, b);



        return sphereActor;
    }

};
#endif // CROSSHAIR_H
