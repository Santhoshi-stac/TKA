#include "Hipcenter.h"
#include <iostream>
#include <Eigen/Dense>
#include <vector>
#include <tuple>
#include <QDebug>

Hipcenter::Hipcenter() {}

// image based
void Hipcenter::slotHipData(double x, double y, double z, Eigen::Quaterniond quartenion_bone)
{
    SPDLOG_INFO("slotHipData");
    if(!isImgBased){
        positions.clear();
        rotations.clear();
        isImgBased = true;
    }

    Eigen::Vector3d position(x, y, z);
    positions.push_back(position);

    Eigen::Vector4d quatVec(quartenion_bone.x(),
                            quartenion_bone.y(),
                            quartenion_bone.z(),
                            quartenion_bone.w());
    rotations.push_back(quatVec);



    if (positions.size() >= minimumRequiredFrames &&
            (positions.size() % minimumRequiredFrames == 0))
    {
        qDebug() << "less than 5000";
        qDebug() << "Triggering processHipData at frame count:" << positions.size();
         SPDLOG_INFO("slotHipData: Triggering processHipData at frame count:, {} ",  positions.size());
        processHipData();
        qDebug()<<"Received 300 markerpositions from camera";
    }
}


// img less
void Hipcenter::slotHipDataImgLess(double x, double y, double z, Eigen::Quaterniond quartenion_bone)
{
     SPDLOG_INFO("slotHipDataImgLess");

    //qDebug()<<" slot here ";
    if(!isImgLess){
        positions.clear();
        rotations.clear();
        isImgLess = true;
    }

    Eigen::Vector3d position(x, y, z);
    positions.push_back(position);

    Eigen::Vector4d quatVec(quartenion_bone.x(),
                            quartenion_bone.y(),
                            quartenion_bone.z(),
                            quartenion_bone.w());
    rotations.push_back(quatVec);

    //qDebug()<<" minimumRequiredFrames "<<minimumRequiredFrames;

    if (positions.size() >= minimumRequiredFrames &&
            (positions.size() % minimumRequiredFrames == 0))
    {
        qDebug() << "Triggering processHipData at frame count:" << positions.size();
        SPDLOG_INFO("slotHipDataImgLess:Triggering processHipData at frame count:, {} ",  positions.size());

        processHipData();
    }
}



Eigen::MatrixXd removeZeroRows(const Eigen::MatrixXd& mat) {
    std::vector<int> nonZeroIndices;

    for (int i = 0; i < mat.rows(); ++i) {
        if (!mat.row(i).isZero(1e-12)) {  // tolerance for floating-point zeros
            nonZeroIndices.push_back(i);
        }
    }

    Eigen::MatrixXd cleaned(nonZeroIndices.size(), mat.cols());
    for (int i = 0; i < nonZeroIndices.size(); ++i) {
        cleaned.row(i) = mat.row(nonZeroIndices[i]);
    }
    return cleaned;
}



///// vel based filt - 08-09-2025 - rupika
//void Hipcenter::processHipData()
//{

//    // Check if sufficient data is available
//    if (positions.empty() || rotations.empty()) {
//        qDebug() << "[WARNING] Insufficient data: positions or rotations are empty.";
//        return;
//    }

//    if (positions.size() != rotations.size()) {
//        qDebug() << "[ERROR] Size mismatch between positions and rotations.";
//        return;
//    }

//    double velocity_threshhold = 1.5;
//    int length = 0;
//    int error = 2;
//    bool len_flag = true;
//    double rms_error = 0.0;
//    double Tau = 2.0;
//    std::queue<Eigen::Vector3d> tool;
//    Eigen::Vector3d disp;
//    Eigen::MatrixXd ref_pos(positions.size(), 3);
//    ref_pos.setZero();

//    Eigen::MatrixXd ref_quat(rotations.size(), 4);
//    ref_quat.setZero();

//    std::cout << "Size of Original Data : " << positions.size() << std::endl;
//    int counter = 0;
//    for (size_t i = 0; i < positions.size(); ++i) {

//        disp << positions[i][0],positions[i][1],positions[i][2];
//        double displacement = disp.norm();
//        tool.push(positions[i]);
//        if (tool.size() == 2) {

//            Eigen::Vector3d v;
//            v << tool.front()[0] - tool.back()[0],
//                    tool.front()[1] - tool.back()[1],
//                    tool.front()[2] - tool.back()[2];
//            auto velocity = v.norm();
//            tool.pop();
//            if ((displacement < (length + error) || len_flag) && ((displacement > length - error) || len_flag) && velocity < velocity_threshhold) {
//                ref_pos.row(i) = positions[i];
//                ref_quat.row(i) = rotations[i];
//            }
//        }

//    }
//    ref_pos = removeZeroRows(ref_pos);
//    ref_quat = removeZeroRows(ref_quat);
//    std::cout << "Size of Data after Velocity based filtering : " << (ref_pos.size())/3 << std::endl;
//    std::vector<Eigen::Matrix3d> ref_mat;
//    for (int i = 0; i < ref_quat.rows(); ++i) {
//        Eigen::Quaterniond quat(ref_quat(i, 3), ref_quat(i, 0), ref_quat(i, 1), ref_quat(i, 2));
//        ref_mat.push_back(quat.toRotationMatrix());
//    }
//    std::vector<std::pair<Eigen::Matrix3d, Eigen::Vector3d>> transformations;
//    for (size_t i = 0; i < ref_pos.rows(); ++i) {
//        Eigen::Matrix3d rotation = ref_mat[i];
//        Eigen::Vector3d translation = ref_pos.row(i).transpose();
//        transformations.emplace_back(rotation, translation);
//    }
//    Eigen::MatrixXd rot_matrices(3 * ref_mat.size(), 3);

//    for (size_t i = 0; i < ref_mat.size(); ++i) {
//        rot_matrices.block<3, 3>(3 * i, 0) = ref_mat[i];
//    }
//    Eigen::MatrixXd translations(ref_pos.rows(), 3);
//    for (size_t i = 0; i < ref_pos.rows(); ++i) {
//        translations.row(i) = ref_pos.row(i);
//    }

//    //    auto [init_offset, init_cam_offset] = aos_method(ref_pos, rot_matrices);
//    auto aos_result = aos_method(ref_pos, rot_matrices);
//    Eigen::VectorXd init_offset = aos_result.first;
//    Eigen::VectorXd init_cam_offset = aos_result.second;

//    std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>> transformations_dynamic;

//    for (const auto& pair : transformations) {
//        Eigen::MatrixXd rot_dynamic = pair.first;
//        Eigen::MatrixXd trans_dynamic = pair.second;
//        transformations_dynamic.emplace_back(rot_dynamic, trans_dynamic);
//    }

//    //    auto [offset, cam_offset, residuals, filter_size] = hip_data_filtering(transformations_dynamic, init_cam_offset, init_offset, Tau);
//    auto result = hip_data_filtering(transformations_dynamic, init_cam_offset, init_offset, Tau);
//    Eigen::VectorXd offset = std::get<0>(result);
//    Eigen::VectorXd cam_offset = std::get<1>(result);
//    double residuals = std::get<2>(result);
//    int filter_size = std::get<3>(result);

//    std::cout << "Size of data after RANSAC based Filtering " << filter_size << std::endl;

//    if (filter_size > 0) {
//        double rms_error = std::sqrt(residuals / (filter_size * 3));
//        qDebug() << "[INFO] RMS Error:" << rms_error;

//        emit signalErrorHip(rms_error);
//    }

//    QList<double> offsetList;
//    offsetList << offset(0) << offset(1) << offset(2);
//    emit signalHipPositionDone(offsetList);

//    qDebug() << "[RESULT] Hip Center in Ref Coordinate Frame:"
//             << offset(0) << offset(1) << offset(2);
//}







void Hipcenter::processHipData()
{

    SPDLOG_INFO("processHipData");
    qDebug()<<" processing .. ";

    // Check if sufficient data is available
    if (positions.empty() || rotations.empty()) {
        qDebug() << "[WARNING] Insufficient data: positions or rotations are empty.";
        SPDLOG_ERROR("processHipData: Insufficient data: positions or rotations are empty.");
        return;
    }

    if (positions.size() != rotations.size()) {
        qDebug() << "[ERROR] Size mismatch between positions and rotations.";
         SPDLOG_ERROR("processHipData: Size mismatch between positions and rotations");
        return;
    }

    double velocity_threshhold = 1.5;
    int length = 0;
    int error = 2;
    bool len_flag = true;
    double rms_error = 0.0;
    double Tau = 2.0;
    std::queue<Eigen::Vector3d> tool;
    Eigen::Vector3d disp;
    Eigen::MatrixXd ref_pos(positions.size(), 3);
    ref_pos.setZero();

    Eigen::MatrixXd ref_quat(rotations.size(), 4);
    ref_quat.setZero();

    std::cout << "Size of Original Data : " << positions.size() << std::endl;
    int counter = 0;
    for (size_t i = 0; i < positions.size(); ++i) {

        disp << positions[i][0],positions[i][1],positions[i][2];
        double displacement = disp.norm();
        tool.push(positions[i]);
        if (tool.size() == 2) {

            Eigen::Vector3d v;
            v << tool.front()[0] - tool.back()[0],
                    tool.front()[1] - tool.back()[1],
                    tool.front()[2] - tool.back()[2];
            auto velocity = v.norm();
            tool.pop();
            if ((displacement < (length + error) || len_flag) && ((displacement > length - error) || len_flag) && velocity < velocity_threshhold) {
                ref_pos.row(i) = positions[i];
                //                ref_quat.row(i) = rotations[i];
                ref_quat.row(i) = rotations[i];

            }
        }
    }

    ref_pos = removeZeroRows(ref_pos);
    ref_quat = removeZeroRows(ref_quat);

    emit signalPlotFilteredPts(ref_pos);


    std::vector<Eigen::Matrix3d> ref_mat;
    for (int i = 0; i < ref_quat.rows(); ++i) {
        Eigen::Quaterniond quat(ref_quat(i, 3), ref_quat(i, 0), ref_quat(i, 1), ref_quat(i, 2));
        ref_mat.push_back(quat.toRotationMatrix());
    }

    std::vector<std::pair<Eigen::Matrix3d, Eigen::Vector3d>> transformations;
    for (size_t i = 0; i < ref_pos.rows(); ++i) {
        Eigen::Matrix3d rotation = ref_mat[i];
        Eigen::Vector3d translation = ref_pos.row(i).transpose();
        transformations.emplace_back(rotation, translation);
    }

    Eigen::MatrixXd rot_matrices(3 * ref_mat.size(), 3);
    for (size_t i = 0; i < ref_mat.size(); ++i) {
        rot_matrices.block<3, 3>(3 * i, 0) = ref_mat[i];
    }

    Eigen::MatrixXd translations(ref_pos.rows(), 3);
    for (size_t i = 0; i < ref_pos.rows(); ++i) {
        translations.row(i) = ref_pos.row(i);
    }



    auto aos_result = aos_method(ref_pos, rot_matrices);
    Eigen::VectorXd init_offset = aos_result.first;
    Eigen::VectorXd init_cam_offset = aos_result.second;

    std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>> transformations_dynamic;
    for (const auto& pair : transformations) {
        Eigen::MatrixXd rot_dynamic = pair.first;
        Eigen::MatrixXd trans_dynamic = pair.second;
        transformations_dynamic.emplace_back(rot_dynamic, trans_dynamic);
    }


    auto result = hip_data_filtering(transformations_dynamic, init_cam_offset, init_offset, Tau);
    Eigen::VectorXd offset = std::get<0>(result);
    Eigen::VectorXd cam_offset = std::get<1>(result);
    double residuals = std::get<2>(result);
    int filter_size = std::get<3>(result);

    if (filter_size > 0) {
        double rms_error = std::sqrt(residuals / (filter_size * 3));
        qDebug() << "[INFO] RMS Error:" << rms_error;
          SPDLOG_INFO("processHipData: RMS Erro, {}", rms_error);

        emit signalErrorHip(rms_error);
    }

    QList<double> offsetList;
    offsetList << offset(0) << offset(1) << offset(2);
    emit signalHipPositionDone(offsetList);

    qDebug() << "[RESULT] Hip Center in Ref Coordinate Frame:"
             << offset(0) << offset(1) << offset(2);

        SPDLOG_INFO("Hip Center in Ref Coordinate Frame: , {} {} {}",  offset(0) , offset(1), offset(2));
}




std::tuple<Eigen::VectorXd, Eigen::VectorXd, double, int> Hipcenter::hip_data_filtering(
        const std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>>& transformations,
        const Eigen::VectorXd& initial_wt,
        const Eigen::VectorXd& initial_drf_t,
        double tau)
{
    std::vector<std::pair<Eigen::MatrixXd, Eigen::MatrixXd>> consensus_set;
    int counter = 0;

    for (const auto& transformation : transformations) {
        const Eigen::Matrix3d& Ri = transformation.first;
        const Eigen::Vector3d& ti = transformation.second;

        double error = (Ri * initial_drf_t + ti - initial_wt).norm();
        if (error < tau) {
            consensus_set.emplace_back(Ri, ti);
            ++counter;
        }
    }

    if (consensus_set.empty())
        consensus_set = transformations;

    Eigen::MatrixXd A(3 * consensus_set.size(), 6);
    Eigen::VectorXd B(3 * consensus_set.size());

    for (size_t i = 0; i < consensus_set.size(); ++i) {
        const std::pair<Eigen::Matrix3d, Eigen::Vector3d>& item = consensus_set[i];
        const Eigen::Matrix3d& Ri = item.first;
        const Eigen::Vector3d& ti = item.second;

        A.block<3, 3>(3 * i, 0) = Ri;
        A.block<3, 3>(3 * i, 3) = Eigen::Matrix3d::Identity();
        B.segment<3>(3 * i) = ti;
    }

    Eigen::VectorXd x = A.colPivHouseholderQr().solve(B);
    Eigen::VectorXd refined_drf_t = -x.head(3);
    Eigen::VectorXd refined_wt = x.tail(3);
    double residual = (A * x - B).norm();

    return {refined_drf_t, refined_wt, residual, counter};
}





std::pair<Eigen::VectorXd, Eigen::VectorXd> Hipcenter::aos_method(
        const Eigen::MatrixXd& translations,
        const Eigen::MatrixXd& rot_matrices)
{
    int m = translations.rows();
    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(3 * m, 6);
    Eigen::VectorXd b = Eigen::VectorXd::Zero(3 * m);
    Eigen::Matrix3d I = Eigen::Matrix3d::Identity();

    for (int i = 0; i < m; ++i) {
        A.block<3, 3>(3 * i, 0) = rot_matrices.block<3, 3>(3 * i, 0);
        A.block<3, 3>(3 * i, 3) = -I;
        b.segment<3>(3 * i) = -translations.row(i).transpose();
    }

    Eigen::VectorXd x = A.colPivHouseholderQr().solve(b);
    return {x.head(3), x.tail(3)};
}
