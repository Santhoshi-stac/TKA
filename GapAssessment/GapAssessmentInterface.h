#ifndef GAPASSESSMENTINTERFACE_H
#define GAPASSESSMENTINTERFACE_H

#include <QObject>
#include <QStackedWidget>
#include "GapAssessment/gapassessmentui.h"
#include "GapAssessment/initialgappanelui.h"
#include "GapAssessment/finalgappanelui.h"
#include "GapAssessment/bonetracking.h"


class GapAssessmentInterface : public QWidget
{
    Q_OBJECT
public:
    explicit GapAssessmentInterface(QWidget *parent = nullptr);

    GapAssessmentUI *m_objGapAssessmentUI;
    InitialGapPanelUI *m_objInitalGapRightpanel;
    FinalGapPanelUI *m_objFinalGapRightPanel;

    QStackedWidget *m_qswGapAssRtPanel;
    QHBoxLayout *m_qhbMainGapLayout;

signals:

public slots:
    void  slotFinalGapAssClicked();
    void  slotInitalGapAssClicked();
    void slotWorkflowMode(QString m_qstrImageMode);
    void resetUI();

    void slotCaptureFinalGap();//anagha


private:



};

#endif // GAPASSESSMENTINTERFACE_H
