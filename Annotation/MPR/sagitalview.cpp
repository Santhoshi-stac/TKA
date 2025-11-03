#include "sagitalview.h"

sagitalView::sagitalView(QWidget *parent) : QWidget(parent)
{
    Initialize();
}

void sagitalView::Initialize()
{
    //     this->setAttribute(Qt::WA_NativeWindow);
//    QVBoxLayout *qvbLayMenuBar= new QVBoxLayout;
//    qvbLayMenuBar->setContentsMargins(0,0,0,0);

//    m_qmenubarSagital = new QMenuBar();
//    m_qmenubarSagital->setObjectName("m_qmenubar");
//    m_qmenubarSagital->setLayoutDirection( Qt::RightToLeft);

//    m_qacMaximSagital= new  QAction(QIcon(":/icons/max1.png"),"");
//    connect(m_qacMaximSagital, &QAction::triggered, this, &sagitalView:: maxThisSagital);
//    m_qacHideSagital=    new QAction(QIcon(":/icons/hide1.png"),"");
//    connect(m_qacHideSagital, &QAction::triggered, this, &sagitalView::hideThisSagital);
//    m_qmenubarSagital->addAction(m_qacMaximSagital);
//    //    m_qmenubarSagital->addAction(m_qacHideSagital);
//    //qvbLayMenuBar->setMenuBar(m_qmenubarSagital); //commented for TKA
//    m_qmenubarSagital->addMenu(new QMenu("Sagittal"));

//    m_objClassSagittalView= new ClassSagittalView;

//    QHBoxLayout *horButLay= new QHBoxLayout;
//    horButLay->setContentsMargins(0,0,0,0);
//    horButLay->addWidget(m_objClassSagittalView);

//    qvbLayMenuBar->addLayout(horButLay);
//    this->setLayout(qvbLayMenuBar);

    //Maximize Button
    m_qpbMax = new QPushButton;
    m_qpbMax->setIcon(QIcon(":/icons/max1.png"));
    //m_qpbMax->setFixedSize(25,25);
    m_qpbMax->setToolTip("Maximize");
    connect(m_qpbMax, &QPushButton::clicked, this, &sagitalView::maxThisSagital);

    //WlWW Reset button
    m_qpbResetWlWw = new QPushButton;
    m_qpbResetWlWw->setIcon(QIcon(":/icons/contrast.png"));
    m_qpbResetWlWw->setCheckable(true);
    //m_qpbResetWlWw->setFixedSize(20,20);
    m_qpbResetWlWw->setToolTip("Reset WL/WW");
    //connect(m_qpbResetWlWw, &QPushButton::clicked, this, &sagitalView::resetWlWw);

    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setAlignment(Qt::AlignTop | Qt::AlignRight); // Align to top-right
    rightLayout->addWidget(m_qpbMax, 0, Qt::AlignRight);
    rightLayout->addWidget(m_qpbResetWlWw, 0, Qt::AlignRight);

    m_objClassSagittalView= new ClassSagittalView;

    QHBoxLayout *leftLayout = new QHBoxLayout;
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->addWidget(m_objClassSagittalView);

    // Main layout
    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout);

    this->setLayout(mainLayout);
}

void sagitalView::hideThisSagital()
{
    emit hideSagital();
}

void sagitalView::maxThisSagital()
{
    //    emit maxSagital();
    maxFromBut();
}

void sagitalView::maxFromBut()
{
    if(boolMaxStatus)
    {
        this->showNormal();
        boolMaxStatus=false;
    }
    else
    {
        this->showMaximized();
        boolMaxStatus=true;
    }
}
