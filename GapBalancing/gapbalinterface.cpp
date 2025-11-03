#include "gapbalinterface.h"
#include "Imageless/CommonDataStorage.h"
#include <cmath>

GapBalInterface::GapBalInterface(QWidget *parent) : QWidget(parent)
{
    qDebug()<<"start of GapBalInterface ctor";
    SPDLOG_INFO("GapBalInterface ");
    m_objGapBalUI = new GapBalancingUI;
    m_objGapBalProc = new GapBalProcessing;
    m_objGapBalViz = new GapBalVisualisation;

    QHBoxLayout* qhblMain = new QHBoxLayout;
    qhblMain->addWidget(m_objGapBalUI);
    this->setLayout(qhblMain);

    //    setupLayout_overall();
    sidebar();

    m_objGapBalViz->setActors(m_objGapBalProc->m_femActor1,m_objGapBalProc->m_femActor2,
                              m_objGapBalProc->m_femActor3, m_objGapBalProc->m_tibActor1,
                              m_objGapBalProc->m_tibActor2, m_objGapBalProc->m_tibActor3);

    m_objGapBalViz->setRenderers(m_objGapBalProc->renderer1,
                                 m_objGapBalProc->renderer2,
                                 m_objGapBalProc->renderer3);

    //  m_objGapBalViz->loadstl();

    m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->AddRenderer(m_objGapBalProc->renderer1);
    m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();

    m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->AddRenderer(m_objGapBalProc->renderer2);
    m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();

    m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->AddRenderer(m_objGapBalProc->renderer3);
    m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();


    connect(m_objGapBalUI, &GapBalancingUI::signalGapBalModeSelection,
            m_objGapBalProc,&GapBalProcessing::slotGapBalModeSelection);

    connect(m_objGapBalUI , &GapBalancingUI::signal_forCut_toInterface , m_objGapBalProc , &GapBalProcessing::slotFromUiCut);

    //    connect(this , &GapBalInterface::whichMode , m_objGapBalProc , &GapBalProcessing::current_mode);

    //athiyaman
	 m_objGapBalUI->pushButton_implant->setChecked(m_objGapBalProc->plane_show);
    m_objGapBalProc->showImplant(m_objGapBalProc->plane_show);
    connect(m_objGapBalUI->pushButton_implant,SIGNAL(clicked(bool)),m_objGapBalProc,SLOT(showImplant(bool))); m_objGapBalUI->pushButton_axis->setChecked(m_objGapBalProc->axis_show);
    m_objGapBalProc->showImplant(m_objGapBalProc->axis_show);
    connect(m_objGapBalUI->pushButton_axis,SIGNAL(clicked(bool)),m_objGapBalProc,SLOT(showAxis(bool)));
	  m_objGapBalUI->pushButton_AnotPoint->setChecked(m_objGapBalProc->point_show);
    m_objGapBalProc->showImplant(m_objGapBalProc->point_show);
    
    connect(m_objGapBalUI->pushButton_AnotPoint,SIGNAL(clicked(bool)),m_objGapBalProc,SLOT(showPoint(bool)));
	connect(m_objGapBalUI->pushButton_cut,SIGNAL(clicked(bool)),m_objGapBalProc,SLOT(showCut(bool)));


    qDebug()<<"end of GapBalInterface ctor";

    connect(m_objGapBalProc, &GapBalProcessing::signalResDepths,
            this, &GapBalInterface::slotResDepths);

	connect(this, &GapBalInterface::sigFemurPlaneDetails, m_objGapBalProc->m_objImplantplanesloader, &ImplantPlanesLoader::slotfemurplanedB);

}


void GapBalInterface::setResectionDepthsInitially(double  varus_deg, double varus_deg_tibia , double medial_laxity, double lateral_laxity, double medial_laxity_flex, double lateral_laxity_flex , double femur_rot , double tibia_rot)
{

    SPDLOG_INFO("set ResectionDepths Initially");
    m_objGapBalUI->m_qlblValueVarusValgusFemur->setText(QString::number(std::abs(varus_deg))+QChar(0x00B0));
    m_objGapBalUI->m_qlblValueVarusValgusTibia->setText(QString::number(std::abs(varus_deg_tibia))+QChar(0x00B0));
    m_objGapBalProc->varusValgusResection = varus_deg;

    m_objGapBalUI->qlblvalueMedLax_Ext->setText(QString::number(medial_laxity)+"");
    m_objGapBalUI->qlblvalueLatLax_Ext->setText(QString::number(lateral_laxity)+"");

    /*f2->ui->degreelabel_F*/m_objGapBalUI->m_qlblValueIntExtFemur->setText( QString::number(std::abs(CommonStorage::instance().get_FemurRotation())) + QChar(0x00B0));
    /*f2->ui->degreelabel_T*/m_objGapBalUI->m_qlblValueIntExtTibia->setText(QString::number(std::abs(CommonStorage::instance().get_TibiaRotation())) + QChar(0x00B0));

    /*f2->ui->leftLbl4*/m_objGapBalUI->qlblvalueMedLax_Flex->setText(QString::number(medial_laxity_flex)+"");
    /*f2->ui->rightLbl4*/m_objGapBalUI->qlblvalueLatLax_Flex->setText(QString::number(lateral_laxity_flex)+"");


    m_objGapBalUI->m_qlblValueFlexExt->setText(
        QString::number(CommonStorage::instance().get_flexionangle()) + QChar(0x00B0)
    );

    m_objGapBalUI->m_qlblValuePosteriorSlope->setText(
        QString::number(CommonStorage::instance().get_pslope()) + QChar(0x00B0)
    );

    m_objGapBalUI->m_qlblIntExtFemur->setText(
        (CommonStorage::instance().get_FemurRotationType())
    );

    m_objGapBalUI->m_qlblIntExtTibia->setText(
        (CommonStorage::instance().get_TibiaRotationType())
    );



    //render1
    m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
    m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
    m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
    m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

    m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
    m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
    m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
    m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));



    //render2
    m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->medialPosteriorResectionDepth));
    m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->lateralPosteriorResectionDepth));
    m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth_flex));
    m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth_flex));
    m_objGapBalProc->total_right_label1 = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth_flex + lateral_laxity_flex;
    m_objGapBalProc->total_left_label1 = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth_flex + medial_laxity_flex;
    m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
    m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


}




void GapBalInterface::set_text_afterInitialvalues(  double  varus_deg, double varus_deg_tibia , double medial_laxity, double lateral_laxity, double medial_laxity_flex, double lateral_laxity_flex , double femur_rot , double tibia_rot , QString femur_varusvalgus_Type , QString tibia_varusvalgus_Type ,QString femur_rot_type ,QString tibia_rot_type ){

    SPDLOG_INFO("set_text_afterInitialvalues");
    SPDLOG_INFO("Varus_deg, {}", varus_deg);
    SPDLOG_INFO("varus_deg_tibia, {}", varus_deg_tibia);
    SPDLOG_INFO("medial_laxity, {}", medial_laxity);
    SPDLOG_INFO("lateral_laxity, {}", lateral_laxity);
    SPDLOG_INFO("Varus_deg, {}", varus_deg);
    SPDLOG_INFO("varus_deg_tibia, {}", varus_deg_tibia);
    SPDLOG_INFO("medial_laxity, {}", medial_laxity);
    SPDLOG_INFO("lateral_laxity, {}", lateral_laxity);
    SPDLOG_INFO("medial_laxity_flex, {}", medial_laxity_flex);
    SPDLOG_INFO("lateral_laxity_flex, {}", lateral_laxity_flex);
    SPDLOG_INFO("femur_rot, {}", femur_rot);
    SPDLOG_INFO("tibia_rot, {}", tibia_rot);

    qDebug() << "GapBalInterface reading done again"<<varus_deg<<medial_laxity<<lateral_laxity<<tibia_rot;

    setupLayout_overall(   varus_deg, varus_deg_tibia, medial_laxity,  lateral_laxity,  medial_laxity_flex,  lateral_laxity_flex  , femur_rot , tibia_rot ,
                           femur_varusvalgus_Type ,  tibia_varusvalgus_Type , femur_rot_type , tibia_rot_type );

    //        varus_deg = CommonStorage::instance().get_native_varus();
    //        medial_laxity = std::abs(CommonStorage::instance().get_ext_med() - m_objGapBalProc->medialProximalResectionDepth);
    //        lateral_laxity = std::abs(CommonStorage::instance().get_ext_lat() - m_objGapBalProc->lateralProximalResectionDepth);
    //        medial_laxity_flex = std::abs(CommonStorage::instance().get_flex_med() - m_objGapBalProc->medialProximalResectionDepth);
    //        lateral_laxity_flex = std::abs(CommonStorage::instance().get_flex_lat() - m_objGapBalProc->lateralProximalResectionDepth);

    //        varus_deg = std::round(CommonStorage::instance().get_native_varus() * 10.0) / 10.0;
    //        medial_laxity = std::round(std::abs(CommonStorage::instance().get_ext_med()) * 10.0) / 10.0;
    //        lateral_laxity = std::round(std::abs(CommonStorage::instance().get_ext_lat()) * 10.0) / 10.0;
    //        medial_laxity_flex = std::round(std::abs(CommonStorage::instance().get_flex_med()) * 10.0) / 10.0;
    //        lateral_laxity_flex = std::round(std::abs(CommonStorage::instance().get_flex_lat()) * 10.0) / 10.0;



    m_objGapBalUI->m_qlblValueVarusValgusFemur->setText(QString::number(std::abs(varus_deg))+QChar(0x00B0));
    m_objGapBalUI->m_qlblValueVarusValgusTibia->setText(QString::number(std::abs(varus_deg_tibia))+QChar(0x00B0));
    m_objGapBalProc->varusValgusResection = varus_deg;

    m_objGapBalUI->qlblvalueMedLax_Ext->setText(QString::number(medial_laxity)+"");
    m_objGapBalUI->qlblvalueLatLax_Ext->setText(QString::number(lateral_laxity)+"");

    /*f2->ui->degreelabel_F*/m_objGapBalUI->m_qlblValueIntExtFemur->setText( QString::number(std::abs(CommonStorage::instance().get_FemurRotation())) + QChar(0x00B0));
    /*f2->ui->degreelabel_T*/m_objGapBalUI->m_qlblValueIntExtTibia->setText(QString::number(std::abs(CommonStorage::instance().get_TibiaRotation())) + QChar(0x00B0));

    /*f2->ui->leftLbl4*/m_objGapBalUI->qlblvalueMedLax_Flex->setText(QString::number(medial_laxity_flex)+"");
    /*f2->ui->rightLbl4*/m_objGapBalUI->qlblvalueLatLax_Flex->setText(QString::number(lateral_laxity_flex)+"");


    m_objGapBalUI->m_qlblValueFlexExt->setText(
        QString::number(CommonStorage::instance().get_flexionangle()) + QChar(0x00B0)
    );

    m_objGapBalUI->m_qlblValuePosteriorSlope->setText(
        QString::number(CommonStorage::instance().get_pslope()) + QChar(0x00B0)
    );

    m_objGapBalUI->m_qlblVarusValgusFemur->setText(
        (CommonStorage::instance().get_FemurvarusvalgusType())
    );

    m_objGapBalUI->m_qlblVarusValgusTibia->setText(
       (CommonStorage::instance().get_TibiavarusvalgusType())
    );


    m_objGapBalUI->m_qlblIntExtFemur->setText(
        (CommonStorage::instance().get_FemurRotationType())
    );

    m_objGapBalUI->m_qlblIntExtTibia->setText(
        (CommonStorage::instance().get_TibiaRotationType())
    );


    //render1
    m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
    m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
    m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
    m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

    m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
    m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
    m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
    m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));

    //render2
    m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->medialPosteriorResectionDepth));
    m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->lateralPosteriorResectionDepth));
    m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth_flex));
    m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth_flex));
    m_objGapBalProc->total_right_label1 = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth_flex + lateral_laxity_flex;
    m_objGapBalProc->total_left_label1 = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth_flex + medial_laxity_flex;
    m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
    m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


}

void GapBalInterface::getFemurplanedetails(QString femurSize)
{
    SPDLOG_INFO("getFemurplanedetails : Size.. {}..", "femurSize");
    qDebug()<<"femurSize"<<femurSize;
    QMap<int, double> femurDetails;
    QVariantList list;
    QVariantList matchedList;

    for (const QVariant &variantList : femurPlaneDetails.values()) {
        list = variantList.toList();

        // Ensure the list has at least 2 elements
        if (list.size() > 1 && list.at(1).toString() == femurSize) {
            matchedList = list;  // Save the matching list
            break;               // Stop after finding the match
        }
    }
    for (int i = 0; i < matchedList.size(); ++i) {
        // Check if the QVariant can convert to int
        bool ok = false;
        double value = matchedList.at(i).toDouble(&ok);
        if (ok) {
            femurDetails.insert(i, value);  // key: index, value: integer from list
        }
    }

    // Print the map
    for (auto it = femurDetails.constBegin(); it != femurDetails.constEnd(); ++it) {
        qDebug() << "Key:" << it.key() << "Value:" << it.value();
    }

    emit sigFemurPlaneDetails(femurDetails); //to be passed to bhavyas class

}





//rename function name
void GapBalInterface::on_pushButton_6_clicked() //F label in toolwindow
{
    qDebug() << "hello Varus from commondatastorage: " << CommonStorage::instance().get_native_varus();

}
void GapBalInterface::initializegapbalslot()
{

    SPDLOG_INFO("initializegapbalslot");
    qDebug()<<"GapBalInterface "<<m_objGapBalViz->m_bpatientfirsttime<<m_objGapBalViz->imagelessregdone;

    m_objGapBalProc->ReadingAnnotationsAndInitializing("/LandmarkDummy.xml");

    if(mode == "1"){
          SPDLOG_INFO("initializegapbalslot image based");
	       m_objGapBalProc->mode = 1;
           m_objGapBalProc->NewRegesteration = true;
           m_objGapBalProc->drawPlanningPlanes();
           m_objGapBalProc->initialise();
           m_objGapBalProc->StartingInitialdepth_check();
    }
    else if(m_objGapBalProc->NewRegesteration == true || m_objGapBalProc->m_bool_changed == true) {

        SPDLOG_INFO("initializegapbalslot image less");
        qDebug() << "Imageless";
        m_objGapBalProc->mode = 0;
        m_objGapBalProc->ImplantcreationAndLoading();
        m_objGapBalProc->NewRegesteration = false;
        m_objGapBalProc->m_bool_changed = false;
        m_objGapBalProc->initialise();
        m_objGapBalProc->StartingInitialdepth_check();
    }
}





void GapBalInterface::setupLayout_overall(double  varus_deg, double varus_deg_tibia, double medial_laxity, double lateral_laxity,
                                          double medial_laxity_flex, double lateral_laxity_flex , double femur_rot , double tibia_rot ,
                                          QString femur_varusvalgus_Type , QString tibia_varusvalgus_Type, QString femur_rot_type , QString tibia_rot_type  )
{
      SPDLOG_INFO("setupLayout_overall ");

    qDebug()<<"---------------------------------------- setupLayout_overall"<<varus_deg <<medial_laxity << lateral_laxity<<tibia_rot;


    m_objGapBalUI->m_qlblValueVarusValgusFemur->setText(QString::number(std::abs(varus_deg))+QChar(0x00B0));
    m_objGapBalUI->m_qlblValueVarusValgusTibia->setText(QString::number(std::abs(varus_deg_tibia))+QChar(0x00B0));




    m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
    m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
    m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
    m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

    m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth+medial_laxity;
    m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth+lateral_laxity;

    m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
    m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));

    m_objGapBalUI->qlblvalueMedLax_Ext->setText(QString::number(medial_laxity)+"");
    m_objGapBalUI->qlblvalueLatLax_Ext->setText(QString::number(lateral_laxity)+"");

    /*f2->ui->degreelabel_F*/m_objGapBalUI->m_qlblValueIntExtFemur->setText( QString::number(std::abs(CommonStorage::instance().get_FemurRotation())) + QChar(0x00B0));
    /*f2->ui->degreelabel_T*/m_objGapBalUI->m_qlblValueIntExtTibia->setText(QString::number(std::abs(CommonStorage::instance().get_TibiaRotation())) + QChar(0x00B0));

    m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->medialPosteriorResectionDepth));
    m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->lateralPosteriorResectionDepth));
    m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
    m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

    m_objGapBalProc->total_right_label1 = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth+medial_laxity_flex;
    m_objGapBalProc->total_left_label1 = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth+lateral_laxity_flex;
    m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
    m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

    m_objGapBalUI->qlblvalueMedLax_Flex->setText(QString::number(medial_laxity_flex)+"");
    m_objGapBalUI->qlblvalueLatLax_Flex->setText(QString::number(lateral_laxity_flex)+"");




    m_objGapBalUI->ctrl_btn->setStyleSheet("border: none; border-radius: 4px;");


    /*f3->ui->degreelabel_F*/m_objGapBalUI->m_qlblValueFlexExt->setText(QString::number(m_objGapBalProc->flexionExtension)+QChar(0x00B0));
    /*f3->ui->degreelabel_T*/m_objGapBalUI->m_qlblValuePosteriorSlope->setText(QString::number(m_objGapBalProc->posteriorSlope)+QChar(0x00B0));
    /*f3->ui->leftUp*/m_objGapBalUI->col3_btn_left->show();
    /*f3->ui->rightUp*/m_objGapBalUI->col3_btn_right->show();
    /*f3->ui->rightDown*/m_objGapBalUI->col3btm_btn_right->show();
    /*f3->ui->leftDown*/m_objGapBalUI->col3btm_btn_left->show();

    m_objGapBalProc->flexionExtensionResction = m_objGapBalProc->flexionExtension;
    m_objGapBalProc->internalexternalResection = femur_rot;
	    m_objGapBalProc->internalexternalResection_tibia = tibia_rot;
    // Arrows




    connect(/*f1->ui->leftUp*/m_objGapBalUI->col1top_btn_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity, medial_laxity_flex, lateral_laxity_flex ]() {
          SPDLOG_INFO("col1top_btn_left click");
        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1top_btn_left";

        m_objGapBalProc->PlaneMovement("pushButton_FAleft" , 1);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));



        //            }

        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });

    connect(m_objGapBalUI->col1top_btn_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {
     SPDLOG_INFO("col1top_btn_right click");
        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1top_btn_right";

        m_objGapBalProc->PlaneMovement("pushButton_FAright" , 1);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

        //            }

        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });

    connect(m_objGapBalUI->col1btm_btn_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {
           SPDLOG_INFO("col1btm_btn_left click");
        qDebug()<<"m_objGapBalUI->col1btm_btn_left";

        m_objGapBalProc->m_iselectedMode = 0;

        m_objGapBalProc->PlaneMovement("pushButton_TAleft" , 1);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


        //            }


        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });

    connect(/*f1->ui->rightDown*/m_objGapBalUI->col1btm_btn_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {


       SPDLOG_INFO("col1btm_btn_right click");
        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1btm_btn_right";

        m_objGapBalProc->PlaneMovement("pushButton_TAright" , 1);


        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

        //        }


        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });

    connect(/*f1->ui->upUp*/m_objGapBalUI->col1top_btn_up,&QPushButton::clicked,this,[this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex](){


     SPDLOG_INFO("col1top_btn_up click");
        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1top_btn_up";
        m_objGapBalProc->PlaneMovement("pushButton_FAup" , 1);

        qDebug() << "In interface class after plane movement";

        qDebug() << "Medial Posterior Depth: " << m_objGapBalProc->medialPosteriorResectionDepth;
        qDebug() << "Lateral Posterior Depth: " << m_objGapBalProc->lateralPosteriorResectionDepth;
        qDebug() << "Medial Distal Depth: " << m_objGapBalProc->medialDistalResectionDepth;
        qDebug() << "Lateral Distal Depth: " << m_objGapBalProc->lateralDistalResectionDepth;

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));
        //            }


        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();

    });

    connect(/*f1->ui->downUp*/m_objGapBalUI->col1top_btn_down,&QPushButton::clicked,this,[this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex](){

      SPDLOG_INFO("col1top_btn_down click");

        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1top_btn_down";

        m_objGapBalProc->PlaneMovement("pushButton_FAdown" , 1);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


        //        }
        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
    });

    connect(/*f1->ui->upDown*/m_objGapBalUI->col1btm_btn_up, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {


        SPDLOG_INFO("col1btm_btn_up click");
        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1btm_btn_up";

        m_objGapBalProc->PlaneMovement("pushButton_TAup" , 1);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

        //            }


        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
    });

    connect(/*f1->ui->downDown*/m_objGapBalUI->col1btm_btn_down, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {

        SPDLOG_INFO("col1btm_btn_down click");
        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1btm_btn_down";

        m_objGapBalProc->PlaneMovement("pushButton_TAdown" , 1);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));




        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
    });

    //varus/valgus

    connect(/*f1->ui->downDown*/m_objGapBalUI->col1top_btn_up_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {

      SPDLOG_INFO("col1top_btn_up_right click");

        m_objGapBalProc->m_iselectedMode = 0;
        qDebug()<<"m_objGapBalUI->col1top_btn_up_right";

        m_objGapBalProc->PlaneMovement("pushButton_FArightdown" , 1);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

        // Varus/Valgus logic (Right = increase angle)
           double& degreeValue = m_objGapBalProc->varusValgusResection;
           QString currentType = CommonStorage::instance().get_FemurvarusvalgusType();

           // Adjust sign on init if needed
           if (degreeValue >= 0 && currentType == "Valgus") degreeValue = -degreeValue;

           double prev = degreeValue;
           degreeValue += 0.5;

           if (prev < 0 && degreeValue >= 0) {
               CommonStorage::instance().setVarusValgusTypeFemur("Varus");
           } else if (prev >= 0 && degreeValue < 0) {
               CommonStorage::instance().setVarusValgusTypeFemur("Valgus");
           }

           m_objGapBalUI->m_qlblValueVarusValgusFemur->setText(QString::number(std::abs(degreeValue)) + QChar(0x00B0));
           m_objGapBalUI->m_qlblVarusValgusFemur->setText(CommonStorage::instance().get_FemurvarusvalgusType());
           m_objGapBalUI->m_qlblVarusValgusTibia->setText(CommonStorage::instance().get_TibiavarusvalgusType());
           CommonStorage::instance().setValues_native_deformity(degreeValue, 0);

           m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
           m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();


    });

    connect(/*f1->ui->downDown*/m_objGapBalUI->col1top_btn_up_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {

       SPDLOG_INFO("col1top_btn_up_left click");
        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1top_btn_up_left";

        m_objGapBalProc->PlaneMovement("pushButton_FAleftdown" , 1);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

        // Varus/Valgus logic (Left = decrease angle)
            double& degreeValue = m_objGapBalProc->varusValgusResection;
            QString currentType = CommonStorage::instance().get_FemurvarusvalgusType();

            // Adjust sign on init if needed
            if (degreeValue >= 0 && currentType == "Valgus") degreeValue = -degreeValue;

            double prev = degreeValue;
            degreeValue -= 0.5;

            if (prev < 0 && degreeValue >= 0) {
                CommonStorage::instance().setVarusValgusTypeFemur("Varus");
            } else if (prev >= 0 && degreeValue < 0) {
                CommonStorage::instance().setVarusValgusTypeFemur("Valgus");
            }

            m_objGapBalUI->m_qlblValueVarusValgusFemur->setText(QString::number(std::abs(degreeValue)) + QChar(0x00B0));
            m_objGapBalUI->m_qlblVarusValgusFemur->setText(CommonStorage::instance().get_FemurvarusvalgusType());
            m_objGapBalUI->m_qlblVarusValgusTibia->setText(CommonStorage::instance().get_TibiavarusvalgusType());
            CommonStorage::instance().setValues_native_deformity(degreeValue, 0);

            m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
            m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
            m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
    });

    connect(/*f1->ui->downDown*/m_objGapBalUI->col1btm_btn_down_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {
       SPDLOG_INFO("col1btm_btn_down_left click");
        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1btm_btn_down_left";

        m_objGapBalProc->PlaneMovement("pushButton_TAleftdown" , 1);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


        // Varus/Valgus logic (Left = decrease angle for Tibia)
        double& degreeValueTibia = m_objGapBalProc->varus_deg_tibia;
        QString currentTypeTibia = CommonStorage::instance().get_TibiavarusvalgusType();

        if (degreeValueTibia >= 0 && currentTypeTibia == "Valgus")
            degreeValueTibia = -degreeValueTibia;

        double prevTibia = degreeValueTibia;
        degreeValueTibia -= 0.5;

        if (prevTibia < 0 && degreeValueTibia >= 0) {
            CommonStorage::instance().setVarusValgusTypeTibia("Varus");
        } else if (prevTibia >= 0 && degreeValueTibia < 0) {
            CommonStorage::instance().setVarusValgusTypeTibia("Valgus");
        }

        m_objGapBalUI->m_qlblValueVarusValgusTibia->setText(QString::number(std::abs(degreeValueTibia)) + QChar(0x00B0));
        m_objGapBalUI->m_qlblVarusValgusTibia->setText(CommonStorage::instance().get_TibiavarusvalgusType());
        m_objGapBalUI->m_qlblVarusValgusFemur->setText(CommonStorage::instance().get_FemurvarusvalgusType());

        CommonStorage::instance().setValues_tibia_deformity(degreeValueTibia,0);

        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();



    });

    connect(/*f1->ui->downDown*/m_objGapBalUI->col1btm_btn_down_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {

       SPDLOG_INFO("col1btm_btn_down_right click");
        m_objGapBalProc->m_iselectedMode = 0;

        qDebug()<<"m_objGapBalUI->col1btm_btn_down";

        m_objGapBalProc->PlaneMovement("pushButton_TArightdown" , 1);


        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

        // Varus/Valgus logic (Right = increase angle for Tibia)
        double& degreeValueTibia = m_objGapBalProc->varus_deg_tibia;
        QString currentTypeTibia = CommonStorage::instance().get_TibiavarusvalgusType();

        // Adjust sign based on initial label
        if (degreeValueTibia >= 0 && currentTypeTibia == "Valgus")
            degreeValueTibia = -degreeValueTibia;

        double prevTibia = degreeValueTibia;
        degreeValueTibia += 0.5;

        if (prevTibia < 0 && degreeValueTibia >= 0) {
            CommonStorage::instance().setVarusValgusTypeTibia("Varus");
        } else if (prevTibia >= 0 && degreeValueTibia < 0) {
            CommonStorage::instance().setVarusValgusTypeTibia("Valgus");
        }

        m_objGapBalUI->m_qlblValueVarusValgusTibia->setText(QString::number(std::abs(degreeValueTibia)) + QChar(0x00B0));
        m_objGapBalUI->m_qlblVarusValgusTibia->setText(CommonStorage::instance().get_TibiavarusvalgusType());
        m_objGapBalUI->m_qlblVarusValgusFemur->setText(CommonStorage::instance().get_FemurvarusvalgusType());

        CommonStorage::instance().setValues_tibia_deformity(degreeValueTibia,0);

        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();

    });

    //varus valgus flex

    connect(/*f2->ui->leftUp*/m_objGapBalUI->col2top_btn_up_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {


   SPDLOG_INFO("col2top_btn_up_right click");
        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2top_btn_up_right";

        m_objGapBalProc->PlaneMovement("pushButton_FArightdown" , 2);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


        // Right button click
        double& degreeValue = m_objGapBalProc->internalexternalResection;
        QString currentType = CommonStorage::instance().get_FemurRotationType();

        // Adjust sign to match type before incrementing
        if (currentType == "Int" && degreeValue >= 0)
            degreeValue = -std::abs(degreeValue);
        else if (currentType == "Ext" && degreeValue < 0)
            degreeValue = std::abs(degreeValue);

        double prev = degreeValue;

        // Apply increment logic based on current type
        if (currentType == "Int")
            degreeValue += 0.5;  // move toward Ext
        else // Ext
            degreeValue += 0.5;  // move more Ext

        // Handle sign change and update type
        if (prev < 0 && degreeValue >= 0)
            CommonStorage::instance().setFemurRotationType("Ext");
        else if (prev >= 0 && degreeValue < 0)
            CommonStorage::instance().setFemurRotationType("Int");

        m_objGapBalUI->m_qlblValueIntExtFemur->setText(QString::number(std::abs(degreeValue)) + QChar(0x00B0));
        m_objGapBalUI->m_qlblIntExtFemur->setText(CommonStorage::instance().get_FemurRotationType());
        m_objGapBalUI->m_qlblIntExtTibia->setText(CommonStorage::instance().get_TibiaRotationType());
        CommonStorage::instance().setFemurRotation(degreeValue, 0);





        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });

    connect(/*f2->ui->leftUp*/m_objGapBalUI->col2top_btn_up_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {


     SPDLOG_INFO("col2top_btn_up_left click");
        m_objGapBalProc->m_iselectedMode = 1;


        qDebug()<<"m_objGapBalUI->col2top_btn_up_left";

        m_objGapBalProc->PlaneMovement("pushButton_FAleftdown" , 2);
        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

        // Left button click
        double& degreeValue = m_objGapBalProc->internalexternalResection;
        QString currentType = CommonStorage::instance().get_FemurRotationType();

        // Adjust sign to match type before decrementing
        if (currentType == "Int" && degreeValue >= 0)
            degreeValue = -std::abs(degreeValue);
        else if (currentType == "Ext" && degreeValue < 0)
            degreeValue = std::abs(degreeValue);

        double prev = degreeValue;

        // Apply decrement logic based on current type
        if (currentType == "Int")
            degreeValue -= 0.5;  // move more Int
        else // Ext
            degreeValue -= 0.5;  // move toward Int

        // Handle sign change and update type
        if (prev < 0 && degreeValue >= 0)
            CommonStorage::instance().setFemurRotationType("Ext");
        else if (prev >= 0 && degreeValue < 0)
            CommonStorage::instance().setFemurRotationType("Int");

        m_objGapBalUI->m_qlblValueIntExtFemur->setText(QString::number(std::abs(degreeValue)) + QChar(0x00B0));
        m_objGapBalUI->m_qlblIntExtFemur->setText(CommonStorage::instance().get_FemurRotationType());
        m_objGapBalUI->m_qlblIntExtTibia->setText(CommonStorage::instance().get_TibiaRotationType());
        CommonStorage::instance().setFemurRotation(degreeValue, 0);





        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });


    connect(/*f2->ui->leftUp*/m_objGapBalUI->col2btm_btn_down_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {


      SPDLOG_INFO("col2btm_btn_down_right click");
        qDebug()<<"pushButton_TArightdown";
        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2btm_btn_down_right";

        m_objGapBalProc->PlaneMovement("pushButton_TArightdown" , 2);


        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));




        double& degreeValue = m_objGapBalProc->internalexternalResection_tibia;
        QString currentType = CommonStorage::instance().get_TibiaRotationType();

        // Normalize sign to current type
        if (currentType == "Int" && degreeValue >= 0)
            degreeValue = -std::abs(degreeValue);
        else if (currentType == "Ext" && degreeValue < 0)
            degreeValue = std::abs(degreeValue);

        double prev = degreeValue;

        // Always increase (toward Ext if Int, or more Ext)
        degreeValue += 0.5;

        if (prev < 0 && degreeValue >= 0)
            CommonStorage::instance().setTibiaRotationType("Ext");
        else if (prev >= 0 && degreeValue < 0)
            CommonStorage::instance().setTibiaRotationType("Int");


        m_objGapBalUI->m_qlblValueIntExtTibia->setText(QString::number(std::abs(degreeValue)) + QChar(0x00B0));
        m_objGapBalUI->m_qlblIntExtFemur->setText(CommonStorage::instance().get_FemurRotationType());
        m_objGapBalUI->m_qlblIntExtTibia->setText(CommonStorage::instance().get_TibiaRotationType());
        CommonStorage::instance().setTibiaRotation(degreeValue, 0);



        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
    });


    connect(/*f2->ui->leftUp*/m_objGapBalUI->col2btm_btn_down_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {


    SPDLOG_INFO("col2btm_btn_down_left click");
        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2btm_btn_down_left";

        m_objGapBalProc->PlaneMovement("pushButton_TAleftdown" , 2);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


        double& degreeValue = m_objGapBalProc->internalexternalResection_tibia;
        QString currentType = CommonStorage::instance().get_TibiaRotationType();

        // Normalize sign to current type
        if (currentType == "Int" && degreeValue >= 0)
            degreeValue = -std::abs(degreeValue);
        else if (currentType == "Ext" && degreeValue < 0)
            degreeValue = std::abs(degreeValue);

        double prev = degreeValue;

        // Always decrease (toward Int if Ext, or more Int)
        degreeValue -= 0.5;

        if (prev < 0 && degreeValue >= 0)
            CommonStorage::instance().setTibiaRotationType("Ext");
        else if (prev >= 0 && degreeValue < 0)
            CommonStorage::instance().setTibiaRotationType("Int");


        m_objGapBalUI->m_qlblValueIntExtTibia->setText(QString::number(std::abs(degreeValue)) + QChar(0x00B0));
        m_objGapBalUI->m_qlblIntExtFemur->setText(CommonStorage::instance().get_FemurRotationType());
        m_objGapBalUI->m_qlblIntExtTibia->setText(CommonStorage::instance().get_TibiaRotationType());
        CommonStorage::instance().setTibiaRotation(degreeValue, 0);





        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
    });


    connect(/*f2->ui->leftUp*/m_objGapBalUI->col2top_btn_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {

       SPDLOG_INFO("col2top_btn_left click");
        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2top_btn_left";

        m_objGapBalProc->PlaneMovement("pushButton_FAleft" , 2);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));
        //            }



        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });
    connect(/*f2->ui->rightUp*/m_objGapBalUI->col2top_btn_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {


       SPDLOG_INFO("col2top_btn_right click");
        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2top_btn_right";


        m_objGapBalProc->PlaneMovement("pushButton_FAright" , 2);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));
        //            }


        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });


    connect(/*f2->ui->leftDown*/ m_objGapBalUI->col2btm_btn_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {

        m_objGapBalProc->m_iselectedMode = 1;
  SPDLOG_INFO("col2btm_btn_left click");
        qDebug()<<"m_objGapBalUI->col2btm_btn_left";

        m_objGapBalProc->PlaneMovement("pushButton_TAleft" , 2);


        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));



        //        }


        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
    });
    connect(/*f2->ui->rightDown*/m_objGapBalUI->col2btm_btn_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {

    SPDLOG_INFO("col2btm_btn_right click");

        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2btm_btn_right";

        m_objGapBalProc->PlaneMovement("pushButton_TAright" , 2);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
    });

    connect(/*f2->ui->upUp*/m_objGapBalUI->col2top_btn_up,&QPushButton::clicked,this,[this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex](){

        SPDLOG_INFO("col2top_btn_up click");

        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2top_btn_up";


        m_objGapBalProc->PlaneMovement("pushButton_FAup" , 2);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));

        //        }

        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });

    connect(/*f2->ui->downUp*/ m_objGapBalUI->col2top_btn_down,&QPushButton::clicked,this,[this,varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex](){

  SPDLOG_INFO("col2top_btn_down click");
        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2top_btn_down";

        m_objGapBalProc->PlaneMovement("pushButton_FAdown" , 2);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


        //        }

        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();
    });

    connect(/*f2->ui->upDown*/ m_objGapBalUI->col2btm_btn_up, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {
     SPDLOG_INFO("col2btm_btn_up click");
        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2btm_btn_up";

        m_objGapBalProc->PlaneMovement("pushButton_TAup" , 2);


        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
    });

    connect(/*f2->ui->downDown*/m_objGapBalUI->col2btm_btn_down, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {

      SPDLOG_INFO("col2btm_btn_down click");
        m_objGapBalProc->m_iselectedMode = 1;

        qDebug()<<"m_objGapBalUI->col2btm_btn_down";

        m_objGapBalProc->PlaneMovement("pushButton_TAdown" , 2);

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));


        //        }
        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();



    });

    //column 3

    connect(m_objGapBalUI->col3_btn_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {
    SPDLOG_INFO("col3_btn_left click");
        qDebug()<<"col3_btn_left";


        m_objGapBalProc->m_iselectedMode = 0;
        m_objGapBalProc->PlaneMovement("pushButton_flexionleft" , 1);
        //            }else{
//        m_objGapBalProc->m_iselectedMode = 1;
//        m_objGapBalProc->PlaneMovement("pushButton_flexionleft" , 2);

        //            }


        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));
        // Read the current degree value from the label (string)


        double degreeValue = m_objGapBalProc->flexionExtensionResction;
        // Increase the value by 0.5
        degreeValue -= 0.5;
        // Update the label with the new value as a string with ° symbol
        m_objGapBalUI->m_qlblValueFlexExt->setText(QString::number(std::abs(degreeValue), 'f', 2) + QChar(0x00B0));
        m_objGapBalProc->flexionExtensionResction = degreeValue;


         CommonStorage::instance().setflexionangle( m_objGapBalProc->flexionExtensionResction,0);




        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();



    });


    connect(m_objGapBalUI->col3_btn_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {
          qDebug()<<"col3_btn_right";
      SPDLOG_INFO("col3_btn_right click");
        m_objGapBalProc->m_iselectedMode = 0;
        m_objGapBalProc->PlaneMovement("pushButton_flexionright" , 1);
        //            }else{
//        m_objGapBalProc->m_iselectedMode = 1;
//        m_objGapBalProc->PlaneMovement("pushButton_flexionright" , 2);
        //            }

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));






        double degreeValue = m_objGapBalProc->flexionExtensionResction;
        // Increase the value by 0.5
        degreeValue += 0.5;
        // Update the label with the new value as a string with ° symbol
        m_objGapBalUI->m_qlblValueFlexExt->setText(QString::number(std::abs(degreeValue), 'f', 2) + QChar(0x00B0));
        m_objGapBalProc->flexionExtensionResction = degreeValue;


         CommonStorage::instance().setflexionangle( m_objGapBalProc->flexionExtensionResction,0);

        m_objGapBalProc->renderer1->GetRenderWindow()->Render();
        m_objGapBalProc->renderer2->GetRenderWindow()->Render();
        m_objGapBalProc->renderer3->GetRenderWindow()->Render();



    });

    connect(m_objGapBalUI->col3btm_btn_left, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {
        qDebug()<<"col3btm_btn_left";
     SPDLOG_INFO("col3btm_btn_left click");
//        m_objGapBalProc->m_iselectedMode = 0;
        m_objGapBalProc->PlaneMovement("pushButton_posteriorLeft" , 1);
        //            }else{
//        m_objGapBalProc->m_iselectedMode = 1;
//        m_objGapBalProc->PlaneMovement("pushButton_posteriorLeft" , 2);
        //            }

        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


        /*f2->ui->leftLbl3*/m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->/*lateralPosteriorResectionDepth*/medialPosteriorResectionDepth));
        /*f2->ui->rightLbl1*/m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->/*medialPosteriorResectionDepth*/lateralPosteriorResectionDepth));
        /*f2->ui->leftLbl1*/m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->/*lateralProximalResectionDepth*/medialProximalResectionDepth));
        /*f2->ui->rightLbl3*/m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->/*medialProximalResectionDepth*/lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1 /*m_objGapBalProc->total_left_label1*/ = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1 /*m_objGapBalProc->total_right_label1*/ = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        /*f2->ui->leftLbl2*/m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        /*f2->ui->rightLbl2*/m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));





      double degreeValue = m_objGapBalProc->pslopeResection;
        // Increase the value by 0.5
        degreeValue -= 0.5;
        // Update the label with the new value as a string with ° symbol
        m_objGapBalUI->m_qlblValuePosteriorSlope->setText(QString::number(std::abs(degreeValue), 'f', 2) + QChar(0x00B0));
        m_objGapBalProc->pslopeResection = degreeValue;

        CommonStorage::instance().setpslope(m_objGapBalProc->pslopeResection,0);


        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();



    });

    connect(m_objGapBalUI->col3btm_btn_right, &QPushButton::clicked, this, [this, varus_deg, medial_laxity, lateral_laxity,
            medial_laxity_flex, lateral_laxity_flex]() {
        SPDLOG_INFO("col3btm_btn_right click");
        qDebug()<<"col3btm_btn_right";
//        m_objGapBalProc->m_iselectedMode = 0;
        m_objGapBalProc->PlaneMovement("pushButton_posteriorRight" , 1);
        //            }else{
//        m_objGapBalProc->m_iselectedMode = 1;
//        m_objGapBalProc->PlaneMovement("pushButton_posteriorRight" , 2);
        //            }



        m_objGapBalUI->label_col1_left1->setText(QString::number(m_objGapBalProc->medialDistalResectionDepth));
        m_objGapBalUI->label_col1_right1->setText(QString::number(m_objGapBalProc->lateralDistalResectionDepth));
        m_objGapBalUI->label_col1_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col1_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity;
        m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity;
        m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
        m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));

        m_objGapBalUI->label_col2_left1->setText(QString::number(m_objGapBalProc->medialPosteriorResectionDepth));
        m_objGapBalUI->label_col2_right1->setText(QString::number(m_objGapBalProc->lateralPosteriorResectionDepth));
        m_objGapBalUI->label_col2_left3->setText(QString::number(m_objGapBalProc->medialProximalResectionDepth));
        m_objGapBalUI->label_col2_right3->setText(QString::number(m_objGapBalProc->lateralProximalResectionDepth));

        m_objGapBalProc->total_right_label1  = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth + lateral_laxity_flex;
        m_objGapBalProc->total_left_label1  = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth + medial_laxity_flex;
        m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
        m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));








        double degreeValue = m_objGapBalProc->pslopeResection;
        // Increase the value by 0.5
        degreeValue += 0.5;
        // Update the label with the new value as a string with ° symbol
        m_objGapBalUI->m_qlblValuePosteriorSlope->setText(QString::number(std::abs(degreeValue), 'f', 2) + QChar(0x00B0));
        m_objGapBalProc->pslopeResection = degreeValue;

        CommonStorage::instance().setpslope(m_objGapBalProc->pslopeResection,0);


        m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
        m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();



    });


    m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
    m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
    m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();
}









void GapBalInterface::sidebar()
{
     SPDLOG_INFO("sidebar");
    qDebug()<<"sidebar";

    auto incrementValue = [](QLabel* label) {
        int value = label->text().toInt();
        value++;
        label->setText(QString::number(value));
        return value;
    };

    auto decrementValue = [](QLabel* label) {
        int value = label->text().toInt();
        value--;
        label->setText(QString::number(value));
        return value;
    };

    //    //---------------- commented for now --------------//
    ////    //extension
    //    connect(/*ui->checkBox*/, &QPushButton::clicked, [this]() {
    //        // Mark checkBox as active
    //        //ui->checkBox->setStyleSheet("color: rgb(30, 30, 30); background-color: rgb(53, 255, 248);");
    //        //ui->checkBox_2->setStyleSheet("background-color: rgb(0, 0, 0);");

    //        // Process actions for checkBox
    //        DimActorColor(actor1, 1);
    //        DimActorColor(actor2, 1);
    //        DimActorColor(actor5, 1);
    //        DimActorColor(actor6, 1);

    //        // Update renders
    //        m_objGapBalUI->m_pvtkExtension->GetRenderWindow()->Render();
    //        m_objGapBalUI->m_pvtkFlexion->GetRenderWindow()->Render();
    //        m_objGapBalUI->m_pvtkLateral->GetRenderWindow()->Render();
    //    });

    //    //flexion
    //    connect(/*ui->checkBox_2*/, &QPushButton::clicked, [this]() {
    //        // Mark checkBox_2 as active
    //        //ui->checkBox_2->setStyleSheet("color: rgb(30, 30, 30); background-color: rgb(53, 255, 248);");

    //        // Mark checkBox process as done
    //        //ui->checkBox->setStyleSheet("background-color: rgb(0, 0, 0);");
    //        //ui->tick1->setStyleSheet("background-color: green; border: 1px solid white;");
    //        //ui->tick1->setText("✓");

    //        // Process actions for checkBox_2
    //        DimActorColor(actor1, -1);
    //        DimActorColor(actor2, -1);
    //        DimActorColor(actor3, 1);
    //        DimActorColor(actor4, 1);

    //        // Update renders
    //        m_objGapBalUI->m_pvtkExtension->GetRenderWindow()->Render();
    //        m_objGapBalUI->m_pvtkFlexion->GetRenderWindow()->Render();
    //        m_objGapBalUI->m_pvtkLateral->GetRenderWindow()->Render();
    //    });



    connect(m_objGapBalUI->m_qpbfemurde, &QPushButton::clicked, [&, this]() {
        SPDLOG_INFO("femur size decrease click");
        if (currentIndex < m_qsFemurSize.size()) {
            currentIndex++;
            m_objGapBalUI->m_qlfemursize->setText(m_qsFemurSize.at(currentIndex));
             m_objGapBalUI->m_qpbfemurde->setIcon(QIcon(":/icons/Minus circle_enabled.png"));
            qDebug()<<"current Index"<<currentIndex<<m_qsFemurSize.size();
            m_objGapBalUI->m_qpbfemurin->setEnabled(true);
            getFemurplanedetails(m_qsFemurSize.at(currentIndex));

            m_objGapBalProc->updateFemurCut();

            if(m_objGapBalUI->pushButton_implant->isChecked()){
                m_objGapBalProc->showImplant(true);
            }

            if(m_objGapBalUI->pushButton_cut->isChecked()){
                m_objGapBalProc->showCut(true);
            }
        }
        if(currentIndex==m_qsFemurSize.size()-1)
        {
            m_objGapBalUI->m_qpbfemurde->setEnabled(false); // Disable button
        m_objGapBalUI->m_qpbfemurde->setIcon(QIcon(":/icons/Minus_circle.png"));
        }

    });

    connect(m_objGapBalUI->m_qpbfemurin, &QPushButton::clicked, [&, this]() {
     SPDLOG_INFO("femur size increase click");
        if (currentIndex > 0) {

            currentIndex--;
            m_objGapBalUI->m_qlfemursize->setText(m_qsFemurSize.at(currentIndex));
            m_objGapBalUI->m_qpbfemurin->setIcon(QIcon(":/icons/Plus_circle.png"));
            m_objGapBalUI->m_qpbfemurin->setEnabled(true);
            m_objGapBalUI->m_qpbfemurde->setEnabled(true);
            getFemurplanedetails(m_qsFemurSize.at(currentIndex));

            m_objGapBalProc->updateFemurCut();

            if(m_objGapBalUI->pushButton_implant->isChecked()){
                m_objGapBalProc->showImplant(true);
            }

            if(m_objGapBalUI->pushButton_cut->isChecked()){
                m_objGapBalProc->showCut(true);
            }
        }
        if (currentIndex == 0) {
            m_objGapBalUI->m_qpbfemurin->setIcon(QIcon(":/icons/Plus circle-1.png"));
            m_objGapBalUI->m_qpbfemurin->setEnabled(false);
        }

    });

    connect(m_objGapBalUI->m_qpbpolyde, &QPushButton::clicked, [&, this]() {
        m_objGapBalProc->tInc = decrementValue(m_objGapBalUI->m_qlpolysize);

    });

    connect(m_objGapBalUI->m_qpbpolyin, &QPushButton::clicked, [&, this]() {
        m_objGapBalProc->tInc = incrementValue(m_objGapBalUI->m_qlpolysize);
    });


}

void GapBalInterface::resetUI()
{

    SPDLOG_INFO("Entered resetUI in Gap Balancing");
    qDebug() <<"Entered resetUI in Gap Balancing";
    m_objGapBalUI->m_qlblValueVarusValgusFemur->setText(QString("0") + QChar(0x00B0));
    m_objGapBalUI->m_qlblValueVarusValgusTibia->setText(QString("0") + QChar(0x00B0));

    m_objGapBalUI->qlblvalueMedLax_Ext->setText("0 ");
    m_objGapBalUI->qlblvalueLatLax_Ext->setText("0 ");

    m_objGapBalUI->m_qlblValueIntExtFemur->setText(QString("0") + QChar(0x00B0));
    m_objGapBalUI->m_qlblValueIntExtTibia->setText(QString("0") + QChar(0x00B0));

    m_objGapBalUI->qlblvalueMedLax_Flex->setText("0 ");
    m_objGapBalUI->qlblvalueLatLax_Flex->setText("0 ");

    m_objGapBalUI->label_col1_left1->setText("0 ");
    m_objGapBalUI->label_col1_right1->setText("0 ");
    m_objGapBalUI->label_col1_left3->setText("0 ");
    m_objGapBalUI->label_col1_right3->setText("0 ");
    m_objGapBalUI->label_col1_left2->setText("0 ");
    m_objGapBalUI->label_col1_right2->setText("0 ");

    m_objGapBalUI->label_col2_left1->setText("0 ");
    m_objGapBalUI->label_col2_right1->setText("0 ");
    m_objGapBalUI->label_col2_left3->setText("0 ");
    m_objGapBalUI->label_col2_right3->setText("0 ");

    m_objGapBalUI->label_col2_left2->setText("0 ");
    m_objGapBalUI->label_col2_right2->setText("0 ");

    //re-setting values to be sent to resection
    m_objGapBalProc->medialDistalResectionDepth = 0;
    m_objGapBalProc->lateralDistalResectionDepth = 0;
    m_objGapBalProc->medialProximalResectionDepth = 0;
    m_objGapBalProc->lateralProximalResectionDepth = 0;
    m_objGapBalProc->medialPosteriorResectionDepth = 0;
    m_objGapBalProc->lateralPosteriorResectionDepth = 0;
    m_objGapBalProc->varusValgusResection = 0;
    m_objGapBalProc->flexionExtensionResction = 0;

}

void GapBalInterface::slotResDepths(double medialDistalResectionDepth, double lateralDistalResectionDepth, double medialPosteriorResectionDepth, double lateralPosteriorResectionDepth, double medialProximalResectionDepth, double lateralProximalResectionDepth)
{
     SPDLOG_INFO("slotResDepths in Gap Balancing,medialDistalResectionDepth,lateralDistalResectionDepth, medialProximalResectionDepth,lateralProximalResectionDepth, {} {} {} {}", medialDistalResectionDepth, lateralDistalResectionDepth, medialProximalResectionDepth, lateralProximalResectionDepth);
    qDebug()<<" GapBalInterface ;; slot recieved "<<medialDistalResectionDepth;

    m_objGapBalUI->label_col1_left1->setText(QString::number(medialDistalResectionDepth));
    m_objGapBalUI->label_col1_right1->setText(QString::number(lateralDistalResectionDepth));
    m_objGapBalUI->label_col1_left3->setText(QString::number(medialProximalResectionDepth));
    m_objGapBalUI->label_col1_right3->setText(QString::number(lateralProximalResectionDepth));
    //    m_objGapBalProc->total_right_label = m_objGapBalProc->lateralDistalResectionDepth + m_objGapBalProc->lateralProximalResectionDepth+medial_laxity;
    //    m_objGapBalProc->total_left_label = m_objGapBalProc->medialDistalResectionDepth + m_objGapBalProc->medialProximalResectionDepth+lateral_laxity;
    //    m_objGapBalUI->label_col1_left2->setText(QString::number(m_objGapBalProc->total_left_label));
    //    m_objGapBalUI->label_col1_right2->setText(QString::number(m_objGapBalProc->total_right_label));


    m_objGapBalUI->label_col2_left1->setText(QString::number(medialPosteriorResectionDepth));
    m_objGapBalUI->label_col2_right1->setText(QString::number(lateralPosteriorResectionDepth));
    m_objGapBalUI->label_col2_left3->setText(QString::number(medialProximalResectionDepth));
    m_objGapBalUI->label_col2_right3->setText(QString::number(lateralProximalResectionDepth));
    //    m_objGapBalProc->total_right_label1 = m_objGapBalProc->lateralPosteriorResectionDepth + m_objGapBalProc->lateralProximalResectionDepth+medial_laxity_flex;
    //    m_objGapBalProc->total_left_label1 = m_objGapBalProc->medialPosteriorResectionDepth + m_objGapBalProc->medialProximalResectionDepth+lateral_laxity_flex;
    //    m_objGapBalUI->label_col2_left2->setText(QString::number(m_objGapBalProc->total_left_label1));
    //    m_objGapBalUI->label_col2_right2->setText(QString::number(m_objGapBalProc->total_right_label1));



    m_objGapBalUI->m_pvtkwExtension->GetRenderWindow()->Render();
    m_objGapBalUI->m_pvtkwFlexion->GetRenderWindow()->Render();
    m_objGapBalUI->m_pvtkwLateral->GetRenderWindow()->Render();

}

void GapBalInterface::slotimplantPlaneDb(QMap<QString, QVariant> femurPlaneData)
{
    SPDLOG_INFO("Femur Implant Plane Details in Gap Bal Interface");
    qDebug()<<"slotimplantPlaneDb";
     //Femur Implant plane details from Database for drawing Planes
     femurPlaneDetails = femurPlaneData;



     for (const QVariant &variantList : femurPlaneDetails.values()) {
         QVariantList list = variantList.toList();


     // Check size and get the second element (index 1)
     if (list.size() > 1) {
         QVariant secondElement = list.at(1);
         QString FemurSize = secondElement.toString();

         m_qsFemurSize<<FemurSize;

         qDebug() << "Value D:" << m_qsFemurSize;  // Should print "D"
     } else {
         qDebug() << "List does not have a second element.";
     }
     }

     SPDLOG_INFO("Femur Implant Plane in Gap Bal Interface: Size F");
     m_objGapBalUI->m_qlfemursize->setText(m_qsFemurSize.at(0));// Set the default femur size the highest Size
    getFemurplanedetails(m_qsFemurSize.at(0));

  //   emit signalFemurSize(m_qsFemurSize);

}

void GapBalInterface::updateButtons() {
     SPDLOG_INFO("updateButtons in Gap Balancing");
     m_objGapBalUI->m_qpbfemurde->setEnabled(currentIndex > 0);
     m_objGapBalUI->m_qpbfemurin->setEnabled(currentIndex < m_qsFemurSize.size() - 1);
}

void GapBalInterface::slotFemurSize(double length, double width, double height)
{
//      SPDLOG_INFO("slotFemurSize in Gap Balancing, {} {} {}", length, height, width);
//    double femlength = length;
//    double femwidth = width;
//    double femheight = height;

//    for (const QVariant &variantList : femurPlaneDetails.values()) {
//        QVariantList list = variantList.toList();

//          double APfem = list.at(2).toDouble();   // Index 2 = third element
//           double MLFem = list.at(3).toDouble();  // Index 3 = fourth element

//           qDebug() << "Third Element:" << femheight;
//           qDebug() << "Fourth Element:" << femwidth;

////           QVariant secondElement = list.at(1);
////           QString FemurSize = secondElement.toString();

//         //  m_qsFemurSize<<FemurSize;

//           if (femheight >  59.197  && femwidth > 63.384) {
//               qDebug()<<"Femur Size D";
//               m_objGapBalUI->m_qlfemursize->setText(m_qsFemurSize.at(2));// Set the default femur size the highest Size
//               getFemurplanedetails(m_qsFemurSize.at(2));
//               currentIndex=2;
//               return;

//               qDebug()<<"FemurSize";
//           } else if (femheight <=  59.197 &&  femheight >59.183  && femwidth > 61.804 &&  femwidth <= 63.384) {
//                qDebug()<<"Femur Size E";
//               m_objGapBalUI->m_qlfemursize->setText(m_qsFemurSize.at(1));// Set the default femur size the highest Size
//               getFemurplanedetails(m_qsFemurSize.at(1));
//                currentIndex=1;
//               return;

//           } else if (femheight <  59.183   &&  femwidth <= 61.804) {
//                qDebug()<<"Femur Size F";
//               m_objGapBalUI->m_qlfemursize->setText(m_qsFemurSize.at(0));// Set the default femur size the highest Size
//               getFemurplanedetails(m_qsFemurSize.at(0));
//                currentIndex=0;
//               return;

//           }
//           else
//           {
//               qDebug()<<"Femur Size F in else condition";
//               m_objGapBalUI->m_qlfemursize->setText(m_qsFemurSize.at(0));// Set the default femur size the highest Size
//               getFemurplanedetails(m_qsFemurSize.at(0));
//                currentIndex=0;
//               return;

//           }

//    }

}
