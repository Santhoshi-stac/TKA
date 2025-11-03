/*
    File Name       : Checkpoint.h
    Project Name    : TKA Robotic Surgery
    Created         : 18-11-2024
    Description     : Header file containing declaration for
                      displaying Femur and Tibia Checkpoint images
    Author(s)       : Anagha M. Gandha
    Version Number  : v0.1
*/

#ifndef CHECKPOINTIMG_H
#define CHECKPOINTIMG_H

#include <QWidget>
#include <QObject>
#include <QDir>
#include <QDebug>
#include <QString>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QStackedWidget>

#include <vtkSmartPointer.h>
#include <vtkActor.h>
#include <QVTKOpenGLWidget.h>
#include <vtkRenderer.h>
#include <vtkProperty.h>
#include <vtkPNGReader.h>
#include <vtkImageViewer2.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkCamera.h>
#include <vtkTextActor.h>
#include <vtkActor.h>
#include <vtkTextProperty.h>
#include <QLabel>
#include "spdlog.h"
		 

class CheckpointImg : public QWidget
{
    Q_OBJECT
public:
    explicit CheckpointImg(QWidget *parent = nullptr);

    QStackedWidget* m_qswCheckpt;
					   QLabel *m_lblRMSE; //santhoshi
    void setRMSEValue(double rmse);
    //void setCheckpointImage(const QString& qstrBone);

signals:

public slots:
    void slotCheckptCaptureClicked(double m_checkpoint[3], QString anatomy);

private:
    QVTKOpenGLWidget*  m_pvtkWidgetChkptFemur ;
    vtkSmartPointer<vtkImageViewer2> m_pvtkImageviewerFemur = vtkSmartPointer<vtkImageViewer2>::New();
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_openGlRenWinFemur = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();

    QVTKOpenGLWidget*  m_pvtkWidgetChkptTibia ;
    vtkSmartPointer<vtkImageViewer2> m_pvtkImageviewerTibia = vtkSmartPointer<vtkImageViewer2>::New();
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_openGlRenWinTibia = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();

    vtkSmartPointer<vtkRenderWindowInteractor> m_pvtkInter1 = vtkSmartPointer<vtkRenderWindowInteractor>::New();
    vtkSmartPointer<vtkRenderWindowInteractor> m_pvtkInter2 = vtkSmartPointer<vtkRenderWindowInteractor>::New();

    vtkSmartPointer<vtkTextActor> actorL = vtkSmartPointer<vtkTextActor>::New();
    vtkSmartPointer<vtkTextActor> actorM = vtkSmartPointer<vtkTextActor>::New();

    void setChkptImageFemur();
    void setChkptImageTibia();

    double m_FemurCheckPt[3];
    double m_TibiaCheckPt[3];
};

#endif // CHECKPOINTIMG_H
