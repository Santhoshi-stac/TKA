#include "toolwindowui.h"

toolwindowui::toolwindowui(QWidget *parent) : QWidget(parent)
{
    m_objfiducialsWindow = new fiducialswindow;

    qlblF = new QLabel("F");
    qlblP = new QLabel("P");
    qlblT = new QLabel("T");
    qlblF->setAlignment(Qt::AlignCenter);
    qlblP->setAlignment(Qt::AlignCenter);
    qlblT->setAlignment(Qt::AlignCenter);
    qlblF->setObjectName("m_objlblF");
    qlblP->setObjectName("m_objlblP");
    qlblT->setObjectName("m_objlblF");

    qlblF->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    qlblP->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    qlblT->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QHBoxLayout* qhblFT = new QHBoxLayout;
    qhblFT->setContentsMargins(0,0,0,0);
    qhblFT->setSpacing(0);
    qhblFT->setMargin(0);

    qhblFT->addWidget(qlblF);
    qhblFT->addWidget(qlblT);
    qhblFT->addWidget(qlblP);

    qsliderF = new CustomSliderBone(Qt::Horizontal);
    qsliderF->setObjectName("sliderReg");
    qsliderF->setRange(0,2300);
    qsliderF->setValue(0);
    qsliderT = new CustomSliderBone(Qt::Horizontal);
    qsliderT->setObjectName("sliderReg");
    qsliderT->setRange(0,2300);
    qsliderT->setValue(0);
    qsliderTool = new CustomSliderTool(Qt::Horizontal);
    qsliderTool->setObjectName("sliderReg");
    qsliderTool->setRange(700,3000);
    qsliderTool->setValue(3000);

    qsliderF->setEnabled(false);
    qsliderT->setEnabled(false);
    qsliderTool->setEnabled(false);

    QHBoxLayout* qhblSlider = new QHBoxLayout;
    qhblSlider->setContentsMargins(0,0,0,0);
    qhblSlider->setSpacing(0);
    qhblSlider->setMargin(0);
    qhblSlider->addWidget(qsliderF);
    qhblSlider->addWidget(qsliderT);
    qhblSlider->addWidget(qsliderTool);

    QVBoxLayout* qvblRightPanel = new QVBoxLayout;
    qvblRightPanel->setContentsMargins(0,10,0,0);//parvathy
    qvblRightPanel->addWidget(m_objfiducialsWindow,60);
    qvblRightPanel->addLayout(qhblSlider,15);
    qvblRightPanel->addLayout(qhblFT,5);

    this->setLayout(qvblRightPanel);
}

void toolwindowui::slotToolNotFound(bool status)
{
    if(status){
        qlblP->setStyleSheet("QLabel { background-color: Red; }");
    }
    else {
        qlblP->setStyleSheet("QLabel { background-color: Green; }");
    }

    emit signalRemoveToolActors(status);
}

void toolwindowui::slotFemurRefNotFound(bool status)
{
    if(status){
        qlblF->setStyleSheet("QLabel { background-color: Red; }");
    }
    else {
        qlblF->setStyleSheet("QLabel { background-color: Green; }");
    }

    emit signalRemoveFRefActors(status);

}

void toolwindowui::slotTibiaRefNotFound(bool status)
{
    if(status){
        qlblT->setStyleSheet("QLabel { background-color: Red; }");
    }
    else {
        qlblT->setStyleSheet("QLabel { background-color: Green; }");
    }
    emit signalRemoveTRefActors(status);
}


void toolwindowui::slotFRefZ(double z)
{
    if(z>=700)
    qsliderF->setValue(3000-(z));
}

void toolwindowui::slotToolZ(double z)
{
    if(z>=700)
    qsliderTool->setValue(z);

}

void toolwindowui::slotTRefZ(double z)
{
    if(z>=700)
    qsliderT->setValue(3000-(z));
}

void toolwindowui::signalSliderPos(double fem, double tib, double tool)
{
//    qsliderF->setValue(fem);
//    qsliderF->update();

//    qsliderTool->setValue(tool);
//    qsliderTool->update();

//    qsliderT->setValue(tib);
//    qsliderT->update();
}
