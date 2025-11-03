#include "checkpointimgless.h"

CheckpointImgless::CheckpointImgless(QWidget *parent) : QWidget(parent)
{
     SPDLOG_INFO("CheckpointImgless");
    m_pvtkWidgetChkptFemur = new QVTKOpenGLWidget;
    m_pvtkImageviewerFemur->OffScreenRenderingOn();
    m_pvtkImageviewerFemur->SetRenderWindow(m_openGlRenWinFemur);
    m_pvtkWidgetChkptFemur->SetRenderWindow(m_openGlRenWinFemur);
    m_openGlRenWinFemur->GetInteractor()->SetInteractorStyle(nullptr);

    m_pvtkWidgetChkptTibia = new QVTKOpenGLWidget;
    m_pvtkImageviewerTibia->OffScreenRenderingOn();
    m_pvtkImageviewerTibia->SetRenderWindow(m_openGlRenWinTibia);
    m_pvtkWidgetChkptTibia->SetRenderWindow(m_openGlRenWinTibia);
    m_openGlRenWinTibia->GetInteractor()->SetInteractorStyle(nullptr);

    m_qswCheckpt = new QStackedWidget;
    m_qswCheckpt->insertWidget(0,m_pvtkWidgetChkptFemur);
    m_qswCheckpt->insertWidget(1,m_pvtkWidgetChkptTibia);
    m_qswCheckpt->setCurrentIndex(0);

    setChkptImageFemur();
    setChkptImageTibia();

    // Create RMSE Label
    m_lblRMSE = new QLabel("RMSE: --");
    m_lblRMSE->setAlignment(Qt::AlignCenter);
    m_lblRMSE->setStyleSheet("QLabel#msgfooter { color: white; }");

    // Organize layout vertically: Viewer + RMSE Label
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(m_qswCheckpt);
    mainLayout->addWidget(m_lblRMSE);  // Add label below the viewer
							
    this->setLayout(mainLayout);
}


void CheckpointImgless::setRMSEValue(double rmse)
{
    SPDLOG_INFO("setRMSEValue");
    qDebug()<<"RMSE";
    m_lblRMSE->setText(QString("RMSE: %1 mm").arg(rmse, 0, 'f', 2));
}
void CheckpointImgless::setChkptImageFemur()
{

    qDebug() << "Femur is first";
    SPDLOG_INFO("setChkptImageFemur");
    m_qswCheckpt->setCurrentIndex(0);

    QString qstrImgpath = QDir::currentPath() + "/CheckpointImage/femur.png";
    qDebug()<<"setChkptImageFemur"<<qstrImgpath;

    if (!QFile::exists(qstrImgpath))
    {
        SPDLOG_INFO("Checkpt image not found at path");
        qDebug() << "Checkpt image not found at path : " << qstrImgpath;
        return;
    }

    vtkSmartPointer<vtkPNGReader> m_pvtkReaderFemur = vtkSmartPointer<vtkPNGReader>::New();
    m_pvtkReaderFemur->SetFileName(qstrImgpath.toStdString().c_str());
    m_pvtkReaderFemur->Update();

    m_pvtkImageviewerFemur->SetInputConnection(m_pvtkReaderFemur->GetOutputPort());

    m_pvtkImageviewerFemur->GetRenderer()->ResetCamera();
    m_pvtkImageviewerFemur->GetRenderer()->GetActiveCamera()->Zoom(1.5);

    m_pvtkImageviewerFemur->Render();
    m_pvtkWidgetChkptFemur->GetRenderWindow()->Render();
}

void CheckpointImgless::setChkptImageTibia()
{

    qDebug() << "Tibia is first";

     SPDLOG_INFO("setChkptImageTibia");
    m_qswCheckpt->setCurrentIndex(1);

    QString qstrImgpath = QDir::currentPath() + "/CheckpointImage/tibia.png";
    qDebug()<<"setChkptImageTibia"<<qstrImgpath;

    if (!QFile::exists(qstrImgpath))
    {
          SPDLOG_INFO("Checkpt image not found at path");
        qDebug() << "Checkpt image not found at path : " << qstrImgpath;
        return;
    }

    vtkSmartPointer<vtkPNGReader> m_pvtkReaderTibia = vtkSmartPointer<vtkPNGReader>::New();
    m_pvtkReaderTibia->SetFileName(qstrImgpath.toStdString().c_str());
    m_pvtkReaderTibia->Update();

    m_pvtkImageviewerTibia->SetInputConnection(m_pvtkReaderTibia->GetOutputPort());

    m_pvtkImageviewerTibia->GetRenderer()->ResetCamera();
    m_pvtkImageviewerTibia->GetRenderer()->GetActiveCamera()->Zoom(1.5);

    m_pvtkImageviewerTibia->Render();
    m_pvtkWidgetChkptTibia->GetRenderWindow()->Render();
}

void CheckpointImgless::slotCheckptCaptureClicked(double m_checkpoint[3], QString anatomy)
{
    qDebug()<<" slot recieved in Checkpoint class "<<m_checkpoint[0]<<m_checkpoint[1]<<m_checkpoint[2]<<" anatomy "<<anatomy;
    SPDLOG_INFO("slot recieved in Checkpoint class , {} {} {}, {}", m_checkpoint[0], m_checkpoint[1], m_checkpoint[2], anatomy.toUtf8().constData());
    if(anatomy == "Femur")
    {
        m_FemurCheckPt[0] = m_checkpoint[0];
        m_FemurCheckPt[1] = m_checkpoint[1];
        m_FemurCheckPt[2] = m_checkpoint[2];
    }
    else{
        m_TibiaCheckPt[0] = m_checkpoint[0];
        m_TibiaCheckPt[1] = m_checkpoint[1];
        m_TibiaCheckPt[2] = m_checkpoint[2];
    }
}
