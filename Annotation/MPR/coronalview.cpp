#include "coronalview.h"

CoronalView::CoronalView(QWidget *parent) : QWidget(parent)
{
    //     this->setAttribute(Qt::WA_NativeWindow);
    Initialize();
}

void CoronalView::Initialize()
{    
//    QVBoxLayout *qvbLayMenuBar= new QVBoxLayout;
//    qvbLayMenuBar->setContentsMargins(0,0,0,0);

//    m_qmenubarCoronal = new QMenuBar();
//    m_qmenubarCoronal->setObjectName("m_qmenubar");
//    m_qmenubarCoronal->setLayoutDirection( Qt::RightToLeft);

//    m_qacMaximCoronal= new  QAction(QIcon(":/icons/max1.png"),"");
//    connect(m_qacMaximCoronal, &QAction::triggered, this, &CoronalView:: maxThisCoronal);
//    m_qacHideCoronal=    new QAction(QIcon(":/icons/hide1.png"),"");
//    connect(m_qacHideCoronal, &QAction::triggered, this, &CoronalView::hideThisCoronal);
//    m_qmenubarCoronal->addAction(m_qacMaximCoronal);
//    //    m_qmenubarCoronal->addAction(m_qacHideCoronal);
//    //qvbLayMenuBar->setMenuBar(m_qmenubarCoronal); //commented for TKA
//    m_qmenubarCoronal->addMenu(new QMenu("Coronal"));

//    m_objClassCoronalView= new ClassCoronalView;

//    QHBoxLayout *horButLay= new QHBoxLayout;
//    horButLay->setContentsMargins(0,0,0,0);
//    horButLay->addWidget(m_objClassCoronalView);//,98);
//    qvbLayMenuBar->addLayout(horButLay);

//    this->setLayout(qvbLayMenuBar);

    //Maximize Button
    m_qpbMax = new QPushButton;
    m_qpbMax->setIcon(QIcon(":/icons/max1.png"));
    m_qpbMax->setToolTip("Maximize");
    connect(m_qpbMax, &QPushButton::clicked, this, &CoronalView::maxThisCoronal);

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

    m_objClassCoronalView= new ClassCoronalView;

    QHBoxLayout *leftLayout = new QHBoxLayout;
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->addWidget(m_objClassCoronalView);

    // Main layout
    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout);

    this->setLayout(mainLayout);
}

void CoronalView::hideThisCoronal()
{
    emit hideCoronal();
}

void CoronalView::maxThisCoronal()
{
    //    emit maxCoronal();
    maxFromBut();
}

void CoronalView::maxFromBut()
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
