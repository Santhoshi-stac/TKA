#ifndef PLANNINGDATA_H
#define PLANNINGDATA_H

#include <QObject>
#include <QDebug>
#include "DataStorage/savelandmark.h"
#include <QFile>
#include <QDomDocument>
#include <QDomElement>
#include <QVector>

//anagha
class PlanningData : public QObject
{
    Q_OBJECT
public:
    explicit PlanningData(QObject *parent = nullptr);

    QHash<QString, QVector<double>> dataHash;
    QHash<QString, QVector<double>> SetPointsInPlanning(); //setter function to set annotation points

    //original kinematics class
    //femur
    double m_FemoralMechAxisP1_HipCen[3] ;
    double m_FemoralMechAxisP2_KneeCen[3] ;
    double m_FemoralTEA_P1_FLE[3]  ;
    double m_FemoralTEA_P2_FME[3]   ;
    double m_FemoralPCA_P1_FLPC[3] ;
    double m_FemoralPCA_P2_FMPC[3] ;
    double m_femoralLateralDistalCondylePoint[3] ;
    double m_femoralMedialDistalCondylePoint[3] ;
    double m_FemoralComponentAxis_P1[3]  ;
    double m_FemoralComponentAxis_P2[3] ;
    double m_FemoralLateralPosteriorCondylePoint[3] ;
    double m_FemoralMedialPosteriorCondylePoint[3] ;

    //tibia
    double m_TibialMechanicalAxis_P1_TKneCen[3] ;
    double m_tibiallateralmalleolus[3] ;
    double m_tibialmedialmalleolus[3] ;
    double m_TPL_P1_TlatPlat[3] ;
    double m_TPL_P2_TMedPlat[3] ;
    double m_TibialLateralPlateauPoint[3];
    double m_TibialMedialPlateauPoint[3] ;
    double m_TibialMechanicalAxis_P2_TankleCen[3];
    double m_tibialtuberosity[3] ;

//------------------------------------------------//


signals:

public slots:
    void GetPointsFromAnnotation(); //getter function to get annotation points

};

#endif // PLANNINGDATA_H
