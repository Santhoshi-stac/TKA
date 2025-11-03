#include "GapAssessmentInterface.h"

GapAssessmentInterface::GapAssessmentInterface(QWidget *parent) : QWidget(parent)
{
    SPDLOG_INFO(" Gap Assesssment Interface class");
    m_objGapAssessmentUI= new GapAssessmentUI;
    m_objInitalGapRightpanel= new InitialGapPanelUI;
    m_objFinalGapRightPanel = new FinalGapPanelUI;

    m_qswGapAssRtPanel= new QStackedWidget;
    m_qswGapAssRtPanel->insertWidget(0,m_objInitalGapRightpanel);
    m_qswGapAssRtPanel->insertWidget(1,m_objFinalGapRightPanel);
    m_qswGapAssRtPanel->setCurrentIndex(0);

    m_qhbMainGapLayout = new QHBoxLayout;
    m_qhbMainGapLayout->addWidget(m_objGapAssessmentUI,80);
    m_qhbMainGapLayout->addWidget(m_qswGapAssRtPanel,20);

    this->setLayout(m_qhbMainGapLayout);

    // ui connects
    connect(m_objInitalGapRightpanel->m_qtableviewInitalGap, &QTableView::clicked,
            m_objInitalGapRightpanel, &InitialGapPanelUI::onTableItemClicked);

    connect(m_objFinalGapRightPanel->m_qtableviewFinalGap, &QTableView::clicked,
            m_objFinalGapRightPanel, &FinalGapPanelUI::onTableItemClicked);

    connect(m_objInitalGapRightpanel->m_qpCaptureInitalGap, &QPushButton::clicked,
            m_objGapAssessmentUI, &GapAssessmentUI::onCaptureClickedInitialGap);

    connect(m_objFinalGapRightPanel->m_qpCaptureFinalGap, &QPushButton::clicked,
            m_objGapAssessmentUI, &GapAssessmentUI::onCaptureClickedFinalGap);

    connect(m_objInitalGapRightpanel->m_qpCaptureInitalGap, &QPushButton::clicked,
            m_objInitalGapRightpanel,&InitialGapPanelUI::changeSelectedItem);

    connect(m_objFinalGapRightPanel->m_qpCaptureFinalGap, &QPushButton::clicked,
            m_objFinalGapRightPanel,&FinalGapPanelUI::changeSelectedItem);

    connect(m_objInitalGapRightpanel, &InitialGapPanelUI::signalItemSelected,
            m_objGapAssessmentUI, &GapAssessmentUI::slotItemSelected);

    connect(m_objFinalGapRightPanel, &FinalGapPanelUI::signalItemSelected,
            m_objGapAssessmentUI, &GapAssessmentUI::slotItemSelectedFinal);


    // algorithm connects
    connect(m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::signalStartWorker,
            m_objGapAssessmentUI->m_objBoneTracking->m_objCalculationsWorker, &CalculationsWorker::slotStartWorker);

    connect(m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::signalFemurPolydata,
            m_objGapAssessmentUI->m_objBoneTracking->m_objCalculationsWorker->m_objCalculations, &Calculations::slotFemurPolydata);

    connect(m_objGapAssessmentUI->m_objBoneTracking->m_objCalculationsWorker->m_objCalculations, &Calculations::signalFlexionAngle,
            m_objGapAssessmentUI, &GapAssessmentUI::colorROMgrid);

    connect(m_objGapAssessmentUI->m_objBoneTracking->m_objCalculationsWorker->m_objCalculations, &Calculations::signalVarusValgusAngle,
            m_objGapAssessmentUI, &GapAssessmentUI::slotVarusValgusAngle);

    connect(m_objGapAssessmentUI->m_objBoneTracking->m_objCalculationsWorker->m_objCalculations, &Calculations::signalLaxity,
            m_objGapAssessmentUI, &GapAssessmentUI::slotLaxity);

    //aamir - gapcameraview connect
    connect(m_objGapAssessmentUI->m_objBoneTracking->m_objCalculationsWorker->m_objCalculations, &Calculations::signalFlexionAngle,
            m_objGapAssessmentUI->m_objBoneTracking, &BoneTracking::setCamera);


    //anagha
    connect(m_objGapAssessmentUI, &GapAssessmentUI::signalCaptureFinalGap,
            this, &GapAssessmentInterface::slotCaptureFinalGap);


}

void GapAssessmentInterface::slotFinalGapAssClicked()
{
    SPDLOG_INFO("slotFinalGapAssClicked");

    qDebug()<<"slotFinalGapAssClicked";
    //m_qswGapAssRtPanel->setCurrentIndex(1);
}

void GapAssessmentInterface::slotInitalGapAssClicked()
{
    SPDLOG_INFO("slotInitalGapAssClicked");
    qDebug()<<"slotFinalGapAssClicked";
    //m_qswGapAssRtPanel->setCurrentIndex(0);
}

void GapAssessmentInterface::slotWorkflowMode(QString m_qstrImageMode)
{
    SPDLOG_INFO("slotWorkflowMode - {}", m_qstrImageMode.toUtf8().constData());
    qDebug()<<" workflow mode "<<m_qstrImageMode;
    m_objGapAssessmentUI->m_objBoneTracking->m_wfMode = m_qstrImageMode;

}

void GapAssessmentInterface::resetUI()
{
    SPDLOG_INFO("ResetUI in GapAssessment");
    qDebug() <<"Entered resetUI in Gap assessment";
    m_objGapAssessmentUI->m_objBoneTracking->slotStlPaths("", "");
    m_objGapAssessmentUI->m_objBoneTracking->clearPreviousRegValues();
    m_objGapAssessmentUI->m_objBoneTracking->m_qvtkRenderer->RemoveActor(m_objGapAssessmentUI->m_objBoneTracking->m_vtkfemurActor);
    m_objGapAssessmentUI->m_objBoneTracking->m_qvtkRenderer->RemoveActor(m_objGapAssessmentUI->m_objBoneTracking->m_vtktibiaActor);
    m_objGapAssessmentUI->m_objBoneTracking->m_qvtkRenderer->RemoveActor(m_objGapAssessmentUI->m_objBoneTracking->actorTplane);

    m_objGapAssessmentUI->m_objBoneTracking->m_qvtkRendererWin->Render();

    m_objGapAssessmentUI->m_qlabelMVal->setText("0 ");
    m_objGapAssessmentUI->m_qlabelLVal->setText("0 ");
    m_objGapAssessmentUI->m_qlVarValLVal->setText("0.0\302\260");
    m_objGapAssessmentUI->m_qlabelAngleVal->setText("0.0\302\260");
    m_objGapAssessmentUI->m_qlabelVarusLeftVal->setText("0.0\302\260");
    m_objGapAssessmentUI->m_qlabelAngleLeftVal->setText("0.0\302\260");
    m_objGapAssessmentUI->m_qlabelMedialLeftVal->setText("0 ");
    m_objGapAssessmentUI->m_qlabelLateralLeftVal->setText("0 ");
    m_objGapAssessmentUI->m_qlabelVarusRightVal->setText("0.0\302\260");
    m_objGapAssessmentUI->m_qlabelAngleRightVal->setText("0.0\302\260");
    m_objGapAssessmentUI->m_qlabelMedialRightVal->setText("0 ");
    m_objGapAssessmentUI->m_qlabelLateralRightVal->setText("0 ");
    m_objGapAssessmentUI->m_qlabelLGreenRect->setMinimumHeight(0);
    m_objGapAssessmentUI->m_qlabelMGreenRect->setMinimumHeight(0);

    m_objGapAssessmentUI->colorROMgrid(0);

    m_objInitalGapRightpanel->m_objCustomTableView->m_captureIndexes.clear();
    QModelIndex index = m_objInitalGapRightpanel->m_qsimgmodel->index(0, 0);
    m_objInitalGapRightpanel->m_qtableviewInitalGap->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
    emit m_objInitalGapRightpanel->signalItemSelected(0);
}

void GapAssessmentInterface::slotCaptureFinalGap()
{
    qDebug() <<"Last capture in Final Gap; Save details to XML ";

    //added by athiyaman - 18/07/25
    m_objGapAssessmentUI->writeData();
    qDebug()<<"Writing!!!";
}
