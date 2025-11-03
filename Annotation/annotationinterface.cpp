#include "annotationinterface.h"

AnnotationInterface::AnnotationInterface(QWidget *parent) : QWidget(parent)
{
 Initialize();
}

void AnnotationInterface::Initialize()
{
    dummyForDelet= new QWidget;
    dummyForDelet->setObjectName("dummyForDelet");
    dummyForDelet->setStyleSheet ( "#dummyForDelet"
                                   "{"
                                   "background-color: black;}");

    m_objannotation = new AnnotationUI;  //layout for F,T annotation
    m_objmdiHolderMPR= new MPRInterface;

    m_qswPlanUI = new QStackedWidget;
    m_qswPlanUI->insertWidget(0,dummyForDelet);
    m_qswPlanUI->insertWidget(1,m_objmdiHolderMPR);
    m_qswPlanUI->setCurrentIndex(1); //0  //anagha

    qhblTabHold= new QHBoxLayout;
    qhblTabHold->addWidget(m_qswPlanUI,80);
    qhblTabHold->addWidget(m_objannotation,20);
    qhblTabHold->setContentsMargins(0,0,0,0);
    this->setLayout(qhblTabHold);

    //added by anagha 31-07-2024
    connect(m_objannotation,&AnnotationUI::signalEnablePointSelection,
            m_objmdiHolderMPR, &MPRInterface::EnablePointSelection);

    //slot to receive whether Femur/Tibia selected ; landmark point id, landmark name
    connect(m_objannotation,&AnnotationUI::signalAnatomyAnnotation,
            m_objmdiHolderMPR,&MPRInterface::slotAnatomyAnnotation);

    connect(m_objannotation,&AnnotationUI::signalAnatomyAnnotation,
            m_objmdiHolderMPR->m_objsavelandmark, &savelandmark::slotLandmarkFeatures);

   //parvathy- saving to data class
    connect(m_objannotation,&AnnotationUI::signalAnatomyAnnotation,
            m_objmdiHolderMPR->m_objlandmarkpoints, &LandmarkPoints::slotLandmarkFeatures);

    connect(m_objmdiHolderMPR,&MPRInterface::signalpointselected,
            m_objannotation, &AnnotationUI::slotpointchecked);//parvathy- for checking if point is selected in mpr
}

//void AnnotInterfaceClass::selectMPR()
//{
//    m_qswPlanUI->setCurrentIndex(1) ;
//}

void AnnotationInterface::slotChkboxSelected(QString qstrselectedType)
{
    m_typeSelection = qstrselectedType;
    qDebug()<<"slotChkboxSelected in annot interface class"<<m_typeSelection;
}

void AnnotationInterface::slotWinLevelWinWidth(int winlevel, int winwidth)
{
    qDebug()<< "slotWinLevelWinWidth in annot interface class"<<winlevel<<winwidth;
    m_imgwinLevel = winlevel;
    m_imgwinWidth = winwidth;
}

void AnnotationInterface::newDataPath(QString segpath,QString fullpath, QString selKnee)
{
    if(blFirstTime)
    {
        qDebug()<<"First time data loading in MPR";
        qDebug()<<"viewerparent wl ww"<<m_imgwinLevel<<m_imgwinWidth;
        qDebug()<<"viewerparent"<<segpath<<fullpath;

        blFirstTime = false; //change first time flag to false

        m_objmdiHolderMPR->m_typeSelection = m_typeSelection; //patient - phantom selection

        //pass window level and window width to MPR 2d views
        m_objmdiHolderMPR->m_objaxialView->m_objClassAxialView->m_winLevel = m_imgwinLevel;
        m_objmdiHolderMPR->m_objaxialView->m_objClassAxialView->m_winWidth = m_imgwinWidth;
        m_objmdiHolderMPR->m_objCoronalView->m_objClassCoronalView->m_winLevel = m_imgwinLevel;
        m_objmdiHolderMPR->m_objCoronalView->m_objClassCoronalView->m_winWidth = m_imgwinWidth;
        m_objmdiHolderMPR->m_objsagitalView->m_objClassSagittalView->m_winLevel = m_imgwinLevel;
        m_objmdiHolderMPR->m_objsagitalView->m_objClassSagittalView->m_winWidth = m_imgwinWidth;

        m_objmdiHolderMPR->SetDicomDirectory(segpath,fullpath, selKnee);
        m_qswPlanUI->setCurrentIndex(1);
    }
    else
    {
        qDebug()<<"Second,Third,etc... data loading in MPR";
        m_qswPlanUI->insertWidget(2,new QWidget);
        m_qswPlanUI->insertWidget(1,new QWidget);

        qhblTabHold->removeWidget(m_objannotation);
        delete m_objmdiHolderMPR;
        delete m_objannotation;

        m_objmdiHolderMPR= new MPRInterface;

        m_objannotation= new AnnotationUI;
        qhblTabHold->addWidget(m_objannotation,20);

        m_objmdiHolderMPR->m_typeSelection = m_typeSelection;
        //anagha commented on 21-02-2025
        //m_objmdiHolderMPR->m_objthreeDView->m_objThreeDRender->m_typeSelection = m_typeSelection;
        m_qswPlanUI->insertWidget(1,m_objmdiHolderMPR);

        //pass window level and window width to MPR 2d views
        m_objmdiHolderMPR->m_objaxialView->m_objClassAxialView->m_winLevel = m_imgwinLevel;
        m_objmdiHolderMPR->m_objaxialView->m_objClassAxialView->m_winWidth = m_imgwinWidth;
        m_objmdiHolderMPR->m_objCoronalView->m_objClassCoronalView->m_winLevel = m_imgwinLevel;
        m_objmdiHolderMPR->m_objCoronalView->m_objClassCoronalView->m_winWidth = m_imgwinWidth;
        m_objmdiHolderMPR->m_objsagitalView->m_objClassSagittalView->m_winLevel = m_imgwinLevel;
        m_objmdiHolderMPR->m_objsagitalView->m_objClassSagittalView->m_winWidth = m_imgwinWidth;

        m_objmdiHolderMPR->SetDicomDirectory(segpath,fullpath, selKnee);
        m_qswPlanUI->setCurrentIndex(1);

        connect(m_objannotation,&AnnotationUI::signalEnablePointSelection,
                m_objmdiHolderMPR, &MPRInterface::EnablePointSelection);

        //slot to receive whether Femur/Tibia selected ; landmark point id, landmark name
        connect(m_objannotation,&AnnotationUI::signalAnatomyAnnotation,
                m_objmdiHolderMPR,&MPRInterface::slotAnatomyAnnotation);

        connect(m_objannotation,&AnnotationUI::signalAnatomyAnnotation,
                m_objmdiHolderMPR->m_objsavelandmark, &savelandmark::slotLandmarkFeatures);

        connect(m_objannotation,&AnnotationUI::signalAnatomyAnnotation,
                m_objmdiHolderMPR->m_objlandmarkpoints, &LandmarkPoints::slotLandmarkFeatures);

        connect(m_objmdiHolderMPR,&MPRInterface::signalpointselected,
                m_objannotation, &AnnotationUI::slotpointchecked);//parvathy- for checking if point is selected in mpr

        emit annotationtabselectionsignal();// for calling the connect statemnet again on tab change
    }
}
