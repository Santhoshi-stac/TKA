#include "threedview.h"

threeDView::threeDView(QWidget *parent) : QWidget(parent)
{
//     this->setAttribute(Qt::WA_NativeWindow);
    Initialize();
}

void threeDView::Initialize()
{
    //menubar to place maximise function
//    QVBoxLayout *qvbLayMenuBar= new QVBoxLayout;
//    m_qmenubarTDV = new QMenuBar();
//    m_qmenubarTDV->setObjectName("m_qmenubar");
//    m_qmenubarTDV->setLayoutDirection( Qt::RightToLeft);

//    m_qacMaximTDV= new  QAction(QIcon(":/icons/max1.png"),"");
//    connect(m_qacMaximTDV, &QAction::triggered, this, &threeDView:: maxThisTDV);

//    m_qacHideTDV=    new QAction(QIcon(":/icons/hide1.png"),"");
//    connect(m_qacHideTDV, &QAction::triggered, this, &threeDView::hideThisTDV);

//    m_qmenubarTDV->addAction(m_qacMaximTDV);
//    //    m_qmenubarTDV->addAction(m_qacHideTDV);
//    m_qmenubarTDV->addMenu(new QMenu("3D"));

//    //qvbLayMenuBar->setMenuBar(m_qmenubarTDV); //commented for TKA

//    m_objThreeDRender= new ThreeDRender;
//    qvbLayMenuBar->addWidget(m_objThreeDRender);
//    this->setLayout(qvbLayMenuBar);


    //Maximize Button
    m_qpbMax = new QPushButton;
    m_qpbMax->setIcon(QIcon(":/icons/max1.png"));
    //m_qpbMax->setFixedSize(10,10);
    m_qpbMax->setToolTip("Maximize");
    connect(m_qpbMax, &QPushButton::clicked, this, &threeDView::maxThisTDV);

    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setAlignment(Qt::AlignTop | Qt::AlignRight); // Align to top-right
    rightLayout->addWidget(m_qpbMax, 0, Qt::AlignRight);

    m_objThreeDRender= new ThreeDRender;

    QHBoxLayout *leftLayout = new QHBoxLayout;
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->addWidget(m_objThreeDRender);

    // Main layout
    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout);

    this->setLayout(mainLayout);
}

void threeDView::hideThisTDV()
{
    emit hideTDV();
}

void threeDView::maxThisTDV()
{
    emit maxTDV();
    maxFromBut();
}

void threeDView::maxFromBut()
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
