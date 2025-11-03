#ifndef MPRINTERFACE_H
#define MPRINTERFACE_H

#include <QObject>
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QVBoxLayout>
#include <QStatusBar>

#include "Annotation/subwindowcust.h"
#include "Annotation/MPR/axialview.h"
#include "Annotation/MPR/sagitalview.h"
#include "Annotation/MPR/coronalview.h"
#include "Annotation/MPR/threedview.h"
#include "DataStorage/savelandmark.h"
#include "DataStorage/landmarkpoints.h"
#include "AppCommon/vtkincludes.h"





class ResliceCursorCallbackaxial : public vtkCommand {
public:
    static ResliceCursorCallbackaxial* New() {
        return new ResliceCursorCallbackaxial;
    }

    vtkTypeMacro(ResliceCursorCallbackaxial, vtkCommand);

    // These must be set after creation
    vtkSmartPointer<vtkResliceCursorWidget> ResliceCursorWidget;
    vtkSmartPointer<vtkAssembly> CircleActor;
    vtkSmartPointer<vtkAssembly> CircleActorcoronal;
    vtkSmartPointer<vtkAssembly> CircleActorsagital;
   //   vtkSmartPointer<vtkResliceCursorWidget> reslicewidget;

    void Execute(vtkObject* caller, unsigned long eventId, void* callData) override {

        if (!ResliceCursorWidget || !CircleActor|| !CircleActorcoronal|| !CircleActorsagital)
            return;

        vtkResliceCursorRepresentation* rep =
            static_cast<vtkResliceCursorRepresentation*>(ResliceCursorWidget->GetRepresentation());

        if (!rep)
            return;

        double center[3];

        rep->GetResliceCursor()->GetCenter(center);

        // Move the circle actor to the new center
        CircleActor->SetPosition(center);
        CircleActorcoronal->SetPosition(center);
        CircleActorsagital->SetPosition(center);



        double initialActorPos[3];
        CircleActor->GetPosition(initialActorPos);
        ResliceCursorWidget->GetInteractor()->GetRenderWindow()->GetRenderers()->Render();

        // Re-render
        ResliceCursorWidget->GetInteractor()->GetRenderWindow()->Render();
    }
};





class MPRInterface : public QWidget
{
    Q_OBJECT
public:
    explicit MPRInterface(QWidget *parent = nullptr);

    QMdiArea *m_qMdiAreaforMPR;
    subwindowCust *m_objsubwcustMPR;
    bool startnow=false;
    bool isActiveSubWinMin=true;

    subwindowCust *m_objsubwindowCustAxial;
    subwindowCust *m_objsubwindowCustCoronal;
    subwindowCust *m_objsubwindowCustSagittal;
    subwindowCust *m_objsubwindowCustThreeD;

    axialView *m_objaxialView;
    CoronalView *m_objCoronalView;
    sagitalView *m_objsagitalView;
    threeDView *m_objthreeDView;
    savelandmark *m_objsavelandmark;
    LandmarkPoints *m_objlandmarkpoints;

    QList <subwindowCust *> m_listmdisubwindow;

    vtkSmartPointer<vtkDICOMImageReader> readerACS = vtkSmartPointer<vtkDICOMImageReader>::New();
    vtkSmartPointer<vtkDICOMImageReader> reader = vtkSmartPointer<vtkDICOMImageReader>::New();
    vtkSmartPointer<vtkImageReslice> m_imgReslice0  = vtkSmartPointer<vtkImageReslice>::New();
    vtkSmartPointer<vtkImageReslice> m_imgReslice1  = vtkSmartPointer<vtkImageReslice>::New();
    vtkSmartPointer<vtkImageReslice> m_imgReslice2  = vtkSmartPointer<vtkImageReslice>::New();

    void setMPRConnections(QString qstrDicomPath, QString fullpath, QString selKnee);     //modified by anagha

    //bool m_boolfirst=true;

    //added by anagha
    QString m_qstrDcmDir;
    QString m_qstrfullpath;
    QString m_qstrselKnee;//parvathy
    void SetDicomDirectory(QString qstrDcmDir,QString fullpath, QString selKnee);
    void slotAnatomyAnnotation(QString from, int anatomyid, const QString &anatomy);

    QSet<QString> selectedAnatomies;  // To store unique anatomy keys
    std::array<double, 3> parseXML(const std::string& filename, const QString& boneName, int anatomyID,QString anatomy);
     std::array<double, 3> parseXML(const std::string& filename, const QString& boneName, int anatomyID);
    std::array<double, 3> retrievePoints(const QString& boneName,  int anatomyID,  QString anatomy);
    bool isRepeatSelection = false;  // to check if the landmark item was already selected

    float* originhip;
    float* originknee;
    float* originankle;

    double noofsliceship;
    int hipemptyslices ;
    double noofslicesknee ;
    int kneeemptyslices;

    double IPPhip;
    int m_infemurdim, m_intibdim , m_infemurhip, m_intibankle;


    double* spacingHip ;
            double* spacingAnkle ;

      double poslastknee;
       double poslastankle;
    vtkSmartPointer<vtkImageData> emptyimageDatahip = vtkSmartPointer<vtkImageData>::New();
     vtkSmartPointer<vtkImageData> emptyimageDataknee = vtkSmartPointer<vtkImageData>::New();


     vtkSmartPointer<vtkImageData> Hipdataconv = vtkSmartPointer<vtkImageData>::New();
      vtkSmartPointer<vtkImageData> kneedataconv = vtkSmartPointer<vtkImageData>::New();



    //vtkResliceCursorWidget *RCW[3];

    void updateSlice(std::array<double, 3> pt); //rupika
    void showCrossHairsAxial(std::array<double,3> pt, vtkRenderer* renderer);
    void showCrossHairsCoronal(std::array<double,3> pt, vtkRenderer* renderer);
    void showCrossHairsSagittal(std::array<double,3> pt, vtkRenderer* renderer);

    //dhanyasree
    void sliceChangeByaxial(double*  centre);
    void sliceChangeBycoronal(double*  centre);
    void sliceChangeBysagital(double*  centre);
    double * sliceCenter1_coronal;
    double *sliceCenter2_sagittal;
    double *sliceCenter3_axial;

    bool firstflag =false;

    void setMPRreset(); //reset vr wl/ww ; //this function is not used

    //kiran
    void ClipTibiaFemur(int index); //for clipping the tibia and femur in 3D
    int m_annotTabIndex = 0;
    int m_sliceindex = 0;

    bool pointchecked = false;
    bool pointincoronal = false;
    int imgwidth;
    double pixelspacing;
    double offsetcoronal;

    double m_dippdiff;

    //parvathy
    AnatomyData landmarkannoatateddata;
    QHash<int, AnatomyData> annotationlandmarkPoints;
    QString m_typeSelection; //phantom-patient selection in browse page




    class ResliceCursorCallback : public vtkCommand
    {
    public:
        static ResliceCursorCallback *New() { return new ResliceCursorCallback; }

        void SetViewers(
            vtkResliceImageViewer* axial,
            vtkResliceImageViewer* coronal,
            vtkResliceImageViewer* sagittal)
        {
            this->Axial = axial;
            this->Coronal = coronal;
            this->Sagittal = sagittal;
        }

        virtual void Execute(vtkObject *caller, unsigned long eventId, void *callData)
        {
            // When the cursor moves, render all views
            if (this->Axial) this->Axial->GetRenderWindow()->Render();
            if (this->Coronal) this->Coronal->GetRenderWindow()->Render();
            if (this->Sagittal) this->Sagittal->GetRenderWindow()->Render();
        }

    protected:
        vtkResliceImageViewer* Axial = nullptr;
        vtkResliceImageViewer* Coronal = nullptr;
        vtkResliceImageViewer* Sagittal = nullptr;
    };

      vtkSmartPointer<vtkResliceCursor> m_vtkreslicecursor = vtkSmartPointer<vtkResliceCursor>::New();
    vtkSmartPointer<vtkResliceCursorWidget> RCW[3];



signals:
    void signalDcmDirectory(QString qstrDcmDir, QString fullpath, QString SelKnee);  //added by anagha
    void signalPickedPt(std::array<double, 3> pt); //rupika
    void signalpointselected(bool pointchecked); //parvathy
    void signalclipsliceno(int femslice, int tibslice, int femhip, int tibankle);
      void signalslicenoClip(int femslice, int tibslice, int femhip, int tibankle);
    void sigdcmStitchData(vtkSmartPointer<vtkImageData> sticheddatafemur,vtkSmartPointer<vtkImageData> sticheddataTibia );

public slots:
    void hindTheSubWindow();
    void maxTheSubWindow();
    void refreshWindow();
    void SliceSlot(); //dhanyasree
    void EnablePointSelection();    //added by anagha
    void slotpointincoronal(bool pointcoronal);

    void resetWlWwAx();
    void resetWlWwCor();
    void resetWlWwSag();
    void slotIPPDiff(double ippdiif);

private:
    //set camera angles for 3D view
    CameraConfig getConfigForAnatomy(int id, const QString &anatomy);
    CameraConfig obtainedConfig;
    void setViewDirection(const QString& anatomy);
    void RotateVector(double* vector, double angleX, double angleY, double angleZ) ;
    double DegreesToRadians(double degrees) {
        return degrees * vtkMath::Pi() / 180.0;
    }
    double m_femoralAxis[3];
    double m_tibialAxis[3];

    vtkSmartPointer<vtkActor> crosshair_actorA = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> crosshair_actorC = vtkSmartPointer<vtkActor>::New();
    vtkSmartPointer<vtkActor> crosshair_actorS = vtkSmartPointer<vtkActor>::New();

    //parvathy
    vtkSmartPointer<vtkImageData> stichPatientData(QString fullSeriesPath);
    vtkSmartPointer<vtkImageData> stichPatientDataFemur(QString fullSeriesPath);
    vtkSmartPointer<vtkImageData> stichPatientDataTibia(QString fullSeriesPath);
    vtkSmartPointer<vtkImageData> stichTibiaStl( QString fullSeriesPath);
    vtkSmartPointer<vtkImageData> stichFemurStl( QString fullSeriesPath);
    vtkSmartPointer<vtkImageData> resamplePatientdata(vtkSmartPointer<vtkImageData> imagedata);

    vtkSmartPointer<vtkImageAppend> imageAppend =vtkSmartPointer<vtkImageAppend>::New();
    vtkSmartPointer<vtkImageAppend> imageAppendFemur =vtkSmartPointer<vtkImageAppend>::New();
    vtkSmartPointer<vtkImageAppend> imageAppendTibia =vtkSmartPointer<vtkImageAppend>::New();
    vtkSmartPointer<vtkImageAppend> imageAppendFemurStl =vtkSmartPointer<vtkImageAppend>::New();
    vtkSmartPointer<vtkImageAppend> imageAppendTibiaStl =vtkSmartPointer<vtkImageAppend>::New();
    vtkSmartPointer<vtkImageData> vtkImagedatahip =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedataknee =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedataankle =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedatafemur =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedatatibia =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedatahipfemur =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedataanklefemur =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedatahiptibia =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedataankletibia =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedatafemurstl =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedatahipstl =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedataanklestl =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedatatibiastl =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedatahiptibiastl =vtkSmartPointer<vtkImageData>::New();
    vtkSmartPointer<vtkImageData> vtkImagedataankletibiastl =vtkSmartPointer<vtkImageData>::New();

    vtkSmartPointer<vtkLineSource> axialLine1 = vtkSmartPointer<vtkLineSource>::New();
    vtkSmartPointer<vtkLineSource> axialLine2 = vtkSmartPointer<vtkLineSource>::New();
    vtkSmartPointer<vtkLineSource> coronalLine1 = vtkSmartPointer<vtkLineSource>::New();
    vtkSmartPointer<vtkLineSource> coronalLine2 = vtkSmartPointer<vtkLineSource>::New();
    vtkSmartPointer<vtkLineSource> sagittalLine1 = vtkSmartPointer<vtkLineSource>::New();
    vtkSmartPointer<vtkLineSource> sagittalLine2 = vtkSmartPointer<vtkLineSource>::New();

    vtkSmartPointer<vtkSphereSource> threedpt = vtkSmartPointer<vtkSphereSource>::New();
    vtkSmartPointer<vtkPolyDataMapper> threedpt_mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    vtkSmartPointer<vtkActor> threedpt_actor = vtkSmartPointer<vtkActor>::New();

    std::array<double,3> m_mdiPickedPt;
    std::array<double,3> m_mditransformedPt;
};

#endif // MPRINTERFACE_H
