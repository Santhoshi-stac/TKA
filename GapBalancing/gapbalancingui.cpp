
#include "gapbalancingui.h"

GapBalancingUI::GapBalancingUI(QWidget *parent) : QWidget(parent)
{
     SPDLOG_INFO("GapBalancingUI Class ");
    qDebug()<<"GapBalancingUI class";

    m_objCustomTableView = new CustomTableView(CustomTableView::TypeB);

    m_pvtkwExtension = new QVTKOpenGLWidget;
    m_pvtkwFlexion = new QVTKOpenGLWidget;
    m_pvtkwLateral = new QVTKOpenGLWidget;

    QSizePolicy sizePolicy1(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
   // sizePolicy1.setHorizontalStretch(0);
    sizePolicy1.setVerticalStretch(0);
    sizePolicy1.setRetainSizeWhenHidden(true);//mportant to preserve the layout even when the button is visible or hidden.

//    m_pvtkwExtension->setSizePolicy(sizePolicy1);
//    m_pvtkwFlexion->setSizePolicy(sizePolicy1);
//    m_pvtkwLateral->setSizePolicy(sizePolicy1);



    //------------- Manufacturer ------------//
    QPushButton *qpbManuf = new QPushButton("Manufacturer");
    qpbManuf->setObjectName("manufactbtn");
    qpbManuf->setCheckable(true);

    // Create the dropdown view (list)
    QListView *qlvManuf = new QListView;
    qlvManuf->setVisible(false);
    qlvManuf->setObjectName("manumodelList");
    // Populate the list view with items
    QStringList qstrlstManuf = {"Smith & Nephew", "Stryker", "Enovis","Medtronic","ConforMIS","Exactech"};
    QStringListModel *model = new QStringListModel(qstrlstManuf);
    qlvManuf->setModel(model);

    //custom combobox manufacturer
    QVBoxLayout *qvblManuf = new QVBoxLayout();
    qvblManuf->setMargin(0);
    qvblManuf->addWidget(qpbManuf, Qt::AlignTop);
    qvblManuf->addWidget(qlvManuf);

    //------------- Model ------------//
    QPushButton *qpbModel = new QPushButton("Model");
    qpbModel->setObjectName("modelbtn");
    qpbModel->setCheckable(true);

    // Create the dropdown view (list)
    QListView *qlvModel = new QListView();
    qlvModel->setVisible(false);
    qlvModel->setObjectName("manumodelList");
    // Populate the list view with items
    QStringList qstrlstModel = {"Femoral component", "Plastic Spacer", "Tibial Component"};
    QStringListModel *model2 = new QStringListModel(qstrlstModel);
    qlvModel->setModel(model2);

    //custom combobox model
    QVBoxLayout *qvblModel = new QVBoxLayout();
    qvblModel->addWidget(qpbModel, Qt::AlignTop);
    qvblModel->addWidget(qlvModel);

    QVBoxLayout *qvblManufModel = new QVBoxLayout;
    qvblManufModel->addLayout(qvblManuf);
    qvblManufModel->addLayout(qvblModel);
    qvblManufModel->addStretch();

    QWidget *qwcbManufModel = new QWidget;
    qwcbManufModel->setFixedHeight(170);
    qwcbManufModel->setLayout(qvblManufModel);

					//------------Icon Button row-------------

    //***implant icon button***
    pushButton_implant = new QPushButton();
    pushButton_implant->setIcon(QIcon(":/icons/3D_tka.png"));
    pushButton_implant->setIconSize(QSize(55, 55));
    pushButton_implant->setObjectName("planningButtonicons");
    pushButton_implant->setCheckable(true);
    pushButton_implant->setToolTip("Implant");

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

    frame_rightpanel = new QFrame();
    frame_rightpanel->setObjectName("frameannotation");
    frame_rightpanel->setFixedWidth(480);
    m_qvbrightpanel = new QVBoxLayout(frame_rightpanel);

    QFrame *m_qfbtnframe = new QFrame;
    m_qfbtnframe->setObjectName("btnFrame");
    m_qfbtnframe->setFixedHeight(80);

    QHBoxLayout *m_qhbButtonlayout = new QHBoxLayout(m_qfbtnframe);
    m_qhbButtonlayout->addWidget(pushButton_implant);
    m_qhbButtonlayout->addWidget(pushButton_cut);
    m_qhbButtonlayout->addWidget(pushButton_axis);
    m_qhbButtonlayout->addWidget(pushButton_AnotPoint);						  
    //------------- Back, Next ------------//
    m_qpbNext = new QPushButton("Next");
    m_qpbNext->setObjectName("backnextButtonnext");
    m_qpbNext->setCheckable(true);
    m_qpbNext->setAutoExclusive(true);

    m_qpbBack = new QPushButton("Back");
    m_qpbBack->setObjectName("backnextButtonback");
    m_qpbBack->setCheckable(true);
    m_qpbBack->setAutoExclusive(true);

    QHBoxLayout *m_qhbbackNextbtn = new QHBoxLayout;
    m_qhbbackNextbtn->addWidget(m_qpbBack);
    m_qhbbackNextbtn->addWidget(m_qpbNext);

    //------------- Femur, Poly ------------//
    QLabel *label_FemurSize = new QLabel("Femur");
    label_FemurSize->setObjectName("labelPlanningName");
    QLabel* label_PolySize = new QLabel("Poly");
    label_PolySize->setObjectName("labelPlanningName");

    //Pushbuttons for femur size change
    m_qpbfemurin = new QPushButton;
    m_qpbfemurin->setIcon(QIcon(":/icons/Plus_circle.png"));
    m_qpbfemurin->setIconSize(QSize(55, 55));
    m_qpbfemurin->setObjectName("m_qpbfemurin");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbfemurin->setStyleSheet(
                "QPushButton#m_qpbfemurin:checked {background-color:transparent;}"
                "QPushButton#m_qpbfemurin:pressed {background-color:transparent;}"
                );

    m_qpbfemurde = new QPushButton;
    m_qpbfemurde->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
    m_qpbfemurde->setIconSize(QSize(55, 55));
    m_qpbfemurde->setObjectName("m_qpbfemurde");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbfemurde->setStyleSheet(
                "QPushButton#m_qpbfemurde:checked {background-color:transparent;}"
                "QPushButton#m_qpbfemurde:pressed {background-color:transparent;}"
                );

    m_qlfemursize = new QLabel(/*"9"*/);
    m_qlfemursize->setObjectName("labelPlanningSize");

    QSpacerItem *m_qsHorizSpacfem = new QSpacerItem(50, 0, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
    QHBoxLayout *m_qhbfemur = new QHBoxLayout;
    m_qhbfemur->setContentsMargins(0, 0, 30, 0);
    m_qhbfemur->addWidget(label_FemurSize);
    m_qhbfemur->addItem(m_qsHorizSpacfem);
    m_qhbfemur->addWidget(m_qpbfemurde,2,Qt::AlignRight);
    m_qhbfemur->addWidget(m_qlfemursize,2);
    m_qhbfemur->addWidget(m_qpbfemurin,0,Qt::AlignLeft);

    //Pushbuttons for Poly size change
    m_qpbpolyin = new QPushButton;
    m_qpbpolyin->setIcon(QIcon(":/icons/Plus_circle.png"));
    m_qpbpolyin->setIconSize(QSize(55, 55));
    m_qpbpolyin->setObjectName("m_qpbpolyin");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbpolyin->setStyleSheet(
                "QPushButton#m_qpbpolyin:checked {background-color:transparent;}"
                "QPushButton#m_qpbpolyin:pressed {background-color:transparent;}"
                );

    m_qpbpolyde = new QPushButton;
    m_qpbpolyde->setIcon(QIcon(":/icons/Minus_circle.png"));
    m_qpbpolyde->setIconSize(QSize(55, 55));
    m_qpbpolyde->setObjectName("m_qpbpolyde");//changed from planningButtons to its button name because in my code calling these buttions via its objectname.
    m_qpbpolyde->setStyleSheet(
                "QPushButton#m_qpbpolyde:checked {background-color:transparent;}"
                "QPushButton#m_qpbpolyde:pressed {background-color:transparent;}"
                );

    m_qlpolysize = new QLabel;
    m_qlpolysize ->setText("9");
    m_qlpolysize->setObjectName("labelPlanningSize");

    QSpacerItem *m_qsHorizSpacpoly = new QSpacerItem(55, 0, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
    QHBoxLayout *m_qhbpoly = new QHBoxLayout;
    m_qhbpoly->setContentsMargins(0, 0, 30, 0);
    m_qhbpoly->addWidget(label_PolySize);
    m_qhbpoly->addItem(m_qsHorizSpacpoly);
    m_qhbpoly->addWidget(m_qpbpolyde,2,Qt::AlignRight);
    m_qhbpoly->addWidget(m_qlpolysize,2);
    m_qhbpoly->addWidget(m_qpbpolyin,0,Qt::AlignLeft);

    //usinh customtableview
    QWidget* m_tableviewWidget = new QWidget;
    QVBoxLayout* tableviewlayout = new QVBoxLayout(m_tableviewWidget);
    m_tableviewWidget->setContentsMargins(0,0,0,0);

    m_qtableviewGapBal = new QTableView;
    tableviewlayout->addWidget(m_qtableviewGapBal);
    m_qtableviewGapBal->setStyleSheet("QTableView { background-color: transparent; font-size:20px; font-family-Inter; font-weight:normal; border-color:transparent;}"
                                      "QTableView::item:hover { "
                                      "  background-color:transparent;  border-color:transparent;" // Hover color
                                      "} "
                                      "QTableView::item {    background-color: transparent; border-color:transparent;} "
                                      "QTableView::item:hover {  background-color: transparent; border-color:transparent;} "
                                      "QTableView::item:selected { "
                                      "    background-color: transparent;  border-color:transparent;"  // Selection color
                                      "}");

    //m_qtableviewGapBal->setFixedHeight(200);
    m_objCustomTableView->setTableView(m_qtableviewGapBal);
    m_qtableviewGapBal->setItemDelegate(m_objCustomTableView);

    model_gapbal = new QStandardItemModel;
    // Populate the table with items
    loadTableViewMenu(m_qtableviewGapBal, model_gapbal,  m_qstrGapBalMenu);
    setTableViewAppearance(m_qtableviewGapBal);

    //------------- Capture ------------//
//    m_qpbCapturePt = new QPushButton("Capture Point");
//    m_qpbCapturePt->setStyleSheet("QPushButton {background-color: transparent;}");

//    QFrame *frame_capture = new QFrame;
//    frame_capture->setObjectName("btnFrame");
//    frame_capture->setFixedHeight(80);
//    QHBoxLayout *qhblCapture = new QHBoxLayout(frame_capture);
//    qhblCapture->addWidget(m_qpbCapturePt,2);

    //------------- Tool window ------------//
//    QFrame *blankWidget = new QFrame;
//    QHBoxLayout* blankbox = new QHBoxLayout;
//    blankbox->addWidget(blankWidget);
//    blankWidget->setStyleSheet("QFrame {border: 1px solid #dcdcdc; border-radius: 8px; }");
//    blankWidget->setFixedSize(200,150);

    //------------- F,T labels ------------//
//    qlblF = new QLabel("F");
//    qlblT = new QLabel("T");
//    qlblF->setAlignment(Qt::AlignCenter);
//    qlblT->setAlignment(Qt::AlignCenter);
//    qlblF->setObjectName("m_objlblF");
//    qlblT->setObjectName("m_objlblP");
//    qlblF->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
//    qlblT->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
//    qlblF->setVisible(true);
//    qlblT->setVisible(true);

//    QHBoxLayout* qhblFT = new QHBoxLayout();
//    qhblFT->setContentsMargins(0,0,0,0);
//    qhblFT->setSpacing(0);
//    qhblFT->setMargin(0);
//    qhblFT->addWidget(qlblF);
//    qhblFT->addWidget(qlblT);

    //-------------- Right panel--------------//
    QFrame* frame_rightpanel = new QFrame();
    frame_rightpanel->setObjectName("frameannotation");
    frame_rightpanel->setFixedWidth(480);

    QVBoxLayout *qvblRightPanel = new QVBoxLayout(frame_rightpanel);
   // qvblRightPanel->addWidget(qwcbManufModel,Qt::AlignTop);//manufacter and  model not needed
    qvblRightPanel->addWidget(m_qfbtnframe,Qt::AlignTop);
    qvblRightPanel->addLayout(m_qhbfemur,Qt::AlignTop);
    qvblRightPanel->addLayout(m_qhbpoly,Qt::AlignTop);
    qvblRightPanel->addWidget(m_qtableviewGapBal,Qt::AlignTop);
//    qvblRightPanel->addWidget(frame_capture);
    qvblRightPanel->addLayout(m_qhbbackNextbtn);
    //qvblRightPanel->addLayout(blankbox);//commented
    qvblRightPanel->setSpacing(30);
    //qvblRightPanel->addLayout(qhblFT,Qt::AlignTop);//commented



    //-------------- Left window--------------//

    QWidget* qwDisplay = new QWidget; //left main view
    QFrame* frame_leftpanel = new QFrame(qwDisplay);

    QGridLayout* gridLayout3D = new QGridLayout(frame_leftpanel);
    gridLayout3D->setObjectName("gridLayout3D");
    gridLayout3D->setRowStretch(0,1);
    gridLayout3D->setRowStretch(1,3);
    gridLayout3D->setColumnStretch(0, 1);
    gridLayout3D->setColumnStretch(1, 1);
    gridLayout3D->setColumnStretch(2, 1);
    QFrame* f1 = new QFrame();
    f1->setFixedHeight(770);
    QFrame* f2 = new QFrame();
    f2->setFixedHeight(770);
    QFrame* f3 = new QFrame();
    f3->setFixedHeight(770);


    int f1size = this->height();
    qDebug()<<"-------height"<<f1size;
    f1size = static_cast<int>(1.7*f1size);

//    f1->setFixedHeight(f1size);
//    f2->setFixedHeight(f1size);
//    f3->setFixedHeight(f1size);
//f1->setSizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Expanding);






    gridLayout3D->addWidget(f1,0,0);
    gridLayout3D->addWidget(f2,0,1);
    gridLayout3D->addWidget(f3,0,2);





    //-------------- Extension--------------//

    //view1();

    //Medial Extension
    QLabel *qlblMedLax_Ext = new QLabel("Laxity");
    qlblvalueMedLax_Ext = new QLabel("0 ");
    qlblvalueMedLax_Ext->setStyleSheet("background-color : grey;border-radius: 8px;");
    QLabel *bt2_col1_laxity1 = new QLabel("  "); //replace with qprogsbar
    bt2_col1_laxity1->setStyleSheet("background-color : green;border-radius: 8px;");

    QVBoxLayout* qvblMed_Ext = new QVBoxLayout;
    qvblMed_Ext->setContentsMargins(0,0,0,0);
    qvblMed_Ext->setSpacing(50);
    qvblMed_Ext->addWidget(qlblMedLax_Ext);
    qvblMed_Ext->addWidget(qlblvalueMedLax_Ext);
    qvblMed_Ext->addWidget(bt2_col1_laxity1);
    qvblMed_Ext->setContentsMargins(0,0,0,0);





    QWidget* qwMedLax_Ext = new QWidget;
    qwMedLax_Ext->setSizePolicy(sizePolicy1);
    qwMedLax_Ext->setLayout(qvblMed_Ext);

    //Lateral Extension
    QLabel *qlblLatLax_Ext = new QLabel("Laxity");
    qlblvalueLatLax_Ext = new QLabel("0 ");
    qlblvalueLatLax_Ext->setStyleSheet("background-color : grey;border-radius: 8px;");
    QLabel *bt2_col1_laxity2 = new QLabel("  ");
    bt2_col1_laxity2->setStyleSheet("background-color : green;border-radius: 8px;");

    QVBoxLayout* qvblLat_Ext = new QVBoxLayout;
    qvblLat_Ext->setContentsMargins(0,0,0,0);
    qvblLat_Ext->setSpacing(50);
    qvblLat_Ext->addWidget(qlblLatLax_Ext);
    qvblLat_Ext->addWidget(qlblvalueLatLax_Ext);
    qvblLat_Ext->addWidget(bt2_col1_laxity2);
    qvblLat_Ext->setContentsMargins(0,0,0,0);


    QWidget*  qwLatLax_Ext = new QWidget;
    qwLatLax_Ext->setSizePolicy(sizePolicy1);
    qwLatLax_Ext->setLayout(qvblLat_Ext);

    //varus femur
    m_qlblVarusValgusFemur = new QLabel;
    m_qlblVarusValgusFemur->setText( "Varus");
    m_qlblValueVarusValgusFemur = new QLabel("0.0"); //chamge to degree
    m_qlblValueVarusValgusFemur->setStyleSheet("background-color:grey;border-radius:3px;");
   // m_qlblValueVarusValgusFemur->setSizePolicy(sizePolicy1);
    m_qlblValueVarusValgusFemur->setFixedSize(60,25);
    m_qlblValueVarusValgusFemur->setAlignment(Qt::AlignHCenter);

    QHBoxLayout* qhblVarusFemur = new QHBoxLayout();
    qhblVarusFemur->setContentsMargins(0,0,0,0);
    qhblVarusFemur->addWidget(m_qlblVarusValgusFemur,2,Qt::AlignRight);
    qhblVarusFemur->addWidget(m_qlblValueVarusValgusFemur,2,Qt::AlignLeft);

    //varus tibia
    m_qlblVarusValgusTibia = new QLabel;
    m_qlblVarusValgusTibia->setText( "Varus");
    m_qlblVarusValgusTibia->setSizePolicy(sizePolicy1);
    m_qlblValueVarusValgusTibia = new QLabel("0.0");
    m_qlblValueVarusValgusTibia->setStyleSheet("background-color:grey;border-radius:3px;");
    m_qlblValueVarusValgusTibia->setFixedSize(60,25);
    m_qlblValueVarusValgusTibia->setAlignment(Qt::AlignHCenter);
   // m_qlblValueVarusValgusTibia->setSizePolicy(sizePolicy1);



    QHBoxLayout* qhblVarusTibia = new QHBoxLayout();
    qhblVarusTibia->setContentsMargins(0,0,0,0);
    qhblVarusTibia->addWidget(m_qlblVarusValgusTibia,2,Qt::AlignRight);
    qhblVarusTibia->addWidget(m_qlblValueVarusValgusTibia,2,Qt::AlignLeft);






    //invisible labels- 3 labels on either side of widget in col 1 and col 2
    //col 1 left set of labels
    label_col1_left1 = new QLabel("0.0");
    label_col1_left2 = new QLabel("0.0");
    label_col1_left3 = new QLabel("0.0");


    label_col1_left1->setAlignment(Qt::AlignHCenter);
    label_col1_left2->setAlignment(Qt::AlignHCenter);
    label_col1_left3->setAlignment(Qt::AlignHCenter);
//    label_col1_left1->setSizePolicy(sizePolicy1);
//   label_col1_left2->setSizePolicy(sizePolicy1);
//    label_col1_left3->setSizePolicy(sizePolicy1);
    label_col1_left1->setFixedSize(60,25);
     label_col1_left2->setFixedSize(60,25);
      label_col1_left3->setFixedSize(60,25);



    label_col1_left1->setStyleSheet("QLabel{background-color:grey}");
    label_col1_left2->setStyleSheet("QLabel{background-color:grey}");
    label_col1_left3->setStyleSheet("QLabel{background-color:grey}");

    QVBoxLayout* qvblMedLax_Ext_hidden = new QVBoxLayout;
    qvblMedLax_Ext_hidden->setContentsMargins(0,0,0,0);
    qvblMedLax_Ext_hidden->setSpacing(50);
    qvblMedLax_Ext_hidden->addWidget(label_col1_left1);
    qvblMedLax_Ext_hidden->addWidget(label_col1_left2);
    qvblMedLax_Ext_hidden->addWidget(label_col1_left3);

    QWidget*   qwMedLax_Ext_hidden = new QWidget;
    qwMedLax_Ext_hidden->setLayout(qvblMedLax_Ext_hidden);
    qwMedLax_Ext_hidden->setVisible(false);

    //col 1 right set of labels
    label_col1_right1 = new QLabel("0.0");
    label_col1_right2 = new QLabel("0.0");
    label_col1_right3 = new QLabel("0.0");

    label_col1_right1->setFixedSize(60,25);
    label_col1_right2->setFixedSize(60,25);
    label_col1_right3->setFixedSize(60,25);
    label_col1_right1->setAlignment(Qt::AlignHCenter);
    label_col1_right2->setAlignment(Qt::AlignHCenter);
    label_col1_right3->setAlignment(Qt::AlignHCenter);

    label_col1_right1->setStyleSheet("QLabel{background-color:grey}");
    label_col1_right2->setStyleSheet("QLabel{background-color:grey}");
    label_col1_right3->setStyleSheet("QLabel{background-color:grey}");

    QVBoxLayout* qvblLatLax_Ext_hidden = new QVBoxLayout;
    qvblLatLax_Ext_hidden->setContentsMargins(0,0,0,0);
    qvblLatLax_Ext_hidden->setSpacing(50);
    qvblLatLax_Ext_hidden->addWidget(label_col1_right1);
    qvblLatLax_Ext_hidden->addWidget(label_col1_right2);
    qvblLatLax_Ext_hidden->addWidget(label_col1_right3);

    QWidget*   qwLatLax_Ext_hidden = new QWidget;
    qwLatLax_Ext_hidden->setLayout(qvblLatLax_Ext_hidden);
    qwLatLax_Ext_hidden->setVisible(false);

    //left window main layout
    QGridLayout *gridlayout_column1 = new QGridLayout(f1);
    gridlayout_column1->setContentsMargins(0,0,0,0);
    gridlayout_column1->addWidget(m_pvtkwExtension,1,1,1,1);
    gridlayout_column1->addWidget(qwMedLax_Ext,1,0,1,1,Qt::AlignVCenter | Qt::AlignHCenter);
    gridlayout_column1->addWidget(qwLatLax_Ext,1,2,1,1,Qt::AlignVCenter | Qt::AlignHCenter);
    gridlayout_column1->addLayout(qhblVarusFemur,0,1,1,1);
    gridlayout_column1->addLayout(qhblVarusTibia,2,1,1,1);

    //setGridLayoutInHeader(gridlayout_column1,0,1);
    //setGridLayoutInFooter(gridlayout_column1,2,1);


    //header
    col1top_btn_up = new QPushButton;
    col1top_btn_up->setIcon(QIcon(":/icons/up_sel.png"));

    col1top_btn_up_right = new QPushButton;
    col1top_btn_up_right->setIcon(QIcon(":/icons/exit_slight_right_sel.png"));

    col1top_btn_up_left = new QPushButton;
    col1top_btn_up_left->setIcon(QIcon(":/icons/exit_slight_left_sel.png"));

    col1top_btn_left = new QPushButton;
    col1top_btn_left->setIcon(QIcon(":/icons/left_sel.png"));

    col1top_btn_right = new QPushButton;
    col1top_btn_right->setIcon(QIcon(":/icons/right_sel.png"));

    col1top_btn_down = new QPushButton;
    col1top_btn_down->setIcon(QIcon(":/icons/down_sel.png"));

    QGridLayout* col1btnlayout = new QGridLayout;
    col1btnlayout->addWidget(col1top_btn_up,0,1,1,1);
    col1btnlayout->addWidget(col1top_btn_up_left,0,0,1,1);

    col1btnlayout->addWidget(col1top_btn_up_right,0,2,1,1);
    col1btnlayout->addWidget(col1top_btn_down,2,1,1,1);
    col1btnlayout->addWidget(col1top_btn_left,1,0,1,1);
    col1btnlayout->addWidget(col1top_btn_right,1,2,1,1);

    QSizePolicy sizePolicy3(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
    sizePolicy3.setHorizontalStretch(0);
    sizePolicy3.setVerticalStretch(0);
    sizePolicy3.setRetainSizeWhenHidden(true);

    for(QPushButton* btn : {col1top_btn_up,col1top_btn_down,col1top_btn_left,col1top_btn_right,col1top_btn_up_left,col1top_btn_up_right})
    {
        btn->setSizePolicy(sizePolicy3);
        btn->setVisible(false);
        hiddenButtonsInHeader.append(btn);
    }

    //g->addLayout(child,x,y,1,1);
    gridlayout_column1->addLayout(col1btnlayout,0,1,1,1);



    //footer
    col1btm_btn_up = new QPushButton;
    col1btm_btn_up->setIcon(QIcon(":/icons/up_sel.png"));
    col1btm_btn_up->setStyleSheet("QIcon {border:2px white;}");

    col1btm_btn_left = new QPushButton;
    col1btm_btn_left->setIcon(QIcon(":/icons/left_sel.png"));

    col1btm_btn_right = new QPushButton;
    col1btm_btn_right->setIcon(QIcon(":/icons/right_sel.png"));

    col1btm_btn_down = new QPushButton;
    col1btm_btn_down->setIcon(QIcon(":/icons/down_sel.png"));

    col1btm_btn_down_left = new QPushButton;
    col1btm_btn_down_left->setIcon(QIcon(":/icons/exit_slight_lefttib_sel.png"));

    col1btm_btn_down_right = new QPushButton;
    col1btm_btn_down_right->setIcon(QIcon(":/icons/exit_slight_rttib_sel.png"));

    QGridLayout* col1btmbtnlayout = new QGridLayout;
    col1btmbtnlayout->addWidget(col1btm_btn_up,0,1,1,1);
    col1btmbtnlayout->addWidget(col1btm_btn_down,2,1,1,1);
    col1btmbtnlayout->addWidget(col1btm_btn_down_left,2,0,1,1);
    col1btmbtnlayout->addWidget(col1btm_btn_down_right,2,2,1,1);
    col1btmbtnlayout->addWidget(col1btm_btn_left,1,0,1,1);
    col1btmbtnlayout->addWidget(col1btm_btn_right,1,2,1,1);


    for(QPushButton* btn : {col1btm_btn_up,col1btm_btn_down,col1btm_btn_left,col1btm_btn_right,col1btm_btn_down_left,col1btm_btn_down_right})
    {
        btn->setSizePolicy(sizePolicy3);
        btn->setVisible(false);
        hiddenButtonsInFooter.append(btn);
    }
    //g->addLayout(child,x,y,1,1);
    gridlayout_column1->addLayout(col1btmbtnlayout,2,1,1,1);







    gridlayout_column1->addWidget(qwMedLax_Ext_hidden,1,0,1,1,Qt::AlignVCenter | Qt::AlignHCenter);
    gridlayout_column1->addWidget(qwLatLax_Ext_hidden,1,2,1,1,Qt::AlignVCenter | Qt::AlignHCenter);



    //-------------- Flexion--------------//

    //view2();

    //Medial Flexion
    QLabel *qlblMedLax_Flex = new QLabel("Laxity");
    qlblvalueMedLax_Flex = new QLabel("0 ");
    qlblvalueMedLax_Flex->setStyleSheet("background-color : grey;border-radius: 8px;");
    QLabel *bt2_col2_laxity1 = new QLabel("  ");
    bt2_col2_laxity1->setStyleSheet("background-color : green;border-radius: 8px;");

    QVBoxLayout* qvblMedLax_Flex = new QVBoxLayout;
    qvblMedLax_Flex->setContentsMargins(0,0,0,0);
    qvblMedLax_Flex->setSpacing(50);
    qvblMedLax_Flex->addWidget(qlblMedLax_Flex);
    qvblMedLax_Flex->addWidget(qlblvalueMedLax_Flex);
    qvblMedLax_Flex->addWidget(bt2_col2_laxity1);
    qvblMedLax_Flex->setContentsMargins(0,0,0,0);

    QWidget*  qwMedLax_Flex = new QWidget;
    qwMedLax_Flex->setSizePolicy(sizePolicy1);
    qwMedLax_Flex->setLayout(qvblMedLax_Flex);

    //Lateral Flexion
    QLabel *qlblLatLax_Flex = new QLabel("Laxity");
    qlblvalueLatLax_Flex = new QLabel("0 ");
    qlblvalueLatLax_Flex->setStyleSheet("background-color : grey;border-radius: 8px;");
    QLabel *bt2_col2_laxity2 = new QLabel("  ");
    bt2_col2_laxity2->setStyleSheet("background-color : green;border-radius: 8px;");

    QVBoxLayout* qvblLat_Flex = new QVBoxLayout;
    qvblLat_Flex->setContentsMargins(0,0,0,0);
    qvblLat_Flex->setSpacing(50);
    qvblLat_Flex->addWidget(qlblLatLax_Flex);
    qvblLat_Flex->addWidget(qlblvalueLatLax_Flex);
    qvblLat_Flex->addWidget(bt2_col2_laxity2);

    QWidget* qwLatLax_Flex = new QWidget;
    qwLatLax_Flex->setSizePolicy(sizePolicy1);
    qwLatLax_Flex->setLayout(qvblLat_Flex);

    //internal
    m_qlblIntExtFemur = new QLabel;
    m_qlblIntExtFemur->setText( "Int.");

    m_qlblValueIntExtFemur = new QLabel("0.0");
    m_qlblValueIntExtFemur->setStyleSheet("background-color:grey;border-radius:3px;");
   // m_qlblValueIntExtFemur->setSizePolicy(sizePolicy1);
    m_qlblValueIntExtFemur->setFixedSize(60,25);
    m_qlblValueIntExtFemur->setAlignment(Qt::AlignHCenter);

    QHBoxLayout* qhblInternal = new QHBoxLayout;
    qhblInternal->setContentsMargins(0,0,0,0);
    qhblInternal->addWidget(m_qlblIntExtFemur,2,Qt::AlignRight);
    qhblInternal->addWidget(m_qlblValueIntExtFemur,2,Qt::AlignLeft);

    m_qlblIntExtTibia = new QLabel;
    m_qlblIntExtTibia->setText( "Int.");
    m_qlblIntExtTibia->setSizePolicy(sizePolicy1);

    m_qlblValueIntExtTibia = new QLabel("0.0");
    m_qlblValueIntExtTibia->setStyleSheet("background-color:grey;border-radius:3px;");
  //  m_qlblValueIntExtTibia->setSizePolicy(sizePolicy1);

 //   m_qlblValueIntExtTibia->setFixedSize(60,25);
     m_qlblValueIntExtTibia->setFixedSize(60,25);
    m_qlblValueIntExtTibia->setAlignment(Qt::AlignHCenter);

    QHBoxLayout* qhblVarus_Flex = new QHBoxLayout();
    qhblVarus_Flex->setContentsMargins(0,0,0,0);
    qhblVarus_Flex->addWidget(m_qlblIntExtTibia,2,Qt::AlignRight);
    qhblVarus_Flex->addWidget(m_qlblValueIntExtTibia,2,Qt::AlignLeft);






    //invisible labels- 3 labels on either side of widget in col 1 and col 2
    //col 1 left set of labels
    label_col2_left1 = new QLabel("0.0");
    label_col2_left2 = new QLabel("0.0");
    label_col2_left3 = new QLabel("0.0");

    //styling of labels
    label_col2_left1->setStyleSheet("QLabel{background-color:grey}");
    label_col2_left2->setStyleSheet("QLabel{background-color:grey}");
    label_col2_left3->setStyleSheet("QLabel{background-color:grey}");


    label_col2_left1->setFixedSize(60,25);
    label_col2_left2->setFixedSize(60,25);
    label_col2_left3->setFixedSize(60,25);
    label_col2_left1->setAlignment(Qt::AlignHCenter);
    label_col2_left2->setAlignment(Qt::AlignHCenter);
    label_col2_left3->setAlignment(Qt::AlignHCenter);



    QVBoxLayout* qvblMedLax_Flex_hidden = new QVBoxLayout;
    qvblMedLax_Flex_hidden->setContentsMargins(0,0,0,0);
    qvblMedLax_Flex_hidden->setSpacing(50);
    qvblMedLax_Flex_hidden->addWidget(label_col2_left1);
    qvblMedLax_Flex_hidden->addWidget(label_col2_left2);
    qvblMedLax_Flex_hidden->addWidget(label_col2_left3);

    QWidget*   qwMedLax_Flex_hidden = new QWidget;
    qwMedLax_Flex_hidden->setVisible(false);
    qwMedLax_Flex_hidden->setLayout(qvblMedLax_Flex_hidden);

    //col 1 right set of labels
    label_col2_right1 = new QLabel("0.0");
    label_col2_right2 = new QLabel("0.0");
    label_col2_right3 = new QLabel("0.0");

    label_col2_right1->setFixedSize(60,25);
    label_col2_right2->setFixedSize(60,25);
    label_col2_right3->setFixedSize(60,25);
    label_col2_right1->setAlignment(Qt::AlignHCenter);
    label_col2_right2->setAlignment(Qt::AlignHCenter);
    label_col2_right3->setAlignment(Qt::AlignHCenter);


    //styling of labels
    label_col2_right1->setStyleSheet("QLabel{background-color:grey}");
    label_col2_right2->setStyleSheet("QLabel{background-color:grey}");
    label_col2_right3->setStyleSheet("QLabel{background-color:grey}");

    QVBoxLayout* qvblLatLax_Flex_hidden = new QVBoxLayout;
    qvblLatLax_Flex_hidden->setContentsMargins(0,0,0,0);
    qvblLatLax_Flex_hidden->setSpacing(50);
    qvblLatLax_Flex_hidden->addWidget(label_col2_right1);
    qvblLatLax_Flex_hidden->addWidget(label_col2_right2);
    qvblLatLax_Flex_hidden->addWidget(label_col2_right3);

    QWidget*  qwLatLax_Flex_hidden = new QWidget;
    qwLatLax_Flex_hidden->setVisible(false);
    qwLatLax_Flex_hidden->setLayout(qvblLatLax_Flex_hidden);

    QGridLayout *gridlayout_column2 = new QGridLayout(f2);
    gridlayout_column2->setContentsMargins(0,0,0,0);
    gridlayout_column2->addWidget(m_pvtkwFlexion,1,1,1,1);
    gridlayout_column2->addWidget(qwMedLax_Flex,1,0,1,1,Qt::AlignVCenter | Qt::AlignHCenter);
    gridlayout_column2->addWidget(qwLatLax_Flex,1,2,1,1,Qt::AlignVCenter | Qt::AlignHCenter);
    gridlayout_column2->addLayout(qhblInternal,0,1,1,1);
    gridlayout_column2->addLayout(qhblVarus_Flex,2,1,1,1);

    //setGridLayoutInHeader(gridlayout_column2,0,1);
    //setGridLayoutInFooter(gridlayout_column2,2,1);



    //header
    col2top_btn_up = new QPushButton;
    col2top_btn_up->setIcon(QIcon(":/icons/up_sel.png"));

    col2top_btn_up_right = new QPushButton;
    col2top_btn_up_right->setIcon(QIcon(":/icons/exit_slight_right_sel.png"));

    col2top_btn_up_left = new QPushButton;
    col2top_btn_up_left->setIcon(QIcon(":/icons/exit_slight_left_sel.png"));

    col2top_btn_left = new QPushButton;
    col2top_btn_left->setIcon(QIcon(":/icons/left_sel.png"));

    col2top_btn_right = new QPushButton;
    col2top_btn_right->setIcon(QIcon(":/icons/right_sel.png"));

    col2top_btn_down = new QPushButton;
    col2top_btn_down->setIcon(QIcon(":/icons/down_sel.png"));

    QGridLayout* col2topbtnlayout = new QGridLayout;
    col2topbtnlayout->addWidget(col2top_btn_up,0,1,1,1);
    col2topbtnlayout->addWidget(col2top_btn_up_left,0,0,1,1);
    col2topbtnlayout->addWidget(col2top_btn_up_right,0,2,1,1);
    col2topbtnlayout->addWidget(col2top_btn_down,2,1,1,1);
    col2topbtnlayout->addWidget(col2top_btn_left,1,0,1,1);
    col2topbtnlayout->addWidget(col2top_btn_right,1,2,1,1);


    for(QPushButton* btn : {col2top_btn_up,col2top_btn_down,col2top_btn_left,col2top_btn_right,col2top_btn_up_left,col2top_btn_up_right})
    {
        btn->setSizePolicy(sizePolicy3);
        btn->setVisible(false);
        hiddenButtonsInHeader.append(btn);
    }

    //g->addLayout(child,x,y,1,1);
    gridlayout_column2->addLayout(col2topbtnlayout,0,1,1,1);






    //footer
    col2btm_btn_up = new QPushButton;
    col2btm_btn_up->setIcon(QIcon(":/icons/up_sel.png"));
    col2btm_btn_up->setStyleSheet("QIcon {border:2px white;}");

    col2btm_btn_left = new QPushButton;
    col2btm_btn_left->setIcon(QIcon(":/icons/left_sel.png"));

    col2btm_btn_right = new QPushButton;
    col2btm_btn_right->setIcon(QIcon(":/icons/right_sel.png"));

    col2btm_btn_down = new QPushButton;
    col2btm_btn_down->setIcon(QIcon(":/icons/down_sel.png"));

    col2btm_btn_down_left = new QPushButton;
    col2btm_btn_down_left->setIcon(QIcon(":/icons/exit_slight_lefttib_sel.png"));

    col2btm_btn_down_right = new QPushButton;
    col2btm_btn_down_right->setIcon(QIcon(":/icons/exit_slight_rttib_sel.png"));

    QGridLayout* col2btmbtnlayout = new QGridLayout;
    col2btmbtnlayout->addWidget(col2btm_btn_up,0,1,1,1);
    col2btmbtnlayout->addWidget(col2btm_btn_down,2,1,1,1);
    col2btmbtnlayout->addWidget(col2btm_btn_left,1,0,1,1);
    col2btmbtnlayout->addWidget(col2btm_btn_right,1,2,1,1);
    col2btmbtnlayout->addWidget(col2btm_btn_down_left,2,0,1,1);
    col2btmbtnlayout->addWidget(col2btm_btn_down_right,2,2,1,1);


    for(QPushButton* btn : {col2btm_btn_up,col2btm_btn_down,col2btm_btn_left,col2btm_btn_right,col2btm_btn_down_left,col2btm_btn_down_right})
    {
        btn->setSizePolicy(sizePolicy3);
        btn->setVisible(false);
        hiddenButtonsInFooter.append(btn);
    }
    //g->addLayout(child,x,y,1,1);
    gridlayout_column2->addLayout(col2btmbtnlayout,2,1,1,1);
    gridlayout_column2->addWidget(qwMedLax_Flex_hidden,1,0,1,1,Qt::AlignVCenter | Qt::AlignHCenter);
    gridlayout_column2->addWidget(qwLatLax_Flex_hidden,1,2,1,1,Qt::AlignVCenter | Qt::AlignHCenter);




    //-------------- Lateral--------------//

    //view3();

    m_qlblFlexExt = new QLabel;
    m_qlblFlexExt->setText( "Flexion");
    m_qlblValueFlexExt = new QLabel("0.0");
    m_qlblValueFlexExt->setStyleSheet("background-color:grey;border-radius:3px;");
    m_qlblValueFlexExt->setFixedSize(60,25);
    m_qlblValueFlexExt->setAlignment(Qt::AlignHCenter);

   // m_qlblValueFlexExt->setSizePolicy(sizePolicy1);

    col3_btn_left = new QPushButton;
    col3_btn_left->setVisible(false);
    col3_btn_left->setIcon(QIcon(":/icons/exit_slight_left_sel.png"));
    col3_btn_right = new QPushButton;
    col3_btn_right->setVisible(false);
    col3_btn_right->setIcon(QIcon(":/icons/exit_slight_right_sel.png"));

    QHBoxLayout* qhblFlexion = new QHBoxLayout();
    qhblFlexion->setContentsMargins(0,0,0,0);
    qhblFlexion->addWidget(col3_btn_left,1,Qt::AlignRight);
    qhblFlexion->addWidget(m_qlblFlexExt,2,Qt::AlignRight);
    qhblFlexion->addWidget(m_qlblValueFlexExt,2,Qt::AlignLeft);
    qhblFlexion->addWidget(col3_btn_right,1,Qt::AlignLeft);

    QSpacerItem *horizontalSpacer1 = new QSpacerItem(80, 10, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
    QSpacerItem *horizontalSpacer2 = new QSpacerItem(80, 10, QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);

    m_qlblPosteriorSlope = new QLabel;
    m_qlblPosteriorSlope->setText( "P.Slope");

    m_qlblValuePosteriorSlope = new QLabel("0.0");
    m_qlblValuePosteriorSlope->setStyleSheet("background-color:grey;border-radius:3px;");
  // m_qlblValuePosteriorSlope->setSizePolicy(sizePolicy1);
    m_qlblValuePosteriorSlope->setFixedSize(60,25);
    m_qlblValuePosteriorSlope->setAlignment(Qt::AlignHCenter);


    QHBoxLayout* qhblPosteriorSlope = new QHBoxLayout();
    qhblPosteriorSlope->setContentsMargins(0,0,0,0);
    qhblPosteriorSlope->addWidget(m_qlblPosteriorSlope,2,Qt::AlignRight);
    qhblPosteriorSlope->addWidget(m_qlblValuePosteriorSlope,2,Qt::AlignLeft);

    QGridLayout *gridlayout_column3 = new QGridLayout(f3);
    gridlayout_column3->setContentsMargins(0,0,0,0);
    gridlayout_column3->addWidget(m_pvtkwLateral,1,1,1,1);
    gridlayout_column3->addLayout(qhblFlexion,0,1,1,1);
    gridlayout_column3->addLayout(qhblPosteriorSlope,2,1,1,1);
    gridlayout_column3->addItem(horizontalSpacer1,1,0,1,1);
    gridlayout_column3->addItem(horizontalSpacer2,1,2,1,1);

    //setGridLayoutInHeaderCol3(gridlayout_column3,0,1);
    //setGridLayoutInFooterCol3(gridlayout_column3,2,1);




    QPushButton* col3_btn_up = new QPushButton; //dummy button ??
    col3_btn_up->setIcon(QIcon(":/icons/up_sel.png"));
    col3_btn_up->setVisible(false);
    col3_btn_up->setMaximumHeight(0);

    //col3_btn_left = new QPushButton;
    //col3_btn_left->setIcon(QIcon(":/icons/left_rotate.png"));
    //col3_btn_right = new QPushButton;
    //col3_btn_right->setIcon(QIcon(":/icons/right_rotate.png"));

    QPushButton* col3_btn_down = new QPushButton;
    col3_btn_down->setMaximumHeight(0);
    col3_btn_down->setIcon(QIcon(":/icons/down_sel.png"));

    QGridLayout* col3topbtnlayout = new QGridLayout;
    col3topbtnlayout->addWidget(col3_btn_up,0,1,1,1);
    col3topbtnlayout->addWidget(col3_btn_down,2,1,1,1);
    col3topbtnlayout->addWidget(col3_btn_left,1,0,1,1); //dummy
    col3topbtnlayout->addWidget(col3_btn_right,1,2,1,1);//dummy

    for(QPushButton* btn : {col3_btn_up,col3_btn_down,col3_btn_left,col3_btn_right})
    {
        btn->setSizePolicy(sizePolicy3);
        btn->setVisible(false);
        hiddenButtonsInHeaderCol3.append(btn);
    }

    gridlayout_column3->addLayout(col3topbtnlayout,0,1,1,1);





    QPushButton* col3btm_btn_up = new QPushButton;
    col3btm_btn_up->setIcon(QIcon(":/icons/up_sel.png"));
    col3btm_btn_up->setVisible(false);
    col3btm_btn_up->setMaximumHeight(0);

    col3btm_btn_left = new QPushButton;
    col3btm_btn_left->setIcon(QIcon(":/icons/exit_slight_lefttib_sel.png"));

    col3btm_btn_right = new QPushButton;
    col3btm_btn_right->setIcon(QIcon(":/icons/exit_slight_rttib_sel.png"));

    QPushButton* col3btm_btn_down = new QPushButton;
    col3btm_btn_down->setMaximumHeight(0);
    col3btm_btn_down->setIcon(QIcon(":/icons/down_sel.png"));

    QGridLayout* col3btmbtnlayout = new QGridLayout;
    col3btmbtnlayout->addWidget(col3btm_btn_up,0,1,1,1);
    col3btmbtnlayout->addWidget(col3btm_btn_down,2,1,1,1);
    col3btmbtnlayout->addWidget(col3btm_btn_left,1,0,1,1);
    col3btmbtnlayout->addWidget(col3btm_btn_right,1,2,1,1);



    for(QPushButton* btn : {col3btm_btn_up,col3btm_btn_down,col3btm_btn_left,col3btm_btn_right})
    {
        btn->setSizePolicy(sizePolicy3);
        btn->setVisible(false);
        hiddenButtonsInFooterCol3.append(btn);
    }

    gridlayout_column3->addLayout(col3btmbtnlayout,2,/*2*/1,1,1);













    ctrl_btn = new QPushButton;
    ctrl_btn->setIcon(QIcon(":/icons/3d.png"));
    gridlayout_column3->addWidget(ctrl_btn,0,2,1,1,Qt::AlignBottom);
    ctrl_btn->setCheckable(true);
  ctrl_btn->setChecked(true);
    ctrl_btn->setVisible(false);

    m_qpbshowcut = new QPushButton;
    m_qpbshowcut->setIcon(QIcon(":/icons/cut.png"));
    m_qpbshowcut->setCheckable(true);




    QVBoxLayout *m_qvbbutlayout = new QVBoxLayout;
    m_qvbbutlayout->addWidget(ctrl_btn);
    m_qvbbutlayout->addWidget(m_qpbshowcut);
    m_qpbshowcut->hide();



    gridlayout_column3->addLayout(m_qvbbutlayout,0,2,1,1,Qt::AlignBottom);




		//commented by athiyaman												

   /*  connect(ctrl_btn, &QPushButton::toggled, this, [=](bool checked) {
        int visible_size_max = QWIDGETSIZE_MAX;

        if(checked)
        {
            for (QPushButton* btn : hiddenButtonsInHeader){
                btn->setMaximumHeight(visible_size_max);
                btn->setVisible(checked);
            }
            for (QPushButton* btn : hiddenButtonsInFooter){
                btn->setMaximumHeight(visible_size_max);
                btn->setVisible(checked);
            }
            hiddenButtonsInHeaderCol3[3]->setVisible(checked);
            hiddenButtonsInHeaderCol3[2]->setVisible(checked);
            hiddenButtonsInFooterCol3[3]->setVisible(checked);
            hiddenButtonsInFooterCol3[2]->setVisible(checked);

            qwMedLax_Ext_hidden->setMaximumHeight(visible_size_max);
            qwMedLax_Ext_hidden->setVisible(checked);
            qwLatLax_Ext_hidden->setMaximumHeight(visible_size_max);
            qwLatLax_Ext_hidden->setVisible(checked);

            qwMedLax_Ext->setMaximumHeight(0);
            qwMedLax_Ext->setVisible(!checked);
            qwLatLax_Ext->setMaximumHeight(0);
            qwLatLax_Ext->setVisible(!checked);

            qwMedLax_Flex_hidden->setMaximumHeight(visible_size_max);
            qwMedLax_Flex_hidden->setVisible(checked);
            qwLatLax_Flex_hidden->setMaximumHeight(visible_size_max);
            qwLatLax_Flex_hidden->setVisible(checked);

            qwMedLax_Flex->setMaximumHeight(0);
            qwMedLax_Flex->setVisible(!checked);

            qwLatLax_Flex->setMaximumHeight(0);
            qwLatLax_Flex->setVisible(!checked);

            //            col3_btn_left->setMaximumHeight(visible_size_max);
            //            col3_btn_left->setVisible(checked);
            //            col3_btn_leftf->setMaximumHeight(visible_size_max);
            //            col3_btn_leftf->setVisible(checked);
            //            col3_btn_right->setMaximumHeight(visible_size_max);
            //            col3_btn_right->setVisible(checked);
            //            col3_btn_rightf->setMaximumHeight( visible_size_max);
            //            col3_btn_rightf->setVisible(checked);
        }
        else
        {
            for (QPushButton* btn : hiddenButtonsInHeader){
                btn->setMaximumHeight(0);
                btn->setVisible(false);
            }
            for (QPushButton* btn : hiddenButtonsInFooter){
                btn->setMaximumHeight(0);
                btn->setVisible(false);
            }
            hiddenButtonsInHeaderCol3[3]->setVisible(false);
            hiddenButtonsInHeaderCol3[2]->setVisible(false);
            hiddenButtonsInFooterCol3[3]->setVisible(false);
            hiddenButtonsInFooterCol3[2]->setVisible(false);
            qwMedLax_Ext_hidden->setMaximumHeight(0);
            qwMedLax_Ext_hidden->setVisible(!checked);
            qwLatLax_Ext_hidden->setMaximumHeight(0);
            qwLatLax_Ext_hidden->setVisible(!checked);

            qwMedLax_Ext->setMaximumHeight(visible_size_max);
            qwMedLax_Ext->setVisible(true);
            qwLatLax_Ext->setMaximumHeight(visible_size_max);
            qwLatLax_Ext->setVisible(true);

            qwMedLax_Flex_hidden->setMaximumHeight(0);
            qwMedLax_Flex_hidden->setVisible(!checked);
            qwLatLax_Flex_hidden->setMaximumHeight(0);
            qwLatLax_Flex_hidden->setVisible(!checked);

            qwMedLax_Flex->setMaximumHeight(visible_size_max);
            qwMedLax_Flex->setVisible(true);

            qwLatLax_Flex->setMaximumHeight(visible_size_max);
            qwLatLax_Flex->setVisible(true);

            //            col3_btn_left->setMaximumHeight(0);
            //            col3_btn_left->setVisible(!checked);
            //            col3_btn_leftf->setMaximumHeight(0);
            //            col3_btn_leftf->setVisible(!checked);
            //            col3_btn_right->setMaximumHeight(0);
            //            col3_btn_right->setVisible(!checked);
            //            col3_btn_rightf->setMaximumHeight( 0);
            //            col3_btn_rightf->setVisible(!checked);
        }
    }); */




//added by athiyaman
 int visible_size_max = QWIDGETSIZE_MAX;

        for (QPushButton* btn : hiddenButtonsInHeader){
            btn->setMaximumHeight(visible_size_max);
            btn->setVisible(Qt::Checked);
        }
			
		 
        for (QPushButton* btn : hiddenButtonsInFooter){
            btn->setMaximumHeight(visible_size_max);
									   
			 
														   
										 
            btn->setVisible(Qt::Checked);
        }
        hiddenButtonsInHeaderCol3[3]->setVisible(Qt::Checked);
        hiddenButtonsInHeaderCol3[2]->setVisible(Qt::Checked);
        hiddenButtonsInFooterCol3[3]->setVisible(Qt::Checked);
        hiddenButtonsInFooterCol3[2]->setVisible(Qt::Checked);
													 
													  
													 
													  

      //  qwMedLax_Ext_hidden->setMaximumHeight(visible_size_max);
          qwMedLax_Ext_hidden->setVisible(Qt::Checked);
     //   qwLatLax_Ext_hidden->setMaximumHeight(visible_size_max);
          qwLatLax_Ext_hidden->setVisible(Qt::Checked);

        qwMedLax_Ext->setMaximumHeight(0);
        qwMedLax_Ext->setVisible(!Qt::Checked);
        qwLatLax_Ext->setMaximumHeight(0);
        qwLatLax_Ext->setVisible(!Qt::Checked);

//        qwMedLax_Flex_hidden->setMaximumHeight(visible_size_max);
          qwMedLax_Flex_hidden->setVisible(Qt::Checked);
//        qwLatLax_Flex_hidden->setMaximumHeight(visible_size_max);
          qwLatLax_Flex_hidden->setVisible(Qt::Checked);

        qwMedLax_Flex->setMaximumHeight(0);
        qwMedLax_Flex->setVisible(!Qt::Checked);

        qwLatLax_Flex->setMaximumHeight(0);
        qwLatLax_Flex->setVisible(!Qt::Checked);












    //Main grid layout
    QGridLayout*  qglMain = new QGridLayout;
    qglMain->setContentsMargins(0,0,0,0);
    qglMain->setObjectName("Main_gridLayout");
    qglMain->addWidget(frame_rightpanel, 0, 1);
    qglMain->addWidget(frame_leftpanel, 0, 0);
    this->setLayout(qglMain);



    connect(m_qtableviewGapBal->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &GapBalancingUI::onTableClicked);

    connect(m_qpbshowcut , &QPushButton::clicked , this , &GapBalancingUI::on_cutIcon_clicked);


//    emit signalGapBalModeSelection(0);


}

void GapBalancingUI::on_cutIcon_clicked()
{
       SPDLOG_INFO("Cut icon is clicked  ");

    qDebug() << "Cut icon is clicked" <<index_cut;
    index_cut ++;
    emit signal_forCut_toInterface(index_cut);

}

void GapBalancingUI::loadTableViewMenu(QTableView *tableView, QStandardItemModel *model,
                                       const QVector<QString> &tableItem)
{
    SPDLOG_INFO("loadTableViewMenu  ");

    model->setRowCount(3);
    model->setColumnCount(1);

    QStandardItem* item1  = new QStandardItem("Extension Gap Balancing");
    QStandardItem* item2  = new QStandardItem("Flexion Gap Balancing");

    model->setItem(0,0,item1);
    model->setItem(2,0,item2);


//    parvathy
    for (int i=1; i<3 ;i=i+2)
    {
//        QStandardItem* lineImage = new QStandardItem;
//        QString imagePath = ":/icons/blankrowimage_1.PNG";
//        QImage image(imagePath);

//        int thumbSize = /*rowht*/20;

//        // Scale the image based on the dynamically determined thumbnail size
//        QPixmap scaledPixmap = QPixmap::fromImage(image).scaled(QSize(thumbSize, thumbSize),
//                                                                Qt::KeepAspectRatio);
//        lineImage->setData(QVariant(scaledPixmap), Qt::DecorationRole);
//        model->setItem(i , 0, lineImage);


    }
    tableView->setModel(model);

//    //setting checkpoint as default selected items for F/T
//    QModelIndex firstIndex = model->index(0, 0); // First row, first column
//    if (firstIndex.isValid())
//    {
//        QItemSelectionModel *selectionModel = tableView->selectionModel();
//        selectionModel->setCurrentIndex(firstIndex, QItemSelectionModel::Select);
//    }

    //hiding aamir

    tableView->setRowHidden(0, true);
    tableView->setRowHidden(1, true);
    tableView->setRowHidden(2, true);

}
void GapBalancingUI::setTableViewAppearance(QTableView *tableView)
{
     SPDLOG_INFO("setTableViewAppearance");
    tableView->setShowGrid(false);
    tableView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    tableView->horizontalHeader()->setVisible(false);
    tableView->verticalHeader()->setVisible(false);
    tableView->horizontalHeader()->setStretchLastSection(true);

    //adjust height to show full contents
    tableView->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
    tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void GapBalancingUI::makeInvisible(QPushButton* qpb)
{
    qpb->setVisible(false);
}

//void GapBalancingUI::setGridLayoutInHeader(QGridLayout* g,int x,int y)
//{
//    QGridLayout* child = new QGridLayout;
//    col1_btn_up = new QPushButton;
//    col1_btn_up->setIcon(QIcon(":/icons/up_arrow.png"));
//    col1_btn_left = new QPushButton;
//    col1_btn_left->setIcon(QIcon(":/icons/left_rotate.png"));
//    col1_btn_right = new QPushButton;
//    col1_btn_right->setIcon(QIcon(":/icons/right_rotate.png"));
//    col1_btn_down = new QPushButton;
//    col1_btn_down->setIcon(QIcon(":/icons/down_arrow.png"));
//    child->addWidget(col1_btn_up,0,1,1,1);
//    child->addWidget(col1_btn_down,2,1,1,1);
//    child->addWidget(col1_btn_left,1,0,1,1);
//    child->addWidget(col1_btn_right,1,2,1,1);

//    QSizePolicy sizePolicy3(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
//    sizePolicy3.setHorizontalStretch(0);
//    sizePolicy3.setVerticalStretch(0);
//    sizePolicy3.setRetainSizeWhenHidden(true);
//    //styling of buttons
//    for(QPushButton* btn : {col1_btn_up,col1_btn_down,col1_btn_left,col1_btn_right})
//    {
//        //btn->setFixedSize(50,50);
//        btn->setSizePolicy(sizePolicy3);
//        btn->setVisible(false);
//        hiddenButtonsInHeader.append(btn);
//    }

//    g->addLayout(child,x,y,1,1);
//}

//specifically for column 3 where all the buttons need not be shown
//void GapBalancingUI::setGridLayoutInHeaderCol3(QGridLayout* g,int x,int y)
//{
//    QGridLayout* child = new QGridLayout;
//    QPushButton* col1_btn_up = new QPushButton;
//    col1_btn_up->setIcon(QIcon(":/icons/up_arrow.png"));
//    col1_btn_up->setVisible(false);
//    col1_btn_up->setMaximumHeight(0);
//    QPushButton* col1_btn_left = new QPushButton;
//    col1_btn_left->setIcon(QIcon(":/icons/left_rotate.png"));
//    QPushButton* col1_btn_right = new QPushButton;
//    col1_btn_right->setIcon(QIcon(":/icons/right_rotate.png"));
//    QPushButton* col1_btn_down = new QPushButton;
//    col1_btn_down->setMaximumHeight(0);

//    col1_btn_down->setIcon(QIcon(":/icons/down_arrow.png"));
//    child->addWidget(col1_btn_up,0,1,1,1);
//    child->addWidget(col1_btn_down,2,1,1,1);
//    child->addWidget(col1_btn_left,1,0,1,1);
//    child->addWidget(col1_btn_right,1,2,1,1);

//    QSizePolicy sizePolicy3(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
//    sizePolicy3.setHorizontalStretch(0);
//    sizePolicy3.setVerticalStretch(0);
//    sizePolicy3.setRetainSizeWhenHidden(true);
//    //styling of buttons
//    for(QPushButton* btn : {col1_btn_up,col1_btn_down,col1_btn_left,col1_btn_right})
//    {
//        //btn->setFixedSize(50,50);
//        btn->setSizePolicy(sizePolicy3);
//        btn->setVisible(false);
//        hiddenButtonsInHeaderCol3.append(btn);
//    }

//    g->addLayout(child,x,y,1,1);
//}

//void GapBalancingUI::setGridLayoutInFooter(QGridLayout *g, int x, int y)
//{
//    QGridLayout* child = new QGridLayout;
//    QPushButton* col1_btn_up = new QPushButton;
//    col1_btn_up->setIcon(QIcon(":/icons/up_arrow.png"));
//    col1_btn_up->setStyleSheet("QIcon {border:2px white;}");
//    QPushButton* col1_btn_left = new QPushButton;
//    col1_btn_left->setIcon(QIcon(":/icons/left_rotate_tib.png"));
//    QPushButton* col1_btn_right = new QPushButton;
//    col1_btn_right->setIcon(QIcon(":/icons/right_rotate_tib.png"));
//    QPushButton* col1_btn_down = new QPushButton;
//    col1_btn_down->setIcon(QIcon(":/icons/down_arrow.png"));
//    child->addWidget(col1_btn_up,0,1,1,1);
//    child->addWidget(col1_btn_down,2,1,1,1);
//    child->addWidget(col1_btn_left,1,0,1,1);
//    child->addWidget(col1_btn_right,1,2,1,1);

//    QSizePolicy sizePolicy3(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
//    sizePolicy3.setHorizontalStretch(0);
//    sizePolicy3.setVerticalStretch(0);
//    sizePolicy3.setRetainSizeWhenHidden(true);
//    //styling of buttons
//    for(QPushButton* btn : {col1_btn_up,col1_btn_down,col1_btn_left,col1_btn_right})
//    {
//        //btn->setFixedSize(50,50);
//        btn->setSizePolicy(sizePolicy3);
//        btn->setVisible(false);
//        hiddenButtonsInFooter.append(btn);
//    }
//    g->addLayout(child,x,y,1,1);
//}

//void GapBalancingUI::setGridLayoutInFooterCol3(QGridLayout* g,int x,int y)
//{
//    QGridLayout* child = new QGridLayout;
//    QPushButton* col1_btn_up = new QPushButton;
//    col1_btn_up->setIcon(QIcon(":/icons/up_arrow.png"));
//    col1_btn_up->setVisible(false);
//    col1_btn_up->setMaximumHeight(0);
//    QPushButton* col1_btn_left = new QPushButton;
//    col1_btn_left->setIcon(QIcon(":/icons/left_rotate_tib.png"));
//    QPushButton* col1_btn_right = new QPushButton;
//    col1_btn_right->setIcon(QIcon(":/icons/right_rotate_tib.png"));
//    QPushButton* col1_btn_down = new QPushButton;
//    col1_btn_down->setMaximumHeight(0);

//    col1_btn_down->setIcon(QIcon(":/icons/down_arrow.png"));
//    child->addWidget(col1_btn_up,0,1,1,1);
//    child->addWidget(col1_btn_down,2,1,1,1);
//    child->addWidget(col1_btn_left,1,0,1,1);
//    child->addWidget(col1_btn_right,1,2,1,1);

//    QSizePolicy sizePolicy3(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
//    sizePolicy3.setHorizontalStretch(0);
//    sizePolicy3.setVerticalStretch(0);
//    sizePolicy3.setRetainSizeWhenHidden(true);
//    //styling of buttons
//    for(QPushButton* btn : {col1_btn_up,col1_btn_down,col1_btn_left,col1_btn_right})
//    {
//        //btn->setFixedSize(50,50);
//        btn->setSizePolicy(sizePolicy3);
//        btn->setVisible(false);
//        hiddenButtonsInFooterCol3.append(btn);
//    }

//    g->addLayout(child,x,y,1,1);
//}

void GapBalancingUI::view1()
{

//    QString col1_openglw = QDir::currentPath() + QDir::separator() + "BoneModel" + QDir::separator() + "FemurModel.stl";

//    if (!QFile::exists(col1_openglw)) {
//        qDebug() << "STL file NOT found at:" << col1_openglw;
//        return;
//    }

//    // Read STL
//    vtkSmartPointer<vtkSTLReader> reader = vtkSmartPointer<vtkSTLReader>::New();
//    reader->SetFileName(col1_openglw.toStdString().c_str());
//    reader->Update();

//    //smoother
//    vtkSmartPointer<vtkSmoothPolyDataFilter> smoother = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
//    smoother->SetInputConnection(reader->GetOutputPort());
//    smoother->SetNumberOfIterations(50);   // Increase for more smoothing
//    smoother->SetRelaxationFactor(0.1);    // Controls how strong the smoothing is (0-1)
//    smoother->FeatureEdgeSmoothingOff();
//    smoother->BoundarySmoothingOn();
//    smoother->Update();

//    // Mapper
//    vtkSmartPointer<vtkOpenGLPolyDataMapper> mapper = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
//    mapper->SetInputConnection(smoother->GetOutputPort());
//    mapper->SetScalarVisibility(false);

//    // Actor
//    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
//    actor->SetMapper(mapper);

//    // Renderer & window
//    vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
//    renderer->AddActor(actor);
//    renderer->SetBackground(0.1, 0.2, 0.3);  // Nice dark background
//    renderer->ResetCamera();

//    vtkSmartPointer<vtkGenericOpenGLRenderWindow> renderWindow = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
//    renderWindow->AddRenderer(renderer);

//    m_pvtkwExtension->SetRenderWindow(renderWindow);
}

void GapBalancingUI::view2()
{
//    // Set up STL file path
//    QString col2_openglw = QDir::currentPath() + QDir::separator() + "BoneModel" + QDir::separator() + "TibiaModel.stl";

//    if (!QFile::exists(col2_openglw)) {
//        qDebug() << "STL file NOT found at:" << col2_openglw;
//        return;
//    }

//    // Read STL
//    vtkSmartPointer<vtkSTLReader> reader_col2 = vtkSmartPointer<vtkSTLReader>::New();
//    reader_col2->SetFileName(col2_openglw.toStdString().c_str());
//    reader_col2->Update();

//    // Optional smoother
//    vtkSmartPointer<vtkSmoothPolyDataFilter> smoother_col2 = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
//    smoother_col2->SetInputConnection(reader_col2->GetOutputPort());
//    smoother_col2->SetNumberOfIterations(50);   // Increase for more smoothing
//    smoother_col2->SetRelaxationFactor(0.1);    // Controls how strong the smoothing is (0-1)
//    smoother_col2->FeatureEdgeSmoothingOff();
//    smoother_col2->BoundarySmoothingOn();
//    smoother_col2->Update();

//    // Mapper
//    vtkSmartPointer<vtkOpenGLPolyDataMapper> mapper_col2 = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
//    mapper_col2->SetInputConnection(smoother_col2->GetOutputPort());
//    mapper_col2->SetScalarVisibility(false);

//    // Actor
//    vtkSmartPointer<vtkActor> actor_col2 = vtkSmartPointer<vtkActor>::New();
//    actor_col2->SetMapper(mapper_col2);

//    // Renderer & window
//    vtkSmartPointer<vtkRenderer> renderer_col2 = vtkSmartPointer<vtkRenderer>::New();
//    renderer_col2->AddActor(actor_col2);
//    renderer_col2->SetBackground(0.1, 0.2, 0.3);  // Nice dark background
//    renderer_col2->ResetCamera();

//    vtkSmartPointer<vtkGenericOpenGLRenderWindow> renderWindow_col2 = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
//    renderWindow_col2->AddRenderer(renderer_col2);
//    m_pvtkwFlexion->SetRenderWindow(renderWindow_col2);
}

void GapBalancingUI::view3()
{
//    // Set up STL file path
//    QString col3_openglw = QDir::currentPath() + QDir::separator() + "BoneModel" + QDir::separator() + "TibiaModel.stl";

//    if (!QFile::exists(col3_openglw)) {
//        qDebug() << "STL file NOT found at:" << col3_openglw;
//        return;
//    }

//    // Read STL
//    vtkSmartPointer<vtkSTLReader> reader_col3 = vtkSmartPointer<vtkSTLReader>::New();
//    reader_col3->SetFileName(col3_openglw.toStdString().c_str());
//    reader_col3->Update();

//    // Optional smoother
//    vtkSmartPointer<vtkSmoothPolyDataFilter> smoother_col3 = vtkSmartPointer<vtkSmoothPolyDataFilter>::New();
//    smoother_col3->SetInputConnection(reader_col3->GetOutputPort());
//    smoother_col3->SetNumberOfIterations(50);   // Increase for more smoothing
//    smoother_col3->SetRelaxationFactor(0.1);    // Controls how strong the smoothing is (0-1)
//    smoother_col3->FeatureEdgeSmoothingOff();
//    smoother_col3->BoundarySmoothingOn();
//    smoother_col3->Update();

//    // Mapper
//    vtkSmartPointer<vtkOpenGLPolyDataMapper> mapper_col3 = vtkSmartPointer<vtkOpenGLPolyDataMapper>::New();
//    mapper_col3->SetInputConnection(smoother_col3->GetOutputPort());
//    mapper_col3->SetScalarVisibility(false);

//    // Actor
//    vtkSmartPointer<vtkActor> actor_col3 = vtkSmartPointer<vtkActor>::New();
//    actor_col3->SetMapper(mapper_col3);

//    // Renderer & window
//    vtkSmartPointer<vtkRenderer> renderer_col3 = vtkSmartPointer<vtkRenderer>::New();
//    renderer_col3->AddActor(actor_col3);
//    renderer_col3->SetBackground(0.1, 0.2, 0.3);  // Nice dark background
//    renderer_col3->ResetCamera();

//    vtkSmartPointer<vtkGenericOpenGLRenderWindow> renderWindow_col3 = vtkSmartPointer<vtkGenericOpenGLRenderWindow>::New();
//    renderWindow_col3->AddRenderer(renderer_col3);
//    m_pvtkwLateral->SetRenderWindow(renderWindow_col3);

}

void GapBalancingUI::onTableClicked(const QModelIndex &index1)
{
     SPDLOG_INFO("onTableClicked");
//    int index = index1.row();
//    //ignore index of blank rows(odd rows)
//    if (index % 2 == 0) //annot items are at even indexes(0,2,4..)
//    {
//        index = index / 2;
//    }
//	qDebug()<<"selected table index : "<<index;// + 1;
//    QString currentItemText = "";
//    switch(index){
//    case 0:{
//        currentItemText = "Extension Gap Balancing";
//        break;
//    }
//    case 1:{
//        currentItemText = "Flexion Gap Balancing";
//        break;
//    }
//    }
//    eventlogger->info("GapBalancing - {}",  currentItemText.toStdString());
//    eventlogger->flush();

    emit signalGapBalModeSelection(0);
}

void GapBalancingUI::slotNextEvent(const int &indexRow)
{
    SPDLOG_INFO("Entered slotNextEvent in GapBalancingUI");
    qDebug() <<"Entered slotNextEvent in GapBalancingUI";
    int i;
    QModelIndex nextIndex;
    for(i=indexRow;i<=2;i+=2){
        nextIndex = model_gapbal->index(i,0);
        if(!m_objCustomTableView->m_captureIndexes.contains(nextIndex)){
            break;
        }
    }
    if(i == 4){
        emit goToResection();
    }else {
        m_qtableviewGapBal->selectionModel()->setCurrentIndex(nextIndex, QItemSelectionModel::SelectCurrent);
        onTableClicked(m_qtableviewGapBal->selectionModel()->currentIndex());
    }
}

void GapBalancingUI::slotBackEvent(const int &indexRow)
{
     SPDLOG_INFO("Entered slotBackEvent in GapBalancingUI");
    int i;
    QModelIndex nextIndex;
    for(i=indexRow;i>=0;i-=2){
        nextIndex = model_gapbal->index(i,0);
        if(!m_objCustomTableView->m_captureIndexes.contains(nextIndex)){
            break;
        }
    }
    if(i < 0){
        emit goToInitialGap();
    }else{
        m_qtableviewGapBal->selectionModel()->setCurrentIndex(nextIndex, QItemSelectionModel::SelectCurrent);
        onTableClicked(m_qtableviewGapBal->selectionModel()->currentIndex());
    }
}
