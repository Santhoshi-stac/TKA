/*
 * File Name : TKAmainwindow.cpp
 * Version Number: 1
 * Project Code : HTG060D
 * Description of the contents of the file: Implementation file of planning module
 * Developer :Divya N S
 * Revision History : 1-8-2024
*/
#include "planninginterface.h"
#include <QSettings>
#include <QFile>
#include <QTextStream>

PlanningInterface::PlanningInterface(QWidget *parent) : QWidget(parent)
{
    m_objSliceView = new SliceView;
    m_planingData = new planningDatabase();

    //Central widget
    centralwidget = new QWidget(this);
    centralwidget->setObjectName("centralwidget");

    //Main grid layout of central widget
    Main_gridLayout = new QGridLayout(centralwidget);
    Main_gridLayout->setContentsMargins(0,0,0,0);
    Main_gridLayout->setObjectName("Main_gridLayout");

    //Stacked widget in Main_gridLayout
    stackedWidget = new QStackedWidget(centralwidget);
    stackedWidget->setObjectName("stackedWidget");

    //Setting up UI
    Main_gridLayout->addWidget(stackedWidget, 0, 0);


    //----------------Center panel---------------------
    frame_centerpanel = new QFrame();
    frame_centerpanel->setObjectName("frame_centerpanel");

    QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
    sizePolicy.setHorizontalStretch(0);
    sizePolicy.setVerticalStretch(0);
    sizePolicy.setHeightForWidth(frame_centerpanel->sizePolicy().hasHeightForWidth());

    frame_centerpanel->setSizePolicy(sizePolicy);
    frame_centerpanel->setMinimumSize(QSize(50, 0));
    frame_centerpanel->setFrameShape(QFrame::StyledPanel);
    frame_centerpanel->setFrameShadow(QFrame::Raised);

    //Vertical layout for center panel buttons
    verticalLayout = new QVBoxLayout(frame_centerpanel);
    verticalLayout->setObjectName("verticalLayout");
    verticalLayout->setContentsMargins(-1, 0, -1, -1);
    verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    verticalLayout->addItem(verticalSpacer_3);


    QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
    sizePolicy1.setHorizontalStretch(0);
    sizePolicy1.setVerticalStretch(0);

    //***CTScan icon button***
    pushButton_2D = new QPushButton();
    pushButton_2D->setIcon(QIcon(":/icons/CT_Scan.png"));
    pushButton_2D->setIconSize(QSize(75,75));
    pushButton_2D->setObjectName("planningButtonicons");
    pushButton_2D->setCheckable(true);// making the button checkable
    pushButton_2D->setToolTip("Slice");

    //***Cut icon button***
    pushButton_cut = new QPushButton();
    pushButton_cut->setIcon(QIcon(":/icons/cut.png"));
    pushButton_cut->setIconSize(QSize(75,75));
    pushButton_cut->setObjectName("planningButtonicons");
    pushButton_cut->setCheckable(true);
    pushButton_cut->setToolTip("Cut");

    //***Axis icon button***
    pushButton_axis = new QPushButton();
    pushButton_axis->setIcon(QIcon(":/icons/axis.png"));
    pushButton_axis->setIconSize(QSize(55, 55));
    pushButton_axis->setObjectName("planningButtonicons");
    pushButton_axis->setCheckable(true);
    pushButton_axis->setToolTip("Axis");


    //***Anototation points icon button***
    pushButton_AnotPoint = new QPushButton();
    pushButton_AnotPoint->setIcon(QIcon(":/icons/points.png"));
    pushButton_AnotPoint->setIconSize(QSize(55, 55));
    pushButton_AnotPoint->setObjectName("planningButtonicons");
    pushButton_AnotPoint->setCheckable(true);
    pushButton_AnotPoint->setToolTip("Points");


    //***implant icon button***
    pushButton_implant = new QPushButton();
    pushButton_implant->setIcon(QIcon(":/icons/3D_tka.png"));
    pushButton_implant->setIconSize(QSize(55, 55));
    pushButton_implant->setObjectName("planningButtonicons");
    pushButton_implant->setCheckable(true);
    pushButton_implant->setToolTip("Implant");


    //***Opacity button for semi transparent view and opaque view of bone***
    pushButton_Implantopacity = new QPushButton();
    pushButton_Implantopacity->setIcon(QIcon(":/icons/bone_opacity.png"));
    pushButton_Implantopacity->setIconSize(QSize(55, 55));
    pushButton_Implantopacity->setObjectName("planningButtonicons");
    pushButton_Implantopacity->setCheckable(true);
    pushButton_Implantopacity->setEnabled(true);
    pushButton_Implantopacity->setToolTip("Opacity");

    verticalSpacer_4 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
    verticalLayout->addItem(verticalSpacer_4);

    //------Right panel---------
    frame_rightpanel = new QFrame();
    frame_rightpanel->setObjectName("frameannotation");
    frame_rightpanel->setFixedWidth(480);
    m_qvbrightpanel = new QVBoxLayout(frame_rightpanel);

    QWidget *m_qwcomboboxlayout = new QWidget;
    m_qwcomboboxlayout->setFixedHeight(394);

    //custom combobox manufacturer
    QVBoxLayout *m_qvbmanufaclayout = new QVBoxLayout();
    m_qvbmanufaclayout->setMargin(0);
    QPushButton *m_qpbmanufacturbutton = new QPushButton("Manufacturer");
    m_qpbmanufacturbutton->setObjectName("manufactbtn");
    m_qvbmanufaclayout->addWidget(m_qpbmanufacturbutton, Qt::AlignTop);
    m_qpbmanufacturbutton->setCheckable(true);

    // Create the dropdown view (list)
    QListView *m_qlvmanufaclist = new QListView();
    m_qlvmanufaclist->setVisible(false);
    m_qlvmanufaclist->setObjectName("manumodelList");

    // Populate the list view with items
    QStringList items = {"Smith & Nephew", "Stryker", "Enovis","Medtronic","ConforMIS","Exactech"};
    QStringListModel *model = new QStringListModel(items);
    m_qlvmanufaclist->setModel(model);
    m_qvbmanufaclayout->addWidget(m_qlvmanufaclist);

    //custom combobox model
    QVBoxLayout *m_qvbmodellayout = new QVBoxLayout();
    QPushButton *m_qpbmodelbutton = new QPushButton("Model");
    m_qpbmodelbutton->setObjectName("modelbtn");
    m_qvbmodellayout->addWidget(m_qpbmodelbutton, Qt::AlignTop);
    m_qpbmodelbutton->setCheckable(true);

    // Create the dropdown view (list)
    QListView *m_qlvmodellist = new QListView();
    m_qlvmodellist->setVisible(false);
    m_qlvmodellist->setObjectName("manumodelList");

    // Populate the list view with items
    QStringList itemsmodel = {"Femoral component", "Plastic Spacer", "Tibial Component"};
    QStringListModel *model2 = new QStringListModel(itemsmodel);
    m_qlvmodellist->setModel(model2);
    m_qvbmodellayout->addWidget(m_qlvmodellist);

    QVBoxLayout *m_combolay = new QVBoxLayout;
    m_combolay->addLayout(m_qvbmanufaclayout);
    m_combolay->addLayout(m_qvbmodellayout);
    m_combolay->addStretch();
    m_qwcomboboxlayout->setLayout(m_combolay);

    //Adding the Manufactur and Model buttons in the right pane
    m_qvbrightpanel->addWidget(m_qwcomboboxlayout,Qt::AlignTop);

    //Add save plan button
    m_qpbSavePlan = new QPushButton("Save Plan Details");
    m_qpbSavePlan->setFixedSize(160,100);
    m_qpbSavePlan->setStyleSheet("QPushButton {"
                                                " border: 2px solid #272727;"
                                                " border-radius: 5px;"
                                                " padding: 5px;"
                                                "}");
    m_qvbrightpanel->addWidget(m_qpbSavePlan,1,Qt::AlignHCenter);


    //   m_qvbrightpanel->addLayout(m_qvbmodellayout);

    //Tibia label
    label_TibiaSize = new QLabel("Tibia");
    label_TibiaSize->setObjectName("labelPlanningName");

    //Next Button
    pushButton_Next = new QPushButton("Next");
    pushButton_Next->setObjectName("backnextButtonnext");
    pushButton_Next->setCheckable(true);
    pushButton_Next->setAutoExclusive(true);

    //Back Button
    pushButton_Back = new QPushButton("Back");
    pushButton_Back->setObjectName("backnextButtonback");
    pushButton_Back->setCheckable(true);
    pushButton_Back->setAutoExclusive(true);

    //Setting spacers
    verticalSpacer_2 = new QSpacerItem(20, 250, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

    // m_qvbrightpanel->addItem(verticalSpacer_2);
    verticalSpacer_5 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);
    verticalSpacer_6 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::MinimumExpanding);

    //*** Size adjustment buttons and labels ***

    label_PolySize = new QLabel("Poly");
    label_PolySize->setObjectName("labelPlanningName");

    label_FemurSize = new QLabel("Femur");
    label_FemurSize->setObjectName("labelPlanningName");//parvathy

    verticalSpacer = new QSpacerItem(20, 10, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);

    QFrame *m_qfbtnframe = new QFrame;
    m_qfbtnframe->setObjectName("btnFrame");
    m_qfbtnframe->setFixedHeight(80);

    QHBoxLayout *m_qhbButtonlayout = new QHBoxLayout(m_qfbtnframe);
    m_qhbButtonlayout->addWidget(pushButton_implant,2);
    m_qhbButtonlayout->addWidget(pushButton_cut,2);
    m_qhbButtonlayout->addWidget(pushButton_2D,2);
    m_qhbButtonlayout->addWidget(pushButton_axis,2);
    m_qhbButtonlayout->addWidget(pushButton_AnotPoint,2);
    m_qhbButtonlayout->addWidget(pushButton_Implantopacity,2);
    m_qvbrightpanel->addWidget(m_qfbtnframe);
    m_qvbrightpanel->addItem(verticalSpacer);

    //Pushbuttons for femur size change
    // QPushButton *m_qpbfemurin = new QPushButton;
    m_qpbfemurin = new QPushButton;
    m_qpbfemurin->setIcon(QIcon(":/icons/Plus_circle.png"));
    m_qpbfemurin->setIconSize(QSize(55, 55));
    m_qpbfemurin->setObjectName("m_qpbfemurin");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbfemurin->setStyleSheet(
                "QPushButton#m_qpbfemurin:checked {background-color:transparent;}"
                "QPushButton#m_qpbfemurin:pressed {background-color:transparent;}"
                );

    // QPushButton *m_qpbfemurde = new QPushButton;
    m_qpbfemurde = new QPushButton;
    m_qpbfemurde->setIcon(QIcon(":/icons/Minus_circle.png"));
    m_qpbfemurde->setIconSize(QSize(55, 55));
    m_qpbfemurde->setObjectName("m_qpbfemurde");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbfemurde->setStyleSheet(
                "QPushButton#m_qpbfemurde:checked {background-color:transparent;}"
                "QPushButton#m_qpbfemurde:pressed {background-color:transparent;}"
                );


    m_qlfemursizeAP = new QLabel();
    m_qlfemursizeAP->setObjectName("labelPlanningSize");
    m_qlfemursizeAP->setToolTip("AP");

    m_qlfemursizeML = new QLabel();
    m_qlfemursizeML->setObjectName("labelPlanningSize");
    m_qlfemursizeML->setToolTip("ML");

    //  QLabel *m_qlfemursize = new QLabel("5");
    //  m_qlfemursize->setObjectName("labelPlanningSize");

    QSpacerItem *m_qsHorizSpacfem = new QSpacerItem(50, 0, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);

    QHBoxLayout *m_qhbfemur = new QHBoxLayout;
    m_qhbfemur->setContentsMargins(0, 0, 30, 0);
    m_qhbfemur->addWidget(label_FemurSize);
    m_qhbfemur->addItem(m_qsHorizSpacfem);
    m_qhbfemur->addWidget(m_qpbfemurde,2,Qt::AlignRight);
    // m_qhbfemur->addWidget(m_qlfemursize,1);
    m_qhbfemur->addWidget(m_qlfemursizeAP,1);
    m_qhbfemur->addWidget(m_qlfemursizeML,1);
    m_qhbfemur->addWidget(m_qpbfemurin,0,Qt::AlignLeft);

    //Pushbuttons for Tibia size change
    m_qpbtibiain = new QPushButton;
    //  QPushButton *m_qpbtibiain = new QPushButton;
    //    m_qpbtibiain->setIcon(QIcon(":/icons/Plus_circle.png"));
    //    m_qpbtibiain->setIconSize(QSize(55, 55));
    m_qpbtibiain->setObjectName("m_qpbtibiain");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbtibiain->setStyleSheet(
                "QPushButton#m_qpbtibiain:checked {background-color:transparent;}"
                "QPushButton#m_qpbtibiain:pressed {background-color:transparent;}"
                );

    m_qpbtibiade = new QPushButton;
    //  QPushButton *m_qpbtibiade = new QPushButton;
    //    m_qpbtibiade->setIcon(QIcon(":/icons/Minus_circle.png"));
    //    m_qpbtibiade->setIconSize(QSize(55, 55));
    m_qpbtibiade->setObjectName("m_qpbtibiade");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbtibiade->setStyleSheet(
                "QPushButton#m_qpbtibiade:checked {background-color:transparent;}"
                "QPushButton#m_qpbtibiade:pressed {background-color:transparent;}"
                );

    // QLabel *m_qltibiasize = new QLabel("4");
    //  m_qltibiasize->setObjectName("labelPlanningSize");
    m_qltibiasizeAP = new QLabel();
    m_qltibiasizeAP->setObjectName("labelPlanningSize");
    m_qltibiasizeAP->setToolTip("AP");
    m_qltibiasizeML = new QLabel();
    m_qltibiasizeML->setObjectName("labelPlanningSize");
    m_qltibiasizeML->setToolTip("ML");

    QSpacerItem *m_qsHorizSpactib = new QSpacerItem(50, 0, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);

    QHBoxLayout *m_qhbtibia = new QHBoxLayout;
    m_qhbtibia->setContentsMargins(0, 0, 25, 0);
    m_qhbtibia->addWidget(label_TibiaSize);
    m_qhbtibia->addItem(m_qsHorizSpactib);
    m_qhbtibia->addWidget(m_qpbtibiade,2,Qt::AlignRight);
    // m_qhbtibia->addWidget(m_qltibiasize,1);
    m_qhbtibia->addWidget(m_qltibiasizeAP,1);
    m_qhbtibia->addWidget(m_qltibiasizeML,1);
    m_qhbtibia->addWidget(m_qpbtibiain,0,Qt::AlignLeft);

    //Pushbuttons for Poly size change
    //  QPushButton *m_qpbpolyin = new QPushButton;
    m_qpbpolyin = new QPushButton;
    m_qpbpolyin->setIcon(QIcon(":/icons/Plus_circle.png"));
    m_qpbpolyin->setIconSize(QSize(55, 55));
    m_qpbpolyin->setObjectName("m_qpbpolyin");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbpolyin->setStyleSheet(
                "QPushButton#m_qpbpolyin:checked {background-color:transparent;}"
                "QPushButton#m_qpbpolyin:pressed {background-color:transparent;}"
                );
    m_qpbpolyde = new QPushButton;
    // QPushButton *m_qpbpolyde = new QPushButton;
    m_qpbpolyde->setIcon(QIcon(":/icons/Minus_circle.png"));
    m_qpbpolyde->setIconSize(QSize(55, 55));
    m_qpbpolyde->setObjectName("m_qpbpolyde");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbpolyde->setStyleSheet(
                "QPushButton#m_qpbpolyde:checked {background-color:transparent;}"
                "QPushButton#m_qpbpolyde:pressed {background-color:transparent;}"
                );
    // QLabel *m_qlpolysize = new QLabel("8");
    //  m_qlpolysize->setObjectName("labelPlanningSize");

    m_qlpolysize = new QLabel();
    m_qlpolysize ->setText("10");
    m_qlpolysize->setObjectName("labelPlanningSize");
    QSpacerItem *m_qsHorizSpacpoly = new QSpacerItem(50, 0, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);

    QHBoxLayout *m_qhbpoly = new QHBoxLayout;
    m_qhbpoly->setContentsMargins(0, 0, 25, 0);
    m_qhbpoly->addWidget(label_PolySize);
    m_qhbpoly->addItem(m_qsHorizSpacpoly);
    m_qhbpoly->addWidget(m_qpbpolyde,2,Qt::AlignRight);
    m_qhbpoly->addWidget(m_qlpolysize,2);
    m_qhbpoly->addWidget(m_qpbpolyin,0,Qt::AlignLeft);

    //setting the buttons in the layout
    m_qvbrightpanel->addLayout(m_qhbfemur,Qt::AlignTop);
    m_qvbrightpanel->addLayout(m_qhbtibia,Qt::AlignTop);
    m_qvbrightpanel->addLayout(m_qhbpoly,Qt::AlignTop);

    //Layout for next and back buttons
    QHBoxLayout *m_qhbbackNextbtn = new QHBoxLayout;
    m_qhbbackNextbtn->addWidget(pushButton_Back);
    m_qhbbackNextbtn->addWidget(pushButton_Next);

    //Adding layout to panel
    m_qvbrightpanel->addLayout(m_qhbbackNextbtn);

    //Adding layout to mainwidget
    Main_gridLayout->addWidget(frame_rightpanel, 0, 1);
    //  this->setCentralWidget(centralwidget);
    this->setLayout(Main_gridLayout);

    //Adding views to main window
    stackedWidget->insertWidget(0,&m_ThreeDView);

    //rupika
    QObject::connect(&m_ThreeDView, &PlanningThreeDView::renderersUpdated, m_objSliceView, &SliceView::onRenderersUpdated);
    QObject::connect(&m_ThreeDView, &PlanningThreeDView::renderWindowsUpdated, m_objSliceView, &SliceView::onRendererWindowsUpdated);

    // Emit the signal when renderers are updated
    emit m_ThreeDView.renderersUpdated(m_ThreeDView.renderer_tka);
    emit m_ThreeDView.renderWindowsUpdated(m_ThreeDView.renderWindow_tka);

    connect(pushButton_2D,SIGNAL(clicked(bool)),this,SLOT(SliceViewSlot(bool)));// rupika
    connect(pushButton_cut,SIGNAL(clicked(bool)),&m_ThreeDView,SLOT(PrimarycutFemurandTibia(bool)));
    connect(pushButton_axis,SIGNAL(clicked(bool)),&m_ThreeDView,SLOT(AxisDisplaySlot(bool)));
    connect(pushButton_AnotPoint,SIGNAL(clicked(bool)),&m_ThreeDView,SLOT(UpdateAnatomicalPoint(bool)));
    connect(pushButton_implant,SIGNAL(clicked(bool)),&m_ThreeDView,SLOT(LoadImplant(bool)));
    connect(pushButton_Implantopacity,SIGNAL(clicked(bool)),this,SLOT(AdjustImplantOpacity(bool)));
    connect(pushButton_implant, SIGNAL(clicked(bool)), this, SLOT(IsSliceViewClicked(bool))); // rupika

    //For implant component size adjustment
    //    connect(m_qpbfemurin,SIGNAL(clicked()),&m_ThreeDView,SLOT(FemurComponentSizeAdjustment()));
    //    connect(m_qpbfemurde,SIGNAL(clicked()),&m_ThreeDView,SLOT(FemurComponentSizeAdjustment()));
    //    connect(m_qpbtibiain,SIGNAL(clicked()),&m_ThreeDView,SLOT(TibiaComponentSizeAdjustment()));
    //    connect(m_qpbtibiade,SIGNAL(clicked()),&m_ThreeDView,SLOT(TibiaComponentSizeAdjustment()));
    //    connect(m_qpbpolyin,SIGNAL(clicked()),&m_ThreeDView,SLOT(SpacerComponentSizeAdjustment()));
    //    connect(m_qpbpolyde,SIGNAL(clicked()),&m_ThreeDView,SLOT(SpacerComponentSizeAdjustment()));

    connect(m_planingData,&planningDatabase::defaultLabel,this,&PlanningInterface::labelDefault);
    connect(m_qpbfemurin, &QPushButton::clicked, this, &PlanningInterface::incrementFemurSize);
    connect(m_qpbfemurde, &QPushButton::clicked, this, &PlanningInterface::decrementFemurSize);
    connect(m_qpbtibiain, &QPushButton::clicked, this, &PlanningInterface::incrementTibiaSize);
    connect(m_qpbtibiade, &QPushButton::clicked, this, &PlanningInterface::decrementTibiaSize);
    connect(m_qpbpolyin, &QPushButton::clicked, this, &PlanningInterface::incrementPolySize);
    connect(m_qpbpolyde, &QPushButton::clicked, this, &PlanningInterface::decrementPolySize);

    connect(this,&PlanningInterface::signalFemTibPolsize,m_planingData,&planningDatabase::slotFemTibPol);
    connect(this,&PlanningInterface::signalTibPolsize,m_planingData,&planningDatabase::slotTibPol);

    //send signal from slider to TwoD viewer
    connect(m_ThreeDView.m_qvsliderF1, &QSlider::valueChanged, m_objSliceView, &SliceView::sliceCoronalF1);
    connect(m_ThreeDView.m_qvsliderT1, &QSlider::valueChanged, m_objSliceView, &SliceView::sliceCoronalT1);

    connect(m_ThreeDView.m_qvsliderF2, &QSlider::valueChanged, m_objSliceView, &SliceView::sliceAxialF2);
    connect(m_ThreeDView.m_qvsliderT2, &QSlider::valueChanged, m_objSliceView, &SliceView::sliceAxialT2);

    connect(m_ThreeDView.m_qvsliderF3, &QSlider::valueChanged, m_objSliceView, &SliceView::sliceSagitalF3);
    connect(m_ThreeDView.m_qvsliderT3, &QSlider::valueChanged, m_objSliceView, &SliceView::sliceSagitalT3);

    QObject::connect(&m_ThreeDView, &PlanningThreeDView::signalFemurSTLdimensions, m_objSliceView, &SliceView::slotFemurDimensions);
    QObject::connect(&m_ThreeDView, &PlanningThreeDView::signalTibiaSTLdimensions, m_objSliceView, &SliceView::slotTibiaDimensions);

    emit m_ThreeDView.signalFemurSTLdimensions(m_ThreeDView.dim);
    emit m_ThreeDView.signalTibiaSTLdimensions(m_ThreeDView.dimT);

    connect(this, &PlanningInterface::signalSliceViewClicked, m_objSliceView, &SliceView::slotSliceViewClicked);

    //For implant and bone opacities
    connect(m_qpbmanufacturbutton, &QPushButton::clicked, this, [this, m_qpbmanufacturbutton,m_qlvmanufaclist]() {
        m_qlvmanufaclist->setVisible(!m_qlvmanufaclist->isVisible());
    });

    connect(m_qpbmodelbutton, &QPushButton::clicked, this, [this, m_qpbmodelbutton,m_qlvmodellist]() {
        m_qlvmodellist->setVisible(!m_qlvmodellist->isVisible());
    });

    //divya added 7-1-2025 to  connect the kinematics completed signal and displaythe values in the UI:
    connect( &m_ThreeDView, &PlanningThreeDView::kinematicscalculated,this,&PlanningInterface::Displaykinematicsvalue);

    //Pass the implant name based on the size calculated
    connect(m_planingData,&planningDatabase::implantName, m_ThreeDView.m_ObjImplantLoad,&ImplantLoad::implantName);

    connect(m_planingData, &planningDatabase::implantstlchanged, this, &PlanningInterface::Slotforimplantstchanged); //connect statement for receiving the path of implant

   connect(m_qpbSavePlan, &QPushButton::clicked, this,&PlanningInterface::SlotPlandetailsSave);
}


//    PlanningInterface::~PlanningInterface()
//    {

//    }

void PlanningInterface::Switch3DViewSlot()
{
    stackedWidget->setCurrentIndex(0);
}


void PlanningInterface::SlotForFemurTibiaPaths(const QString &qstrFemurStl, const QString &qstrTibiaStl)
{

}

void PlanningInterface::noofannotationsSlot(int pointsannotated)
{
    qDebug()<<"noofannotationsSlot"<<pointsannotated;
    noofpointsannotated =pointsannotated;

}

//void PlanningInterface::PlanningButtonclickedSlot()
//{

//    qDebug() << QDateTime::currentDateTime().toString("hh:mm:ss.zzz") <<"noofpointsannotated"<<noofpointsannotated;
//    if(m_bpatientfirsttime || m_isimplantchanged)
//    {


//        qDebug()<<" m_bpatientfirsttime plnning"<<m_bpatientfirsttime;
//        // if (noofpointsannotated >=15)
//        {
//            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<<" noofpointsannotated" << noofpointsannotated;
//            m_bpatientfirsttime= false;
//            m_ThreeDView.IntializePlanningWindows(); //added 29-01-2025 by anagha

//            // femur
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralMechAxisP1_HipCen), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralMechAxisP1_HipCen),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_hipCentre); // hip center
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralMechAxisP2_KneeCen), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralMechAxisP2_KneeCen),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_KneeCentre); // knee center
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralTEA_P1_FLE), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralTEA_P1_FLE),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_LateralEpicondyle); // lat epicondyle
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralTEA_P2_FME), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralTEA_P2_FME),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_MedialEpicondyle); // med ep
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralPCA_P1_FLPC), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralPCA_P1_FLPC),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_LateralPosteriorCondyle); // lat post
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralPCA_P2_FMPC), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralPCA_P2_FMPC),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_MedialPosteriorCondyle); // med post
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_femoralLateralDistalCondylePoint), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_femoralLateralDistalCondylePoint),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_LateralDistalCondyle); // lat dis
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_femoralMedialDistalCondylePoint), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_femoralMedialDistalCondylePoint),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_MedialDistalCondyle); // med dis
//            // tibia
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_TPL_P1_TlatPlat), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_TPL_P1_TlatPlat),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_LateralPlateau); // lat plat
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_TPL_P2_TMedPlat), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_TPL_P2_TMedPlat),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_MedialPlateau); // med plat
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_TibialMechanicalAxis_P1_TKneCen), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_TibialMechanicalAxis_P1_TKneCen),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_KneeCentre); // knee center
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_tibiallateralmalleolus), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_tibiallateralmalleolus),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_LateralMalleolus); // lat mall
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_tibialmedialmalleolus), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_tibialmedialmalleolus),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_MedialMalleolus); // med mall
//            std::copy(std::begin(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_tibialtuberosity), std::end(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_tibialtuberosity),
//                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_Tuberosity); // tubero

//            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " LoadedImplant started";
//            // to load implant in background
//            m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->GetPointsFRomAnnotationmodule();//added on 21-10-24
//            m_ImplantsLoaded = m_ThreeDView.m_ObjImplantLoad->LoadedImplant(m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralMechAxisP1_HipCen,//hipcentre
//                                                                            m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralMechAxisP2_KneeCen,//knee centre
//                                                                            m_ThreeDView. m_ObjAxisDisplayView->m_objKinematicsClass->m_femoralLateralDistalCondylePoint,
//                                                                            m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_femoralMedialDistalCondylePoint,
//                                                                            m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_TibialMechanicalAxis_P1_TKneCen,
//                                                                            m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_tibiallateralmalleolus,
//                                                                            m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_tibialmedialmalleolus);
//            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " LoadedImplant completed";
//            m_ThreeDView. renderer_tka[0]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter);
//            m_ThreeDView. renderer_tka[1]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal);
//            m_ThreeDView. renderer_tka[2]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral);
//            m_ThreeDView. renderer_tka[3]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter);
//            m_ThreeDView. renderer_tka[4]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal);
//            m_ThreeDView. renderer_tka[5]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral);


//            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter->SetVisibility(true);
//            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal->SetVisibility(true);
//            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral->SetVisibility(true);
//            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter->SetVisibility(true);
//            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal->SetVisibility(true);
//            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral->SetVisibility(true);
//            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " LoadedImplant visualization";


//            for (int i=0; i<=5; ++i)
//            {
//                //        m_ThreeDView. renderer_tka[i]->AddActor(m_ImplantsLoaded[i]);
//                m_ThreeDView. renderWindow_tka[i]->Render();
//            }



//            m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->GetPointsFRomAnnotationmodule();//added on 21-10-24
//            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " cropStl_Femur";
//            m_ThreeDView.m_ObjImplantLoad->cropStl_Femur(m_ThreeDView.smoothFilterFemur->GetOutput(),m_ThreeDView.renderer_tka[0],
//                    m_ThreeDView.renderer_tka[1],m_ThreeDView.renderer_tka[2],
//                    m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralTEA_P1_FLE,
//                    m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_FemoralTEA_P2_FME);
//            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " cropStl_Tibia";
//            m_ThreeDView.m_ObjImplantLoad->cropStl_Tibia(m_ThreeDView.smoothFilterTibia->GetOutput(), m_ThreeDView.renderer_tka[3],
//                    m_ThreeDView.renderer_tka[4],m_ThreeDView.renderer_tka[5],
//                    m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_TibialLateralPlateauPoint,
//                    m_ThreeDView.m_ObjAxisDisplayView->m_objKinematicsClass->m_TibialMedialPlateauPoint);
//            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " findResectionDepth_Femur";
//            m_ThreeDView.m_ObjImplantLoad->m_objKinematics->findResectionDepth_Femur
//                    (m_ThreeDView.m_ObjImplantLoad->posteriorPlaneSource,m_ThreeDView. m_ObjImplantLoad->distalPlaneSource_fem,
//                     m_ThreeDView. m_ObjImplantLoad->axesActor_femur);
//            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " findResectionDepthTibia";

//            m_ThreeDView.m_ObjImplantLoad->m_objKinematics->findResectionDepthTibia(m_ThreeDView.m_ObjImplantLoad->distalPlaneSource_tib,
//                                                                                       m_ThreeDView.m_ObjImplantLoad->axesActor_tib);

//            emit m_ThreeDView.kinematicscalculated();//signal emit to indicate kinematics is calculated.



//            m_ThreeDView. cutting_done_femur = false ;//divya added on 21-1-25
//            m_ThreeDView.femur_cutActor_Anterior->SetVisibility(false);
//            m_ThreeDView. femur_cutActor_Distal->SetVisibility(false);
//            m_ThreeDView. femur_cutActor_Lateral->SetVisibility(false);

//            m_ThreeDView. cutting_done_tibia = false ;//divya added on 21-1-25
//            m_ThreeDView.  tibia_cutActor_Anterior->SetVisibility(false);
//            m_ThreeDView. tibia_cutActor_Distal->SetVisibility(false);
//            m_ThreeDView. tibia_cutActor_Lateral->SetVisibility(false);


//            for (int i=0; i<=5; ++i)
//            {
//                m_ThreeDView. m_ObjImplantLoad->m_ImplantActors[i] ->SetVisibility(false);
//                m_ThreeDView. actor_3dtka[i]->SetVisibility(true);
//                m_ThreeDView.renderer_tka[i]->Render();
//                m_ThreeDView. renderWindow_tka[i]->Render();
//            }
//        }

//    }
//    qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " implant load completed";
//}




void PlanningInterface::PlanningButtonclickedSlot()
{

    qDebug() << QDateTime::currentDateTime().toString("hh:mm:ss.zzz") <<"noofpointsannotated"<<noofpointsannotated;



    //added by anagha 21-03-2025
    m_ThreeDView.m_objPlanningData->GetPointsFromAnnotation(); //set values in qhash
    QHash<QString, QVector<double>> tempHasPts = m_ThreeDView.m_objPlanningData->SetPointsInPlanning(); //get values from qhash
    m_ThreeDView.m_ObjAxisDisplayView->getPointsFromPlanningData(tempHasPts);




    if(m_bpatientfirsttime || m_isimplantchanged)
    {
        qDebug()<<" m_bpatientfirsttime plnning"<<m_bpatientfirsttime;

        if (noofpointsannotated >=15)


        {
            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<<" noofpointsannotated" << noofpointsannotated;
            m_bpatientfirsttime= false;

            m_ThreeDView.IntializePlanningWindows(); //anagha 29-01-2025

            // femur
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_FemoralMechAxisP1_HipCen), std::end(m_ThreeDView.m_objPlanningData->m_FemoralMechAxisP1_HipCen),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_hipCentre); // hip center
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_FemoralMechAxisP2_KneeCen), std::end(m_ThreeDView.m_objPlanningData->m_FemoralMechAxisP2_KneeCen),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_KneeCentre); // knee center
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_FemoralTEA_P1_FLE), std::end(m_ThreeDView.m_objPlanningData->m_FemoralTEA_P1_FLE),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_LateralEpicondyle); // lat epicondyle
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_FemoralTEA_P2_FME), std::end(m_ThreeDView.m_objPlanningData->m_FemoralTEA_P2_FME),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_MedialEpicondyle); // med ep
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_FemoralPCA_P1_FLPC), std::end(m_ThreeDView.m_objPlanningData->m_FemoralPCA_P1_FLPC),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_LateralPosteriorCondyle); // lat post
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_FemoralPCA_P2_FMPC), std::end(m_ThreeDView.m_objPlanningData->m_FemoralPCA_P2_FMPC),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_MedialPosteriorCondyle); // med post
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_femoralLateralDistalCondylePoint), std::end(m_ThreeDView.m_objPlanningData->m_femoralLateralDistalCondylePoint),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_LateralDistalCondyle); // lat dis
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_femoralMedialDistalCondylePoint), std::end(m_ThreeDView.m_objPlanningData->m_femoralMedialDistalCondylePoint),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->f_MedialDistalCondyle); // med dis
            // tibia
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_TPL_P1_TlatPlat), std::end(m_ThreeDView.m_objPlanningData->m_TPL_P1_TlatPlat),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_LateralPlateau); // lat plat
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_TPL_P2_TMedPlat), std::end(m_ThreeDView.m_objPlanningData->m_TPL_P2_TMedPlat),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_MedialPlateau); // med plat
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_TibialMechanicalAxis_P1_TKneCen), std::end(m_ThreeDView.m_objPlanningData->m_TibialMechanicalAxis_P1_TKneCen),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_KneeCentre); // knee center
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_tibiallateralmalleolus), std::end(m_ThreeDView.m_objPlanningData->m_tibiallateralmalleolus),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_LateralMalleolus); // lat mall
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_tibialmedialmalleolus), std::end(m_ThreeDView.m_objPlanningData->m_tibialmedialmalleolus),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_MedialMalleolus); // med mall
            std::copy(std::begin(m_ThreeDView.m_objPlanningData->m_tibialtuberosity), std::end(m_ThreeDView.m_objPlanningData->m_tibialtuberosity),
                      m_ThreeDView.m_ObjImplantLoad->m_objKinematics->t_Tuberosity); // tubero

            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " LoadedImplant started";
            // to load implant in background
            //m_ThreeDView.m_objPlanningData->GetPointsFRomAnnotationmodule();//added on 21-10-24 //commented
            m_ImplantsLoaded = m_ThreeDView.m_ObjImplantLoad->LoadedImplant(m_ThreeDView.m_objPlanningData->m_FemoralMechAxisP1_HipCen,//hipcentre
                                                                            m_ThreeDView.m_objPlanningData->m_FemoralMechAxisP2_KneeCen,//knee centre
                                                                            m_ThreeDView. m_objPlanningData->m_femoralLateralDistalCondylePoint,
                                                                            m_ThreeDView.m_objPlanningData->m_femoralMedialDistalCondylePoint,
                                                                            m_ThreeDView.m_objPlanningData->m_TibialMechanicalAxis_P1_TKneCen,
                                                                            m_ThreeDView.m_objPlanningData->m_tibiallateralmalleolus,
                                                                            m_ThreeDView.m_objPlanningData->m_tibialmedialmalleolus);
            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " LoadedImplant completed";
            m_ThreeDView. renderer_tka[0]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter);
            m_ThreeDView. renderer_tka[1]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal);
            m_ThreeDView. renderer_tka[2]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral);
            m_ThreeDView. renderer_tka[3]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter);
            m_ThreeDView. renderer_tka[4]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal);
            m_ThreeDView. renderer_tka[5]->AddActor(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral);


            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter->SetVisibility(false);
             m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal->SetVisibility(false);
             m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral->SetVisibility(false);
             m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter->SetVisibility(false);
             m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal->SetVisibility(false);
             m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral->SetVisibility(false);
            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " LoadedImplant visualization";


            //---------------------Add planes in all 6 views instead of implant----------------------------
            m_ThreeDView. renderer_tka[0]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_distalpl);
            m_ThreeDView. renderer_tka[0]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_anteriorpl);
            m_ThreeDView. renderer_tka[0]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_posteripl);
            m_ThreeDView. renderer_tka[0]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_Chamf1);
            m_ThreeDView. renderer_tka[0]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_Chamf2);

            m_ThreeDView. renderer_tka[1]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_anteriorpl);
            m_ThreeDView. renderer_tka[1]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_posteripl);
            m_ThreeDView. renderer_tka[1]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_distalpl);
            m_ThreeDView. renderer_tka[1]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_Chamf1);
            m_ThreeDView. renderer_tka[1]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_Chamf2);


            m_ThreeDView. renderer_tka[2]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_anteriorpl);
            m_ThreeDView. renderer_tka[2]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_posteripl);
            m_ThreeDView. renderer_tka[2]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_distalpl);
            m_ThreeDView. renderer_tka[2]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_Chamf1);
            m_ThreeDView. renderer_tka[2]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_Chamf2);

            m_ThreeDView. renderer_tka[3]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_Actortib_ante_distalpl);
            m_ThreeDView. renderer_tka[4]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_Actortib_dist_distalpl);
            m_ThreeDView. renderer_tka[5]->AddActor(m_ThreeDView.m_ObjImplantLoad->m_Actortib_later_distalpl);



            for (int i=0; i<=5; ++i)
            {
                //        m_ThreeDView. renderer_tka[i]->AddActor(m_ImplantsLoaded[i]);
                m_ThreeDView. renderWindow_tka[i]->Render();
            }



            //m_ThreeDView.m_objPlanningData->GetPointsFRomAnnotationmodule();//added on 21-10-24 //commented
            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " cropStl_Femur";
            m_ThreeDView.m_ObjImplantLoad->cropStl_Femur(m_ThreeDView.smoothFilterFemur->GetOutput(),m_ThreeDView.renderer_tka[0],
                    m_ThreeDView.renderer_tka[1],m_ThreeDView.renderer_tka[2],
                    m_ThreeDView.m_objPlanningData->m_FemoralTEA_P1_FLE,
                    m_ThreeDView.m_objPlanningData->m_FemoralTEA_P2_FME);

            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " cropStl_Tibia";
            m_ThreeDView.m_ObjImplantLoad->cropStl_Tibia(m_ThreeDView.smoothFilterTibia->GetOutput(), m_ThreeDView.renderer_tka[3],
                    m_ThreeDView.renderer_tka[4],m_ThreeDView.renderer_tka[5],
                    m_ThreeDView.m_objPlanningData->m_TibialLateralPlateauPoint,
                    m_ThreeDView.m_objPlanningData->m_TibialMedialPlateauPoint);

            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " findResectionDepth_Femur";
            m_ThreeDView.m_ObjImplantLoad->m_objKinematics->findResectionDepth_Femur
                    (m_ThreeDView.m_ObjImplantLoad->posteriorPlaneSource,m_ThreeDView. m_ObjImplantLoad->distalPlaneSource_fem,
                     m_ThreeDView. m_ObjImplantLoad->axesActor_femur);

            qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " findResectionDepthTibia";
            m_ThreeDView.m_ObjImplantLoad->m_objKinematics->findResectionDepthTibia(m_ThreeDView.m_ObjImplantLoad->distalPlaneSource_tib,
                                                                                       m_ThreeDView.m_ObjImplantLoad->axesActor_tib);





            emit m_ThreeDView.kinematicscalculated();//signal emit to indicate kinematics is calculated.

            m_ThreeDView. cutting_done_femur = false ;//divya added on 21-1-25
            m_ThreeDView.femur_cutActor_Anterior->SetVisibility(false);
            m_ThreeDView. femur_cutActor_Distal->SetVisibility(false);
            m_ThreeDView. femur_cutActor_Lateral->SetVisibility(false);

            m_ThreeDView. cutting_done_tibia = false ;//divya added on 21-1-25
            m_ThreeDView.  tibia_cutActor_Anterior->SetVisibility(false);
            m_ThreeDView. tibia_cutActor_Distal->SetVisibility(false);
            m_ThreeDView. tibia_cutActor_Lateral->SetVisibility(false);


            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_distalpl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_anteriorpl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_posteripl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_Chamf1->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_ante_Chamf2->SetVisibility(false);

            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_anteriorpl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_posteripl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_distalpl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_Chamf1->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_dist_Chamf2->SetVisibility(false);


            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_anteriorpl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_posteripl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_distalpl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_Chamf1->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_ActorFEM_later_Chamf2->SetVisibility(false);

            m_ThreeDView.m_ObjImplantLoad->m_Actortib_ante_distalpl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_Actortib_dist_distalpl->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->m_Actortib_later_distalpl->SetVisibility(false);


            for (int i=0; i<=5; ++i)
            {
                m_ThreeDView. m_ObjImplantLoad->m_ImplantActors[i] ->SetVisibility(false);
                m_ThreeDView. actor_3dtka[i]->SetVisibility(true);
                m_ThreeDView.renderer_tka[i]->Render();
                m_ThreeDView. renderWindow_tka[i]->Render();
            }
        }

    }
    qDebug()<< QDateTime::currentDateTime().toString("hh:mm:ss.zzz")<< " implant load completed";
}









void PlanningInterface::SliceViewSlot(bool clicked)
{
    qDebug()<<" slice view slot ... "<<clicked;
    if (clicked){
        // show slice view
        m_ThreeDView.Issliceview = true;  //To check whether it is slice view or not
        if ( pushButton_implant->isChecked())  //commented for testing
        {
            qDebug() << "Both buttons are clicked (checked)";
            m_objSliceView->boolLoadImplant = true;
            m_objSliceView->m_implantPolydataFC = m_ThreeDView.m_ObjImplantLoad->mapper_fem_Anter->GetInput();
            m_objSliceView->m_implantPolydataTC = m_ThreeDView.m_ObjImplantLoad->mapper_tib_Anter->GetInput();
            m_objSliceView->m_implantPolydataFA = m_ThreeDView.m_ObjImplantLoad->mapper_fem_Distal->GetInput();
            m_objSliceView->m_implantPolydataTA = m_ThreeDView.m_ObjImplantLoad->mapper_tib_Distal->GetInput();
            m_objSliceView->m_implantPolydataFS = m_ThreeDView.m_ObjImplantLoad->mapper_fem_Lateral->GetInput();
            m_objSliceView->m_implantPolydataTS = m_ThreeDView.m_ObjImplantLoad->mapper_tib_Lateral->GetInput();

            //divya updated on 21-1-25
            //for (int i=0; i<=5; ++i)
            //{
            // m_ThreeDView.m_ObjImplantLoad->m_ImplantActors[i]->SetVisibility(false);
            //}

            //-----divya updated on 21-1-25------

            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter ->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral->SetVisibility(false);
            m_ThreeDView.tibia_cutActor_Anterior->SetVisibility(false);
            m_ThreeDView.tibia_cutActor_Distal->SetVisibility(false);
            m_ThreeDView.tibia_cutActor_Lateral->SetVisibility(false);
            m_ThreeDView.femur_cutActor_Anterior->SetVisibility(false);
            m_ThreeDView.femur_cutActor_Distal->SetVisibility(false);
            m_ThreeDView.femur_cutActor_Lateral->SetVisibility(false);

        }
        else if(!pushButton_implant->isChecked()) { // remove implant outline
            m_objSliceView->boolLoadImplant = false;
        }

        for (int i=0; i<=5; ++i)
        {
            m_ThreeDView.actor_3dtka[i]->SetVisibility(false);
            m_ThreeDView.renderer_tka[i]->Render();
        }


        //---set the range for the slider in Femur and tibia viewer 1
        m_ThreeDView.m_qvsliderF1->setRange(0,m_objSliceView->numberOfSlicesCoronal);
        m_ThreeDView.m_qvsliderF1->setValue(m_objSliceView->numberOfSlicesCoronal);
        m_ThreeDView.m_qvsliderF1->setEnabled(true);
        m_ThreeDView.m_qvsliderF1->setHidden(false);


        m_ThreeDView.m_qvsliderT1->setRange(0,m_objSliceView->numberOfSlicesCoronal);
        m_ThreeDView.m_qvsliderT1->setValue(m_objSliceView->numberOfSlicesCoronal);
        m_ThreeDView.m_qvsliderT1->setEnabled(true);
        m_ThreeDView.m_qvsliderT1->setHidden(false);


        //---set the range for the slider in Femur and tibia viewer 2
        double largerNumSliceAxial = std::max(m_objSliceView->m_femurSlices, m_objSliceView->m_tibiaSlices);
        //int m_largerNumSliceAxial = static_cast<int>(std::round(largerNumSliceAxial));
        //--------------------------------------
        int femurdummy = 456;
        int tibiadummy = 385;
        //---------------------------------------------


        m_ThreeDView.m_qvsliderF2->setRange(0,femurdummy);
        m_ThreeDView.m_qvsliderF2->setValue(femurdummy);
        m_ThreeDView.m_qvsliderF2->setEnabled(true);
        m_ThreeDView.m_qvsliderF2->setHidden(false);


        m_ThreeDView.m_qvsliderT2->setRange(0,tibiadummy);
        m_ThreeDView.m_qvsliderT2->setValue(tibiadummy);
        m_ThreeDView.m_qvsliderT2->setEnabled(true);
        m_ThreeDView.m_qvsliderT2->setHidden(false);


        //---set the range for the slider in Femur and tibia viewer 3
        m_ThreeDView.m_qvsliderF3->setRange(0,m_objSliceView->numberOfSlicesSagital);
        m_ThreeDView.m_qvsliderF3->setValue(m_objSliceView->numberOfSlicesSagital);
        m_ThreeDView.m_qvsliderF3->setEnabled(true);
        m_ThreeDView.m_qvsliderF3->setHidden(false);


        m_ThreeDView.m_qvsliderT3->setRange(0,m_objSliceView->numberOfSlicesSagital);
        m_ThreeDView.m_qvsliderT3->setValue(m_objSliceView->numberOfSlicesSagital);
        m_ThreeDView.m_qvsliderT3->setEnabled(true);
        m_ThreeDView.m_qvsliderT3->setHidden(false);


        m_objSliceView->m_femurPolydata = m_ThreeDView.smoothFilterFemur->GetOutput();
        m_objSliceView->m_tibiaPolydata = m_ThreeDView.smoothFilterTibia->GetOutput();

        emit signalSliceViewClicked();

        m_ThreeDView.renderer_tka[0]->AddVolume(m_objSliceView->m_volFemurCor);
        m_ThreeDView.renderer_tka[1]->AddVolume(m_objSliceView->m_volFemurAx);
        m_ThreeDView.renderer_tka[2]->AddVolume(m_objSliceView->m_volFemurSag);
        m_ThreeDView.renderer_tka[3]->AddVolume(m_objSliceView->m_volTibiaCor);
        m_ThreeDView.renderer_tka[4]->AddVolume(m_objSliceView->m_volTibiaAx);
        m_ThreeDView.renderer_tka[5]->AddVolume(m_objSliceView->m_volTibiaSag);

        m_objSliceView->RemoveActors(false);

    }
    else {
        // hide slice view
        m_ThreeDView.Issliceview = false;//To check whether it is slice view or not

        qDebug()<<" hide slice view ";
        m_ThreeDView.renderer_tka[0]->RemoveVolume(m_objSliceView->m_volFemurCor);
        m_ThreeDView.renderer_tka[1]->RemoveVolume(m_objSliceView->m_volFemurAx);
        m_ThreeDView.renderer_tka[2]->RemoveVolume(m_objSliceView->m_volFemurSag);
        m_ThreeDView.renderer_tka[3]->RemoveVolume(m_objSliceView->m_volTibiaCor);
        m_ThreeDView.renderer_tka[4]->RemoveVolume(m_objSliceView->m_volTibiaAx);
        m_ThreeDView.renderer_tka[5]->RemoveVolume(m_objSliceView->m_volTibiaSag);

        m_objSliceView->RemoveActors(true);

        m_ThreeDView.m_qvsliderF1->setEnabled(false);
        m_ThreeDView.m_qvsliderT1->setEnabled(false);
        m_ThreeDView.m_qvsliderF2->setEnabled(false);
        m_ThreeDView.m_qvsliderT2->setEnabled(false);
        m_ThreeDView.m_qvsliderF3->setEnabled(false);
        m_ThreeDView.m_qvsliderT3->setEnabled(false);

        m_ThreeDView.m_qvsliderF1->setHidden(true);
        m_ThreeDView.m_qvsliderT1->setHidden(true);
        m_ThreeDView.m_qvsliderF2->setHidden(true);
        m_ThreeDView.m_qvsliderT2->setHidden(true);
        m_ThreeDView.m_qvsliderF3->setHidden(true);
        m_ThreeDView.m_qvsliderT3->setHidden(true);




        m_objSliceView->RemoveActors(true);

        //-------divya updated on 21-1-25-----------
        //divya added condition if cutting is done then cut actor needs to displayed
        //  if( m_ThreeDView.cutting_done_tibia == false &&  m_ThreeDView.cutting_done_femur == false)
        {
            qDebug()<<"cutting_done_tibia false-----  else condtion ";

            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter ->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal->SetVisibility(false);
            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral->SetVisibility(false);
            m_ThreeDView.tibia_cutActor_Anterior->SetVisibility(false);
            m_ThreeDView.tibia_cutActor_Distal->SetVisibility(false);
            m_ThreeDView.tibia_cutActor_Lateral->SetVisibility(false);
            m_ThreeDView.femur_cutActor_Anterior->SetVisibility(false);
            m_ThreeDView.femur_cutActor_Distal->SetVisibility(false);
            m_ThreeDView.femur_cutActor_Lateral->SetVisibility(false);

            for (int i=0; i<=5; ++i)
            {
                m_ThreeDView.actor_3dtka[i]->SetVisibility(true);
                m_ThreeDView.renderer_tka[i]->Render();
            }
        }
        //        else
        //        {
        //            qDebug()<<" else condtion ";
        //            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter ->SetVisibility(false);
        //            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal->SetVisibility(false);
        //            m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral->SetVisibility(false);
        //            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter->SetVisibility(false);
        //            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal->SetVisibility(false);
        //            m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral->SetVisibility(false);
        //            m_ThreeDView.tibia_cutActor_Anterior->SetVisibility(true);
        //            m_ThreeDView.tibia_cutActor_Distal->SetVisibility(true);
        //            m_ThreeDView.tibia_cutActor_Lateral->SetVisibility(true);
        //            m_ThreeDView.femur_cutActor_Anterior->SetVisibility(true);
        //            m_ThreeDView.femur_cutActor_Distal->SetVisibility(true);
        //            m_ThreeDView.femur_cutActor_Lateral->SetVisibility(true);

        //            for (int i=0; i<=5; ++i)
        //            {
        //                m_ThreeDView.actor_3dtka[i]->SetVisibility(false);
        //                m_ThreeDView.renderer_tka[i]->Render();
        //            }
        //        }

        if (pushButton_implant->isChecked()) {
            qDebug()<<"implantbtnenabled = true";
            implantbtnenabled = true;
        } else {
            qDebug()<<"implantbtnenabled = false";
            implantbtnenabled = false;
        }
        if (pushButton_cut->isChecked()) {
            qDebug()<<"cutbtnenabled = true";
            cutbtnenabled = true;
        }else {
            qDebug()<<"cutbtnenabled = false";
            cutbtnenabled = false;
        }

        //  m_ThreeDView.switchingcutcondition(cutbtnenabled);

        m_ThreeDView.PrimarycutFemurandTibia(cutbtnenabled);
        m_ThreeDView.LoadImplant(implantbtnenabled);
        IsSliceViewClicked(implantbtnenabled);

    }
    if (!pushButton_implant->isChecked())
    {
        m_objSliceView->m_corSlicedImplantF->SetVisibility(false);
        m_objSliceView->m_corSlicedImplantT->SetVisibility(false);
        m_objSliceView->m_sagSlicedImplantF->SetVisibility(false);
        m_objSliceView->m_sagSlicedImplantT->SetVisibility(false);
        m_objSliceView->m_axSlicedImplantF->SetVisibility(false);
        m_objSliceView->m_axSlicedImplantT->SetVisibility(false);

    }

    for (int i=0; i<=5; ++i)
    {
        m_ThreeDView.renderer_tka[i]->Render();
        m_ThreeDView.renderWindow_tka[i]->Render();
    }


    m_ThreeDView.TopRightLateralFemur3DWidget->update();
    m_ThreeDView.TopMiddleDistalFemur3DWidget->update();
    m_ThreeDView.TopLeftAnteriorFemur3DWidget->update();
    m_ThreeDView.BottomRightLateralTibia3DWidget->update();
    m_ThreeDView.BottomMiddleDistalTibia3DWidget->update();
    m_ThreeDView.BottomLeftAnteriorTibia3DWidget->update();

}


//divya added on 7-1-2025
void PlanningInterface::Displaykinematicsvalue()
{
    qDebug()<<" display kinematics values ------------------------------------------ **";

    //resection depths
    //if (m_ThreeDView.m_ObjImplantLoad->m_objKinematics->femurMedialDepth ==true) {
    //    m_ThreeDView.label_ValueF1->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_medialDistalResectionDepth);
    //}else if(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->femurMedialDepth ==false)
    //{
    //     m_ThreeDView.label_ValueF1->setText("0.0");
    //}
    //if (m_ThreeDView.m_ObjImplantLoad->m_objKinematics->femurLateralDepth ==true) {
    //    m_ThreeDView.label_ValueF4->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_lateralDistalResectionDepth);
    //}else if(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->femurMedialDepth ==false)
    //{
    //     m_ThreeDView.label_ValueF4->setText("0.0");
    //}

    m_ThreeDView.label_ValueF1->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_medialDistalResectionDepth);
    m_ThreeDView.label_ValueF4->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_lateralDistalResectionDepth);
    m_ThreeDView.label_ValueF11->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_medialPosteriorResectionDepth);
    m_ThreeDView.label_Value21->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_lateralPosteriorResectionDepth);

    //femur rotation
    m_ThreeDView.label_Fem_VarValgValue->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_valgusVarusAngle+ "°");
    m_ThreeDView.label_FDIntExtValue->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_internalExternalRotationAngle+ "°");
    m_ThreeDView.label_FL_FlexExtenValue->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_flexionExtensionAngle+ "°");
    double pcaval = (m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Femur_internalExternalRotationAngle).toDouble() + 3.0;
    m_ThreeDView.label_FDIntExtPCAValue->setText(QString::number(pcaval)+"°");


    //*****Tibia*****
    //resection depths
    m_ThreeDView.label_ValueF3->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Tibia_medialProximalResectionDepth);
    m_ThreeDView.label_ValueF6->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Tibia_lateralProximalResectionDepth);
    m_ThreeDView.label_Value13->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Tibia_medialProximalResectionDepth);
    m_ThreeDView.label_Value23->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Tibia_lateralProximalResectionDepth);


    //Rotation values
    m_ThreeDView.label_Tib_VarValgusValue->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Tibia_valgusVarusAngle+ "°");
    m_ThreeDView.label_Tib_InterExterValue->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Tibia_internalExternalRotationAngle+ "°");
    m_ThreeDView.label_TibPSlopeValue->setText(m_ThreeDView.m_ObjImplantLoad->m_objKinematics->Tibia_Posteriorslope+ "°");
}


void PlanningInterface::IsSliceViewClicked(bool clicked)
{

    if ( pushButton_2D->isChecked()) {
        qDebug() << "Both buttons are clicked (checked)";

        m_objSliceView->boolLoadImplant = true;
        m_objSliceView->m_implantPolydataFC = m_ThreeDView.m_ObjImplantLoad->mapper_fem_Anter->GetInput();
        m_objSliceView->m_implantPolydataTC = m_ThreeDView.m_ObjImplantLoad->mapper_tib_Anter->GetInput();
        m_objSliceView->m_implantPolydataFA = m_ThreeDView.m_ObjImplantLoad->mapper_fem_Distal->GetInput();
        m_objSliceView->m_implantPolydataTA = m_ThreeDView.m_ObjImplantLoad->mapper_tib_Distal->GetInput();
        m_objSliceView->m_implantPolydataFS = m_ThreeDView.m_ObjImplantLoad->mapper_fem_Lateral->GetInput();
        m_objSliceView->m_implantPolydataTS = m_ThreeDView.m_ObjImplantLoad->mapper_tib_Lateral->GetInput();

        for (int i=0; i<=5; ++i)
        {
            m_ImplantsLoaded[i]->SetVisibility(false);
        }
    }
    else if(!pushButton_implant->isChecked()) {
        m_objSliceView->boolLoadImplant = false;
    }

    //if(!clicked){
    if(!clicked && pushButton_2D->isChecked()){

        qDebug()<<" hide implant button " <<clicked;

        m_objSliceView->m_corSlicedImplantF->SetVisibility(false);
        m_objSliceView->m_corSlicedImplantT->SetVisibility(false);
        m_objSliceView->m_sagSlicedImplantF->SetVisibility(false);
        m_objSliceView->m_sagSlicedImplantT->SetVisibility(false);
        m_objSliceView->m_axSlicedImplantF->SetVisibility(false);
        m_objSliceView->m_axSlicedImplantT->SetVisibility(false);
    }
    //else {
    else if (clicked && pushButton_2D->isChecked()) {
        qDebug()<<" hide implant button " <<clicked;

        m_objSliceView->m_corSlicedImplantF->SetVisibility(true);
        m_objSliceView->m_corSlicedImplantT->SetVisibility(true);
        m_objSliceView->m_sagSlicedImplantF->SetVisibility(true);
        m_objSliceView->m_sagSlicedImplantT->SetVisibility(true);
        m_objSliceView->m_axSlicedImplantF->SetVisibility(true);
        m_objSliceView->m_axSlicedImplantT->SetVisibility(true);
    }

    m_ThreeDView.renderWindow_tka[0]->Render();
    m_ThreeDView.renderWindow_tka[1]->Render();
    m_ThreeDView.renderWindow_tka[2]->Render();
    m_ThreeDView.renderWindow_tka[3]->Render();
    m_ThreeDView.renderWindow_tka[4]->Render();
    m_ThreeDView.renderWindow_tka[5]->Render();

}

void PlanningInterface::AdjustImplantOpacity(bool value)
{
    qDebug()<<" adjusting opacity ";

//    double opacity = 0.7;

//    vtkTexture *tex = m_ThreeDView.m_ObjImplantLoad->actor_fem_Anter->GetTexture();
//    if(value == true) // make translucent
//    {
//        // coronal
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_fem_Anter)
//            {
//                actor->GetProperty()->SetOpacity(opacity);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // axial
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_fem_Distal)
//            {
//                actor->GetProperty()->SetOpacity(opacity);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // sagital
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_fem_Lateral)
//            {
//                actor->GetProperty()->SetOpacity(opacity);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // tibia
//        // coronal
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_tib_Anter)
//            {
//                actor->GetProperty()->SetOpacity(opacity);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // axial
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_tib_Distal)
//            {
//                actor->GetProperty()->SetOpacity(opacity);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // sagital
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_tib_Lateral)
//            {
//                actor->GetProperty()->SetOpacity(opacity);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//    }
//    else // make opaque
//    {
//        // coronal
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Anter->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_fem_Anter)
//            {
//                actor->GetProperty()->SetOpacity(1);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // axial
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Distal->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_fem_Distal)
//            {
//                actor->GetProperty()->SetOpacity(1);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // sagital
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_fem_Lateral->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_fem_Lateral)
//            {
//                actor->GetProperty()->SetOpacity(1);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // tibia
//        // coronal
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Anter->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_tib_Anter)
//            {
//                actor->GetProperty()->SetOpacity(1);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // axial
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Distal->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_tib_Distal)
//            {
//                actor->GetProperty()->SetOpacity(1);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//        // sagital
//        for (unsigned int i = 0; i < m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral->GetParts()->GetNumberOfItems(); i++)
//        {
//            vtkActor* actor = vtkActor::SafeDownCast(m_ThreeDView.m_ObjImplantLoad->actorAssem_tib_Lateral->GetParts()->GetItemAsObject(i));
//            if (actor && actor == m_ThreeDView.m_ObjImplantLoad->actor_tib_Lateral)
//            {
//                actor->GetProperty()->SetOpacity(1);
//                actor->ForceOpaqueOn();
//                actor->SetTexture(tex);
//            }
//        }
//    }

//    for (int i=0; i<=5; ++i)
//    {
//        m_ThreeDView.renderWindow_tka[i]->Render();
//    }
}


void PlanningInterface::Switch2DViewSlot()
{
    stackedWidget->setCurrentIndex(1);
}


void PlanningInterface::labelDefault(double ap, double ml, QString fsize,double ap2, double ml2, QString tsize )
{
    double femurAP = 0.0;
    double femurML = 0.0;
    double tibiaAP = 0.0;
    double tibiaML = 0.0;



    //               for (const auto& key : m_planingData->femurImplantData1.keys()) {
    //                   QVariantList rowData = m_planingData->femurImplantData1.value(key).toList();
    //                   if (rowData.size() >= 4 && rowData[1].toString() == defaultFemurSize) {
    //                       femurAP = rowData[2].toDouble();
    //                       femurML = rowData[3].toDouble();
    //                       break;
    //                   }
    //               }
    //               m_qlfemursizeAP ->setText(QString::number(femurAP));
    //               m_qlfemursizeML ->setText(QString::number(femurML));
    //               qDebug() << "Femur_AP QLabel Value:" << m_qlfemursizeAP->text();
    //                   qDebug() << "Femur_ML QLabel Value:" << m_qlfemursizeML->text();


    //                   for (const auto& key : m_planingData->tibiaImplantData1.keys()) {
    //                       QVariantList rowData = m_planingData->tibiaImplantData1.value(key).toList();
    //                       if (rowData.size() >= 4 && rowData[1].toString() == defaulttibiaSize) {
    //                           tibiaAP = rowData[2].toDouble();
    //                           tibiaML = rowData[3].toDouble();
    //                           break;
    //                       }
    //                   }
    //                   m_qltibiasizeAP ->setText(QString::number(tibiaAP));
    //                   m_qltibiasizeML ->setText(QString::number(tibiaML));
    //                   qDebug() << "Femur_AP QLabel Value:" << m_qltibiasizeAP->text();
    //                   qDebug() << "Femur_ML QLabel Value:" << m_qltibiasizeML->text();




    //                   QList<int> requiredRows = {1, 5 ,9, 13, 17, 21};

    //                   int index = 1;
    //                   for (int i : requiredRows) {
    //                           QString key = QString::number(i);
    //                           if (m_planingData->tibiaImplantData1.contains(key)) {
    //                               QVariantList valueList;
    //                               QList<QVariant> value = m_planingData->tibiaImplantData1.value(key).toList();
    //                               for (const QVariant &v : value) {
    //                                   valueList.append(v);
    //                               }
    //                               uniqueTibiaData.insert(QString::number(index), valueList);
    //                               index++;
    //                           }
    //                   }
    //                   for (auto it =uniqueTibiaData.begin(); it != uniqueTibiaData.end(); ++it) {
    //                               qDebug() << "tibiakey:" << it.key() << "Data:" << it.value();

    //                           }

    //                   QList<int> requiredRows2 = {1,2,3,4};

    //                   for (int i : requiredRows2) {
    //                           QString key = QString::number(i);
    //                           if (m_planingData->tibiaImplantData1.contains(key)) {
    //                               QVariantList valueList;
    //                               QList<QVariant> value = m_planingData->tibiaImplantData1.value(key).toList();
    //                               for (const QVariant &v : value) {
    //                                   valueList.append(v);
    //                               }
    //                               polySize.insert(key, valueList);
    //                           }
    //                   }


    m_qlfemursizeAP ->setText(QString::number(ap));
    m_qlfemursizeML ->setText(QString::number(ml));
    double fsize1=0.0;
    for (const auto& key : m_planingData->femurImplantData1.keys()) {
        QVariantList rowData = m_planingData->femurImplantData1.value(key).toList();
        if (rowData.size() >= 4 && rowData[1].toString() == fsize) {
            fsize1=rowData[0].toDouble();
            break;
        }
    }
    qDebug()<<"fsize1"<<fsize1;
    currentFemurSize = QString::number(fsize1);
    qDebug() << "Femur_AP QLabel Value:" << m_qlfemursizeAP->text();
    qDebug() << "Femur_ML QLabel Value:" << m_qlfemursizeML->text();
    QStringList keys =  m_planingData->femurImplantData1.keys();
    keys.sort();
    int indx = keys.indexOf(currentFemurSize);
    if (indx < keys.size() ) {
        m_qpbfemurde->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
        m_qpbfemurde->setIconSize(QSize(55, 55));
    }
    if (indx == keys.size() - 1) {
        m_qpbfemurin->setIcon(QIcon(":/icons/Plus circle-1.png"));
        m_qpbfemurin->setIconSize(QSize(55, 55));
    }


    if (indx <= 1) {
        m_qpbfemurde->setIcon(QIcon(":/icons/Minus_circle.png"));
        m_qpbfemurde->setIconSize(QSize(55, 55));

    }



    QList<int> requiredRows = {1, 5 ,9, 13, 17, 21};

    int index = 1;
    for (int i : requiredRows) {
        QString key = QString::number(i);
        if (m_planingData->tibiaImplantData1.contains(key)) {
            QVariantList valueList;
            QList<QVariant> value = m_planingData->tibiaImplantData1.value(key).toList();
            for (const QVariant &v : value) {
                valueList.append(v);
            }
            uniqueTibiaData.insert(QString::number(index), valueList);
            index++;
        }
    }
    for (auto it =uniqueTibiaData.begin(); it != uniqueTibiaData.end(); ++it) {
        qDebug() << "tibiakey:" << it.key() << "Data:" << it.value();

    }

    QList<int> requiredRows2 = {1,2,3,4};

    for (int i : requiredRows2) {
        QString key = QString::number(i);
        if (m_planingData->tibiaImplantData1.contains(key)) {
            QVariantList valueList;
            QList<QVariant> value = m_planingData->tibiaImplantData1.value(key).toList();
            for (const QVariant &v : value) {
                valueList.append(v);
            }
            polySize.insert(key, valueList);
        }
    }


    qDebug()<<"tsize"<<tsize;


    m_qltibiasizeAP ->setText(QString::number(ap2));
    m_qltibiasizeML ->setText(QString::number(ml2));
    qDebug() << "Femur_AP QLabel Value:" << m_qltibiasizeAP->text();
    qDebug() << "Femur_ML QLabel Value:" << m_qltibiasizeML->text();

    currentTibiaSize = tsize;


    QStringList tibiaKeys = uniqueTibiaData.keys();
    std::sort(tibiaKeys.begin(), tibiaKeys.end(), [](const QString &a, const QString &b) {
        return a.toInt() < b.toInt();
    });

    int tibiaIndex = tibiaKeys.indexOf(currentTibiaSize);


    if (tibiaIndex == 0) {

        m_qpbtibiade->setIcon(QIcon(":/icons/Minus_circle.png"));
        m_qpbtibiade->setIconSize(QSize(55, 55));
        m_qpbtibiain->setIcon(QIcon(":/icons/Plus_circle.png"));
        m_qpbtibiain->setIconSize(QSize(55, 55));
    } else if (tibiaIndex > 0 && tibiaIndex < tibiaKeys.size() - 1) {

        m_qpbtibiade->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
        m_qpbtibiade->setIconSize(QSize(55, 55));
        m_qpbtibiain->setIcon(QIcon(":/icons/Plus_circle.png"));
        m_qpbtibiain->setIconSize(QSize(55, 55));
    } else if (tibiaIndex == tibiaKeys.size() - 1) {

        m_qpbtibiade->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
        m_qpbtibiade->setIconSize(QSize(55, 55));
        m_qpbtibiain->setIcon(QIcon(":/icons/Plus circle-1.png"));
        m_qpbtibiain->setIconSize(QSize(55, 55));
    }


}

void PlanningInterface::setupFemurTibiaLogic(QPushButton *m_qpbfemurin, QPushButton *m_qpbfemurde, QLabel *m_qlfemursizeAP, QLabel *m_qlfemursizeML, QLabel *m_qltibiasizeAP, QLabel *m_qltibiasizeML, QString &currentFemurSize, QString &currentTibiaSize, const QVariantMap &femurImplantData1, const QVariantMap &tibiaImplantData1, const QVariantMap &implantMatchingData1)
{
    qDebug()<<"$$$$$";

}
void PlanningInterface::incrementFemurSize() {
    // Get the list of keys and find the next size
    QStringList keys =  m_planingData->femurImplantData1.keys();
    keys.sort();
    int index = keys.indexOf(currentFemurSize);
    qDebug()<<"currentFemurSize"<<currentFemurSize;
    if (index < keys.size() - 1) {
        currentFemurSize  = keys[index + 1];
        qDebug()<<"currentFemurSize"<<currentFemurSize;
        updateFemurSizeLabels();
        updateTibiaSizesBasedOnFemur();
        m_qpbfemurde->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
        m_qpbfemurde->setIconSize(QSize(55, 55));

        qDebug() << "currentfemur"<<femurSize;
        qDebug() << "currentTibia"<<currentTibiaSize;
        QString defaultpoly = m_qlpolysize->text();
        qDebug() << "currentpoly"<<defaultpoly;

        emit signalFemTibPolsize(femurSize,currentTibiaSize,defaultpoly);

    } /*else {
    //          m_qpbfemurin->setIcon(QIcon(":/icons/Plus circle-1.png"));
    //            m_qpbfemurin->setIconSize(QSize(55, 55));
            qDebug() << "Already at the largest femur size!";
        }*/
    if (index == keys.size() - 2) {
        m_qpbfemurin->setIcon(QIcon(":/icons/Plus circle-1.png"));
        m_qpbfemurin->setIconSize(QSize(55, 55));
    }
}

void PlanningInterface::decrementFemurSize()
{
    QStringList keys = m_planingData->femurImplantData1.keys();
    keys.sort();
    int index = keys.indexOf(currentFemurSize);

    if (index > 0) {
        m_qpbfemurde->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
        m_qpbfemurde->setIconSize(QSize(55, 55));
        currentFemurSize = keys[index - 1];
        updateFemurSizeLabels();
        updateTibiaSizesBasedOnFemur();
        m_qpbfemurin->setIcon(QIcon(":/icons/Plus_circle.png"));
        m_qpbfemurin->setIconSize(QSize(55, 55));

        qDebug() << "currentfemur"<<femurSize;
        qDebug() << "currentTibia"<<currentTibiaSize;
        QString defaultpoly = m_qlpolysize->text();
        qDebug() << "currentpoly"<<defaultpoly;

        emit signalFemTibPolsize(femurSize,currentTibiaSize,defaultpoly);

    } /*else {
    //            m_qpbfemurde->setIcon(QIcon(":/icons/Minus_circle.png"));
    //             m_qpbfemurde->setIconSize(QSize(55, 55));
               qDebug() << "Already at the smallest femur size!";
           }*/
    if (index == 1) {
        m_qpbfemurde->setIcon(QIcon(":/icons/Minus_circle.png"));
        m_qpbfemurde->setIconSize(QSize(55, 55));

    }
}
void PlanningInterface::updateFemurSizeLabels()
{
    double femurAP;
    double femurML;
    if ( m_planingData->femurImplantData1.contains(currentFemurSize)) {
        for (const auto& key : m_planingData->femurImplantData1.keys()) {
            QVariantList rowData = m_planingData->femurImplantData1.value(key).toList();
            if (rowData.size() >= 4 && rowData[0].toString() == currentFemurSize) {
                femurSize = rowData[1].toString();
                femurAP = rowData[2].toDouble();
                femurML = rowData[3].toDouble();
                break;

            }
        }
        // Update QLabel values
        m_qlfemursizeAP->setText(QString::number(femurAP));
        m_qlfemursizeML->setText(QString::number(femurML));

        qDebug() << "Updated Femur Size to:" << femurSize
                 << ", AP:" << femurAP << ", ML:" << femurML;


    }

    else {
        qDebug() << "Invalid femur size!";
    }
}
void PlanningInterface::incrementTibiaSize() {


    QStringList keys = matchSizeMap.keys();
    std::sort(keys.begin(), keys.end(), [](const QString &a, const QString &b) {
        return a.toInt() < b.toInt();
    });
    // keys.sort();

    int index = keys.indexOf(currentTibiaSize);
    qDebug()<<"currentTibiaSize"<<currentTibiaSize;

    qDebug()<<index;
    qDebug()<<keys.size();

    if (index < keys.size() - 1 ) {

        currentTibiaSize  = keys[index + 1];
        updateTibiaSizeLabels();
        m_qpbtibiade->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
        m_qpbtibiade->setIconSize(QSize(55, 55));

        qDebug() << "currentTibia"<<currentTibiaSize;
        QString defaultpoly = m_qlpolysize->text();
        qDebug() << "currentpoly"<<defaultpoly;

        emit signalTibPolsize(currentTibiaSize,defaultpoly);

    } /*else {
              m_qpbtibiain->setIcon(QIcon(":/icons/Plus circle-1.png"));
                m_qpbtibiain->setIconSize(QSize(55, 55));
            qDebug() << "Already at the largest tibia size!";
        }*/
    if (index == keys.size() - 2) {
        m_qpbtibiain->setIcon(QIcon(":/icons/Plus circle-1.png"));
        m_qpbtibiain->setIconSize(QSize(55, 55));
    }
}

void PlanningInterface::decrementTibiaSize()
{
    QStringList keys = matchSizeMap.keys();
    std::sort(keys.begin(), keys.end(), [](const QString &a, const QString &b) {
        return a.toInt() < b.toInt();
    });
    int index = keys.indexOf(currentTibiaSize);

    if (index > 0) {
        currentTibiaSize = keys[index - 1];
        updateTibiaSizeLabels();
        m_qpbtibiade->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
        m_qpbtibiade->setIconSize(QSize(55, 55));
        m_qpbtibiain->setIcon(QIcon(":/icons/Plus_circle.png"));
        m_qpbtibiain->setIconSize(QSize(55, 55));

        qDebug() << "currentTibia"<<currentTibiaSize;
        QString defaultpoly = m_qlpolysize->text();
        qDebug() << "currentpoly"<<defaultpoly;

        emit signalTibPolsize(currentTibiaSize,defaultpoly);
    } else {
        //  m_qpbtibiade->setIcon(QIcon(":/icons/Minus_circle.png"));
        //   m_qpbtibiade->setIconSize(QSize(55, 55));
        qDebug() << "Already at the smallest tibia size!";
    }
    if(index ==1)
    {
        m_qpbtibiade->setIcon(QIcon(":/icons/Minus_circle.png"));
        m_qpbtibiade->setIconSize(QSize(55, 55));
    }
}
void PlanningInterface::incrementPolySize() {
    // Get the list of keys and find the next size
    QStringList keys =  polySize.keys();
    int index = keys.indexOf(currentPolySize);

    if (index < keys.size() - 1) {
        currentPolySize  = keys[index + 1];
        updatePolySizeLabels();
        m_qpbpolyde->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
        m_qpbpolyde->setIconSize(QSize(55, 55));

        qDebug() << "currentTibia"<<currentTibiaSize;
        QString defaultpoly = m_qlpolysize->text();
        qDebug() << "currentpoly"<<defaultpoly;

        emit signalTibPolsize(currentTibiaSize,defaultpoly);

    } else {
        //           m_qpbpolyin->setIcon(QIcon(":/icons/Plus circle-1.png"));
        //            m_qpbpolyin->setIconSize(QSize(55, 55));
        qDebug() << "Already at the largest poly size!";
    }
    if(index == keys.size() - 2)
    {
        m_qpbpolyin->setIcon(QIcon(":/icons/Plus circle-1.png"));
        m_qpbpolyin->setIconSize(QSize(55, 55));
    }
}
void PlanningInterface::decrementPolySize()
{
    QStringList keys = polySize.keys();
    int index = keys.indexOf(currentPolySize);

    if (index > 0) {
        currentPolySize = keys[index - 1];
        updatePolySizeLabels();
        m_qpbpolyde->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
        m_qpbpolyin->setIcon(QIcon(":/icons/Plus_circle.png"));
        m_qpbpolyde->setIconSize(QSize(55, 55));
        m_qpbpolyin->setIconSize(QSize(55, 55));

        qDebug() << "currentTibia"<<currentTibiaSize;
        QString defaultpoly = m_qlpolysize->text();
        qDebug() << "currentpoly"<<defaultpoly;

        emit signalTibPolsize(currentTibiaSize,defaultpoly);
    } else {
        //        m_qpbpolyde->setIcon(QIcon(":/icons/Minus_circle.png"));
        //        m_qpbpolyde->setIconSize(QSize(55, 55));
        qDebug() << "Already at the smallest poly size!";
    }
    if(index==1)
    {
        m_qpbpolyde->setIcon(QIcon(":/icons/Minus_circle.png"));
        m_qpbpolyde->setIconSize(QSize(55, 55));
    }
}
void PlanningInterface::updatePolySizeLabels()
{
    //    double poly;

    if ( polySize.contains(currentPolySize)) {
        for (const auto& key : polySize.keys()) {
            QVariantList rowData =polySize.value(key);
            if (rowData.size() >= 5 && rowData[0].toString() == currentPolySize) {
                poly = rowData[4].toDouble();

                break;

            }
        }

        m_qlpolysize->setText(QString::number(poly));
        qDebug() << "Updated poly Size to:" << poly;



    }

    else {
        qDebug() << "Invalid femur size!";
    }
}

void PlanningInterface::updateTibiaSizesBasedOnFemur()
{
    QList<QString> matchingTibiaSizes;
    for (const auto& key : m_planingData->implantMatchingData1.keys()) {
        QVariantList rowData = m_planingData->implantMatchingData1.value(key).toList();
        if (rowData.size() >= 2 && rowData[1].toString() == femurSize) {
            matchingTibiaSizes.append(rowData[2].toString());
        }
    }
    for (int i = 0; i < matchingTibiaSizes.size(); ++i) {
        qDebug() << "Index" << i << ":" << matchingTibiaSizes.at(i);
    }


    if (!matchSizeMap.isEmpty()) {
        matchSizeMap.clear();
    } else {
        qDebug() << "Map empty.";
    }
    for (const QString& key : matchingTibiaSizes) {
        if (uniqueTibiaData.contains(key)) {
            matchSizeMap.insert(key, uniqueTibiaData.value(key));
        } else {
            qDebug() << "Key not found in matchSizeMap:" << key;
        }
    }
    for (auto it =matchSizeMap.begin(); it != matchSizeMap.end(); ++it) {
        qDebug() << "keymatch:" << it.key() << "Data:" << it.value();

    }
    if (!matchSizeMap.isEmpty()) {
        currentTibiaSize = matchSizeMap.firstKey();
        updateTibiaSizeLabels();
        qDebug() << "Current tibia size updated to:" << currentTibiaSize;
        //  emit signalTibiasize(currentTibiaSize);

    } else {
        qDebug() << "No matching tibia.";
    }

}


void PlanningInterface::updateTibiaSizeLabels()
{
    //    double tibiaAP;
    //    double tibiaML;
    //    bool sizeFound = false;
    //    if ( m_planingData->tibiaImplantData1.contains(currentTibiaSize)) {
    //        for (const auto& key : m_planingData->tibiaImplantData1.keys()) {
    //           QVariantList rowData = m_planingData->tibiaImplantData1.value(key).toList();
    //           if (rowData.size() >= 4 && rowData[1].toString() == currentTibiaSize) {
    //               tibiaAP = rowData[2].toDouble();
    //               tibiaML = rowData[3].toDouble();
    //               sizeFound = false;
    //               break;

    //             }
    //        }
    //               // Update QLabel values
    //               m_qltibiasizeAP->setText(QString::number(tibiaAP));
    //               m_qltibiasizeML->setText(QString::number(tibiaML));

    //               qDebug() << "Updated tibia Size to:" << currentTibiaSize
    //                        << ", AP:" << tibiaAP << ", ML:" << tibiaML;
    //           }

    //        else {
    //           qDebug() << "Invalid tibia size!";
    //       }
    bool sizeFound = false;
    QVariantList rowData;
    qDebug() <<"fun";
    if (uniqueTibiaData.contains(currentTibiaSize)) {
        rowData = uniqueTibiaData.value(currentTibiaSize);
        qDebug() <<"fun";
        sizeFound = true;
    }

    if (sizeFound && rowData.size() >= 3) {
        double tibiaAP = rowData[2].toDouble();
        double tibiaML = rowData[3].toDouble();

        m_qltibiasizeAP->setText(QString::number(tibiaAP));
        m_qltibiasizeML->setText(QString::number(tibiaML));
        qDebug() << "Updated tibia Size to:" << currentTibiaSize << ", AP:" << tibiaAP << ", ML:" << tibiaML;
        //emit signalTibiasize(currentTibiaSize);
    } else {
        qDebug() << "Size not found or invalid tibia size!";
    }
}



void PlanningInterface::tibiastlpathslot(QString stlpath)
{
    //m_direc_tibia = stlpath;
    qDebug()<<"m_direc_tibia"<<stlpath;
}

void PlanningInterface::femurstlpathslot(QString stlpath)
{

    // m_direc_femur = stlpath;
    qDebug()<<"m_direc_femur"<<stlpath;

}

void PlanningInterface::slotpatientfirsttime(bool firsttime)
{
    m_bpatientfirsttime = firsttime;


}
void PlanningInterface::Slotforimplantstchanged( QString femoralimplant, QString tibialimplant)
{
    //m_ThreeDView.m_ObjImplantLoad->m_direc_femoralimplant.clear();
    //m_ThreeDView.m_ObjImplantLoad->m_direc_tibialimplant.clear();
    if (!femoralimplant.isEmpty())
    {
        m_ThreeDView.m_ObjImplantLoad->m_direc_femoralimplant.clear();
        m_ThreeDView.m_ObjImplantLoad->m_direc_femoralimplant = femoralimplant; // set the implant path
    }
    if (!tibialimplant.isEmpty())
    {
        m_ThreeDView.m_ObjImplantLoad->m_direc_tibialimplant.clear();
        m_ThreeDView.m_ObjImplantLoad->m_direc_tibialimplant = tibialimplant; // set the implant path
    }
    m_isimplantchanged = true;    // make m_isimplantchanged true so the execute the PlanningButtonclickedSlot fucntion
    PlanningButtonclickedSlot();  // call the fucntion to visualize and manipulate the loaded implant
    m_isimplantchanged = false;   //Disable m_isimplantchanged after use
    bool impbtnenabled;
    bool iscutbtnenabled;
    if (pushButton_implant->isChecked()) {
        qDebug()<<"implantbtnenabled = true";
        impbtnenabled = true;
    } else {
        qDebug()<<"implantbtnenabled = false";
        impbtnenabled = false;
    }
    if (pushButton_cut->isChecked()) {
        qDebug()<<"cutbtnenabled = true";
        iscutbtnenabled = true;
    }else {
        qDebug()<<"cutbtnenabled = false";
        iscutbtnenabled = false;
    }
    m_ThreeDView.PrimarycutFemurandTibia(iscutbtnenabled);
    m_ThreeDView.LoadImplant(impbtnenabled);
    IsSliceViewClicked(impbtnenabled);
}

void PlanningInterface::SlotPlandetailsSave()
{
    qDebug()<<"Save Plane Details";



emit signalResectionPlaneDetails(m_ThreeDView.m_ObjImplantLoad->edgePoints_fem, m_ThreeDView.m_ObjImplantTransformations->Transform_Fem,m_ThreeDView.m_ObjImplantLoad->edgePoints_tib,m_ThreeDView.m_ObjImplantTransformations->Transform_Tib,m_ThreeDView.m_ObjImplantLoad->impThick_dist,m_ThreeDView.m_ObjImplantLoad->impThick_post );
}
