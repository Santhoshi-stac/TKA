#ifndef HIPCENTER_H
#define HIPCENTER_H

#include <QObject>
#include <Eigen/Dense>
#include <vector>
#include <tuple>
#include <queue>
#include <AppCommon/fiducialstruct.h>
#include "spdlog.h"


class Hipcenter : public QObject
{
    Q_OBJECT

    //public:
    //    explicit Hipcenter(QObject* parent = nullptr);

public:
    Hipcenter();
    std::vector<Eigen::Vector3d> positions;
//    std::vector<Eigen::Quaterniond> rotations;
    std::vector<Eigen::Vector4d> rotations;
    int minimumRequiredFrames;

public slots:
    // Slot to receive real-time position and rotation data
    void slotHipData(double x, double y, double z, Eigen::Quaterniond quartenion_bone);
    //void slotcheck(const QString& hi);

    void slotHipDataImgLess(double x, double y, double z, Eigen::Quaterniond quartenion_bone);


signals:
    void signalErrorHip(double error);
    void signalHipPositionDone(QList<double> offset);
    void signalPlotFilteredPts(Eigen::MatrixXd  positions);
private:
    void processHipData();

    std::tuple<Eigen::VectorXd, Eigen::VectorXd, double, int> hip_data_filtering(
            const std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>>& transformations,
            const Eigen::VectorXd& initial_wt,
            const Eigen::VectorXd& initial_drf_t,
            double tau);

    std::pair<Eigen::VectorXd, Eigen::VectorXd> aos_method(
            const Eigen::MatrixXd& translations,
            const Eigen::MatrixXd& rot_matrices);

    bool isImgLess = false;
    bool isImgBased = false;



};

#endif // HIPCENTER_H
