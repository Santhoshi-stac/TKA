#ifndef LANDMARKPOINTS_H
#define LANDMARKPOINTS_H

#include <QObject>
#include <QHash>
#include <QDebug>
#include <iostream>
#include <fstream>
#include <sstream>
#include <array>

#include <qobject.h>
#include <qdebug.h>
//#include <vtkEventQtSlotConnect.h>
#include <QObject>
#include <QtWidgets>
//#include <vtkXMLDataElement.h>
//#include <vtkXMLUtilities.h>
//#include <vtkSmartPointer.h>


 struct AnatomyData {
       QString boneName;
       int anatomyId;
       QString anatomy;
       double x, y, z;
   };


class LandmarkPoints : public QObject
{
      Q_OBJECT
public:
    LandmarkPoints(QObject *parent = nullptr);

    AnatomyData anatomyData;
    QHash<int, AnatomyData> landmarkData ;
     QString trimmed_anatomyname = "";
    int noofannotations = 0;

    //Divya
    static QHash<QString, QVector<double>> m_PlanningPoints;  // List to store the data
       QVector<double>coordVec = {0,0,0};

    signals:
       void   landmarkDataSignal(QHash<int,  AnatomyData> landmarkData);
        void  landmarkDataSignalReg(QHash<int,  AnatomyData> landmarkData);


private :
     std::array<double, 3> landmarkPoint;
     int currentKey=0;;
     QString m_qsboneName;
     int m_intanatomyid;
     QString m_qsanatomy;
      void writeLandmarkstoArray();
      bool dataexists ;





public slots:
    void slotLandmarkPoint(std::array<double, 3> point);
    void slotLandmarkFeatures(QString bone_name, int anatomyid, const QString &anatomy);
};

#endif // LANDMARKPOINTS_H
