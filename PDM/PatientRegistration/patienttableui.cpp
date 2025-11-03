/*
    File Name       : dbmanager.cpp
    Project Name    : TKA
    Created         : 12-03-2024
    Description     : Source file for connecting to Database, query, retrieval, etc
                      and displaying the database model to GUI.
    Author(s)       : Anagha M. Gandha
    Version Number  : v0.1
*/

#include "patienttableui.h"



PatienttableUI::PatienttableUI(QWidget *parent) : QWidget(parent)
{
    qDebug()<<"*********Start of DbManager ctor";
    InitializeWin();
    qDebug()<<"*********End of DbManager ctor";
}

void PatienttableUI::InitializeWin()
{
    qDebug()<<"*********InitializeWin in DbManager";

    m_objPatientData = new patientdata;
    m_objImageSelectionInterface = new ImageSelectionInterface;

    m_qpsqlTblModel = new QSqlTableModel(this, m_qsqlPatientDb);
    m_qptableView = new QTableView;
    m_qpsqlTblModel->setEditStrategy(QSqlTableModel::OnFieldChange);
    m_qpsqlTblModel->setTable("patient");
    m_qpsqlTblModel->select();     //to populate the model with data
    m_qptableView->setModel(m_qpsqlTblModel);
    m_qptableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_qptableView->setObjectName("patienttable");
    m_qptableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_qptableView->resizeRowsToContents();
    m_qptableView->setSortingEnabled(false);
    m_qptableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_qptableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_qptableView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_qptableView->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    m_qptableView->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    m_qptableView->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);
    m_qptableView->horizontalHeader()->setSectionResizeMode(6, QHeaderView::Stretch);
    // m_qptableView->horizontalHeader()->setSectionResizeMode(7, QHeaderView::Stretch);
    m_qptableView->horizontalHeader()->setSectionResizeMode(7, QHeaderView::Stretch);
    m_qptableView->horizontalHeader()->setSectionResizeMode(8, QHeaderView::Stretch);
    m_qptableView->setShowGrid(true);
    m_qptableView->update();

    m_qptableView->setAlternatingRowColors(true);

    m_qptableView->hideColumn(5);//address
    m_qptableView->hideColumn(7);//aadhaar

    //add Edit, View, Delete buttons
    //m_qptableView->setIndexWidget(m_qptableView->model()->index(0,2), new QPushButton);

    //qss for patient table


    //    m_qptableView->setStyleSheet("QTableView { background-color: transparent; font-size:20px; font-family-Inter; font-weight:normal; border-color:transparent;}"
    //                                              "QTableView::item:hover { "
    //                                              "  background-color:transparent;  border-color:transparent;" // Hover color
    //                                              "} "
    //                                              "QTableView::item {  margin-top:2px; margin-bottom:2px;  background-color: transparent; border-color:transparent;} "
    //                                              "QTableView::item:selected { "
    //                                              "    background-color: transparent;  border-color:transparent;"  // Selection color
    //                                              "}");




    m_qlineditKeyword = new QLineEdit;
    m_qlineditKeyword->setPlaceholderText("Search by keyword");
    m_qlineditKeyword->setFixedSize(200,30);
    m_qlineditKeyword->setClearButtonEnabled(true);

    QLabel* lblDateFrom = new QLabel("Date   From :");
    lblDateFrom->setAlignment(Qt::AlignCenter);
    lblDateFrom->setObjectName("pdmlblsearch");
    lblDateFrom->setFixedSize(200,30);
    QLabel* lblDateTo = new QLabel("To");
    lblDateTo->setObjectName("pdmlblsearch");
    lblDateTo->setAlignment(Qt::AlignCenter);
    lblDateTo->setFixedSize(25,30);

    dateEditFrom = new CustomDateEdit;
    dateEditFrom->setStyleSheet("font-size:16px;");//16

    dateEditTo = new CustomDateEdit;
    dateEditTo->setStyleSheet("font-size:16px;");//16


    dateEditFrom->setMinimumDate(QDate(1990,01,01));
    dateEditFrom->setFixedSize(120,30);
    dateEditFrom->setToolTip("Select any date from 01-01-1990");

    dateEditTo->setMaximumDate(QDate::currentDate());
    dateEditTo->setFixedSize(120,30);
    dateEditTo->setToolTip("valid date till today");

    dateEditFrom->setDate(QDate(1990,01,01));

    dateEditTo->setDate(QDate::currentDate());

    //added on 11-07-2024
    m_qbtnSearchByKeyword = new QPushButton();
    m_qbtnSearchByKeyword->setFixedSize(40,10);
    m_qbtnSearchByKeyword->setIcon(QIcon(":/icons/Search.png"));
    m_qlineditKeyword->setClearButtonEnabled(true);
    //qbtnSearchByKeyword->setToolTip("Search by keyword only");  "font-size:16px;"
    m_qbtnSearchByDate = new QPushButton("Filter");
    //m_qbtnSearchByDate->setStyleSheet("QPushButton { width: 60px; height: 20px; font-size:16px; font-family-Inter; font-weight:normal;}");
    //m_qbtnSearchByDate->setObjectName("filterbtn");
    m_qbtnSearchByDate->setObjectName("m_SelectButton");
    m_qbtnSearchByDate->setToolTip("Filter between selected dates");
    m_qbtnSearchByDate->setCheckable(true);




    m_qbtnRefresh = new QPushButton();
    m_qbtnRefresh->setFixedSize(40, 40);
    m_qbtnRefresh->setStyleSheet("QPushButton { width: 60px; height: 20px; }");
    m_qbtnRefresh->setIcon(QIcon(":/icons/refreshbtn.png"));  // Replace with your refresh icon path
    m_qbtnRefresh->setToolTip("Refresh Table");


    //anagha 18-07-2025
    m_qlineditKeyword->setStyleSheet("font-size:18px;font-family-Inter; font-weight:normal;");
    lblDateFrom->setStyleSheet("font-size:18px;font-family-Inter; font-weight:normal;");
    lblDateTo->setStyleSheet("font-size:18px;font-family-Inter; font-weight:normal;");
    //m_qbtnSearchByDate->setStyleSheet("font-size:18px;");



    QHBoxLayout*  topLayout = new QHBoxLayout;
    //topLayout->addStretch(20);
    topLayout->setAlignment(Qt::AlignTop);
    topLayout->addWidget(m_qlineditKeyword, 0, Qt::AlignRight);
    topLayout->addWidget(m_qbtnSearchByKeyword,0, Qt::AlignTop); //added


    dateEditFrom->setEnabled(true);
    dateEditTo->setEnabled(true);
    m_qbtnSearchByDate->setEnabled(true);
    lblDateFrom->setEnabled(true);
    lblDateTo->setEnabled(true);

    //commented on 17-07-2024
    //filter by date
    topLayout->addSpacing(70);
    topLayout->addWidget(lblDateFrom);
    topLayout->addWidget(dateEditFrom);
    topLayout->addWidget(lblDateTo);
    topLayout->addWidget(dateEditTo);
    topLayout->addWidget(m_qbtnSearchByDate,0,Qt::AlignLeft); //added
    topLayout->setSpacing(5);
    topLayout->addWidget(m_qbtnRefresh, 1, Qt::AlignLeft);

    QWidget*   topWidget  = new QWidget;
    topWidget->setLayout(topLayout);

    //added by Parvathy
    //    m_qbtnSelectPatient= new QPushButton("Select"); //button commented
    //    m_qbtnSelectPatient->setObjectName("m_SelectButton");
    //    m_qbtnSelectPatient->setCheckable(true);

    //    QHBoxLayout*  m_qhblBottomLayout = new QHBoxLayout;
    //    m_qhblBottomLayout->addWidget(m_qbtnSelectPatient);
    //    m_qhblBottomLayout->setAlignment(Qt::AlignCenter);
    //    qDebug()<<"opened db 5";

    //    QWidget*   bottomWidget  = new QWidget;
    //    bottomWidget->setLayout(m_qhblBottomLayout);
    //qDebug()<<"opened db 6";


    m_qpvblSearchLayout = new QVBoxLayout;
    m_qpvblSearchLayout->addWidget(topWidget);
    m_qpvblSearchLayout->addWidget(m_qptableView);
    //m_qpvblSearchLayout->addWidget(bottomWidget);

    m_qwPatient = new  QWidget;
    m_qwPatient->setLayout(m_qpvblSearchLayout);
    //qDebug()<<"opened db 7";

    QVBoxLayout *qvblMiddle = new QVBoxLayout;
    //  qvblMiddle->addWidget(m_qwPatient,90);
    qvblMiddle->addWidget(m_objImageSelectionInterface->m_objImageSelection->qwBrowseSeg);//,10);
    QWidget* qwMiddle = new QWidget;
    qwMiddle->setLayout(qvblMiddle);

    QWidget* dummyForDelet= new QWidget;
    dummyForDelet->setObjectName("dummyForDelet");
    dummyForDelet->setStyleSheet ( "#dummyForDelet"
                                   "{"
                                   "background-color: black;}");





    m_qswMode = new QStackedWidget;
    m_qswMode->insertWidget(0,dummyForDelet);
    m_qswMode->insertWidget(1,qwMiddle);
    m_qswMode->insertWidget(2,m_objImageSelectionInterface->m_objImageSelection->m_qwPatSelect);
    m_qswMode->setCurrentIndex(0);

    m_qpvblMain = new QVBoxLayout;
    m_qpvblMain->addLayout(m_objImageSelectionInterface->m_objImageSelection->m_qpvblBrowseLayout,40);
    m_qpvblMain->addWidget(m_qwPatient,50);
    m_qpvblMain->addWidget(m_qswMode,10);
    this->setLayout(m_qpvblMain);




    m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageLessBtn->setChecked(true);
    switchMode("0");

    m_objImageSelectionInterface->m_objImageSelection->m_qbtnPatientData->hide();
    m_objImageSelectionInterface->m_objImageSelection->m_qbtnPhantomData->hide();
    m_objImageSelectionInterface->m_objImageSelection->m_qbtnPhantomTest->hide();





    //connect clear(x) signal from qlinedit(seach bar) to restore default tableview
    for (int i(0); i < m_qlineditKeyword->children().size(); ++i)
    {
        QAction *myClearAction(qobject_cast<QAction *>(m_qlineditKeyword->children().at(i)));
        // Connect the triggered signal of the clear action to a slot or lambda function
        if (myClearAction)
        {
            connect(myClearAction, &QAction::triggered, this, &PatienttableUI::ClearFilter);
        }
    }

    //Save the selected patient details to the patient data class
    //    connect(m_qbtnSelectPatient, &QPushButton::clicked, this, &PatienttableUI::SelectedPatientDetails);




    connect(this, &PatienttableUI::refreshsignal,
            m_objImageSelectionInterface->m_objImageSelection,&imageselection::refreshview);

    connect(m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalImageMode,
            this,&PatienttableUI::switchMode);

    connect(m_objImageSelectionInterface->m_objImageSelection->m_qpbPatSelect,&QPushButton::clicked,
            this,&PatienttableUI::onSelectButtonClicked);

    connect(m_objImageSelectionInterface->m_objImageSelection,&imageselection::signalSelKnee,
            this, &PatienttableUI::slotSelKnee);

 //bhavya

 //m_qlineditKeyword->installEventFilter(this);
// dateEditFrom->installEventFilter(this);
// dateEditTo->installEventFilter(this);
// QLineEdit* fromLineEdit = dateEditFrom->findChild<QLineEdit*>();
// QLineEdit* toLineEdit = dateEditTo->findChild<QLineEdit*>();
//qApp->installEventFilter(this);
// if (fromLineEdit) fromLineEdit->installEventFilter(this);
// if (toLineEdit) toLineEdit->installEventFilter(this);

 m_qlineditKeyword->clearFocus();
 dateEditFrom->clearFocus();
 dateEditTo->clearFocus();
  m_qlineditKeyword->setFocusPolicy(Qt::ClickFocus);
  dateEditFrom->setFocusPolicy(Qt::ClickFocus);
  dateEditTo->setFocusPolicy(Qt::ClickFocus);

  // Show keyboard when any of these get focus

  connect(dateEditFrom, &CustomDateEdit::focusGained, [this]() { m_objKeyboard->show(); });
  connect(dateEditTo,   &CustomDateEdit::focusGained, [this]() { m_objKeyboard->show(); });
}


//bhavya

//bool PatienttableUI::eventFilter(QObject *obj, QEvent *event)
//{
//    QLineEdit* fromLineEdit = dateEditFrom->findChild<QLineEdit*>();
//    QLineEdit* toLineEdit = dateEditTo->findChild<QLineEdit*>();
//    if (obj == m_qlineditKeyword || obj == fromLineEdit ||
//            obj == toLineEdit )
//    {
//        //show keyboard only if linedit is in focus
//        if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::FocusIn)
//        {


//            //QTimer::singleShot(0, this, [this]() {
//                           m_objKeyboard->show();
//                       //});

//        }

//        else if (event->type() == QEvent::FocusOut)
//        {
//            QTimer::singleShot(0, this, [this]()
//            {
//                QWidget* newFocus = QApplication::focusWidget();
//                QLineEdit* fromLE = dateEditFrom->findChild<QLineEdit*>();
//                QLineEdit* toLE   = dateEditTo->findChild<QLineEdit*>();

//                bool stillInput = (newFocus == m_qlineditKeyword) ||
//                                  (newFocus == dateEditFrom) || (newFocus == fromLE) ||
//                                  (newFocus == dateEditTo)   || (newFocus == toLE);

//                if (!stillInput)
//                    m_objKeyboard->hide();
//            });
//        }

//    }

//    return QWidget::eventFilter(obj, event);

//}





//commented by bhavya
//bool PatienttableUI::eventFilter(QObject* obj, QEvent* event) {
//    if (obj == m_qlineditKeyword) {
//        if (event->type() == QEvent::FocusIn) {
//            m_objKeyboard->show();
//        } else if (event->type() == QEvent::FocusOut) {
//            QTimer::singleShot(0, this, [this](){ m_objKeyboard->hide(); });
//        }
//    }
//    return QWidget::eventFilter(obj, event);
//}


void PatienttableUI::GoToPatRegstr(/*const*/ QStringList &qstrList)
{
    m_qstrEdit = qstrList;
    qDebug()<<"GoToPatRegstr in dbmanager "<<m_qstrEdit;
    emit SignalString(m_qstrEdit); //display the selected table contents in the pat reg form(to edit if needed)
    qDebug()<<"emitted strlist";
}

//void PatienttableUI::TempSlot(QString id, QStringList qstrlistDet)
//{
//    qDebug()<<"TempSlot";
//    m_pid = id;
//    m_qpstrLstUpdatedDetails = qstrlistDet;
//}

void PatienttableUI::slotOnPatientInserted()
{
    qDebug()<<"New Patient Reg";

    m_qpsqlTblModel->select();    // populate the model with data
    m_qptableView->setModel(m_qpsqlTblModel);
    m_qptableView->setShowGrid(true);
    m_qptableView->resizeRowsToContents();
    //sorted by id; ascending
    //    m_qptableView->setSortingEnabled(false);//commented
    m_qptableView->update();

    //m_qpstrLstPatientDetails.clear();//

    m_blNewPatient = true; //flag for new pat reg


    //m_objImageSelectionInterface->m_objImageSelection->m_qpbPatSelect->setChecked(false);



    ////////////
    //QMessageBox::information(this, "Saved", "Details saved successfully.");

    QString msg = "Details saved successfully." ;
    QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "Saved", msg);
    msgBox->setStandardButtons(QMessageBox::Ok);
    msgBox->setAttribute(Qt::WA_DeleteOnClose);
    msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    msgBox->show();

    checkSelectionStatus(m_blNewPatient);

    qDebug()<<"New Patient Reg; End of.";
}

void PatienttableUI::GetRowContents()
{
    //m_objImageSelectionInterface->m_objImageSelection->m_qfbrowseframe->hide(); //commented
    QItemSelectionModel* selmodel = m_qptableView->selectionModel();
    int rowid = selmodel->currentIndex().row();
    qDebug()<<"Selected rowid"<<rowid;

    QStringList qstrlstSelection;
    qstrlstSelection.append(m_qpsqlTblModel->index(rowid,0).data().toString());
    qstrlstSelection.append(m_qpsqlTblModel->index(rowid,1).data().toString());
    qstrlstSelection.append(m_qpsqlTblModel->index(rowid,2).data().toString());
    qstrlstSelection.append(m_qpsqlTblModel->index(rowid,3).data().toString());
    qstrlstSelection.append(m_qpsqlTblModel->index(rowid,4).data().toString());
    qstrlstSelection.append(m_qpsqlTblModel->index(rowid,5).data().toString());
    qstrlstSelection.append(m_qpsqlTblModel->index(rowid,6).data().toString());
    //    qstrlstSelection.append(m_qpsqlTblModel->index(rowid,7).data().toString());
    qstrlstSelection.append(m_qpsqlTblModel->index(rowid,7).data().toString());

    qDebug()<<"qstrlist selection"<<qstrlstSelection;

    //if any row selected, set flag
    m_blPatientSel = true; //anagha 25-08-2025

    m_qstrGender = qstrlstSelection.at(2);
    emit signalPatientGender(m_qstrGender);

    emit refreshsignal();

    //edit pat details in reg ui
    GoToPatRegstr(qstrlstSelection); ////////

    emit patientSelected(qstrlstSelection.first()); //pass pat id to db class

    //m_objImageSelectionInterface->m_objImageSelection->m_qpbPatSelect->setChecked(false);

    //Save the details of the patient selected
    m_objPatientData->patientDetails(qstrlstSelection); //not used?
}

void PatienttableUI::FilterByKeyword(const QString keyword)
{
    QString qstrkeyword = keyword;
    qDebug()<<"FilterByKeyWord; Obtained keyword"<<qstrkeyword;
    QString filter = QString(
                "Patient_id LIKE '%%1%' OR "
                "NAME LIKE '%%1%' OR "
                "GENDER LIKE '%%1%' OR "
                "Age LIKE '%%1%' OR "
                "DOB LIKE '%%1%' OR "
                "ADDRESS LIKE '%%1%' OR "
                "REFPHYSICIAN LIKE '%%1%' OR "
                //          "UID LIKE '%%1%' OR "
                "Aadhaar LIKE '%%1%'"
                ).arg(keyword);

    m_qpsqlTblModel->setFilter(filter);
    m_qpsqlTblModel->select();
    m_qptableView->resizeRowsToContents();
    m_qptableView->setShowGrid(true);



    // Check if any rows are returned after filtering
    if (m_qpsqlTblModel->rowCount() == 0) {
        //QMessageBox::warning(this, "No Results", "No matching records found.");
        QString msg = "No matching records found." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "No Results", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();




    }

}

void PatienttableUI::FilterByDate(const QString fromDate,const QString toDate)
{
    qDebug()<<"FilterByDate";
    // Create filter query
    QString filter = QString("Reg_date BETWEEN '%1' AND '%2'").arg(fromDate, toDate);

    // Apply filter to the table model
    m_qpsqlTblModel->setFilter(filter);
    m_qpsqlTblModel->select();
    m_qptableView->resizeRowsToContents();
    m_qptableView->setShowGrid(true);

    // Check if any rows are returned after filtering
    if (m_qpsqlTblModel->rowCount() == 0)
    {
        int ret=QMessageBox::warning(m_qptableView, "No Results", "No matching records found for the selected date range.");
        if (ret == QMessageBox::Ok)
        {
            qDebug() << "Resetting filter and date fields.";
            m_qpsqlTblModel->setFilter("");  // Clear the filter
            m_qpsqlTblModel->select();  // Refresh the data

            // Reset date fields to default values
            dateEditFrom->setDate(QDate(1990, 1, 1));  // Earliest possible date
            dateEditTo->setDate(QDate::currentDate()); // Today's date
        }
    }
}

void PatienttableUI::RefreshTable(){
    m_qpsqlTblModel->setFilter("");  // Clear the filter
    m_qpsqlTblModel->select();  // Refresh the data

    // Reset date fields to default values
    dateEditFrom->setDate(QDate(1990, 1, 1));  // Earliest possible date
    dateEditTo->setDate(QDate::currentDate()); // Today's date
}

void PatienttableUI::StartKeywordSearch()
{
    qDebug()<<"StartKeywordSearch";

    QString keyword = m_qlineditKeyword->text().trimmed();
    qDebug()<<"keyword"<<keyword;
    emit SignalSendKeyword(keyword);
}

void PatienttableUI::StartDateSearch()
{
    qDebug()<<"StartDateSearch";

    QDate fromDate = dateEditFrom->date();
    QDate toDate = dateEditTo->date();
    qDebug()<<"from and to date"<<dateEditFrom<<dateEditTo;

    // Ensure that 'From' date is not greater than 'To' date
    if (fromDate > toDate)
    {
        //QMessageBox::warning(this, "Invalid Date Range", "The 'From' date cannot be greater than the 'To' date.");

        QString msg = "The 'From' date cannot be greater than the 'To' date." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Invalid Date Range", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        msgBox->show();

        return;
    }

    // Convert dates to string format (optional, if needed for SQL or display)
    QString fromDateString = fromDate.toString("yyyy-MM-dd");
    QString toDateString = toDate.toString("yyyy-MM-dd");
    qDebug()<<"from and to date"<<fromDateString<<toDateString;
    emit SignalSendDate(fromDateString,toDateString);
}

void PatienttableUI::UpdateDBTable(QString patientid,QStringList qstrUpdate)
{
    qDebug()<<"Start of UpdateDBTable";

    // Get the unique ID for the record you want to update
    QString id = patientid;
    qDebug() << "id to be updated"<<id;

    QStringList qstrlistDetails = qstrUpdate;
    // m_qpstrLstUpdatedDetails = qstrUpdate;
    qDebug()<<"str values received in UpdateDBTable : "<<qstrlistDetails;

    //TempSlot(id,qstrlistDetails ); //anagha commented this func on 30-09-2025
    //qDebug()<<"TempSlot";
    m_pid = id;
    m_qpstrLstUpdatedDetails = qstrlistDetails;

    //PatientUpdate(); ////update db and table ui

    id.clear();
    qstrlistDetails.clear();
}

//func not used
void PatienttableUI::PatientUpdate()
{
    qDebug()<<"PatientUpdate in PatienttableUI"<<m_qpstrLstUpdatedDetails;

    if(m_qpstrLstUpdatedDetails.at(1).isEmpty())
    {
        //QMessageBox::warning(this, "Warning", "Please enter name.");
        QString msg = "Please enter name." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Invalid Data", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        msgBox->show();
    }
    else if(m_qpstrLstUpdatedDetails.at(2)=="Select")
    {
        //qDebug()<<"Warning";

        //QMessageBox::warning(this, "Warning", "Please select gender.");
        QString msg = "Please select gender." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Invalid Data", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        msgBox->show();
    }
    else if(m_qpstrLstUpdatedDetails.at(3).isEmpty())
    {
        //QMessageBox::warning(this, "Warning", "Please enter age.");
        QString msg = "Please enter age." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Invalid Data", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        msgBox->show();
    }
    else if(m_qpstrLstUpdatedDetails.at(4)<=0)
    {
//        QMessageBox::warning(this, "Warning", "Please enter valid age.");
        QString msg = "Please enter valid age." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Invalid Data", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        msgBox->show();

    }
    else if(!m_qpstrLstUpdatedDetails.at(7).isEmpty()&&(m_qpstrLstUpdatedDetails.at(7).length() <12 || m_qpstrLstUpdatedDetails.at(7).length() > 12))
    {
        //QMessageBox::warning(this, "Warning", "Please enter valid 12 digit Aadhaar number.");
        QString msg = "Please enter valid 12 digit Aadhaar number." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Invalid Data", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        msgBox->show();
    }
    else
    {
        qDebug() << "Requesting patient update...";
        emit requestPatientUpdate(m_qpstrLstUpdatedDetails, m_pid);
    }
}

void PatienttableUI::slotOnPatientUpdated()
{
    qDebug() << "Patient details updated, refreshing UI.";

    // Refresh the table model
    m_qpsqlTblModel->select();
    m_qptableView->setModel(m_qpsqlTblModel);
    m_qptableView->setShowGrid(true);
    m_qptableView->update();

    //qDebug() << "Table updated after patient update.";

    emit SignalEnableNewReg();  // Notify UI or other components
}

void PatienttableUI::ClearFilter()
{
    qDebug()<<"ClearFilter";
    m_qpsqlTblModel->setFilter("");
    m_qpsqlTblModel->select();
    m_qptableView->resizeRowsToContents();
    m_qptableView->setShowGrid(true);
}

//func not used?
void PatienttableUI::SelectedPatientDetails()
{
    QItemSelectionModel* selmodel = m_qptableView->selectionModel();
    int rowid = selmodel->currentIndex().row();
    qDebug()<<"Selected rowid"<<rowid;

    if (rowid > -1)
    {
        qDebug()<<"SelectedPatientDetails";

        //        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageBasedBtn->setAutoExclusive(false);
        //        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageBasedBtn->setChecked(false);
        //        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageLessBtn->setAutoExclusive(false);
        //        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageLessBtn->setChecked(false);
        //m_objImageSelectionInterface->m_objImageSelection->m_qfbrowseframe->show(); //commented
        //m_objImageSelectionInterface->m_objImageSelection->m_qcbKnee->setCurrentIndex(0); //commented

        //                renderer->RemoveVolume(volume);
        //                m_pvtkOpenGLRenWinSTL->Render();

        emit refreshsignal();

        //??????????????????????
        m_objImageSelectionInterface->m_objImageSelection->buttonGroup->setExclusive(false);
        m_objImageSelectionInterface->m_objImageSelection->m_qbtnPhantomData->setChecked(false);
        m_objImageSelectionInterface->m_objImageSelection->m_qbtnPatientData->setChecked(false);


        QStringList qstrlstSelection;
        qstrlstSelection.append(m_qpsqlTblModel->index(rowid,0).data().toString());
        qstrlstSelection.append(m_qpsqlTblModel->index(rowid,1).data().toString());
        qstrlstSelection.append(m_qpsqlTblModel->index(rowid,2).data().toString());
        qstrlstSelection.append(m_qpsqlTblModel->index(rowid,3).data().toString());
        qstrlstSelection.append(m_qpsqlTblModel->index(rowid,4).data().toString());
        qstrlstSelection.append(m_qpsqlTblModel->index(rowid,5).data().toString());
        qstrlstSelection.append(m_qpsqlTblModel->index(rowid,6).data().toString());
        qstrlstSelection.append(m_qpsqlTblModel->index(rowid,7).data().toString());
        qstrlstSelection.append(m_qpsqlTblModel->index(rowid,8).data().toString());

        qDebug()<<"SelectedPatientDetails"<<qstrlstSelection;
        emit patientSelected(qstrlstSelection.first());
        //Save the details of the patient selected
        m_objPatientData->patientDetails(qstrlstSelection);
    }
    else
    {
        QMessageBox::warning(this, tr("Warning"), tr("Please select a patient"));
    }

}

//        if(!m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageLessBtn->isChecked()
//                &&  m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection->m_qcbKnee->currentText() != "Left Knee"
//                &&  m_objPatientDBM->m_objDbManager->m_objImageSelectionInterface->m_objImageSelection->m_qcbKnee->currentText() != "Right Knee" )
//            QMessageBox::warning(this, tr("Warning"), tr("hjfgkhgkd"));
//        else
//        {


void PatienttableUI::switchMode(const QString &qstrImageMode)
{
    qDebug()<<"switchMode in PatientPage";

    if (qstrImageMode == "0")
    {
        qDebug()<<"Imageless,,";


        m_qswMode->setCurrentIndex(2); //previously 0

        m_objImageSelectionInterface->m_objImageSelection->m_qbtnPatientData->hide();
        m_objImageSelectionInterface->m_objImageSelection->m_qbtnPhantomData->hide();
        m_objImageSelectionInterface->m_objImageSelection->m_qbtnPhantomTest->hide();


        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageBasedBtn->setAutoExclusive(false);
        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageBasedBtn->setChecked(false);
        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageLessBtn->setAutoExclusive(false);
        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageLessBtn->setChecked(false);

        emit signalImagelessPatReg();

        emit refreshsignal();


        //[to do] emit signal surgery details


    }

    else if(qstrImageMode == "1")
    {
        qDebug()<<"Imagebased,,";

        //        m_qpvblMain->addWidget(m_qwPatient);//,45);
        //        m_qpvblMain->addWidget(m_objImageSelectionInterface->m_objImageSelection->qwBrowseSeg);//,10);

        m_qswMode->setCurrentIndex(1);


        m_objImageSelectionInterface->m_objImageSelection->m_qbtnPatientData->show();
        m_objImageSelectionInterface->m_objImageSelection->m_qbtnPhantomData->show();
        m_objImageSelectionInterface->m_objImageSelection->m_qbtnPhantomTest->show();



        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageBasedBtn->setAutoExclusive(false);
        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageBasedBtn->setChecked(false);
        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageLessBtn->setAutoExclusive(false);
        m_objImageSelectionInterface->m_objImageSelection->m_qrbtnImageLessBtn->setChecked(false);


    }

}

void PatienttableUI::onSelectButtonClicked()
{
    qDebug()<<"onSelectButtonClicked"<<"knee sideee"<<m_qstrKneeSide<<m_blPatientSel<<m_blNewPatient;

    m_objImageSelectionInterface->m_objImageSelection->m_qpbPatSelect->setChecked(true);

    if(m_qstrKneeSide != "L" && m_qstrKneeSide != "R")
    {
        //QMessageBox::warning(this, tr("Warning"), tr("Please select Right or Left knee"));
        QString msg = "Please select Right or Left knee" ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Operating knee side not selected", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        msgBox->show();
    }
    else if (!(m_blPatientSel || m_blNewPatient))
    {
        //QMessageBox::warning(this, tr("Warning"), tr("Please select or register a patient ")); //window will stay under main app sometimes
        qDebug()<<"bool sattus"<<m_blPatientSel<<m_blNewPatient;
        //did stay on top[recheck later]
        QString msg = "Please select or register a patient" ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Patient not selected", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        msgBox->show();
    }

    else
    {
        emit signalEnableReg_Cdvr(true);//to enable reg/resection buttons
        emit signalNewPatient();

        //29-09-2025
        //reset flags
        //        m_blPatientSel = false;
        //        m_blNewPatient = false;
        //        m_objImageSelectionInterface->m_objImageSelection->m_qpbPatSelect->setChecked(false);
    }

    //    //reset flags
//        m_blPatientSel = false;
//        m_blNewPatient = false;
//        m_objImageSelectionInterface->m_objImageSelection->m_qpbPatSelect->setChecked(false);

    //emit signalNewPatient();

}

void PatienttableUI::slotSelKnee(const QString qstrSelKnee)
{
    SPDLOG_INFO("slotSelKnee - {}", qstrSelKnee.toUtf8().constData());
    qDebug()<<"slotSelKnee in patienttableui"<<qstrSelKnee;

    m_qstrKneeSide = qstrSelKnee;
}

void PatienttableUI::checkSelectionStatus(bool status)
{
    qDebug()<<"checkSelectionStatus"<<status;

    if (status && (m_qstrKneeSide == "L" || m_qstrKneeSide == "R")) {
        // Force button click
        //nextButton->click();
        // emit signalPat(true);
        signalEnableReg_Cdvr(true);
    }

    emit signalNewPatient();

    //reset flag
//    m_blNewPatient = false;
//    qDebug()<<"Resetting new pat reg flag to"<<m_blNewPatient;
}

//void DbManager::DeleteFromDB()
//{
//    qDebug()<<"DeleteFromDB";

//    QSqlQuery* sqlqry = new QSqlQuery(m_qsqlPatientDb);
//    try
//    {
//        sqlqry->prepare("DELETE FROM Patient WHERE ID = ?;");
//        qDebug() << "Prepared DELETE statement";
//    }
//    //    catch (const std::exception& e)
//    //    {
//    //        qDebug() << "Exception occurred in DB DELETE prepare" << e.what();
//    //    }

//    catch (const std::exception& e)
//    {
//        qDebug() << "Exception occurred in DB delete prepare" << e.what();
//        delete sqlqry;
//        return;
//    }


//    sqlqry->addBindValue(m_pid);                    // ID

//    try
//    {
//        if (sqlqry->exec())
//        {
//            qDebug() << "Executed delete statement";
//        }
//        else
//        {
//            qDebug() << "Failed to execute delete statement" << sqlqry->lastError().text();
//        }
//    }
//    catch (const std::exception& e)
//    {
//        qDebug() << "Exception in query execute" << e.what();
//    }

//    delete sqlqry;

//    // Refresh the table view
//    m_qpsqlTblModel->select();    // Repopulate the model with data
//    m_qptableView->setModel(m_qpsqlTblModel);
//    m_qptableView->setShowGrid(true);
//    m_qptableView->update();
//    qDebug() << "End of DELETE db model";

//}
