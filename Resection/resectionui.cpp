#include "resectionui.h"

ResectionUI::ResectionUI(QWidget *parent) : QWidget(parent)
{

    qDebug() << "Resection UI class constructor called";
    SPDLOG_INFO("Inside ResectionUI class");
    //left panel


    m_qlabelMLeft= new QLabel("M", this);
    m_qlabelMLeft->setObjectName("labelML");
    m_qlabelMLeft->setAlignment(Qt::AlignCenter);
    m_qlabelMLeft->setMinimumWidth(80);
    m_qlabelMLeft->setMinimumHeight(30);
    m_qlabelMLeft->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    m_qlabelMTLeftVal= new QLabel("0", this);
    m_qlabelMTLeftVal->setObjectName("label_VarValValue");
    m_qlabelMTLeftVal->setMinimumWidth(80);
    m_qlabelMTLeftVal->setMinimumHeight(30);
    m_qlabelMTLeftVal->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);



    QVBoxLayout *m_qvblMLeft = new QVBoxLayout;
    m_qvblMLeft->setContentsMargins(0,0,0,0);
    // m_qvblMLeft->addLayout(m_qhblMLeft);
    //    m_qvblMLeft->addWidget(m_qlabelMLeftVal);
    m_qvblMLeft->addWidget(m_qlabelMLeft);
    m_qvblMLeft->addWidget(m_qlabelMTLeftVal);


    m_qlabelLLeft= new QLabel("L", this);
    m_qlabelLLeft->setObjectName("labelML");
    m_qlabelLLeft->setAlignment(Qt::AlignCenter);
    m_qlabelLLeft->setMinimumWidth(80);
    m_qlabelLLeft->setMinimumHeight(30);
    m_qlabelLLeft->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_qlabelLTLeftVal= new QLabel("0", this);
    m_qlabelLTLeftVal->setObjectName("label_VarValValue");
    m_qlabelLTLeftVal->setMinimumWidth(80);
    m_qlabelLTLeftVal->setMinimumHeight(30);
    m_qlabelLTLeftVal->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);



    QVBoxLayout *m_qvblLLeft = new QVBoxLayout;
    m_qvblLLeft->setContentsMargins(0,0,0,0);
    // m_qvblLLeft->addLayout(m_qhblLLeft);
    //    m_qvblLLeft->addWidget(m_qlabelLLeftVal);
    m_qvblLLeft->addWidget(m_qlabelLLeft);
    m_qvblLLeft->addWidget(m_qlabelLTLeftVal);


    m_qlabelVarus= new QLabel("Planned Varus", this);
    m_qlabelVarus->setMinimumWidth(80);
    m_qlabelVarus->setMaximumHeight(30);
    m_qlabelVarusVal= new QLabel("0.0\302\260", this);
    m_qlabelVarusVal->setObjectName("label_VarValValue");

    m_qlabelDynamicVarus= new QLabel("Varus", this);
    //m_qlabelDynamicVarus->setObjectName("labelMLGreen");
    m_qlabelDynamicVarus->setMinimumWidth(80);
    m_qlabelDynamicVarus->setMaximumHeight(30);
    m_qlabelDynamicVarusVal= new QLabel("0.0\302\260", this);
    m_qlabelDynamicVarusVal->setObjectName("label_VarValValue");

    QHBoxLayout *m_qhblVarus = new QHBoxLayout;
    m_qhblVarus->setContentsMargins(0,0,0,0);
    m_qhblVarus->addWidget(m_qlabelVarus);
    m_qhblVarus->addWidget(m_qlabelVarusVal);

    QHBoxLayout *m_qhblDynamicVarus = new QHBoxLayout;
    m_qhblDynamicVarus->setContentsMargins(0,0,0,0);
    m_qhblDynamicVarus->addWidget(m_qlabelDynamicVarus);
    m_qhblDynamicVarus->addWidget(m_qlabelDynamicVarusVal);

    QVBoxLayout *m_qhblAllVarus = new QVBoxLayout;
    m_qhblAllVarus->setContentsMargins(0,0,0,0);
    //m_qhblAllVarus->addLayout(m_qhblVarus);
    m_qhblAllVarus->addLayout(m_qhblDynamicVarus);

    m_qvtkLeftWidget= new QVTKOpenGLWidget(this);

    m_qglLeftGrid= new QGridLayout;
    m_qglLeftGrid->setSpacing(3);
    m_qglLeftGrid->setContentsMargins(0, 0, 0, 0);
    m_qglLeftGrid->addLayout(m_qhblAllVarus,0,0,1,1,Qt::AlignTop | Qt::AlignCenter);
    m_qglLeftGrid->addWidget(m_qlabelMTLeftVal, 5, 0, 1, 1, Qt::AlignLeft  | Qt::AlignCenter);
    m_qglLeftGrid->addWidget(m_qlabelLTLeftVal, 5, 0, 1, 1, Qt::AlignRight | Qt::AlignCenter);

    m_qlabelMTLeftVal->raise();

    m_qlabelMRight= new QLabel("M", this);
    m_qlabelMRight->setObjectName("labelML");
    m_qlabelMRight->setAlignment(Qt::AlignCenter);
    m_qlabelMRight->setMinimumWidth(80);
    m_qlabelMRight->setMinimumHeight(30);
    m_qlabelMRight->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_qlabelMTRightVal= new QLabel("0", this);
    m_qlabelMTRightVal->setObjectName("label_VarValValue");
    m_qlabelMTRightVal->setMinimumWidth(80);
    m_qlabelMTRightVal->setMinimumHeight(30);
    m_qlabelMTRightVal->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);


    QVBoxLayout *m_qvblMRight = new QVBoxLayout;
    m_qvblMRight->setContentsMargins(0,0,0,0);
    //    m_qvblMRight->addWidget(m_qlabelMRightVal);
    m_qvblMRight->addWidget(m_qlabelMRight);
    m_qvblMRight->addWidget(m_qlabelMTRightVal);

    m_qlabelLTRightVal= new QLabel("0", this);
    m_qlabelLTRightVal->setObjectName("label_VarValValue");
    m_qlabelLTRightVal->setMinimumWidth(80);
    m_qlabelLTRightVal->setMinimumHeight(30);
    m_qlabelLTRightVal->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_qlabelLRight= new QLabel("L", this);
    m_qlabelLRight->setObjectName("labelML");
    m_qlabelLRight->setAlignment(Qt::AlignCenter);
    m_qlabelLRight->setMinimumWidth(80);
    m_qlabelLRight->setMinimumHeight(30);
    m_qlabelLRight->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);






    QVBoxLayout *m_qvblLRight = new QVBoxLayout;
    m_qvblLRight->setContentsMargins(0,0,0,0);

    //    m_qvblLRight->addWidget(m_qlabelLRightVal);
    m_qvblLRight->addWidget(m_qlabelLRight);
    m_qvblLRight->addWidget(m_qlabelLTRightVal);

    m_qlabelFlexion= new QLabel("Planned Flexion", this);
    m_qlabelFlexion->setMinimumWidth(80);
    m_qlabelFlexion->setMaximumHeight(30);
    m_qlabelFlexionVal= new QLabel("0.0\302\260", this);
    m_qlabelFlexionVal->setObjectName("label_VarValValue");

    m_qlabelDynamicFlexion= new QLabel("Flexion", this);
    //m_qlabelDynamicFlexion->setObjectName("labelMLGreen");
    m_qlabelDynamicFlexion->setMinimumWidth(80);
    m_qlabelDynamicFlexion->setMaximumHeight(30);
    m_qlabelDynamicFlexionVal= new QLabel("0.0\302\260", this);
    m_qlabelDynamicFlexionVal->setObjectName("label_VarValValue");

    QHBoxLayout *m_qhblFlexion = new QHBoxLayout;
    m_qhblFlexion->setContentsMargins(0,0,0,0);
    m_qhblFlexion->addWidget(m_qlabelFlexion);
    m_qhblFlexion->addWidget(m_qlabelFlexionVal);

    QHBoxLayout *m_qhblDynamicFlexion = new QHBoxLayout;
    m_qhblDynamicFlexion->setContentsMargins(0,0,0,0);
    m_qhblDynamicFlexion->addWidget(m_qlabelDynamicFlexion);
    m_qhblDynamicFlexion->addWidget(m_qlabelDynamicFlexionVal);

    QVBoxLayout *m_qhblAllFlexion = new QVBoxLayout;
    m_qhblAllFlexion->setContentsMargins(0,0,0,0);
    //m_qhblAllFlexion->addLayout(m_qhblFlexion);
    m_qhblAllFlexion->addLayout(m_qhblDynamicFlexion);

    QLabel *m_qlabelBlank = new QLabel(this);
    m_qlabelBlank->setMinimumWidth(80);
    m_qlabelBlank->setMinimumHeight(30);
    m_qlabelBlank->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    m_qvtkRightWidget= new QVTKOpenGLWidget(this);

    m_qglRightGrid= new QGridLayout;
    m_qglRightGrid->setSpacing(3);
    m_qglRightGrid->setContentsMargins(0, 0, 0, 0);

    m_qglRightGrid->addLayout(m_qhblAllFlexion,0,0,1,1,Qt::AlignTop | Qt::AlignCenter);
    m_qglRightGrid->addWidget(m_qlabelBlank,5,0,1,1,Qt::AlignCenter | Qt::AlignCenter);
    //m_qglRightGrid->addLayout(m_qvblLRight,1,2,3,1,Qt::AlignCenter | Qt::AlignRight);

    m_qlabelRMSE = new QLabel("RMSE: 0.0", this);
    //m_qlabelRMSE->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    m_qlabelRMSE->setMinimumWidth(80);
    m_qlabelRMSE->setMaximumHeight(30);
    m_qlabelRMSE->setAlignment(Qt::AlignCenter);
    m_qlabelRMSE ->setVisible(true);

    QFrame *separator = new QFrame();
    separator->setFrameShape(QFrame::VLine);
    separator->setFrameShadow(QFrame::Sunken);
    separator->setLineWidth(0.5);
    separator->setStyleSheet("background-color: rgb(51, 51, 51);");

    QHBoxLayout *leftLayout = new QHBoxLayout;
    leftLayout->setSpacing(0);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->addLayout(m_qglLeftGrid);
    leftLayout->addWidget(separator);
    leftLayout->addLayout(m_qglRightGrid);


    QVBoxLayout *leftLayoutFull = new QVBoxLayout;
    leftLayoutFull->setSpacing(5);
    leftLayoutFull->setContentsMargins(0, 0, 0, 0);
    leftLayoutFull->addLayout(leftLayout);
    leftLayoutFull->addWidget(m_qlabelRMSE, Qt::AlignCenter);

    //right panel
    m_objCustomTableView = new CustomTableView(CustomTableView::TypeB);

    m_qtableviewResection = new QTableView;
    m_qtableviewResection->setStyleSheet("QTableView { background-color: transparent; font-size:20px; font-family-Inter; font-weight:normal; border-color:transparent;}"
                                         "QTableView::item:hover { "
                                         "  background-color:transparent;  border-color:transparent;" // Hover color
                                         "} "
                                         "QTableView::item {    background-color: transparent; border-color:transparent;} "
                                         "QTableView::item:hover {  background-color: transparent; border-color:transparent;} "
                                         "QTableView::item:selected { "
                                         "    background-color: transparent;  border-color:transparent;"  // Selection color
                                         "}");
    m_qtableviewResection->setSelectionMode(QAbstractItemView::SingleSelection);

    m_qtableviewResection->setFixedHeight(200);



    QLabel *m_qlabelInput= new QLabel(this);
    m_qlabelInput->setText("Posterior depth :");
    m_qlabelInput->setAlignment(Qt::AlignRight);

    m_inputLine = new QLineEdit(this);
    m_inputLine->setText("0.00"); // Pre-filled text
    m_inputLine->setAlignment(Qt::AlignLeft); // keep cursor at start
    m_inputLine->setCursorPosition(0);
    m_inputLine->setFixedWidth(80);

    QDoubleValidator* validator = new QDoubleValidator(this);
    validator->setNotation(QDoubleValidator::StandardNotation);
    validator->setDecimals(2); // Optional: limit to 2 decimal places
    m_inputLine->setValidator(validator);

    QLabel *m_qlabelmm= new QLabel(this);
    m_qlabelmm->setText("mm");
    m_qlabelmm->setAlignment(Qt::AlignLeft);
    m_inputLine->setFixedWidth(80);

   /* QWidget **/inputBoxContainer = new QWidget(this);
    /*QHBoxLayout**/ qhblInputBox = new QHBoxLayout(inputBoxContainer);
    qhblInputBox->addWidget(m_qlabelInput);
    qhblInputBox->addWidget(m_inputLine);
    qhblInputBox->addWidget(m_qlabelmm);
    qhblInputBox->setAlignment(Qt::AlignLeft);
    inputBoxContainer->setVisible(false);

    connect(m_inputLine, &QLineEdit::editingFinished, this, [=](){
        QString finalInput = m_inputLine->text();
        qDebug() << "Final input:" << finalInput;
        emit signalPosGap(finalInput);
    });




    m_resectionCheckpointBtn = new QPushButton ("Checkpoint Verfication", this);
    m_resectionCheckpointBtn->setObjectName("nextButtonreg");
    m_resectionCheckpointBtn->setVisible(true);

    m_rmseLabel = new QLabel("RMSE: 0.00 mm", this);   // <-- add this
    m_rmseLabel->setAlignment(Qt::AlignCenter);  // optional
    m_rmseLabel->setVisible(true);

    QHBoxLayout* qhblCheckPtBox = new QHBoxLayout;
    qhblCheckPtBox->addWidget(m_resectionCheckpointBtn);
    qhblCheckPtBox->addWidget(m_rmseLabel);

    m_resectionVerifyBtn = new QPushButton ("Plane Verification", this);
    m_resectionVerifyBtn->setObjectName("nextButtonreg");
    m_resectionVerifyBtn->setVisible(true);

    m_resectionResetBtn = new QPushButton ("Reset Resection", this);
    m_resectionResetBtn->setObjectName("nextButtonreg");
    m_resectionResetBtn->setVisible(true);

    QHBoxLayout* qhblVeifyResetBtn = new QHBoxLayout;
    qhblVeifyResetBtn->addWidget(m_resectionVerifyBtn);
    qhblVeifyResetBtn->addWidget(m_resectionResetBtn);

    m_axisBtntoggle = new QPushButton(this);
    m_axisBtntoggle->setIcon(QIcon(":/icons/axisbutton.png"));
    m_axisBtntoggle->setIconSize(QSize(50, 50));
    // m_axisBtntoggle->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    m_axisBtntoggle->setFlat(true);
    m_axisBtntoggle->setVisible(true);

    m_boneopacBtnToggle = new QPushButton(this);
    m_boneopacBtnToggle->setIcon(QIcon(":/icons/bone_opacity.png"));
    m_boneopacBtnToggle->setIconSize(QSize(40, 40));
    m_boneopacBtnToggle->setFlat(true);
    m_boneopacBtnToggle->setVisible(true);

    m_boneopacBtnToggle->setStyleSheet(
                "QPushButton { "
                "   border: 2px solid white; "
                "   border-radius: 8px; "      // rounded corners
                "   padding: 5px; "
                "} "

                );


    QHBoxLayout* qhblAxisOpacity = new QHBoxLayout();
    qhblAxisOpacity->setSpacing(50); // space between buttons
    qhblAxisOpacity->addStretch();   // center alignment
    qhblAxisOpacity->addWidget(m_axisBtntoggle);
    qhblAxisOpacity->addWidget(m_boneopacBtnToggle);
    qhblAxisOpacity->addStretch();


    m_qpbBack = new QPushButton("Back");
    m_qpbNext = new QPushButton("Next");
    m_qpbBack->setObjectName("backButtonreg");
    m_qpbNext->setObjectName("nextButtonreg");

    m_qpbBack->setCheckable(true);
    m_qpbNext->setCheckable(true);

    m_qpbBack->setShortcut(QKeySequence(Qt::Key_B));
    m_qpbNext->setShortcut(QKeySequence(Qt::Key_N));

    QVBoxLayout* qvblVerify = new QVBoxLayout();
    qvblVerify->addLayout(qhblCheckPtBox);  // on top
    qvblVerify->addSpacing(10);
    qvblVerify->addLayout(qhblAxisOpacity);
    qvblVerify->addLayout(qhblVeifyResetBtn);


    QHBoxLayout* qhblBackNext = new QHBoxLayout();
    qhblBackNext->addWidget(m_qpbBack);
    qhblBackNext->addWidget(m_qpbNext);

    qvblRes = new QVBoxLayout;
    qvblRes->addSpacing(20);
    qvblRes->addWidget(m_qtableviewResection);
    qvblRes->addSpacing(20);
    qvblRes->addWidget(inputBoxContainer);
    qvblRes->addLayout(qvblVerify);
    qvblRes->addLayout(qhblBackNext);

    QFrame* frame_resection = new QFrame(this);
    frame_resection->setLayout(qvblRes);
    frame_resection->setObjectName("frame_registration");
    frame_resection->setFixedWidth(480);
    QVBoxLayout* rightlayout = new QVBoxLayout();
    rightlayout->addWidget(frame_resection);

    //customizing tableview
    m_objCustomTableView->setTableView(m_qtableviewResection);
    m_qtableviewResection->setItemDelegate(m_objCustomTableView);

    model = new QStandardItemModel;

    loadTableViewMenu(m_qtableviewResection, model);

    m_qtableviewResection->setRowHeight(0,40);
    m_qtableviewResection->setRowHeight(1,40);
    m_qtableviewResection->setRowHeight(2,40);
    m_qtableviewResection->setRowHeight(3,40);
    m_qtableviewResection->setRowHeight(4,40);

    setTableViewAppearance(m_qtableviewResection);

    //main layout
    QHBoxLayout *mainLayout = new QHBoxLayout();
    mainLayout->setSpacing(30);
    mainLayout->addLayout(leftLayoutFull);
    mainLayout->addLayout(rightlayout);

    this->setLayout(mainLayout);

    connect(m_qtableviewResection->selectionModel(), &QItemSelectionModel::currentChanged, this, &ResectionUI::onSelectionChanged);
    connect(m_resectionVerifyBtn, &QPushButton::clicked, this, &ResectionUI::onVerifyClicked);

    emit signalItem(0);

}

void ResectionUI::checkpointWarning()
{
    qDebug()<<" show checkpoint warning ... ";

    // Create the message box
    QString msg = "Please verify Checkpoint ! " ;

    QMessageBox *msgBox = new QMessageBox(
                QMessageBox::Warning,
                "Warning",
                msg,
                QMessageBox::NoButton,
                nullptr
                );
    msgBox->setStandardButtons(QMessageBox::NoButton); // No buttons

    msgBox->setWindowModality(Qt::NonModal);   // keep app usable
    msgBox->setAttribute(Qt::WA_DeleteOnClose); // auto delete after closing

    // Auto close after 2 seconds
    QTimer::singleShot(2000, msgBox, &QMessageBox::accept);

    // Show the popup
    msgBox->show();

}

void ResectionUI::onSelectionChanged(const QModelIndex &index1)
{
    int index = index1.row();

    qDebug()<<"------onSelectionChanged in RESECTION-------"<<index<<m_qstrSelKnee;
    SPDLOG_INFO("onSelectionChanged in RESECTION : {}, {}", index/2, m_qstrSelKnee.toUtf8().constData());

    m_rmseLabel->setText("RMSE: 0.0 mm");
    planeCutDone = false;
    enablePlaneCut = false;

    checkpointWarning();

    if(index==2){

        inputBoxContainer->setVisible(false);
        m_inputLine->setText("0.00"); // Pre-filled text


        emit showTibiaSTL();
        emit toolOrientTibia();
        if(m_qstrSelKnee == "R")
        {
            m_qlabelLLeft->setText("M");
            m_qlabelMLeft->setText("L");
        }
        else
        {
            m_qlabelLLeft->setText("L");
            m_qlabelMLeft->setText("M");
        }
        //        m_qlabelMLeftVal->setText(QString::number(tibiaMedialDepth));
        //        m_qlabelLLeftVal->setText(QString::number(tibiaLateralDepth));
        //        m_qlabelMRightVal->setText(QString::number(tibiaMedialDepth));
        //        m_qlabelLRightVal->setText(QString::number(tibiaLateralDepth));
        //        m_qlabelFlexion->setText("Planned P. Slope");
        m_qlabelDynamicFlexion->setText("P. Slope");
        m_qlabelDynamicFlexionVal->setVisible(true);
        m_qlabelDynamicVarus->setText(varusValgusVal < 0 ? "Valgus" : "Varus");
        //        m_qlabelFlexionVal->setText(QString::number(fabs(pSlopeVal))+ "°");
        m_qlabelMTLeftVal->setText(QString::number(dynamicTibiaMedialDepth, 'f', 2));
        m_qlabelLTLeftVal->setText(QString::number(dynamicTibiaLateralDepth, 'f', 2));
        m_qlabelDynamicFlexionVal->setText(QString::number(dynamicpSlopeVal, 'f', 2));
        m_qlabelDynamicVarusVal->setText(QString::number(fabs(dynamicTibiaVarusValgusVal), 'f', 2));
        eventlogger->info("Resection - Proximal Tibia Resection");
        eventlogger->flush();

        emit signalResAnatomy("Tibia");

    }
    else if(index==0 || index==4){
        emit toolOrientFemur();
        //        m_qlabelFlexion->setVisible(true);
        //        m_qlabelFlexionVal->setVisible(true);

        emit signalResAnatomy("Femur");

        if(index==0){

            inputBoxContainer->setVisible(false);
            m_inputLine->setText("0.00"); // Pre-filled text

            emit showFemurSTL("distal");
            if(m_qstrSelKnee == "R")
            {
                m_qlabelLLeft->setText("M");
                m_qlabelMLeft->setText("L");
            }
            else
            {
                m_qlabelLLeft->setText("L");
                m_qlabelMLeft->setText("M");
            }
            //            m_qlabelMLeftVal->setText(QString::number(femurMedialDistalDepth));
            //            m_qlabelLLeftVal->setText(QString::number(femurLateralDistalDepth));
            //            m_qlabelMRightVal->setText(QString::number(femurMedialDistalDepth));
            //            m_qlabelLRightVal->setText(QString::number(femurLateralDistalDepth));
            //            m_qlabelFlexionVal->setText(QString::number(fabs(flexionExtensionVal))+ "°");

            if(flexionExtensionVal<0){
                //                m_qlabelFlexion->setText("Planned Extension");
                m_qlabelDynamicFlexion->setText("Extension");
            }else {
                //                m_qlabelFlexion->setText("Planned Flexion");
                m_qlabelDynamicFlexion->setText("Flexion");
            }
            m_qlabelDynamicVarus->setText(varusValgusVal < 0 ? "Valgus" : "Varus");
            m_qlabelDynamicFlexionVal->setVisible(true);
            m_qlabelMTLeftVal->setText(QString::number(dynamicFemurMedialDistalDepth, 'f', 2));
            m_qlabelLTLeftVal->setText(QString::number(dynamicFemurLateralDistalDepth, 'f', 2));
            m_qlabelDynamicFlexionVal->setText(QString::number(fabs(dynamicFlexionExtensionVal), 'f', 2));
            m_qlabelDynamicVarusVal->setText(QString::number(fabs(dynamicDistalVarusValgusVal), 'f', 2));

            eventlogger->info("Resection - Distal Femur Resection");
            eventlogger->flush();
        }
        else if(index==4){
            inputBoxContainer->setVisible(true);

            emit showFemurSTL("posterior");
            if(m_qstrSelKnee == "R")
            {
                m_qlabelLLeft->setText("L");
                m_qlabelMLeft->setText("M");
            }
            else
            {
                m_qlabelLLeft->setText("M");
                m_qlabelMLeft->setText("L");
            }

            m_qlabelMTLeftVal->setText(QString::number(femurLateralPosteriorDepth, 'f', 2));
            m_qlabelLTLeftVal->setText(QString::number(femurMedialPosteriorDepth, 'f', 2));

            m_qlabelDynamicVarus->setText(internalexternalval < 0 ? "Int." : "Ext.");
            m_qlabelDynamicFlexion->setText("");
            m_qlabelDynamicFlexionVal->setVisible(false);
            eventlogger->info("Resection - Posterior Femur Resection");
            eventlogger->flush();


        }
    }

    emit signalChangeFiducial(index);

    emit signalItem(index);
}




void ResectionUI::receiveResDepths(const double &femurMedialDistalResDepth, const double &femurLateralDistalResDepth, const double &tibiaMedialResDepth, const double &tibiaLateralResDepth, const double &femurMedialPosteriorResDepth, const double &femurLateralPosteriorResDepth, const double &varusValgusResVal, const double &flexionExtensionResVal, const double &internalExternalResVal, const double &pSlopeResVal)
{
    qDebug()<<"Inside Receive depths Resection" << femurMedialDistalResDepth << femurLateralDistalResDepth;
    SPDLOG_INFO("Inside receiveResDepths, depths received - Femur medial distal depth: {}\n "
                "Femur lateral distal depth: {}\n"
                "Tibia medial depth: {}\n"
                "Tibia lateral depth: {}\n"
                "Femur medial posterior depth: {}\n"
                "Femur lateral posterior depth: {}\n"
                "varus/valgus value: {}\n"
                "int/ext value: {}\n"
                "flexion/extension: {}\n"
                "p.Slope value: {}",
                femurMedialDistalResDepth, femurLateralDistalResDepth,
                tibiaMedialResDepth, tibiaLateralResDepth,
                femurMedialPosteriorResDepth, femurLateralPosteriorResDepth,
                varusValgusVal, internalexternalval,
                internalexternalval, pSlopeVal);

    femurMedialDistalDepth = femurMedialDistalResDepth;
    femurLateralDistalDepth = femurLateralDistalResDepth;
    tibiaMedialDepth = tibiaMedialResDepth;
    tibiaLateralDepth = tibiaLateralResDepth;
    femurMedialPosteriorDepth = femurMedialPosteriorResDepth;
    femurLateralPosteriorDepth = femurLateralPosteriorResDepth;
    varusValgusVal = varusValgusResVal;
    flexionExtensionVal = flexionExtensionResVal;
    internalexternalval = internalExternalResVal;
    pSlopeVal = pSlopeResVal;
    QModelIndex currentIndex = m_qtableviewResection->selectionModel()->currentIndex();
    onSelectionChanged(currentIndex);
    //    m_qlabelVarusVal->setText(QString::number(fabs(varusValgusVal))+ "°");
    //    m_qlabelFlexionVal->setText(QString::number(fabs(flexionExtensionVal))+ "°");
    //    if(varusValgusVal<0){
    //        m_qlabelVarus->setText("Planned Valgus");
    //    }else {
    //        m_qlabelVarus->setText("Planned Varus");
    //    }




    CommonStorage::instance().setValues_resection(femurMedialDistalResDepth,femurLateralDistalResDepth,
                                                  tibiaMedialResDepth, tibiaLateralResDepth,
                                                  femurMedialPosteriorResDepth, femurLateralPosteriorResDepth,
                                                  varusValgusResVal, flexionExtensionResVal,
                                                  internalExternalResVal, pSlopeResVal);




}
void ResectionUI::loadTableViewMenu(QTableView *tableView, QStandardItemModel *model)
{
    SPDLOG_INFO("Setting up table view menu in Resection");

    //for proximal
    //model->setRowCount(5);
    model->setRowCount(3);
    model->setColumnCount(1);

    QStandardItem* item1  = new QStandardItem("Distal Femur Resection");
    QStandardItem* item2  = new QStandardItem("Proximal Tibia Resection");
    QStandardItem* item3  = new QStandardItem("Posterior Femur Resection");

    model->setItem(0,0,item1);
    model->setItem(2,0,item2);
    //for proximal
    model->setItem(4,0,item3);

    //parvathy
    //for proximal
    for (int i=1; i<5 ;i=i+2)
        //for (int i=1; i<3 ;i=i+2)
    {
        QStandardItem* lineImage = new QStandardItem;
        QString imagePath = ":/icons/blankrowimage_1.PNG";
        QImage image(imagePath);

        int thumbSize = /*rowht +*/20;

        // Scale the image based on the dynamically determined thumbnail size
        QPixmap scaledPixmap = QPixmap::fromImage(image).scaled(QSize(thumbSize, thumbSize),
                                                                Qt::KeepAspectRatio);
        lineImage->setData(QVariant(scaledPixmap), Qt::DecorationRole);
        model->setItem(i , 0, lineImage);
    }
    tableView->setModel(model);

    //setting checkpoint as default selected items for F/T
    QModelIndex firstIndex = model->index(0, 0); // First row, first column
    if (firstIndex.isValid())
    {
        QItemSelectionModel *selectionModel = tableView->selectionModel();
        selectionModel->setCurrentIndex(firstIndex, QItemSelectionModel::Select);
    }
}

void ResectionUI::setTableViewAppearance(QTableView *tableView)
{
    SPDLOG_INFO("Setting up table view appearance in Resection");

    tableView->setShowGrid(false);
    tableView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    tableView->horizontalHeader()->setVisible(false);
    tableView->verticalHeader()->setVisible(false);
    tableView->horizontalHeader()->setStretchLastSection(true);
    //tableView->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);//will stretch fully

    //adjust height to show full contents
    tableView->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
    tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void ResectionUI::slotSelKnee(const QString qstrSelKnee)
{
    qDebug()<<"slotSelKnee in ResectionUI"<<qstrSelKnee;
    SPDLOG_INFO("slotSelKnee in ResectionUI - {}", m_qstrSelKnee.toUtf8().constData());

    m_qstrSelKnee = qstrSelKnee;
    if(qstrSelKnee == "R")
    {
        m_qlabelMRight->setText("L");
        m_qlabelLRight->setText("M");
    }
    else
    {
        m_qlabelMRight->setText("M");
        m_qlabelLRight->setText("L");
    }
}

void ResectionUI::onVerifyClicked()
{
    QModelIndex selectedIndex = m_qtableviewResection->selectionModel()->currentIndex();
    if(selectedIndex.isValid())
    {
        m_objCustomTableView->setCaptureIndex(selectedIndex);
    }
}


void ResectionUI::slotNextEvent(const int &indexRow)
{
    qDebug() <<"Entered slotNextEvent in Resection UI";
    SPDLOG_INFO("slot next event in Resesction UI - {}", indexRow);

    int i;
    QModelIndex nextIndex;
    for(i=indexRow;i<=4;i+=2){
        nextIndex = model->index(i,0);
        if(!m_objCustomTableView->m_captureIndexes.contains(nextIndex)){
            break;
        }
    }

    //for normal workflow
    //if(i == 6){
    //emit goToFinalGap();
    //}else {
    //m_qtableviewResection->selectionModel()->setCurrentIndex(nextIndex, QItemSelectionModel::SelectCurrent);
    //onSelectionChanged(m_qtableviewResection->selectionModel()->currentIndex());
    //}

    //for cadaverflow

    if(planeCutDone){
        if(i!=6){
            m_qtableviewResection->selectionModel()->setCurrentIndex(nextIndex, QItemSelectionModel::SelectCurrent);
            onSelectionChanged(m_qtableviewResection->selectionModel()->currentIndex());
        }
    }else{
        QString coloredRmse = m_rmseLabel->text();
        QString prefix = "Checkpoint RMSE: ";
        QString suffix = " mm";
        coloredRmse.remove(0, prefix.length());
        coloredRmse.chop(suffix.length());
        qDebug() << "Extracted RMSE:" << coloredRmse;

        QRegularExpression regex("<span[^>]*>([^<]*)</span>");
        QRegularExpressionMatch match = regex.match(coloredRmse);

        QString number;
        if (match.hasMatch()) {
            number = match.captured(1);  // This will be "24.48"
            qDebug() << "Extracted number:" << number;
        }

        double rmseValue = number.toDouble();

        if(rmseValue < 0.5 && rmseValue != 0)
            if(enablePlaneCut){
                m_resectionVerifyBtn->click();
            } else
                enablePlaneCut = true;
        else {
            m_resectionCheckpointBtn->click();
        }
    }

}

void ResectionUI::slotBackEvent(const int &indexRow)
{
    SPDLOG_INFO("slot back event in Resesction UI - {}", indexRow);

    int i;
    QModelIndex nextIndex;
    for(i=indexRow;i>=0;i-=2){
        nextIndex = model->index(i,0);
        //if(!m_objCustomTableView->m_captureIndexes.contains(nextIndex)){
        break;
        //}
    }
    if(i < 0){
        emit goToGapBalancing();
    }else{
        m_qtableviewResection->selectionModel()->setCurrentIndex(nextIndex, QItemSelectionModel::SelectCurrent);
        onSelectionChanged(m_qtableviewResection->selectionModel()->currentIndex());
    }
}



void ResectionUI::updateDistance(QString bone, double medial, double lateral, double vv, double fep)
{
    SPDLOG_INFO("updateDistance in Resesction UI ");
    if (std::isnan(medial) || std::isnan(lateral))
        return;

    if(m_qstrSelKnee == "R"){
        m_qlabelMTLeftVal->setText(QString::number(lateral, 'f', 2));
        m_qlabelLTLeftVal->setText(QString::number(medial, 'f', 2));
        m_qlabelMTRightVal->setText(QString::number(lateral, 'f', 2));
        m_qlabelLTRightVal->setText(QString::number(medial, 'f', 2));
    }else {
        m_qlabelMTLeftVal->setText(QString::number(medial, 'f', 2));
        m_qlabelLTLeftVal->setText(QString::number(lateral, 'f', 2));
        m_qlabelMTRightVal->setText(QString::number(medial, 'f', 2));
        m_qlabelLTRightVal->setText(QString::number(lateral, 'f', 2));
    }

    if (vv > 0)
        m_qlabelDynamicVarus->setText("Varus");
    else if (vv < 0)
        m_qlabelDynamicVarus->setText("Valgus");


    m_qlabelDynamicVarusVal->setText(QString::number(fabs(vv), 'f', 2));

    double absFep = fabs(fep);
    QString flexionLabel;
    if (bone == "distal") {
        if (fep > 0) {
            flexionLabel = "Flexion";
        } else {
            flexionLabel = "Flexion";
        }

        dynamicFemurMedialDistalDepth = medial;
        dynamicFemurLateralDistalDepth = lateral;
        dynamicDistalVarusValgusVal = vv;
        dynamicFlexionExtensionVal = fep;

        m_qlabelDynamicFlexionVal->setVisible(true);
        m_qlabelDynamicFlexion->setText(flexionLabel);
        m_qlabelDynamicFlexionVal->setText(QString::number(fep, 'f', 2));

        if (vv > 0)
            m_qlabelDynamicVarus->setText("Varus");
        else if (vv < 0)
            m_qlabelDynamicVarus->setText("Valgus");

        m_qlabelDynamicVarusVal->setText(QString::number(fabs(vv), 'f', 2));

    }
    else if (bone == "proximal") {
        flexionLabel = "P.Slope";
        dynamicTibiaMedialDepth = medial;
        dynamicTibiaLateralDepth = lateral;
        dynamicTibiaVarusValgusVal = vv;
        dynamicpSlopeVal = fep;

        m_qlabelDynamicFlexionVal->setVisible(true);
        m_qlabelDynamicFlexion->setText(flexionLabel);
        m_qlabelDynamicFlexionVal->setText(QString::number(dynamicpSlopeVal, 'f', 2));

        if (vv > 0)
            m_qlabelDynamicVarus->setText("Varus");
        else if (vv < 0)
            m_qlabelDynamicVarus->setText("Valgus");


        m_qlabelDynamicVarusVal->setText(QString::number(fabs(vv), 'f', 2));

    }
    else { // posterior femur or other
        flexionLabel = (absFep <= 0) ? "Ext." : "Int.";
        dynamicFemurMedialPosteriorDepth = medial;
        dynamicFemurLateralPosteriorDepth = lateral;
        dynamicPosteriorVarusValgusVal = vv;
        dynamicInternalexternalval = vv;

        m_qlabelDynamicFlexion->setText("");
        m_qlabelDynamicFlexionVal->setVisible(false);

        if (vv > 0)
            m_qlabelDynamicVarus->setText("Ext.");
        else if (vv < 0)
            m_qlabelDynamicVarus->setText("Int.");

        m_qlabelDynamicVarusVal->setText(QString::number(fabs(vv), 'f', 2));

    }
}



void ResectionUI::updateRMSEText(double rmse)
{
    SPDLOG_INFO("updateRMSEText resection");
    //    qDebug() <<"updateRMSEText resection";
    QString text = QString("RMSE: %1").arg(rmse, 0, 'f', 2);
    m_qlabelRMSE->setText(text);
    if(rmse<0.5 && rmse >0)
        m_qlabelRMSE->setStyleSheet("QLabel { color : rgb(0, 255, 0); }");
    else
        m_qlabelRMSE->setStyleSheet("QLabel { color : rgb(255, 255, 255); }");
}

