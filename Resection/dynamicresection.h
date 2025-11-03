#ifndef DYNAMICRESECTION_H
#define DYNAMICRESECTION_H

#include <QObject>
#include <QDebug>
#include <QThread>
#include <Eigen/Dense>
#include <AppCommon/fiducialstruct.h>
#include <AppCommon/vtkincludes.h>
#include <vtkLine.h>
#include <vtkMath.h>
#include <vtkProp3DCollection.h>
#include <QVector3D>
#include <QFile>
#include <QDir>
#include "spdlog.h"


class DynamicResection : public QObject
{
    Q_OBJECT
public:
    explicit DynamicResection(QObject *parent = nullptr);

    void CalculateDistalFemurResDepth(vtkTransform *transformMatstlinRef, bool isGapBalDone);
    void CalculateTibiaResDepth(vtkTransform *transformMatstlinRef, bool isGapBalDone);
    void CalculatePosteriorFemurResDepth(vtkTransform *transformMatstlinRef, bool isGapBalDone);
    void CalculateVarus();
    void CalculateFlexion();
    void CalculateInternal();
    void CalculatePslope();

    void generateResectionPlanes(const Eigen::Vector3d &distalFemurOrigin, const Eigen::Vector3d &distalFemurPoint1, const Eigen::Vector3d &distalFemurPoint2, const Eigen::Vector3d &proximalTibiaOrigin, const Eigen::Vector3d &proximalTibiaPoint1, const Eigen::Vector3d &proximalTibiaPoint2, const Eigen::Vector3d &posteriorFemurOrigin, const Eigen::Vector3d &posteriorFemurPoint1, const Eigen::Vector3d &posteriorFemurPoint2);
    void readRegValues( QVector<WorldLandmarkPoint> fem,  QVector<WorldLandmarkPoint> tib);
    void readctValues( QVector<ImageLandmarkPoint> fem,  QVector<ImageLandmarkPoint> tib);

    //for rmse
    void setEnableRMSECalculation(bool enable);
    vtkSmartPointer<vtkPolyData> m_polyDataFemur;
    vtkSmartPointer<vtkPolyData> m_polyDataTibia;
    void startRMSELoop(QString anatomy, int intervalMs, QString cut);
    QTimer* m_rmseTimer = nullptr;
    void stopRMSELoop();
    QString m_anatomy;

    Eigen::Matrix4d ptRegmatrixF=  Eigen::Matrix4d::Identity();
    Eigen::Matrix4d ptRegmatrixT=  Eigen::Matrix4d::Identity();
    QVector<WorldLandmarkPoint> m_worldlandmarkPointsFemur;
    QVector<WorldLandmarkPoint> m_worldlandmarkPointsTibia;
    QVector<ImageLandmarkPoint> m_camPointsFemur;
    QVector<ImageLandmarkPoint> m_camPointsTibia;

    vtkSmartPointer<vtkAssembly> femurAxeses = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> tibiaAxeses = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> femurAxeses1 = vtkSmartPointer<vtkAssembly>::New();
    vtkSmartPointer<vtkAssembly> tibiaAxeses1 = vtkSmartPointer<vtkAssembly>::New();


     vtkSmartPointer<vtkPlaneSource> posteriorPlaneT =  vtkSmartPointer<vtkPlaneSource>::New();
      vtkSmartPointer<vtkPlaneSource> tibiaPlaneT =  vtkSmartPointer<vtkPlaneSource>::New();
      vtkSmartPointer<vtkPlaneSource> distalPlaneT  = vtkSmartPointer<vtkPlaneSource>::New();

    QString m_imageMode = 0;

    // transformed
    std::array<double, 3> hipCenterT = {0,0,0};
    std::array<double, 3> f_kneecenterT = {0,0,0};
    std::array<double, 3> f_medEpicondT = {0,0,0};
    std::array<double, 3> f_latEpicondT = {0,0,0};
    std::array<double, 3> f_medDistCondT = {0,0,0};
    std::array<double, 3> f_latDistCondT = {0,0,0};
    std::array<double, 3> f_medPostCondT = {0,0,0};
    std::array<double, 3> f_latPostCondT = {0,0,0};
    std::array<double, 3> t_kneecenterT = {0,0,0};
    std::array<double, 3> t_medMallT = {0,0,0};
    std::array<double, 3> t_latMallT = {0,0,0};
    std::array<double, 3> t_medPlatT = {0,0,0};
    std::array<double, 3> t_latPlatT = {0,0,0};
    std::array<double, 3> t_tubT = {0,0,0};
    std::array<double, 3> t_anklecenterT = {0,0,0};

    double whitesideStart[3];
    double whitesideEnd[3];

    vtkSmartPointer<vtkPlaneSource> generateTransformedPlane(vtkMatrix4x4* matrix){

        vtkSmartPointer<vtkPlaneSource> plane = vtkSmartPointer<vtkPlaneSource>::New();
        plane->SetOrigin(0, -32,-32);
        plane->SetPoint1(0, 32, -32);
        plane->SetPoint2(0, -32, 32);
        plane->Update();

        double origin[4], p1[4], p2[4];
        plane->GetOrigin(origin);
        plane->GetPoint1(p1);
        plane->GetPoint2(p2);

        // Convert to homogeneous coordinates
        origin[3] = p1[3] = p2[3] = 1.0;

        double newOrigin[4], newP1[4], newP2[4];
        matrix->MultiplyPoint(origin, newOrigin);
        matrix->MultiplyPoint(p1, newP1);
        matrix->MultiplyPoint(p2, newP2);

        vtkSmartPointer<vtkPlaneSource> newPlane = vtkSmartPointer<vtkPlaneSource>::New();
        newPlane->SetOrigin(newOrigin);
        newPlane->SetPoint1(newP1);
        newPlane->SetPoint2(newP2);
        newPlane->Update();

        return newPlane;
    }

    void receiveTibiaToolPosition_checkpoint(Eigen::Vector4d point);
    void receiveFemurToolPosition_checkpoint(Eigen::Vector4d point);


    void check_femurmarker_visiblity_imageless(bool status);
    void check_Tibiamarker_visiblity_imageless(bool status);
    void check_Toolmarker_visiblity_imageless(bool status);
    bool femurMarker_status_imageless_res;
    bool TibiaMarker_status_imageless_res;
    bool ToolMarker_status_imageless_res;



signals:
    void sendDistance(QString bone, double medial, double lateral, double vv, double fep);
    void planeStatus(bool status);
    void signalGotvalues(std::array<double, 3>, std::array<double, 3>, std::array<double, 3>, std::array<double, 3>, std::array<double, 3>, std::array<double, 3>,
                         std::array<double, 3>, std::array<double, 3>, std::array<double, 3>, std::array<double, 3>, std::array<double, 3>, std::array<double, 3>);
    void rmseCalculated(double rmse);
    void Sendtoolpostocheckpoint(Eigen::Vector4d m_toolFemurCoord);
    void Sendtoolpostocheckpoint_tibia(Eigen::Vector4d m_toolTibiaCoord);


public slots:
    void receiveTibiaToolPosition(QVector3D position);
    void receiveFemurToolPosition(QVector3D position);
    void calculateRMSE(QString anatomy, QString cut);
    void slotDistalCutPlaneData(double* normal);

private:

    bool m_enableRMSECalculation = false;
    bool isDistalCutDone = false;

    double distalCutPlaneNormal[3] = {0,0,0};
    double intExt = 0;

    QVector3D m_toolTibiaCoord;
    QVector3D m_toolFemurCoord;

    std::array<double, 3> transformPoint(std::array<double, 3> input , const Eigen::Matrix4d& transformMatrix);

    // variables
    std::array<double, 3> hipCenter = {0,0,0};
    std::array<double, 3> f_kneecenter = {0,0,0};
    std::array<double, 3> f_medEpicondyle = {0,0,0};
    std::array<double, 3> f_latEpicondyle = {0,0,0};
    std::array<double, 3> f_medDistCond = {0,0,0};
    std::array<double, 3> f_latDistCond = {0,0,0};
    std::array<double, 3> f_medPostCond = {0,0,0};
    std::array<double, 3> f_latPostCond = {0,0,0};
    std::array<double, 3> t_kneecenter = {0,0,0};
    std::array<double, 3> t_medMall = {0,0,0};
    std::array<double, 3> t_latMall = {0,0,0};
    std::array<double, 3> t_medPlat = {0,0,0};
    std::array<double, 3> t_latPlat = {0,0,0};
    std::array<double, 3> t_tub = {0,0,0};

    std::array<double, 3> t_anklecenter = {0,0,0};



    std::array<double, 3> medialDistalEndPoint = {0,0,0};
    std::array<double, 3> lateralDistalEndPoint = {0,0,0};
    std::array<double, 3> medialPlatEndPoint = {0,0,0};
    std::array<double, 3> lateralPlatEndPoint = {0,0,0};
    std::array<double, 3> medialPostEndPoint = {0,0,0};
    std::array<double, 3> lateralPostEndPoint = {0,0,0};

    std::array<double, 3> medialDistalExtensionPoint;
    std::array<double, 3> lateralDistalExtensionPoint;
    std::array<double, 3> medialPlatExtensionPoint;
    std::array<double, 3> lateralPlatExtensionPoint;
    std::array<double, 3> medialPostExtensionPoint;
    std::array<double, 3> lateralPostExtensionPoint;

    vtkVector3d MLX;
    vtkVector3d PDZ;
    vtkVector3d APY;
    vtkVector3d TX;
    vtkVector3d TZ;
    vtkVector3d TY;

    vtkSmartPointer<vtkPlaneSource> distalFemurResectionPlaneSource;
    vtkSmartPointer<vtkPlaneSource> tibiaResectionPlaneSource;
    vtkSmartPointer<vtkPlaneSource> posteriorFemurResectionPlaneSource;

    QString dirPath = QDir::currentPath() + "/dynamicResectionValues.csv";

    vtkSmartPointer<vtkPlaneSource> createPlane(const Eigen::Vector3d& origin, const Eigen::Vector3d& point1, const Eigen::Vector3d& point2)
    {
        vtkSmartPointer<vtkPlaneSource> planeSource = vtkSmartPointer<vtkPlaneSource>::New();
        planeSource->SetOrigin(origin.x(), origin.y(), origin.z());
        planeSource->SetPoint1(point1.x(), point1.y(), point1.z());
        planeSource->SetPoint2(point2.x(), point2.y(), point2.z());
        planeSource->Update();

        return planeSource;
    }

    bool checkPlaneAlignment(double center1[3], double normal1[3], double center2[3],  double normal2[3]){
        //qDebug() << "checkPlaneAlignment";
        if (fabs(normal1[0] - normal2[0]) < 0.1 &&
                fabs(normal1[1] - normal2[1]) < 0.1 &&
                fabs(normal1[2] - normal2[2]) < 0.1) {
            if (fabs(center1[0] - center2[0]) < 10 &&
                    fabs(center1[1] - center2[1]) < 10 &&
                    fabs(center1[2] - center2[2]) < 10) {
                return true;
            }
       }
        return false;
    }

    vtkSmartPointer<vtkActor> PlotLandmarksWithSpheres(std::array<double, 3> d)
    {
        double x = d[0];
        double y = d[1];
        double z = d[2];

        vtkSmartPointer<vtkSphereSource> sphere = vtkSmartPointer<vtkSphereSource>::New();
        sphere->SetCenter(x, y, z);
        sphere->SetRadius(4.0);
        sphere->SetThetaResolution(16);
        sphere->SetPhiResolution(16);

        vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper->SetInputConnection(sphere->GetOutputPort());

        vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
        actor->SetMapper(mapper);
        actor->GetProperty()->SetColor(1,0,0);

        return actor;
    }

    void writeToCSV(const QString& filePath, const QStringList &values){
//        qDebug() << "Inside writeToCSV";
        if (values.size() != 23) {
            qWarning("Error: Expected 6 values to append.");
            return;
        }

        bool writeHeader = false;

        QFile file(filePath);

        if (!file.exists() || file.size() == 0) {
                writeHeader = true;
        }

        if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            QTextStream out(&file);

            if(writeHeader)
                out << "cutName" << "," << "Axis Start x" << "," << "Axis Start y" << "," << "Axis Start z" << ","
                    << "Axis End x" << "," << "Axis End y" << "," << "Axis End z" << ","
                    << "Medial Point x" << "," << "Medial Point y" << "," << "Medial Point z" << ","
                    << "Lateral Point x" << "," << "Lateral Point y" << "," << "Lateral Point" << ","
                    << "Origin x" << "," << "Origin y" << "," << "Origin z" << ","
                    << "Normal x" << "," << "Normal y" << "," << "Normal z" << ","     
                    << "Medial Resection Depth" << "," << "Lateral Resection Depth" << ","
                    << "Varus/Valgus" << "," << "Flexion/Extension" << "\n";

            out << values.join(",") << "\n";

            file.close();
        } else {
            qWarning("Could not open file for appending.");
        }
    }
};

#endif // DYNAMICRESECTION_H
