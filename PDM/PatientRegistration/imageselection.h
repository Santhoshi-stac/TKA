#ifndef IMAGESELECTION_H
#define IMAGESELECTION_H

#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QRadioButton>
#include <QPushButton>
#include <QFileDialog>
#include <QtDebug>
#include <QMessageBox>
#include <QStackedWidget>
#include <QComboBox>
#include <QLabel>
#include <QProgressBar>
#include <QDir>
#include <qprocess.h>
#include <QThread>
#include <QMessageBox>
#include <QProgressDialog>
#include <QtConcurrent>
#include <QFile>
#include <QDomDocument>
#include <QDebug>
#include <QButtonGroup>
#include <QStringList>
#include <QCheckBox>
#include <QString>

#include <itkImageSeriesReader.h>
#include <itkGDCMImageIO.h>
#include <itkGDCMSeriesFileNames.h>
#include <itkMetaDataObject.h>
#include <windows.h>
#include <shellapi.h>  // For ShellExecute function
#include <iostream>
#include <vector>
#include <algorithm>
#include <iostream>
#include <cstring>

#include "spdlog.h"
#include "AppCommon/vtkincludes.h"
#include "AppCommon/itkincludes.h"
#include "AppCommon/imageconfiguration.h"
#include "AISegmentation/aisegment.h"

#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QDebug>
#include "computehuvalue.h"

class imageselection : public QWidget
{
    Q_OBJECT
public:
    explicit imageselection(QWidget *parent = nullptr);

    //create class objects
    aiSegment *m_objaiSegment;
    Imageconfiguration config;
    ComputeHUValue *m_objComputeHU;    

    QProgressBar *progressBar;
    QProgressDialog *progressDialog;
    QProgressDialog *progressDialogimage;

    QPushButton* m_qbtnBrowseImage;
    QPushButton* m_qbtnSegmentImage;
    QPushButton* m_qpbManual;

    QPushButton* m_qpbPatSelect; QWidget * m_qwPatSelect;//for imagelss

    QCheckBox* m_qrbtnImageLessBtn;
    QCheckBox* m_qrbtnImageBasedBtn;
    QCheckBox* m_qbtnPatientData;
    QCheckBox* m_qbtnPhantomData;
    QCheckBox* m_qbtnPhantomTest;
    QButtonGroup *buttonGroup;

    QVTKOpenGLWidget *m_qwDCMWidget;
    QVTKOpenGLWidget *m_qwSTLWidget;
    QStackedWidget *m_qsStackedWidget;

    QVBoxLayout *m_qpvblBrowseLayout;
    QFrame *m_qfbrowseframe;


				    QWidget* qwBrowseSeg;

    QString m_qsimagePath;
    QComboBox *m_qcbKnee;
    QString m_qsSelectedKnee;
    double currentProgress = 0;
    QString progressmsg = " ";

    vtkNew <vtkGenericOpenGLRenderWindow> m_pvtkOpenGLRenWinDcm;
    vtkSmartPointer<vtkDICOMImageReader> m_pvtkDcmReader;
    vtkNew <vtkRenderWindowInteractor> m_pvtkInter;
    vtkNew<vtkResliceImageViewer> m_pvtkImageViewer;
    vtkSmartPointer<vtkResliceImageViewer>m_ResliceImageViewer = vtkSmartPointer<vtkResliceImageViewer>::New();
    vtkSmartPointer<vtkRenderWindowInteractor> m_Interaction = vtkSmartPointer<vtkRenderWindowInteractor> ::New();
    vtkSmartPointer<vtkGenericOpenGLRenderWindow> m_RenderWindow = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
    vtkNew <vtkGenericOpenGLRenderWindow> m_pvtkOpenGLRenWinSTL;

    vtkNew<vtkRenderer> m_pvtkRendererSTL;
    vtkNew <vtkSTLReader> m_pvtkSTLReader;
    vtkNew <vtkSTLWriter> m_pvtkSTLWriter;
    vtkNew <vtkPolyDataMapper> m_pvtkSTLMapper;
    vtkNew <vtkActor> m_pvtkSTLActor;
    vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper> mapper =   vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper>::New();
    vtkSmartPointer<vtkColorTransferFunction> volumeColor=vtkSmartPointer<vtkColorTransferFunction>::New();
    vtkSmartPointer<vtkPiecewiseFunction> opacityFun  = vtkSmartPointer<vtkPiecewiseFunction>::New();
    vtkSmartPointer<vtkVolumeProperty> property = vtkSmartPointer<vtkVolumeProperty>::New();
    vtkSmartPointer<vtkVolume> volume = vtkSmartPointer<vtkVolume>::New();
    vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();

    QTimer *timer;
    QTimer *closeTimer;

    //***dhanyasree
    QString m_qstrConfig;
    QString dataString;
    QString subDataString;
    bool isPatient= false;
    bool isPhantom= false;
    bool isTestData = false;
    QString selected = nullptr;
    QStringList valuesList;
    QString m_qsImageMode;
    QString m_qsKneeSide;

    bool m_bpatientfirstload = false;//for checking if patient is loaded first time for segmenting

    //stitching //parvathy
    void CopySeries(QString foldername);
    bool copyFiles(const QString &sourceDir, const QString &destDir) ;
    QFileDialog *fileDialog;
    QStringList getSubdirsWithDcmIfExactlyThree(QString qstrpath) ;
    void  IdentifyFromSeparateFolders(QStringList folderPaths);
    bool copyFileToFolder(const QString& sourcePath, const QString& destFolder);
		      std::string GetSeriesNumber(const QString &filePath);
												   

    std::string hipPath;
    std::string kneePath;
    std::string anklePath;





    int m_Pat = -200;
    int m_Phantom = -800;


    QString m_qstrKneeSide;

signals:
    //anagha
    void signalKneeDcmDir(QString qstrKneeDcmDir);
    void valuesCollected(const QStringList &values);
    void chkboxSelectionChanged(QString selectedType);  // Signal emitted when selection changes
    void signalpatientfirsttime(bool patientfirsttime);
    void signalOnWorkFinished(QString m_qsimagePath,QString qstrSelMode,QString m_qsSelectedKnee);
    void signalWinLevelWinWidth(int winlevel, int winwidth);
    void signalImageMode(const QString& qstrImageMode);
    void signalPhantomPat(int val);
    void signalLoadPreSegData(bool);
    void signalIPPdiff(double zposdiff);

    void signalSelKnee(const QString qstrSelKnee);//to pass to Gap assessment, resection,etc


    //testing only
    void signalLoadedSeg(QString m_qstrDcmFull, QString m_qstrDcmFemur, QString m_qstrDcmTibia,QString m_qsSelectedKnee);
    void signalLoadedMultmask(QString m_qstrDcmFull, QString multFem, QString multTib,QString m_qsSelectedKnee);
    void signalShowManualSeg(QString femmask, QString tibmask, QString browsepath);//
    void signalKnee(QString knee);
    void signalSurgeryDetailsSave(QStringList selectedPatientDetails);
    void signalLoadedStl(const QString& m_qstrStlFemur, const QString& m_qstrStlTibia);










public slots:
    void BrowseandLoadImage();
    void segmentExecute();
    void LoadDCM();
    void LoadSTL();
    void updateProgress();
    void startReading();
    void readConfigData(const QString &tagName, const QString &filePath, Imageconfiguration &config);
    void parseElement(const QDomNode &node, int depth,Imageconfiguration &config);
    void refreshview();




private slots:
    void onCheckboxToggled(int state);  // Slot to handle patient/phantom checkbox toggling
    void onImageModeToggled(int state);  // Slot to handle image-based/imageless checkbox toggling
    void slotLoadPreSegData(bool);
    void onKneeSideToggled(QString qstrSide);


private:
    void executeSegInThread();
    QThread *workerThreadSaks;
    QString findKneeDirectory(const QString &parentPath) ;
    void getWinLevelWinWidth(const QString& folderPath); //get wl ww from tags
    void deleteOutputFolderContents(const QString &delFol);
    bool checkBrowsedFolderName(const QString& browsePath); //this function is for checking if brwsed folder should be for pre segmented datasets

public:
    QString getValueFromTag(const QString &tagName, const Imageconfiguration  &config)
    {
        for (int i = 0; i < config.tags.size(); ++i) {
            if (config.tags[i] == tagName) {
                return config.values[i];
            }
        }
        return "";
    }
    //    QString getAttributeValue(const QString &tagName, const configdata &config)
    //    {
    //        if (config.attributes.contains(tagName)) {
    //            return config.attributes.value(tagName);
    //        }
    //        return "";
    //    }
};

#endif // IMAGESELECTION_H
