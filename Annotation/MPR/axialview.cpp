
#include "axialview.h"

axialView::axialView(QWidget *parent) : QWidget(parent)
{
    //     this->setAttribute(Qt::WA_NativeWindow);
    Initialize();
}

void axialView::Initialize()
{
    //menubar to place maximise function
//    m_qmenubarAxial = new QMenuBar();
//    m_qmenubarAxial->setObjectName("m_qmenubar");
//    m_qmenubarAxial->setLayoutDirection( Qt::RightToLeft);
//    m_qmenubarAxial->setStyleSheet("#m_qmenubarAxial{"
//                                     "background: #000000;}");

//    m_qacMaxim = new  QAction(QIcon(":/icons/max1.png"),"");
//    connect(m_qacMaxim, &QAction::triggered, this, &axialView::maxThis);

//    m_qacHide = new QAction(QIcon(":/icons/hide1.png"),"");
//    connect(m_qacHide, &QAction::triggered, this, &axialView::  hideThis);

//    m_qmenubarAxial->addAction(m_qacMaxim);
    ////    m_qmenubarAxial->addAction(m_qacHide);
    //m_qmenubarAxial->addMenu(new QMenu("Axial")); //

//    QHBoxLayout *qvbLayMenuBar= new QHBoxLayout;
//    qvbLayMenuBar->setContentsMargins(0,0,0,0);
//    qvbLayMenuBar->setMenuBar(m_qmenubarAxial); //commented for TKA

//    m_objClassAxialView= new ClassAxialView;

//    QHBoxLayout *horButLay= new QHBoxLayout;
//    horButLay->setContentsMargins(0,0,0,0);
//    horButLay->addWidget(m_objClassAxialView);//,98);
//    qvbLayMenuBar->addLayout(horButLay);
//    this->setLayout(qvbLayMenuBar);

    //Maximize Button
    m_qpbMax = new QPushButton;
    m_qpbMax->setIcon(QIcon(":/icons/max1.png"));
    //m_qpbMax->setFixedSize(10,10);
    m_qpbMax->setToolTip("Maximize");
    connect(m_qpbMax, &QPushButton::clicked, this, &axialView::maxThis);

    //WlWW Reset button
    m_qpbResetWlWw = new QPushButton;
    m_qpbResetWlWw->setIcon(QIcon(":/icons/contrast.png"));
    m_qpbResetWlWw->setCheckable(true);
    m_qpbResetWlWw->setToolTip("Reset WL/WW");

    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setAlignment(Qt::AlignTop | Qt::AlignRight); // Align to top-right
    rightLayout->addWidget(m_qpbMax, 0, Qt::AlignRight);
    rightLayout->addWidget(m_qpbResetWlWw, 0, Qt::AlignRight);

    m_objClassAxialView = new ClassAxialView;



    QHBoxLayout *leftLayout = new QHBoxLayout;
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->addWidget(m_objClassAxialView);



    // Main layout
    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout);





    this->setLayout(mainLayout);
}

void axialView::hideThis()
{
    qDebug()<<"Clicked hide";
    emit hideAxial();
}

void axialView::maxThis()
{
    qDebug()<<"Clicked max";
    //    emit maxAxial();
    maxFromBut();
}

void axialView::maxFromBut()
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

