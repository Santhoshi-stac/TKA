#ifndef CLASSAXIALVIEW_H
#define CLASSAXIALVIEW_H

#include <QVTKOpenGLWidget.h>
#include <QWidget>
#include <QDir>
#include <QObject>
#include <QDebug>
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
#include "vtkImageReslice.h"
#include "vtkImageMedian3D.h"

//#include <vtkDICOMMetaData.h>
//#include <vtkMedicalImageProperties.h>
#include <vtkTextProperty.h>
//#include <vtkDICOMReader.h>


#include <vtkActor.h>
#include <vtkAlgorithm.h>
#include <vtkAlgorithmOutput.h>
#include <vtkAssembly.h>
#include <vtkAxesActor.h>
#include <vtkCallbackCommand.h>
#include <vtkCommand.h>
#include <vtkExecutive.h>
#include <vtkInformation.h>
#include <vtkInteractorStyleImage.h>
#include <vtkPropPicker.h>
#include "vtkTransform.h"
#include <vtkViewport.h>
#include "vtkEventQtSlotConnect.h"
#include "vtkCommand.h"
#include "vtkObject.h"
#include <vtkCornerAnnotation.h>

#include <vector>
#include <array>
#include <QPainter>
#include "Annotation/Interactors/CustomInteractorStyle.h"
#include <vtkDiskSource.h>
#include <vtkNamedColors.h>
#include <vtkRegularPolygonSource.h>
#include "CrossHair.h"




class ClassAxialView : public QWidget
{
    Q_OBJECT
public:
    explicit ClassAxialView(QWidget *parent = nullptr);

    QVTKOpenGLWidget *m_QVTKOpenGLWidgetAxial;
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_RenderWindowAxial = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    vtkSmartPointer<vtkResliceImageViewer>m_ResliceImageViewerAxial = vtkSmartPointer<vtkResliceImageViewer>::New();
    vtkSmartPointer<vtkRenderWindowInteractor> m_InteractionAxial = vtkSmartPointer<vtkRenderWindowInteractor> ::New();
    vtkResliceCursorLineRepresentation* rep;
    vtkSmartPointer<CustomInteractorStyle> style_custom = vtkSmartPointer<CustomInteractorStyle>::New(); //dhanyasree




    double m_parallelScale = 0;
    int m_winLevel = 0;
    int m_winWidth = 0;

    void axialView(vtkDICOMImageReader *reader, QString m_qstrselKnee);
    void axialView(vtkImageData* imagedata, QString selKnee);
    void ExecuteAxial(vtkObject* caller, unsigned long eventId, void* callData); //this function is not used
     vtkSmartPointer<vtkActor> diskActor = vtkSmartPointer<vtkActor>::New();
     vtkSmartPointer<vtkRegularPolygonSource> circleSource =  vtkSmartPointer<vtkRegularPolygonSource>::New();
       ToolVisualizer toolVisualizer;

signals:
    void signalPickedPtAxial(std::array<double, 3> point);
    void axeSlice(double* newSlice);//d

private:
    bool leftonly; //d

    vtkNew<vtkCornerAnnotation> txtL;
    vtkNew<vtkCornerAnnotation> txtM;
    void setCornerAnnotinAx(); //M,L,A,P text annotation //anagha


    //d
protected:
    void mouseMoveEvent(QMouseEvent* event) override
     {
         QWidget::mouseMoveEvent(event);  // Call base for normal behavior

         if (m_ResliceImageViewerAxial->GetResliceCursor() && toolVisualizer.circleAssembly)
         {
             double center[3];
             m_ResliceImageViewerAxial->GetResliceCursor()->GetCenter(center);
             toolVisualizer.circleAssembly->SetPosition(center);
             m_ResliceImageViewerAxial->GetRenderWindow()->Render();  // Update render window
         }
     }
    void mouseDoubleClickEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton)
        {
            //            if (this->windowState() & Qt::WindowFullScreen)
            //            {
            qDebug()<<"1";
            int axialpickedpt[2];
            m_RenderWindowAxial->GetInteractor()->GetEventPosition(axialpickedpt);

            vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
            picker->Pick(axialpickedpt[0], axialpickedpt[1], 0, m_RenderWindowAxial->GetRenderers()->GetFirstRenderer());

            double pickedPosition[3];
            picker->GetPickPosition(pickedPosition);
            std::array<double, 3> point = {pickedPosition[0], pickedPosition[1], pickedPosition[2]};
              toolVisualizer.circleAssembly->SetPosition(pickedPosition);

            qDebug()<< "Picked position in Axial: ("
                    << pickedPosition[0] << ", "
                    << pickedPosition[1] << ", "
                    << pickedPosition[2] << ")" ;

            emit signalPickedPtAxial(point);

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
        //           else  if (event->button() == Qt::LeftButton)
        //        {
        //            if(leftonly=true)
        //            {
        //                qDebug() << "Axial left";
        //                int axialPickedPt[2];
        //                           m_RenderWindowAxial->GetInteractor()->GetEventPosition(axialPickedPt);

        //                           // Use a vtkPropPicker to pick the 3D point in the scene
        //                           vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
        //                           picker->Pick(axialPickedPt[0], axialPickedPt[1], 0, m_RenderWindowAxial->GetRenderers()->GetFirstRenderer());

        //                           // Get the picked 3D position
        //                           double pickedPosition[3];
        //                           picker->GetPickPosition(pickedPosition);
        //                           std::array<double, 3> point = {pickedPosition[0], pickedPosition[1], pickedPosition[2]};

        //                           // Output the picked position
        //                           qDebug() << "Picked position: ("
        //                                    << pickedPosition[0] << ", "
        //                                    << pickedPosition[1] << ", "
        //                                    << pickedPosition[2] << ")";
        //                           emit signalPickedPtAxial(point);

        //            }
        //         }

        QWidget::mousePressEvent(event); // Call the base class to ensure event propagation
    }

    void wheelEvent(QWheelEvent *event) override
    {
        int currentslice=m_ResliceImageViewerAxial->GetSlice();
        int maxSlice = m_ResliceImageViewerAxial->GetSliceMax();
        int minSlice = m_ResliceImageViewerAxial->GetSliceMin();

        if (event->angleDelta().y() > 0) {
            qDebug() << "Mouse wheel rolled up ";
            if (currentslice < maxSlice) {
                m_ResliceImageViewerAxial->SetSlice(currentslice + 1);
                qDebug() << "Moving to next slice in Axial: " << currentslice + 1;
            }

        } else {
            qDebug() << "Mouse wheel rolled down ";
            if (currentslice > minSlice) {
                m_ResliceImageViewerAxial->SetSlice(currentslice - 1);
                qDebug() << "Moving to prev slice in Axial: " << currentslice - 1;
            }
        }

        double* axe_center;
        axe_center = m_ResliceImageViewerAxial->GetResliceCursor()->GetCenter();

        //qDebug() << "axe_center: " <<axe_center[0]<<axe_center[1]<<axe_center[2];
        emit axeSlice(axe_center);
        toolVisualizer.circleAssembly->SetPosition(axe_center);
        m_ResliceImageViewerAxial->GetRenderWindow()->Render();



        QWidget::wheelEvent(event);
    }


};

#endif // CLASSAXIALVIEW_H
