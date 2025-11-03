#include "rmsevcalculation.h"
#include <vtkCellLocator.h>
#include <vtkGenericCell.h>
#include <vtkSmartPointer.h>
#include <vtkPolyData.h>
#include <vtkIdList.h>
#include <QVector3D>
#include <QtDebug>
#include <limits>
#include <cmath>
#include <vtkKdTreePointLocator.h>

RMSEvcalculation::RMSEvcalculation(QObject *parent) : QObject(parent)
{

}



void RMSEvcalculation::receiveTibiaToolPosition(QVector3D position)
{
    if (!m_enableRMSECalculation) {
        return;
    }

    m_toolTibiaCoord = position;

//    if (m_polyDataTibia) // should be m_polyDataTibia for Tibia, not Femur
//        calculateRMSE("Tibia");
}

void RMSEvcalculation::receiveFemurToolPosition(QVector3D position)
{
    if (!m_enableRMSECalculation) {
        return;
    }

    m_toolFemurCoord = position;

    // Define the file path
    QString filePath = "femur_tool_position.txt";

    // Open the file for writing (append mode)
    QFile file(filePath);
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << "Position: "
            << position.x() << ", "
            << position.y() << ", "
            << position.z() << "\n";
        file.close();
    } else {
        qWarning("Could not open file for writing.");
    }



}

void RMSEvcalculation::setEnableRMSECalculation(bool enable)
{
    m_enableRMSECalculation = enable;
    qDebug() << "RMSE flag now in rmse calculation=" << m_enableRMSECalculation;
}


// good
void RMSEvcalculation::startRMSELoop(QString anatomy, int intervalMs)
{
    if (!m_rmseTimer) {
        m_rmseTimer = new QTimer(this);
    } else {
        // Disconnect previous connection
        m_rmseTimer->disconnect();
    }

    // Always connect with latest anatomy value
    connect(m_rmseTimer, &QTimer::timeout, this, [=]() {
        calculateRMSE(anatomy);
    });

    if (!m_rmseTimer->isActive()) {
        m_rmseTimer->start(intervalMs);
        qDebug() << "RMSE loop started with anatomy:" << anatomy;
    }
}


void RMSEvcalculation::calculateRMSE(QString anatomy)
{
//    qDebug()<<" calculating ------------------------- ";

    vtkSmartPointer<vtkPolyData> polyData;
    QVector3D toolCoord;

    if (anatomy == "Femur") {
        polyData = m_polyDataFemur;
        toolCoord = m_toolFemurCoord;
    } else if (anatomy == "Tibia") {
        polyData = m_polyDataTibia;
        toolCoord = m_toolTibiaCoord;
    } else {
        qWarning() << "Unknown anatomy type for RMSE calculation";
        return;
    }

    if (!polyData || polyData->GetNumberOfPoints() == 0) {
        //qWarning() << "Invalid or empty polyData for" << anatomy;
        return;
    }

    double minSquaredDistance = std::numeric_limits<double>::max();
    double sumSquaredError = 0.0;
    vtkIdType numPoints = polyData->GetNumberOfPoints();
    QVector3D closestPoint;

    for (vtkIdType i = 0; i < numPoints; ++i) {
        double pt[3];
        polyData->GetPoint(i, pt);
        QVector3D point(pt[0], pt[1], pt[2]);

        double distanceSquared = (point - toolCoord).lengthSquared();
        sumSquaredError += distanceSquared;

        if (distanceSquared < minSquaredDistance) {
            minSquaredDistance = distanceSquared;
            closestPoint = point;
        }
    }

    double rmse = std::sqrt(sumSquaredError / static_cast<double>(numPoints));
    double minDistance = std::sqrt(minSquaredDistance);

    emit rmseCalculated(minDistance);
}


void RMSEvcalculation::stopRMSELoop()
{
    if (m_rmseTimer && m_rmseTimer->isActive()) {
        m_rmseTimer->stop();
        qDebug() << "RMSE loop stopped";
    }
}

