/*
    File Name       : patientdbm.cpp
    Project Name    : VTPS
    Created         : 12-03-2024
    Description     : Source file containing implementation for
                      Patient Database Management
    Author(s)       : Anagha M. Gandha
    Version Number  : v0.1
*/

#include "patientreginterface.h"

PatientRegInterface::PatientRegInterface(QWidget *parent) : QWidget(parent)
{
    qDebug()<<"********Start of PatientDBM UI ctor";
    SPDLOG_INFO("PatientRegInterface");

    //initialize class objects
    m_objPatientReg = new PatientRegistrationUI;
    m_objDbManager = new PatienttableUI;
    //m_objProject = new ProjectWidget;


    m_objKeyboard = new VirtualKeyboard(this);
    m_objKeyboard->setWindowFlags(Qt::Tool | Qt::FramelessWindowHint |
                                  Qt::WindowStaysOnTopHint | Qt::WindowDoesNotAcceptFocus);
    m_objKeyboard->setAttribute(Qt::WA_ShowWithoutActivating);
    m_objKeyboard->setFocusPolicy(Qt::NoFocus);
    m_objKeyboard->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);


    m_objPatientReg->setKeyboard(m_objKeyboard);
    m_objDbManager->setKeyboard(m_objKeyboard);


    QPoint fixedPos(25, 550); // adjust X,Y as needed
     m_objKeyboard->resize(1350, 350);
    m_objKeyboard->move(fixedPos);
    m_objKeyboard->hide(); // hide initially




    //--------------Main widget-----------//
    QHBoxLayout* qhblPatReg = new QHBoxLayout;
    qhblPatReg->addWidget(m_objPatientReg);
    QWidget*  qwPatReg = new QWidget;
    qwPatReg->setLayout(qhblPatReg);


    QHBoxLayout* qphblPatientPage = new QHBoxLayout;
    qphblPatientPage->addWidget(m_objDbManager,80);
    qphblPatientPage->addWidget(qwPatReg,20);
    qphblPatientPage->setContentsMargins(0,0,0,0);


    QWidget* qpwPatientPage = new QWidget;
    qpwPatientPage->setLayout(qphblPatientPage);

    QVBoxLayout* qpvblMain = new QVBoxLayout;
    qpvblMain ->addWidget(qpwPatientPage);
    this->setLayout(qpvblMain);

//    //display patient details from selected row only in next page(Patient page)
//    connect(m_objDbManager,&DbManager::selectedRowContents,
//            m_objProject, &ProjectWidget::displayPatientDetails);


    //edit pat details
    connect(m_objDbManager, &PatienttableUI::SignalString,
            m_objPatientReg,&PatientRegistrationUI::EditPatientForm);

    connect(m_objDbManager->m_qptableView,&QTableView::clicked,
            m_objDbManager, &PatienttableUI::GetRowContents);

    //added on 12-07-2024
    //-------- filter by keyword ---------//
    connect(m_objDbManager, &PatienttableUI::SignalSendKeyword,
            m_objDbManager, &PatienttableUI::FilterByKeyword);
    connect(m_objDbManager, &PatienttableUI::SignalSendDate,
            m_objDbManager, &PatienttableUI::FilterByDate);


    connect(m_objDbManager->m_qbtnSearchByKeyword, &QPushButton::clicked,
            m_objDbManager, &PatienttableUI::StartKeywordSearch);
    connect(m_objDbManager->m_qbtnSearchByDate, &QPushButton::clicked,
            m_objDbManager, &PatienttableUI::StartDateSearch);


    //added on 17-07-2024
    //-------- update table after editing ---------//
    connect(m_objPatientReg, &PatientRegistrationUI::signalUpdateDetails,
            m_objDbManager, &PatienttableUI::UpdateDBTable);

    connect(m_objPatientReg->m_qpbUpdate, &QPushButton::clicked,
            m_objDbManager, &PatienttableUI::RefreshTable);

    //enable new reg //23-07-2024
    connect(m_objDbManager, &PatienttableUI::SignalEnableNewReg,
            m_objPatientReg, &PatientRegistrationUI::EnableNewReg);



    //anagha 19-07-2025
    connect(m_objDbManager, &PatienttableUI::signalImagelessPatReg,
            m_objPatientReg, &PatientRegistrationUI::NewRegistrationImgless);

    //bhavya

    m_objDbManager->dateEditFrom->setFocusPolicy(Qt::ClickFocus);
    m_objDbManager->dateEditTo->setFocusPolicy(Qt::ClickFocus);


    // Get internal editors *after widgets are visible*
    QTimer::singleShot(0, this, [this]() {
        QLineEdit* fromLE = m_objDbManager->dateEditFrom->findChild<QLineEdit*>();
        QLineEdit* toLE   = m_objDbManager->dateEditTo->findChild<QLineEdit*>();

        connect(qApp, &QApplication::focusChanged, this,
            [this, fromLE, toLE](QWidget* old, QWidget* now)
        {
            QList<QWidget*> inputWidgets = {
                // PatientRegistration line edits
                m_objPatientReg->m_qplineEditPatName,
                m_objPatientReg->m_qplineEditPatAge,
                m_objPatientReg->m_qplineEditPatAddress,
                m_objPatientReg->m_qplineEditRefPhysician,
                m_objPatientReg->m_qplineEditPatAadhar,

                // Patienttable line edits and date editors
                m_objDbManager->m_qlineditKeyword,
                m_objDbManager->dateEditFrom,
                m_objDbManager->dateEditTo,
                fromLE, toLE
            };

            bool focused = false;
            for (QWidget* w : inputWidgets)
            {
                if (w && (w == now || w->isAncestorOf(now)))
                {
                    focused = true;
                    break;
                }
            }

            if (focused)
            {
                if (!m_objKeyboard->isVisible())
                    m_objKeyboard->show();
            }
            else if (!m_objKeyboard->isAncestorOf(now))
            {
                m_objKeyboard->hide();
            }
        });
    });







    //get last patient ID
//    connect(m_objDbManager, &DbManager::getLastId, m_objPatientReg,
//            &PatientRegistrationUI::NewRegistration);
//    connect( m_objPatientReg, &PatientRegistrationUI::signalgetlastPatID, m_objDbManager, &DbManager::slotgetLastPatId);
    //added 24-07-2024
//    connect(m_objPatientReg, &PatientRegistrationUI::SignalClearEntry,
//            m_objDbManager, &DbManager::DeleteFromDB);


    qDebug()<<"*********End of homepage ctor";
}
