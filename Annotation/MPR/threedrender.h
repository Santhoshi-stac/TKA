/*
 * File Name : ThreedRender.h
 * Version Number: 1
 * Project Code : HTG060D
 * Description of the contents of the file : Header of ThreedRender of MPR module
 * Developer :Anagha M Gandha
 * Revision History : 1-8-2024
*/



#ifndef THREEDRENDER_H
#define THREEDRENDER_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QDir>
#include <QMouseEvent>
#include <QWidget>
#include <array>
#include <vtkImplicitBoolean.h>
#include <vtkBox.h>

#include <AppCommon/vtkincludes.h>
#include <AppCommon/imageconfiguration.h>
#include "Annotation/Interactors/d3CustomInteractorStyle.h"

//struct to store config values from file
struct CameraConfig {
    double direction[3];
    double viewUp[3];
    double location[3];
};

class ThreeDRender : public QWidget
{
    Q_OBJECT
public:
    explicit ThreeDRender(QWidget *parent = nullptr);

    void Execute3D(vtkObject *caller, unsigned long eventId, void *callData); //function not used
    void setOrienActPos(double* actorBounds);
    void Femur3D();
    void Tibia3D();
    void Femur3D(vtkImageData* stichedFemurData, int isovalue, int b);
    void Tibia3D(vtkImageData* stichedTibiaData, int isovalue, int b);
    void FemurStlWrite(vtkImageData* stichedFemur,  int isovalue,  int b);
    void TibiaStlWrite(vtkImageData* stichedFemur,  int isovalue, int b);


    void RemoveBoneActor();

    vtkSmartPointer<vtkActor> GetFemurActor();
    vtkSmartPointer<vtkActor> GetTibiaActor();

    QVTKOpenGLWidget *m_VTK3DWidget;
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_3DRenderWindow  =vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    vtkSmartPointer<vtkRenderWindowInteractor> m_3DInteractor = vtkSmartPointer<vtkRenderWindowInteractor>::New();
    vtkSmartPointer<vtkRenderer> m_3DRenderer = vtkSmartPointer<vtkRenderer>::New();
    vtkNew<vtkActor> boneActorfemur;
    vtkNew<vtkActor> boneActortibia;

    double* m_actorBounds;

    //QString m_typeSelection; //phantom-patient selection in browse page

    //to set camera orientation
    QMap<QString, QString> configMap; //private variable
    CameraConfig getConfigForAnatomy(const QString &anatomy, int id);
    void loadConfigMap();
   // void setStlPaths(/*const QString& qstrStlFull,*/ const QString &qstrStlFemur, const QString qstrStlTibia);

    int m_iContourNum; int m_iContourValue;
    void getHUValueFromTags(int contourNo, double contourValue);


    // vtkSmartPointer<vtkImagePlaneWidget> planeWidget[3];
     //  vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();

signals:
    void signalPickedPt3D(std::array<double, 3> point);

private:

    vtkNew<vtkNamedColors> colors;

    //for VR
    //    vtkSmartPointer<vtkColorTransferFunction> colorTransferFunction = vtkSmartPointer<vtkColorTransferFunction>::New();
    //    vtkSmartPointer<vtkGPUVolumeRayCastMapper> volumeMapper = vtkSmartPointer<vtkGPUVolumeRayCastMapper>::New();
    //    vtkSmartPointer<vtkPiecewiseFunction> opacityTransferFunction = vtkSmartPointer<vtkPiecewiseFunction>::New();
    //    vtkSmartPointer<vtkVolume> volume1 = vtkSmartPointer<vtkVolume>::New();

    //    vtkSmartPointer<vtkTransform> transform1 =  vtkSmartPointer<vtkTransform>::New();
    //    vtkSmartPointer<vtkTransform> transform2 =  vtkSmartPointer<vtkTransform>::New();

    //dhanyasree //custom 3d interactor
    vtkSmartPointer<d3CustomInteractorStyle> adjust =vtkSmartPointer<d3CustomInteractorStyle> ::New();
                //vtkNew<vtkCornerAnnotation> cornerAnnotation;

    float orientation[6]; // Class variable to store orientation values (0020,0037)

    QMap<QString, QString> valueMap;

    //anagha 03-01-2025
    vtkSmartPointer <vtkAnnotatedCubeActor> setOrientationMarker();
    vtkSmartPointer <vtkProperty> setBoneProperty();
    vtkNew <vtkProperty> m_pvtkBoneProperty;
    vtkNew <vtkAnnotatedCubeActor> orienCubeActor;
    vtkNew <vtkOrientationMarkerWidget> orienMarkerWdgt;

    int femurslice,tibslice;

public slots:
    void configValues(const QStringList &values);
 void slotclipsliceno(int femslice, int tibiaslice, int femurhip,int tibankle);
 void slotManual(bool);
    void slotAI(bool);


private:
    bool leftonly;
    QString m_qstrDcmFemur;
    QString m_qstrDcmTibia;

protected:
  //  bool event(QEvent *event) override;
    //    void mousePressEvent(QMouseEvent *event) override
    //        {
    //            if (event->button() == Qt::LeftButton) {
    //                qDebug() << "ThreeD Left ";

    //                int axialpickedpt[2];
    //                m_3DRenderWindow->GetInteractor()->GetEventPosition(axialpickedpt);

    //                vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
    //                picker->Pick(axialpickedpt[0], axialpickedpt[1], 0, m_3DRenderWindow->GetRenderers()->GetFirstRenderer());

    //                double pickedPosition[3];
    //                picker->GetPickPosition(pickedPosition);
    //                std::array<double, 3> point = {pickedPosition[0], pickedPosition[1], pickedPosition[2]};

    //                qDebug()<< "Picked position: ("
    //                          << pickedPosition[0] << ", "
    //                          << pickedPosition[1] << ", "
    //                          << pickedPosition[2] << ")" ;

    //               emit signalPickedPt3D(point);


    //            } else if (event->button() == Qt::RightButton) {
    //                qDebug() << "ThreeD Right";
    //            }

    //            QWidget::mousePressEvent(event); // Call the base class to ensure event propagation
    //        }

    //        void mouseMoveEvent(QMouseEvent *event) override
    //        {
    //            qDebug() << "Mouse moved to position:" << event->pos();


    //            QWidget::mouseMoveEvent(event);
    //        }

    void mouseDoubleClickEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton)
        {
            //            if (this->windowState() & Qt::WindowFullScreen)
            //            {
            //qDebug()<<"1";
            int axialpickedpt[2];
            m_3DRenderWindow->GetInteractor()->GetEventPosition(axialpickedpt);

            vtkSmartPointer<vtkPropPicker> picker = vtkSmartPointer<vtkPropPicker>::New();
            picker->Pick(axialpickedpt[0], axialpickedpt[1], 0, m_3DRenderWindow->GetRenderers()->GetFirstRenderer());

            double pickedPosition[3];
            picker->GetPickPosition(pickedPosition);
            std::array<double, 3> point = {pickedPosition[0], pickedPosition[1], pickedPosition[2]};

            qDebug()<< "Picked position in 3D: ("
                    << pickedPosition[0] << ", "
                    << pickedPosition[1] << ", "
                    << pickedPosition[2] << ")" ;

            emit signalPickedPt3D(point);
        }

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

        QWidget::mousePressEvent(event); // Call the base class to ensure event propagation
    }
};

#endif // THREEDRENDER_H
