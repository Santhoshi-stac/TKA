#include "fiducialswindow.h"



fiducialswindow::fiducialswindow(QWidget *parent) : QWidget(parent)
{
    qDebug()<<" fiducial markers windpw ";
    m_qvtkToolwin = new QVTKOpenGLNativeWidget (this);
    m_openGLToolWin = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    m_qvtkToolwinRenderer = vtkSmartPointer<vtkRenderer>::New();

    m_qvtkToolwin->SetRenderWindow(m_openGLToolWin);  // Attach render window to widget
    m_openGLToolWin->AddRenderer(m_qvtkToolwinRenderer);  // Add renderer to render window
    m_openGLToolWin->GetInteractor()->SetInteractorStyle(nullptr);

    m_openGLToolWin->GlobalWarningDisplayOff();

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(m_qvtkToolwin);
    this->setLayout(mainLayout);



    // Print the widget size at this point
    qDebug() << "m_qvtkToolwin size:" << m_qvtkToolwin->size();
    qDebug() << "this widget size:" << this->size();
}


void fiducialswindow::slotRemoveFRefActors(bool st)
{
    m_boolisFRefVisible = st; // true - not found
    for (auto &actor : sphereActorsF) {
        actor->SetVisibility(!m_boolisFRefVisible);
    }
}

void fiducialswindow::slotRemoveTRefActors(bool st)
{
    m_boolisTRefVisible = st;
    for (auto &actor : sphereActorsTib) {
        actor->SetVisibility(!m_boolisTRefVisible);
    }
}

void fiducialswindow::slotRemoveToolActors(bool st)
{
    m_boolisToolVisible = st;

    for (auto &actor : sphereActorsT) {
        actor->SetVisibility(!m_boolisToolVisible);
    }
}


void fiducialswindow::slotFiducials(const QList<QVariantMap> &femurData, const QList<QVariantMap> &tibiaData, const QList<QVariantMap> &toolData)
{

    if (boolOnce) {


        for (auto &actor : sphereActorsF) {       
//            actor->GetProperty()->LightingOff();
            m_qvtkToolwinRenderer->AddActor(actor);
        }
        for (auto &actor : sphereActorsTib) {
//             actor->GetProperty()->LightingOff();
            m_qvtkToolwinRenderer->AddActor(actor);
        }
        for (auto &actor : sphereActorsT) {
//             actor->GetProperty()->LightingOff();
            m_qvtkToolwinRenderer->AddActor(actor);
        }

        // Plane dimensions
        double width = 2000.0;
        double height = 1500.0;

        vtkSmartPointer<vtkPlaneSource> planeSource = vtkSmartPointer<vtkPlaneSource>::New();

        // Center the plane at origin (0,0,0)
        planeSource->SetOrigin(-width / 2.0, -height / 2.0, 0.0);
        planeSource->SetPoint1(width / 2.0, -height / 2.0, 0.0);
        planeSource->SetPoint2(-width / 2.0, height / 2.0, 0.0);

        planeSource->Update();

        vtkSmartPointer<vtkPolyDataMapper> planeMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        planeMapper->SetInputConnection(planeSource->GetOutputPort());

        vtkSmartPointer<vtkActor> planeActor = vtkSmartPointer<vtkActor>::New();
        planeActor->SetMapper(planeMapper);

        // Optional: Set plane color (light gray)

//        m_qvtkToolwinRenderer->AddActor(planeActor);

        boolOnce = false;

        // After adding planeActor to renderer

        vtkCamera* camera = m_qvtkToolwinRenderer->GetActiveCamera();
        camera->SetParallelProjection(true);
        camera->SetPosition(0.0, 0.0, 500.0);
        camera->SetFocalPoint(0.0, 0.0, 0.0);
        camera->SetViewUp(0.0, -1.0, 0.0);
        camera->SetParallelScale(height / 2.0);  // half the plane height
        camera->Zoom(1.2);



        // Calculate aspect ratios
        double widgetWidth = m_qvtkToolwin->width();
        double widgetHeight = m_qvtkToolwin->height();
        double widgetAspect = widgetWidth / widgetHeight;
        double planeAspect = width / height;
        double widthScaleFactor = widgetAspect / planeAspect;


        // Stretch plane horizontally
        planeActor->SetScale(widthScaleFactor, 1.0, 1.0);




        double aspect = widgetWidth / widgetHeight;

        double visibleHeight = height;
        double visibleWidth = visibleHeight * aspect;

        // Vertical line
        vtkSmartPointer<vtkLineSource> verticalLine = vtkSmartPointer<vtkLineSource>::New();
        verticalLine->SetPoint1(0.0, visibleHeight / 2.0, 0.0);
        verticalLine->SetPoint2(0.0, -visibleHeight / 2.0, 0.0);
        verticalLine->Update();

        vtkSmartPointer<vtkPolyDataMapper> verticalLineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        verticalLineMapper->SetInputConnection(verticalLine->GetOutputPort());

        vtkSmartPointer<vtkActor> verticalLineActor = vtkSmartPointer<vtkActor>::New();
        verticalLineActor->SetMapper(verticalLineMapper);              // <-- THIS WAS MISSING
        verticalLineActor->GetProperty()->SetColor(0.5, 0.5, 0.5); // grey
        verticalLineActor->GetProperty()->SetOpacity(0.7);          // light transparent
        verticalLineActor->GetProperty()->SetLineWidth(1);
        verticalLineActor->GetProperty()->LightingOff();

        // ... horizontal line code unchanged


        // Horizontal line
        vtkSmartPointer<vtkLineSource> horizontalLine = vtkSmartPointer<vtkLineSource>::New();
        horizontalLine->SetPoint1(-visibleWidth / 2.0, 0.0, 0.0);
        horizontalLine->SetPoint2(visibleWidth / 2.0, 0.0, 0.0);
        horizontalLine->Update();

        vtkSmartPointer<vtkPolyDataMapper> horizontalLineMapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        horizontalLineMapper->SetInputConnection(horizontalLine->GetOutputPort());

        vtkSmartPointer<vtkActor> horizontalLineActor = vtkSmartPointer<vtkActor>::New();
        horizontalLineActor->SetMapper(horizontalLineMapper);
        horizontalLineActor->GetProperty()->SetColor(0.5, 0.5, 0.5); // grey
        horizontalLineActor->GetProperty()->SetOpacity(0.7);          // light transparent
        horizontalLineActor->GetProperty()->SetLineWidth(1);
         horizontalLineActor->GetProperty()->LightingOff();

        m_qvtkToolwinRenderer->AddActor(verticalLineActor);
        m_qvtkToolwinRenderer->AddActor(horizontalLineActor);

//        m_qvtkToolwin->GetRenderWindow()->Render();

    }


//    qDebug()<<" tool size"<<toolData.size();
//    qDebug()<<" fem size"<<femurData.size();
//    qDebug()<<" tib size"<<tibiaData.size();


    if (!femurData.isEmpty() && femurData.size() <= m_FrefFiducials)
    {
//        qDebug()<<" fem vis";

        for (int i = 0; i < femurData.size(); ++i) {
            const QVariantMap& fiducial = femurData[i];
            double x = fiducial["x"].toDouble();
            double y = fiducial["y"].toDouble();
            double z = fiducial["z"].toDouble();
            double radius = fiducial["radius"].toDouble() *2;
            bool status = fiducial["status"].toBool();

            auto sphereSource = vtkSphereSource::SafeDownCast(sphereActorsF[i]->GetMapper()->GetInputAlgorithm());
                 if (sphereSource) {
                     sphereSource->SetRadius(radius);
                     sphereSource->Update();
                 }

            sphereActorsF[i]->SetPosition(x, y, 0);
            if (status){
                sphereActorsF[i]->GetProperty()->SetColor(1.0, 0.65, 0.0); // true = green
            }
            else if (!status){
                sphereActorsF[i]->GetProperty()->SetColor(1.0, 0.0, 0.0); // false = red
            }
        }
    }

    if (!tibiaData.isEmpty() && tibiaData.size() <= m_TrefFiducials)
    {
//        qDebug()<<" tib vis";

        // Update positions and radii
        for (int i = 0; i < tibiaData.size(); ++i) {
            const QVariantMap& fiducial = tibiaData[i];
            double x = fiducial["x"].toDouble();
            double y = fiducial["y"].toDouble();
            double z = fiducial["z"].toDouble();
            double radius = fiducial["radius"].toDouble()*2;
            bool status = fiducial["status"].toBool();

            auto sphereSource = vtkSphereSource::SafeDownCast(sphereActorsTib[i]->GetMapper()->GetInputAlgorithm());
                 if (sphereSource) {
                     sphereSource->SetRadius(radius);
                     sphereSource->Update();
                 }

            sphereActorsTib[i]->SetPosition(x, y, 0);
            if (status){
                sphereActorsTib[i]->GetProperty()->SetColor(1.0, 0.43, 0.71); // true = yellow
            }
            else if (!status){
                sphereActorsTib[i]->GetProperty()->SetColor(1.0, 0.0, 0.0); // false = red
            }
        }
    }

    if (!toolData.isEmpty() && toolData.size() <= m_toolFiducials)
    {
//        qDebug()<<" tool vis";
        // Update positions and radii
        for (int i = 0; i < toolData.size(); ++i) {

            const QVariantMap& fiducial = toolData[i];
            double x = fiducial["x"].toDouble();
            double y = fiducial["y"].toDouble();
            double z = fiducial["z"].toDouble();
            double radius = fiducial["radius"].toDouble()*2;
            bool status = fiducial["status"].toBool();

            auto sphereSource = vtkSphereSource::SafeDownCast(sphereActorsT[i]->GetMapper()->GetInputAlgorithm());
                 if (sphereSource) {
                     sphereSource->SetRadius(radius);
                     sphereSource->Update();
                 }

            sphereActorsT[i]->SetPosition(x, y, 0);
            if (status){
                sphereActorsT[i]->GetProperty()->SetColor(1.0, 1.0, 1.0); // true = yellow
            }
            else if (!status){
                sphereActorsT[i]->GetProperty()->SetColor(1.0, 0.0, 0.0); // false = red
            }
        }
    }
    m_qvtkToolwinRenderer->ResetCameraClippingRange();

    m_qvtkToolwinRenderer->GetRenderWindow()->Render();

}




void fiducialswindow::drawQuadrantGraph()
{

    while (sphereActorsF.size() < m_FrefFiducials) {
        qDebug()<<" creating actors ";
        auto sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        sphereSource->SetRadius(5);

        auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper->SetInputConnection(sphereSource->GetOutputPort());

        auto actor = vtkSmartPointer<vtkActor>::New();
        actor->SetMapper(mapper);
        actor->SetPosition(0,0,0);

        sphereActorsF.append(actor);
    }


    while (sphereActorsTib.size() < m_TrefFiducials) {
        qDebug()<<" creating actors tibia ";

        auto sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        sphereSource->SetRadius(5);

        auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper->SetInputConnection(sphereSource->GetOutputPort());

        auto actor = vtkSmartPointer<vtkActor>::New();
        actor->SetMapper(mapper);
        actor->SetPosition(0,0,0);

        sphereActorsTib.append(actor);
    }

    while (sphereActorsT.size() < m_toolFiducials) {

        auto sphereSource = vtkSmartPointer<vtkSphereSource>::New();
        sphereSource->SetRadius(5);

        auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper->SetInputConnection(sphereSource->GetOutputPort());

        auto actor = vtkSmartPointer<vtkActor>::New();
        actor->SetMapper(mapper);
        actor->SetPosition(0,0,0);

        sphereActorsT.append(actor);
    }


    m_openGLToolWin->GetInteractor()->SetInteractorStyle(nullptr);

    m_openGLToolWin->Start();
}
