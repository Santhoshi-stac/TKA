#include "planningdata.h"

PlanningData::PlanningData(QObject *parent) : QObject(parent)
{

}

void PlanningData::GetPointsFromAnnotation()
{
    //qDebug()<<"Get points in PlanningData and set to public qhash variable";

    dataHash = savelandmark::m_PlanningPoints;

    QVector<double> FHCvalues = dataHash.value("Hip Centre");
    m_FemoralMechAxisP1_HipCen[0] = FHCvalues[0];
    m_FemoralMechAxisP1_HipCen[1] = FHCvalues[1];
    m_FemoralMechAxisP1_HipCen[2] = FHCvalues[2];

//    qDebug()<<"-----m_FemoralMechAxisP1_HipCen"<<m_FemoralMechAxisP1_HipCen[0]<<m_FemoralMechAxisP1_HipCen[1]
//           <<m_FemoralMechAxisP1_HipCen[2];

    QVector<double> FeKneeCentr = dataHash.value("Femoral Knee Centre");
    m_FemoralMechAxisP2_KneeCen[0] = FeKneeCentr[0];
    m_FemoralMechAxisP2_KneeCen[1] = FeKneeCentr[1];
    m_FemoralMechAxisP2_KneeCen[2] = FeKneeCentr[2];

    QVector<double> FLEvalues = dataHash.value("Femoral Lateral Epicondyle");
    m_FemoralTEA_P1_FLE[0] = FLEvalues[0] ;
    m_FemoralTEA_P1_FLE[1] = FLEvalues[1];
    m_FemoralTEA_P1_FLE[2] = FLEvalues[2];

    QVector<double> FMEvalues = dataHash.value("Femoral Medial Epicondyle");
    m_FemoralTEA_P2_FME[0]  =  FMEvalues[0];
    m_FemoralTEA_P2_FME[1]  =  FMEvalues[1];
    m_FemoralTEA_P2_FME[2]  =  FMEvalues[2];

    QVector<double> FLPCvalues = dataHash.value("Femoral Lateral Posterior Condyle");
    m_FemoralPCA_P1_FLPC[0] = FLPCvalues[0];
    m_FemoralPCA_P1_FLPC[1] = FLPCvalues[1];
    m_FemoralPCA_P1_FLPC[2] = FLPCvalues[2];

    QVector<double> FMPCvalues = dataHash.value("Femoral Medial Posterior Condyle");
    m_FemoralPCA_P2_FMPC[0] = FMPCvalues[0];
    m_FemoralPCA_P2_FMPC[1] = FMPCvalues[1];
    m_FemoralPCA_P2_FMPC[2] = FMPCvalues[2];

    //********Femoral component line *************
    int femimplant_posterior_width =13;
    double femcomponentcentrepoint[3] ={m_FemoralMechAxisP2_KneeCen[0] ,m_FemoralMechAxisP2_KneeCen[1]- femimplant_posterior_width,m_FemoralMechAxisP2_KneeCen[2]};

    // Set the length (1 cm on each side of p)
    double half_length = 50.0;


    double direction[3] = {1, 0, 0}; // Example direction vector//{0.9189, 0.3927, -0.0428}; ->for old

    // Normalize the direction vector
    double magnitude = std::sqrt(direction[0] * direction[0] +
            direction[1] * direction[1] +
            direction[2] * direction[2]);
    direction[0] /= magnitude;
    direction[1] /= magnitude;
    direction[2] /= magnitude;

    // Calculate start and end points of the line
    double femcomponentstartPoint[3] = {femcomponentcentrepoint[0] - half_length * direction[0],
                                        femcomponentcentrepoint[1]- half_length* direction[1],
                                        femcomponentcentrepoint[2]- half_length* direction[2]};
    double femcomponentendPoint[3] = {femcomponentcentrepoint[0] + half_length * direction[0],
                                      femcomponentcentrepoint[1]+ half_length* direction[1],
                                      femcomponentcentrepoint[2]+ half_length* direction[2]};


    m_FemoralComponentAxis_P1[0] = femcomponentstartPoint[0];
    m_FemoralComponentAxis_P1[1] = femcomponentstartPoint[1];
    m_FemoralComponentAxis_P1[2] = femcomponentstartPoint[2];

    m_FemoralComponentAxis_P2[0] = femcomponentendPoint[0];
    m_FemoralComponentAxis_P2[1] = femcomponentendPoint[1];
    m_FemoralComponentAxis_P2[2] = femcomponentendPoint[2];

    //--Anotomicalpoints-

    m_FemoralLateralPosteriorCondylePoint[0] =  m_FemoralPCA_P1_FLPC[0];
    m_FemoralLateralPosteriorCondylePoint[1] =  m_FemoralPCA_P1_FLPC[1];
    m_FemoralLateralPosteriorCondylePoint[2] =  m_FemoralPCA_P1_FLPC[2];

    m_FemoralMedialPosteriorCondylePoint[0] = m_FemoralPCA_P2_FMPC[0];
    m_FemoralMedialPosteriorCondylePoint[1] = m_FemoralPCA_P2_FMPC[1];
    m_FemoralMedialPosteriorCondylePoint[2] = m_FemoralPCA_P2_FMPC[2];

    QVector<double> FLDCvalues = dataHash.value("Femoral Lateral Distal Condyle");
    m_femoralLateralDistalCondylePoint[0] = FLDCvalues[0];
    m_femoralLateralDistalCondylePoint[1] = FLDCvalues[1];
    m_femoralLateralDistalCondylePoint[2] = FLDCvalues[2];


    QVector<double> FMDCvalues = dataHash.value("Femoral Medial Distal Condyle");
    m_femoralMedialDistalCondylePoint[0] = FMDCvalues[0];
    m_femoralMedialDistalCondylePoint[1] = FMDCvalues[1];
    m_femoralMedialDistalCondylePoint[2] = FMDCvalues[2];

    //-----------------------TIBIA------------------------------------------------------
    //*************Tibial plateau line********************

    //--commented for testing 17-1-25--
    QVector<double> LPalues = dataHash.value("Tibial Lateral Plateau");
    m_TPL_P1_TlatPlat[0] = LPalues[0];
    m_TPL_P1_TlatPlat[1] = LPalues[1];
    m_TPL_P1_TlatPlat[2] = LPalues[2];
    m_TibialLateralPlateauPoint[0] = m_TPL_P1_TlatPlat[0];
    m_TibialLateralPlateauPoint[1] = m_TPL_P1_TlatPlat[1];
    m_TibialLateralPlateauPoint[2] = m_TPL_P1_TlatPlat[2];

    QVector<double> MPalues = dataHash.value("Tibial Medial Plateau");
    m_TPL_P2_TMedPlat[0]  = MPalues[0];
    m_TPL_P2_TMedPlat[1]  = MPalues[1];
    m_TPL_P2_TMedPlat[2]  = MPalues[2];
    m_TibialMedialPlateauPoint[0] = m_TPL_P2_TMedPlat[0];
    m_TibialMedialPlateauPoint[1] = m_TPL_P2_TMedPlat[1];
    m_TibialMedialPlateauPoint[2] = m_TPL_P2_TMedPlat[2];

    //*************Tibial mechanical axis********************
    QVector<double> TKneecnetre = dataHash.value("Tibial Knee Centre");
    m_TibialMechanicalAxis_P1_TKneCen[0] = TKneecnetre[0];
    m_TibialMechanicalAxis_P1_TKneCen[1] = TKneecnetre[1];
    m_TibialMechanicalAxis_P1_TKneCen[2] = TKneecnetre[2];

    QVector<double> ankle_center(3);  // To store the mean of the two points

    QVector<double> tibLatMall = dataHash.value("Tibial Lateral Malleolus");
    m_tibiallateralmalleolus[0] = tibLatMall[0];
    m_tibiallateralmalleolus[1] = tibLatMall[1];
    m_tibiallateralmalleolus[2] = tibLatMall[2];

    QVector<double> tibMedMall = dataHash.value("Tibial Medial Malleolus");
    m_tibialmedialmalleolus[0] = tibMedMall[0];
    m_tibialmedialmalleolus[1] = tibMedMall[1];
    m_tibialmedialmalleolus[2] = tibMedMall[2];

    // Calculate the mean for each coordinate
    for (int i = 0; i < 3; ++i) {
        ankle_center[i] = (m_tibiallateralmalleolus[i] + m_tibialmedialmalleolus[i]) / 2.0;
    }
    m_TibialMechanicalAxis_P2_TankleCen[0] =  ankle_center[0];
    m_TibialMechanicalAxis_P2_TankleCen[1] =  ankle_center[1];
    m_TibialMechanicalAxis_P2_TankleCen[2] =  ankle_center[2];

    QVector<double> TibiaTuberosity = dataHash.value("Tibia Tuberosity");
    m_tibialtuberosity[0] = TibiaTuberosity[0];
    m_tibialtuberosity[1] = TibiaTuberosity[1];
    m_tibialtuberosity[2] = TibiaTuberosity[2];

}


QHash<QString, QVector<double>> PlanningData::SetPointsInPlanning()
{
    qDebug() << "Return annotated points from PlanningData"<<dataHash;

    //testing whether vales are returned
//    QVector<double> FHCvalues = dataHash.value("Hip Centre");
//    m_FemoralMechAxisP1_HipCen[0] = FHCvalues[0];
//    m_FemoralMechAxisP1_HipCen[1] = FHCvalues[1];
//    m_FemoralMechAxisP1_HipCen[2] = FHCvalues[2];

//    qDebug()<<"testing whether vales are returned"<<m_FemoralMechAxisP1_HipCen[0]<<m_FemoralMechAxisP1_HipCen[1]
//           <<m_FemoralMechAxisP1_HipCen[2];

    return dataHash;
}
