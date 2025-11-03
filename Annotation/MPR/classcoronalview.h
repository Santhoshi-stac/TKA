#ifndef CLASSCORONALVIEW_H
#define CLASSCORONALVIEW_H

#include <QVTKOpenGLWidget.h>
//#include <QVTKOpenGLNativeWidget.h>
#include <QWidget>
#include <QDir>
#include <QDebug>
#include <QVBoxLayout>
#include <QMouseEvent>

#include <vtkCamera.h>
#include <vtkCellPicker.h>
#include "vtkDICOMImageReader.h"
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include "vtkImageData.h"
#include <vtkImagePlaneWidget.h>
#include <vtkPiecewiseFunction.h>
#include <vtkPlane.h>
#include <vtkPlaneSource.h>
#include <vtkPlaneWidget.h>
#include <vtkProperty.h>
#include <vtkRenderer.h>
#include <vtkRendererCollection.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkResliceCursor.h>
#include "vtkResliceCursorActor.h"
#include "vtkResliceCursorLineRepresentation.h"
#include "vtkResliceCursorPolyDataAlgorithm.h"
#include "vtkResliceCursorRepresentation.h"
#include "vtkResliceCursorWidget.h"
#include "vtkResliceImageViewer.h"
#include "vtkSmartPointer.h"
#include "vtkImageMedian3D.h"


#include <vtkActor.h>
#include <vtkAlgorithm.h>
#include <vtkAlgorithmOutput.h>
#include <vtkAssembly.h>
#include <vtkAxesActor.h>
#include <vtkCallbackCommand.h>
#include <vtkCommand.h>
#include <vtkExecutive.h>
#include "vtkDICOMImageReader.h"
#include <vtkInformation.h>
#include "vtkImageData.h"
#include <vtkImagePlaneWidget.h>
#include <vtkInteractorStyleImage.h>
#include <vtkPiecewiseFunction.h>
#include <vtkPlane.h>
#include <vtkPlaneSource.h>
#include <vtkPlaneWidget.h>
#include <vtkProperty.h>
#include <vtkPropPicker.h>
#include "vtkTransform.h"
#include <vtkViewport.h>

#include <vtkEventQtSlotConnect.h>
#include "vtkCornerAnnotation.h"
#include "vtkNamedColors.h"
#include "vtkTextProperty.h"
#include "vtkImageFlip.h"
#include "CrossHair.h"

#include <array>

//d
#include "Annotation/Interactors/CustomInteractorStyle.h"


class ResliceCursorCallback : public vtkCommand {
public:
    static ResliceCursorCallback* New() {
        return new ResliceCursorCallback;
    }

    vtkTypeMacro(ResliceCursorCallback, vtkCommand);

    // These must be set after creation
    vtkSmartPointer<vtkResliceCursorWidget> ResliceCursorWidget;
    vtkSmartPointer<vtkAssembly> CircleActor;
   //   vtkSmartPointer<vtkResliceCursorWidget> reslicewidget;

    void Execute(vtkObject* caller, unsigned long eventId, void* callData) override {

        if (!ResliceCursorWidget || !CircleActor)
            return;

        vtkResliceCursorRepresentation* rep =
            static_cast<vtkResliceCursorRepresentation*>(ResliceCursorWidget->GetRepresentation());

        if (!rep)
            return;

        double center[3];

        rep->GetResliceCursor()->GetCenter(center);

        // Move the circle actor to the new center
        CircleActor->SetPosition(center);
        double initialActorPos[3];
        CircleActor->GetPosition(initialActorPos);
        ResliceCursorWidget->GetInteractor()->GetRenderWindow()->GetRenderers()->Render();

        // Re-render
        ResliceCursorWidget->GetInteractor()->GetRenderWindow()->Render();
    }
};

class ClassCoronalView : public QWidget
{
    Q_OBJECT
public:
    explicit ClassCoronalView(QWidget *parent = nullptr);

    QVTKOpenGLWidget *m_QVTKOpenGLWidgetCoronal;
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_RenderWindowCoronal = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    vtkSmartPointer<vtkResliceImageViewer>m_ResliceImageViewerCoronal = vtkSmartPointer<vtkResliceImageViewer>::New();
    vtkSmartPointer<vtkRenderWindowInteractor> m_InteractionCoronal = vtkSmartPointer<vtkRenderWindowInteractor> ::New();
    vtkResliceCursorLineRepresentation* rep;
    vtkSmartPointer<CustomInteractorStyle> style_custom = vtkSmartPointer<CustomInteractorStyle> ::New();
    int imgwidth;
    double pixelspacing;
    double offsetcoronal;
    double m_parallelScale = 0;
    int m_winLevel;
    int m_winWidth;

    void coronalView(vtkDICOMImageReader *reader, QString selKnee);
    void coronalView(vtkImageData *imagedata, QString selKnee);
    void ExecuteCoronal(vtkObject* caller, unsigned long eventId, void* callData); //this function is not used
    ToolVisualizer toolVisualizer;

signals:
    void signalPickedPtCoronal(std::array<double, 3> point );
    void pointinCoronal(bool coronal);
    void corSlice(double* newslice);//d

    //d
private:
    bool leftonly;
    bool coronal = false;

    vtkNew<vtkCornerAnnotation> txtL;
    vtkNew<vtkCornerAnnotation> txtM;
    void setCornerAnnotinCor(); //M,L,S,I text annotation //anagha

protected:
    void mouseDoubleClickEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton)
        {
            //            if (this->windowState() & Qt::WindowFullScreen)
            //            {
            qDebug()<<"1";
            int axialpickedpt[2];
            m_RenderWindowCoronal->GetInteractor()->GetEventPosition(axialpickedpt);

            vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
            picker->Pick(axialpickedpt[0], axialpickedpt[1], 0, m_RenderWindowCoronal->GetRenderers()->GetFirstRenderer());

            double pickedPosition[3];
            picker->GetPickPosition(pickedPosition);

            // std::array<double, 3> point = {286-pickedPosition[0], pickedPosition[1], pickedPosition[2]};
            std::array<double, 3> point = {/*offsetcoronal-*/pickedPosition[0], pickedPosition[1], pickedPosition[2]};          

            toolVisualizer.circleAssembly->SetPosition(pickedPosition);

            qDebug()<< "Picked position in Coronal: ("
                    << pickedPosition[0] << ", "
                    << pickedPosition[1] << ", "
                    << pickedPosition[2] << ")" ;

            qDebug()<< "Picked point coronal: ("
                    << point[0] << ", "
                    << point[1] << ", "
                    << point[2] << ")" ;

            emit pointinCoronal(true);

            emit signalPickedPtCoronal(point);

            //            }
            //            else
            //            {
            //                qDebug()<<"2";
            //            }
        }

        // Call the base class implementation
        QWidget::mouseDoubleClickEvent(event);
    }
    void mousePressEvent(QMouseEvent *event) override
    {
        if(event->buttons() & Qt::LeftButton && event->buttons() & Qt::RightButton  )
        {
            qDebug()<<"nothing";
            leftonly= false;
            //return;
        }
        //        else  if (event->button() == Qt::LeftButton)
        //            {
        //            if(leftonly=true)
        //                {
        //                qDebug() << "Coronal Left ";
        //                int axialpickedpt[2];
        //                m_RenderWindowCoronal->GetInteractor()->GetEventPosition(axialpickedpt);

        //                vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
        //                picker->Pick(axialpickedpt[0], axialpickedpt[1], 0, m_RenderWindowCoronal->GetRenderers()->GetFirstRenderer());

        //                double pickedPosition[3];
        //                picker->GetPickPosition(pickedPosition);
        //                std::array<double, 3> point = {pickedPosition[0], pickedPosition[1], pickedPosition[2]};

        //                qDebug()<< "Picked position: ("
        //                          << pickedPosition[0] << ", "
        //                          << pickedPosition[1] << ", "
        //                          << pickedPosition[2] << ")" ;

        //         emit signalPickedPtCoronal(point);
        //            }

        //        }
        QWidget::mousePressEvent(event); // Call the base class to ensure event propagation
    }
    void wheelEvent(QWheelEvent *event) override
    {
        int currentslice=m_ResliceImageViewerCoronal->GetSlice();
        int maxSlice = m_ResliceImageViewerCoronal->GetSliceMax();
        int minSlice = m_ResliceImageViewerCoronal->GetSliceMin();

        if (event->angleDelta().y() > 0) {
             qDebug() << "Mouse wheel rolled up ";
            if (currentslice < maxSlice) {
                m_ResliceImageViewerCoronal->SetSlice(currentslice + 1);
                qDebug() << "Moving to next slice in Coronal: " << currentslice + 1;
            }

        } else {
              qDebug() << "Mouse wheel rolled down ";
            if (currentslice > minSlice) {
                m_ResliceImageViewerCoronal->SetSlice(currentslice - 1);
                  qDebug() << "Moving to prev slice in Coronal: " << currentslice - 1;
            }

        }
        double* cor_center;
        cor_center = m_ResliceImageViewerCoronal->GetResliceCursor()->GetCenter();
        //qDebug() << "cor_center: " <<cor_center[0]<<cor_center[1]<<cor_center[2];
        emit corSlice(cor_center);


        toolVisualizer.circleAssembly->SetPosition(cor_center);
        m_ResliceImageViewerCoronal->GetRenderWindow()->Render();



        QWidget::wheelEvent(event);
    }
};

#endif // CLASSCORONALVIEW_H
