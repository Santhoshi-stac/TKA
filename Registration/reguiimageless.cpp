#include "reguiimageless.h"

RegUIImageless::RegUIImageless(QWidget *parent) : QWidget(parent)
{
    qDebug()<<"RegUIImageless class";
    SPDLOG_INFO("Inside RegUIImageless");

    m_objCustomTableView = new CustomTableView(CustomTableView::TypeB);
    m_objThumbnailView = new CustomThumbnailView;

    //------------- right panel layout --------------//
    m_qtableviewFemurReg = new QTableView;
    m_qtableviewFemurReg->setStyleSheet("QTableView { background-color: transparent; font-size:18px; font-family-Inter; font-weight:normal; border-color:transparent;}"
                                        "QTableView::item:hover { "
                                        "  background-color:transparent;  border-color:transparent;" // Hover color
                                        "} "
                                        "QTableView::item {    background-color: transparent; border-color:transparent;} "
                                        "QTableView::item:hover {  background-color: transparent; border-color:transparent;} "
                                        "QTableView::item:selected { "
                                        "    background-color: transparent;  border-color:transparent;"  // Selection color
                                        "}");

    m_qtableviewFemurReg->setFixedHeight(180);

    m_qtableviewFemurReg->setSelectionMode(QAbstractItemView::SingleSelection);
    //  m_qtableviewFemurReg->setRowHeight(0,42);
    //  m_qtableviewFemurReg->setRowHeight(1,0);
    // m_qtableviewFemurReg->setRowHeight(2,42);
    // m_qtableviewFemurReg->setRowHeight(3,0);
    //  m_qtableviewFemurReg->setRowHeight(4,42);

    QVBoxLayout* qvblFemurReg = new QVBoxLayout;
    qvblFemurReg->addSpacing(15);
    qvblFemurReg->addWidget(m_qtableviewFemurReg);
    QWidget* m_qwFemurReg = new QWidget;
    m_qwFemurReg->setLayout(qvblFemurReg);
    m_qwFemurReg->setStyleSheet("QWidget:hover{background-transparent;}");

    m_qtableviewTibiaReg = new QTableView;
    m_qtableviewTibiaReg->setFixedHeight(180);
    m_qtableviewTibiaReg->setStyleSheet("QTableView { background-color: transparent; font-size:18px;font-family-Inter; font-weight:normal;  border-color:transparent;}"
                                        "QTableView::item { background-color: transparent; }"
                                        "QTableView::item:hover { "
                                        "   border-color:transparent;  background-color: transparent; " // Hover color
                                        "} "
                                        "QTableView::item:selected { "
                                        "    border-color:transparent;  background-color: transparent; "  // Selection color
                                        "}");
    m_qtableviewTibiaReg->setSelectionMode(QAbstractItemView::SingleSelection);

    //  m_qtableviewTibiaReg->setRowHeight(0,42);
    //  m_qtableviewTibiaReg->setRowHeight(1,0);
    //  m_qtableviewTibiaReg->setRowHeight(2,42);
    //  m_qtableviewTibiaReg->setRowHeight(3,0);
    //  m_qtableviewTibiaReg->setRowHeight(4,42);

    QVBoxLayout* qvblTibiaReg = new QVBoxLayout;
    qvblTibiaReg->addSpacing(15);
    qvblTibiaReg->addWidget(m_qtableviewTibiaReg,0,Qt::AlignVCenter);
    QWidget* m_qwTibiaReg = new QWidget;
    m_qwTibiaReg->setLayout(qvblTibiaReg);

    //place the tables into tab widget
    m_qtbwRegistration = new QTabWidget;
    m_qtbwRegistration->setObjectName("RegistrationTab");
    m_qtbwRegistration->tabBar()->setObjectName("AnnotationTabBar");
    //    // m_qtbwRegistration->setStyleSheet("QTabWidget::tab-bar {length:2000px; width:1000px;}");
    m_qtbwRegistration->insertTab(0,m_qwFemurReg,"Femur");
    m_qtbwRegistration->insertTab(1,m_qwTibiaReg,"Tibia");
    m_qtbwRegistration->setCurrentIndex(0);

    m_qpbCaptureReg = new QPushButton("Capture Point",this);
    m_qpbCaptureReg->setObjectName("capturepointreg");
    m_qpbCaptureRegStatic = new QPushButton("Capture Static");
    m_qpbVerifCheckpoint = new QPushButton ("Verify",this);

    m_qpbCaptureRegStatic->setObjectName("capturepointreg");
    m_qpbCaptureRegStatic->setVisible(false);

    m_qpbVerifCheckpoint->setObjectName("capturepointreg");
    m_qpbVerifCheckpoint->setVisible(true);


    QSizePolicy sp_retaincapture = m_qpbCaptureReg->sizePolicy();
    sp_retaincapture.setRetainSizeWhenHidden(true);
    m_qpbCaptureReg->setSizePolicy(sp_retaincapture);



    m_qpbBack = new QPushButton("Back");
    m_qpbNext = new QPushButton("Next");
    m_qpbBack->setObjectName("backButtonreg");
    m_qpbNext->setObjectName("nextButtonreg");


    m_axisBtntoggle = new QPushButton;
    m_axisBtntoggle->setIcon(QIcon(":/icons/axisbutton.png"));
    m_axisBtntoggle->setIconSize(QSize(50, 50));
    m_axisBtntoggle->setFlat(true);
    m_axisBtntoggle->setVisible(false);   // hidden initially




    m_boneopacBtnToggle = new QPushButton;
    m_boneopacBtnToggle->setIcon(QIcon(":/icons/bone_opacity.png"));
    m_boneopacBtnToggle->setIconSize(QSize(40, 40));
    m_boneopacBtnToggle->setFlat(true);
    m_boneopacBtnToggle->setVisible(false);


    m_boneopacBtnToggle->setStyleSheet(
                "QPushButton { "
                "   border: 2px solid white; "
                "   border-radius: 8px; "      // rounded corners
                "   padding: 5px; "
                "} "

                );

    QSizePolicy sp_retain = m_boneopacBtnToggle->sizePolicy();
    sp_retain.setRetainSizeWhenHidden(true);
    m_boneopacBtnToggle->setSizePolicy(sp_retain);



    m_qpbBack->setCheckable(true);
    m_qpbNext->setCheckable(true);

    //m_qpbCaptureReg->setShortcut(QKeySequence(Qt::Key_C));
    m_qpbBack->setShortcut(QKeySequence(Qt::Key_B));
    //m_qpbNext->setShortcut(QKeySequence(Qt::Key_N));

    /// adding progress bar for hip center RUPIKA
    m_progressBar = new QProgressBar;
    m_progressBar->setRange(0, 100);  // Set the range from 0 to 100
    m_progressBar->setValue(0);       // Initial value is 0
    m_progressBar->setGeometry(10, 10, 200, 10); // Set geometry as needed
    m_progressBar->setStyleSheet(R"(
                                 QProgressBar {
                                 border: 1px solid gray;
                                 border-radius: 7px;
                                 height: 10px; /* Controls thickness */
                                 text-align: center;
                                 }

                                 QProgressBar::chunk {
                                 background-color: rgb(0, 255, 255);
                                 border-radius: 7px;
                                 }
                                 )");
    m_progressBar->setVisible(false);

    QHBoxLayout* qhblBackNext = new QHBoxLayout;
    qhblBackNext->addWidget(m_qpbBack);
    qhblBackNext->addWidget(m_qpbNext);

    QHBoxLayout* qhblcapregstat = new QHBoxLayout;
    qhblcapregstat->addWidget(m_qpbCaptureReg);
    qhblcapregstat->addWidget(m_qpbCaptureRegStatic);
    qhblcapregstat->addWidget(m_qpbVerifCheckpoint);

    qvblReg = new QVBoxLayout;
    qvblReg->addWidget(m_qtbwRegistration,25);


    QHBoxLayout* qhblIcons = new QHBoxLayout;
    qhblIcons->addSpacing(50);
    qhblIcons->addWidget(m_axisBtntoggle);
    qhblIcons->addStretch();
    qhblIcons->addWidget(m_boneopacBtnToggle);
    qhblIcons->addSpacing(170);

    //qvblReg->setSpacing(24);//parvathy
    qvblReg->addLayout(qhblIcons);
    //qvblReg->addStretch();
    qvblReg->addLayout(qhblcapregstat);
    qvblReg->addLayout(qhblBackNext);

    QFrame* frame_registration = new QFrame;
    frame_registration->setLayout(qvblReg);
    frame_registration->setObjectName("frame_registration");
    frame_registration->setFixedWidth(480);
    QVBoxLayout* qvblframereg = new QVBoxLayout;
    qvblframereg->addWidget(frame_registration);

    //--------------------- left side ---------------------//

    QWidget* qwDummy = new QWidget;
    qwDummy->setObjectName("qwDummy");
    qwDummy->setStyleSheet("#qwDummy {"
                           "background-color: black;"
                           "}");

    m_qtableviewRegFemur = new QListView;
    m_qtableviewVerFemur = new QListView;
    m_qtableviewRegTibia = new QListView;
    m_qtableviewVerTibia = new QListView;

    //-------------- set stack index for right widget --------------//

    m_qswThumbnail = new QStackedWidget;
    m_qswThumbnail->insertWidget(0,qwDummy);
    m_qswThumbnail->insertWidget(1,m_qtableviewRegFemur);
    m_qswThumbnail->insertWidget(2,m_qtableviewVerFemur);
    m_qswThumbnail->insertWidget(3,m_qtableviewRegTibia);    //added 31-10-2024
    m_qswThumbnail->insertWidget(4,m_qtableviewVerTibia);    //added 31-10-2024
    m_qswThumbnail->setCurrentIndex(0);

    m_qswThumbnail->hide();

    //    m_qswThumbnail->setFixedWidth(170);
    //    m_qswThumbnail->setSizePolicy(QSizePolicy::Expanding);

    //------------------ main layout-----------------//
    QHBoxLayout* qhblMain = new QHBoxLayout;
    //    qhblMain->addWidget(m_qswThumbnail,10);
    qhblMain->addLayout(qvblframereg/*,90*/);
    this->setLayout(qhblMain);

    //-------------------------------------------------------------------------------
    //customize tableview uisng the custom class
    //right panel table
    m_objCustomTableView->setTableView(m_qtableviewFemurReg);
    m_qtableviewFemurReg->setItemDelegate(m_objCustomTableView);
    m_objCustomTableView->setTableView(m_qtableviewTibiaReg                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               );
    m_qtableviewTibiaReg->setItemDelegate(m_objCustomTableView);

    model1 = new QStandardItemModel;
    model2 = new QStandardItemModel;

    // Populate the table with items
    loadTableViewMenu(m_qtableviewFemurReg, model1, m_qstrFemurMenu);
    loadTableViewMenu(m_qtableviewTibiaReg, model2, m_qstrTibiaMenu);


    //adding custom row height to table
    m_qtableviewFemurReg->setRowHeight(0,46);
    m_qtableviewFemurReg->setRowHeight(1,34);
    m_qtableviewFemurReg->setRowHeight(2,46);
    m_qtableviewFemurReg->setRowHeight(3,34);
    m_qtableviewFemurReg->setRowHeight(4,46);

    m_qtableviewTibiaReg->setRowHeight(0,46);
    m_qtableviewTibiaReg->setRowHeight(1,34);
    m_qtableviewTibiaReg->setRowHeight(2,46);
    m_qtableviewTibiaReg->setRowHeight(3,34);
    m_qtableviewTibiaReg->setRowHeight(4,46);

    //tableview appearance
    setTableViewAppearance(m_qtableviewFemurReg);
    setTableViewAppearance(m_qtableviewTibiaReg);
    //-------------------------------------------------------------------------------

    //------------------ Femur thumbnails---------------//
    modelRegFemur = new QStandardItemModel;
    modelVerFemur = new QStandardItemModel;

    //------------------ Tibia thumbnails---------------//
    modelRegTibia = new QStandardItemModel;
    modelVerTibia = new QStandardItemModel;
    //---------------------------------------------------

    m_qtableviewRegFemur->setModel(modelRegFemur);
    m_qtableviewVerFemur->setModel(modelVerFemur);
    m_qtableviewRegTibia->setModel(modelRegTibia);
    m_qtableviewVerTibia->setModel(modelVerTibia);

    //draw delgate for thumbnail view
    m_qtableviewRegFemur->setItemDelegate(m_objThumbnailView);
    m_qtableviewVerFemur->setItemDelegate(m_objThumbnailView);
    m_qtableviewRegTibia->setItemDelegate(m_objThumbnailView);
    m_qtableviewVerTibia->setItemDelegate(m_objThumbnailView);

    connect(m_qtableviewRegFemur->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &RegUIImageless::onSelectionChanged);
    connect(m_qtableviewVerFemur->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &RegUIImageless::onSelectionChanged);
    connect(m_qtableviewRegTibia->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &RegUIImageless::onSelectionChanged);
    connect(m_qtableviewVerTibia->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &RegUIImageless::onSelectionChanged);

    m_objThumbnailView->setTableView(m_qtableviewRegFemur);
    m_objThumbnailView->setTableView(m_qtableviewVerFemur);
    m_objThumbnailView->setTableView(m_qtableviewRegTibia);
    m_objThumbnailView->setTableView(m_qtableviewVerTibia);

    m_qtableviewRegFemur->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_qtableviewRegFemur->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_qtableviewRegTibia->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_qtableviewRegTibia->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_qtableviewVerFemur->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_qtableviewVerFemur->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_qtableviewVerTibia->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_qtableviewVerTibia->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_qtableviewRegFemur->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_qtableviewRegTibia->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_qtableviewVerFemur->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_qtableviewVerTibia->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Configure QListView settings
    QList<QListView*> listViews = { m_qtableviewRegFemur, m_qtableviewVerFemur, m_qtableviewRegTibia ,m_qtableviewVerTibia };
    for (auto listView : listViews)
    {

        listView->setViewMode(QListView::IconMode); // Icon mode instead of list
        listView->setFlow(QListView::LeftToRight);  // Arrange items in rows
        listView->setWrapping(true);                // Enable wrapping to next row
        listView->setResizeMode(QListView::Adjust); // Adjust layout dynamically
        listView->setUniformItemSizes(true);
        listView->setSpacing(25);//parvathy

        // Set icon and grid size to fit more in a row
        listView->setIconSize(QSize(110, 110));       // Smaller icons -> more fit in a row
        listView->setGridSize(QSize(150, 150));       // Control spacing between items
        QScroller::grabGesture(listView->viewport(), QScroller::TouchGesture);
        listView->setDragEnabled(false);

    }

    //thumbnail table
    // Load items from the RegistrationThumbnails file
    //femur thumbnail location
    qstrRegFemurThumbnail = QDir::currentPath() +"/thumbnails/registrationscreen/Femur" ;
    qstrVerFemurThumbnail = QDir::currentPath() +"/thumbnails/verificationscreen/Femur" ;
    //tibia thumbnail location
    qstrRegTibiaThumbnail = QDir::currentPath() +"/thumbnails/registrationscreen/Tibia" ;
    qstrVerTibiaThumbnail = QDir::currentPath() +"/thumbnails/verificationscreen/Tibia" ;

    // Set page sizes and current page for each list
    m_pageSize = 15;
    m_currentPage1 = 0;
    m_currentPage2 = 0;
    m_currentPage3 = 0;
    m_currentPage4 = 0;


    // Load files for each list
    loadFilesForList(qstrRegFemurThumbnail, m_fileList1);
    loadFilesForList(qstrVerFemurThumbnail, m_fileList2);
    loadFilesForList(qstrRegTibiaThumbnail, m_fileList3);
    loadFilesForList(qstrVerTibiaThumbnail, m_fileList4);


    // Display the first page for each list
    displayPage(m_currentPage1, m_qtableviewRegFemur,qstrRegFemurThumbnail, modelRegFemur, m_fileList1, m_currentPage1);
    displayPage(m_currentPage2, m_qtableviewVerFemur,qstrVerFemurThumbnail, modelVerFemur, m_fileList2, m_currentPage2);
    displayPage(m_currentPage3, m_qtableviewRegTibia,qstrRegTibiaThumbnail, modelRegTibia, m_fileList3, m_currentPage3);
    displayPage(m_currentPage4, m_qtableviewVerTibia,qstrVerTibiaThumbnail, modelVerTibia, m_fileList4, m_currentPage4);


    m_qtableviewRegFemur->setFocus();

    //set thumbnail size
    m_qtableviewRegFemur->setObjectName("regthumbnailtable");
    m_qtableviewVerFemur->setObjectName("regthumbnailtable");
    m_qtableviewRegTibia->setObjectName("regthumbnailtable");
    m_qtableviewVerTibia->setObjectName("regthumbnailtable");

    //--------------- right panel connects -----------------//
    connect(m_qtableviewFemurReg->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &RegUIImageless::onTableMenuSelectionChanged);

    connect(m_qtableviewTibiaReg->selectionModel(), &QItemSelectionModel::currentChanged,
            this, &RegUIImageless::onTableMenuSelectionChanged);

    //--------------- thumbnail connects -----------------//
    //femur
    connect(m_qtableviewRegFemur, &QListView::clicked, this, &RegUIImageless::onItemClicked1);
    connect(m_qtableviewVerFemur, &QListView::clicked, this, &RegUIImageless::onItemClicked2);
    //tibia
    connect(m_qtableviewRegTibia, &QListView::clicked, this, &RegUIImageless::onItemClicked3);
    connect(m_qtableviewVerTibia, &QListView::clicked, this, &RegUIImageless::onItemClicked4);

    //on capture click change colour to green
    connect(m_qpbCaptureReg, &QPushButton::clicked,this,&RegUIImageless::onCaptureClicked);


}

void RegUIImageless::loadNewData()
{
    slotSelKnee(type_knee);
    loadTableViewMenu(m_qtableviewTibiaReg, model2, m_qstrTibiaMenu);
    loadTableViewMenu(m_qtableviewFemurReg, model1, m_qstrFemurMenu);
}


void RegUIImageless::loadFilesForList(const QString &path, QFileInfoList &fileList)
{
    SPDLOG_INFO("loadFilesForList imageless");
    QDir dir(path);
    if (dir.exists())
    {
        // Get all "R" image files in the directory
        QFileInfoList unsortedFileList = dir.entryInfoList(QStringList() << "R*.png" << "R*.jpg" << "R*.jpeg", QDir::Files);

        // Sort the file list numerically by the suffix number
        std::sort(unsortedFileList.begin(), unsortedFileList.end(), [](const QFileInfo &a, const QFileInfo &b) {
            QRegularExpression re("R(\\d+)");
            QRegularExpressionMatch matchA = re.match(a.fileName());
            QRegularExpressionMatch matchB = re.match(b.fileName());

            if (matchA.hasMatch() && matchB.hasMatch()) {
                int numA = matchA.captured(1).toInt();
                int numB = matchB.captured(1).toInt();
                return numA < numB;
            }

            return a.fileName() < b.fileName();
        });

        // Store the sorted list
        fileList = unsortedFileList;
        qDebug() << "Loaded files:";
        for (const QFileInfo &fileInfo : fileList) {
            qDebug() << fileInfo.fileName();  // Or use fileInfo.absoluteFilePath() for full path
        }


    }
}

//change thumbnail images according to knee side //anagha
void RegUIImageless::slotSelKnee(const QString qstrSelKnee)
{


    type_knee = qstrSelKnee;
    qDebug() << "knee selected in imageless is of type : " << type_knee;
    SPDLOG_INFO("knee selected in imageless is of type : {}", type_knee.toUtf8().constData());


    qDebug()<<"slotSelKnee in RegUIImageless"<<qstrSelKnee;

    emit typeofknee_signal(type_knee);

    if(qstrSelKnee == "R")
    {
        SPDLOG_INFO("slotSelKnee in RegUIImageless R");
        qstrRegFemurThumbnail = QDir::currentPath() +"/thumbnails/registrationscreen/Femur_R" ;
        qstrVerFemurThumbnail = QDir::currentPath() +"/thumbnails/verificationscreen/Femur_R" ;
        //tibia thumbnail location
        qstrRegTibiaThumbnail = QDir::currentPath() +"/thumbnails/registrationscreen/Tibia_R" ;
        qstrVerTibiaThumbnail = QDir::currentPath() +"/thumbnails/verificationscreen/Tibia_R" ;
    }
    else
    {
        SPDLOG_INFO("slotSelKnee in RegUIImageless L");
        qstrRegFemurThumbnail = QDir::currentPath() +"/thumbnails/registrationscreen/Femur" ;
        qstrVerFemurThumbnail = QDir::currentPath() +"/thumbnails/verificationscreen/Femur" ;
        //tibia thumbnail location
        qstrRegTibiaThumbnail = QDir::currentPath() +"/thumbnails/registrationscreen/Tibia" ;
        qstrVerTibiaThumbnail = QDir::currentPath() +"/thumbnails/verificationscreen/Tibia" ;
    }

    // Load files for each list
    loadFilesForList(qstrRegFemurThumbnail, m_fileList1);
    loadFilesForList(qstrVerFemurThumbnail, m_fileList2);
    loadFilesForList(qstrRegTibiaThumbnail, m_fileList3);
    loadFilesForList(qstrVerTibiaThumbnail, m_fileList4);





    //    // Display the first page for each list
    displayPage(m_currentPage1, m_qtableviewRegFemur,qstrRegFemurThumbnail, modelRegFemur, m_fileList1, m_currentPage1);
    displayPage(m_currentPage2, m_qtableviewVerFemur,qstrVerFemurThumbnail, modelVerFemur, m_fileList2, m_currentPage2);
    displayPage(m_currentPage3, m_qtableviewRegTibia,qstrRegTibiaThumbnail, modelRegTibia, m_fileList3, m_currentPage3);
    displayPage(m_currentPage4, m_qtableviewVerTibia,qstrVerTibiaThumbnail, modelVerTibia, m_fileList4, m_currentPage4);


    //    m_qtableviewRegFemur->update();
    //    m_qtableviewVerFemur->update();
    //    m_qtableviewRegTibia->update();
    //    m_qtableviewVerTibia->update();

    //m_qtableviewRegFemur->repaint();
    //   // m_qtableviewRegFemur->repaint();


    // QCoreApplication::processEvents();// Ensure that the UI updates are processed


    m_qtableviewRegFemur->viewport()->update();
    m_qtableviewVerFemur->viewport()->update();
    m_qtableviewRegFemur->viewport()->update();
    m_qtableviewRegFemur->viewport()->update();


}

void RegUIImageless::displayPage(int page, QListView* listView, QString path,QStandardItemModel* model,
                                 QFileInfoList &fileList, int &currentPage)
{
    SPDLOG_INFO("displayPage RegUIImageless ");
    // Clear the model
    model->clear();

    // Calculate the range of items to display on the current page
    int startIndex = page * (m_pageSize - 2); // Leave 1 spot for U/D
    int endIndex = qMin(startIndex + (m_pageSize), fileList.size());

    // Add "U" icon if it's not the first page
    if (page > 0) {
        //QStandardItem* upItem = new QStandardItem(QIcon(path + "/U.png"), "Up");
        QStandardItem* upItem = new QStandardItem(QIcon(path + "/U.png"), "");
        upItem->setData("U");  // Store data to identify the item as "Up"
        model->appendRow(upItem);

        for (int i = startIndex+1; i < endIndex; ++i)
        {
            QString fileName = fileList[i].fileName();   // Get the full file name (e.g., "R5.png")
            QString baseName = fileList[i].baseName();   // Get only the base name (e.g., "R5")
            qDebug()<<"filenmae"<<fileName<<baseName;
            QStandardItem* item = new QStandardItem(QIcon(fileList[i].absoluteFilePath()), "");  // Empty text for display
            item->setData(baseName, Qt::UserRole + 2);  // Store the base file name without extension

            model->appendRow(item);
        }

    }
    else
    {
        for (int i = startIndex; i < endIndex; ++i)
        {
            QString fileName = fileList[i].fileName();   // Get the full file name (e.g., "R5.png")
            QString baseName = fileList[i].baseName();   // Get only the base name (e.g., "R5")
            qDebug()<<"filenmae"<<fileName<<baseName;
            QStandardItem* item = new QStandardItem(QIcon(fileList[i].absoluteFilePath()), "");  // Empty text for display
            item->setData(baseName, Qt::UserRole + 2);  // Store the base file name without extension

            model->appendRow(item);
        }
    }

    // Add "D" icon if it's not the last page
    if (endIndex < fileList.size()) {
        //        QStandardItem* downItem = new QStandardItem(QIcon(path + "/D.png"), "Down");
        QStandardItem* downItem = new QStandardItem(QIcon(path + "/D.png"), "");
        downItem->setData("D");  // Store data to identify the item as "Down"
        model->appendRow(downItem);
    }

}



void RegUIImageless::onItemClicked1(const QModelIndex &index)
{
    SPDLOG_INFO("onItemClicked1 ");
    QString data = index.data(Qt::UserRole + 1).toString();
    eventlogger->info("Registration Femur Registration F{} R{}", m_currentPage1, index.row());
    eventlogger->flush();


    if (data == "U") {
        if (m_currentPage1 > 0) {
            m_currentPage1--;
            displayPage(m_currentPage1, m_qtableviewRegFemur,qstrRegFemurThumbnail, modelRegFemur, m_fileList1, m_currentPage1);
            if (AllselectedIndexesRegFemur.count()>0)
            {
                retainThumbnailItemColour(m_qtableviewRegFemur,AllselectedIndexesRegFemur, modelRegFemur,m_currentPage1);

            }        }
    } else if (data == "D") {
        qDebug()<<"D Click"<<m_currentPage1<<m_fileList1.size()<<m_pageSize;
        if (m_currentPage1 <= (m_fileList1.size() - 1) / (m_pageSize - 1)) {
            qDebug()<<"D Click"<<m_currentPage1<<m_fileList1.size()<<m_pageSize;
            m_currentPage1++;

            displayPage(m_currentPage1, m_qtableviewRegFemur, qstrRegFemurThumbnail,modelRegFemur, m_fileList1, m_currentPage1);
            if (AllselectedIndexesRegFemur.count()>0)
            {
                retainThumbnailItemColour(m_qtableviewRegFemur,AllselectedIndexesRegFemur, modelRegFemur,m_currentPage1);

            }        }
    }

    else  if (data == "") {
        QString baseName = index.data(Qt::UserRole + 2).toString();  // Get the base file name (e.g., "R5")
        bool ok;
        int itemNumber = baseName.mid(1).toInt(&ok);  // Extract the integer part after "R"

        if (ok) {
            //qDebug() << "Selected thumbnail in femur reg :" << itemNumber;  // Debug output for item number
            emit signalThumbnailSelection("Femur Registration","R", itemNumber);
        } else {
            qDebug() << "Conversion failed for:" << baseName;
            SPDLOG_ERROR("Conversion failed for: {}", baseName.toUtf8().constData());


        }
    }
}


void RegUIImageless::onItemClicked2(const QModelIndex &index) {
    SPDLOG_INFO("onItemClicked2 ");
    QString data = index.data(Qt::UserRole + 1).toString();
    eventlogger->info("Registration Femur Verification F{} V{}", m_currentPage2, index.row());
    eventlogger->flush();

    if (data == "U") {
        if (m_currentPage2 > 0) {
            m_currentPage2--;
            displayPage(m_currentPage2, m_qtableviewVerFemur,qstrVerFemurThumbnail, modelVerFemur, m_fileList2, m_currentPage2);
            if (AllselectedIndexesVerFemur.count()>0)
            {
                retainThumbnailItemColour(m_qtableviewVerFemur,AllselectedIndexesVerFemur, modelVerFemur,m_currentPage2);

            }        }
    } else if (data == "D") {
        if (m_currentPage2 < (m_fileList2.size() - 1) / (m_pageSize - 1)) {
            m_currentPage2++;
            displayPage(m_currentPage2, m_qtableviewVerFemur,qstrVerFemurThumbnail, modelVerFemur, m_fileList2, m_currentPage2);
            if (AllselectedIndexesVerFemur.count()>0)
            {
                retainThumbnailItemColour(m_qtableviewVerFemur,AllselectedIndexesVerFemur, modelVerFemur,m_currentPage2);

            }        }
    }

    else  if (data == "") {
        QString baseName = index.data(Qt::UserRole + 2).toString();  // Get the base file name (e.g., "R5")
        bool ok;
        int itemNumber = baseName.mid(1).toInt(&ok);  // Extract the integer part after "R"

        if (ok) {
            qDebug()<<"emit vertifictaion on item clicked";
            //qDebug() << "Selected thumbnail in femur ver : " << itemNumber;  // Debug output for item number
            emit signalThumbnailSelection("Femur Verification","V", itemNumber);
        } else {
            qDebug() << "Conversion failed for:" << baseName;
            SPDLOG_ERROR("Conversion failed for: {}", baseName.toUtf8().constData());

        }
    }
}

void RegUIImageless::onItemClicked3(const QModelIndex &index) {
    SPDLOG_INFO("onItemClicked3");
    QString data = index.data(Qt::UserRole + 1).toString();
    eventlogger->info("Registration Tibia Registration T{} R{}", m_currentPage3, index.row());
    eventlogger->flush();
    if (data == "U") {
        if (m_currentPage3 > 0) {
            m_currentPage3--;
            displayPage(m_currentPage3, m_qtableviewRegTibia,qstrRegTibiaThumbnail, modelRegTibia, m_fileList3, m_currentPage3);
            if (AllselectedIndexesRegTibia.count()>0)
            {
                retainThumbnailItemColour(m_qtableviewRegTibia,AllselectedIndexesRegTibia, modelRegTibia,m_currentPage3);

            }
        }
    } else if (data == "D") {
        if (m_currentPage3 < (m_fileList3.size() - 1) / (m_pageSize - 1)) {
            m_currentPage3++;
            displayPage(m_currentPage3, m_qtableviewRegTibia,qstrRegTibiaThumbnail, modelRegTibia, m_fileList3, m_currentPage3);
            if (AllselectedIndexesRegTibia.count()>0)
            {
                retainThumbnailItemColour(m_qtableviewRegTibia,AllselectedIndexesRegTibia, modelRegTibia,m_currentPage3);

            }
        }
    }

    else  if (data == "") {
        QString baseName = index.data(Qt::UserRole + 2).toString();  // Get the base file name (e.g., "R5")
        bool ok;
        int itemNumber = baseName.mid(1).toInt(&ok);  // Extract the integer part after "R"

        qDebug()<<" ---------------------------------------------------------- itemNumber"<<itemNumber;
        SPDLOG_ERROR("itemNumber:{}",itemNumber );

        if (ok) {
            //qDebug() << "Selected thumbnail in tibia reg :" << itemNumber;  // Debug output for item number
            emit signalThumbnailSelection("Tibia Registration","R", itemNumber);
        } else {
            qDebug() << "Conversion failed for:" << baseName;
            SPDLOG_ERROR("Conversion failed for: {}", baseName.toUtf8().constData());

        }
    }
}

void RegUIImageless::onItemClicked4(const QModelIndex &index) {
    SPDLOG_INFO("onItemClicked4");
    QString data = index.data(Qt::UserRole + 1).toString();
    eventlogger->info("Registration Tibia Verification T{} V{}", m_currentPage4, index.row());
    eventlogger->flush();

    if (data == "U") {
        if (m_currentPage1 > 0) {
            m_currentPage1--;
            displayPage(m_currentPage1, m_qtableviewVerTibia,qstrVerTibiaThumbnail, modelVerTibia, m_fileList1, m_currentPage1);
            if (AllselectedIndexesVerTibia.count()>0)
            {
                retainThumbnailItemColour(m_qtableviewVerTibia,AllselectedIndexesVerTibia, modelVerTibia,m_currentPage1);

            }        }
    } else if (data == "D") {
        if (m_currentPage1 < (m_fileList1.size() - 1) / (m_pageSize - 1)) {
            m_currentPage1++;
            displayPage(m_currentPage1, m_qtableviewVerTibia,qstrVerTibiaThumbnail, modelVerTibia, m_fileList1, m_currentPage1);
            if (AllselectedIndexesVerTibia.count()>0)
            {
                retainThumbnailItemColour(m_qtableviewVerTibia,AllselectedIndexesVerTibia, modelVerTibia,m_currentPage1);

            }        }
    }
    else  if (data == "") {
        QString baseName = index.data(Qt::UserRole + 2).toString();  // Get the base file name (e.g., "R5")
        bool ok;
        int itemNumber = baseName.mid(1).toInt(&ok);  // Extract the integer part after "R"

        if (ok) {
            //qDebug() << "Selected thumbnail in tibia ver :" << itemNumber;  // Debug output for item number
            emit signalThumbnailSelection("Tibia Verification","V", itemNumber);
        } else {
            qDebug() << "Conversion failed for:" << baseName;
            SPDLOG_ERROR("Conversion failed for: {}", baseName.toUtf8().constData());

        }
    }
}

void RegUIImageless::slotNumHipPtsCollected(int num, bool isDone)
{
    SPDLOG_INFO("slotNumHipPtsCollected, {} ", num);
    //    qDebug() << "hello hipcenter"<<num;
    if(isDone && isNewReg){
        m_progressBar->setValue(100);
        m_progressBar->update();
        isNewReg = false;
    }
    else if(isNewReg){

        int progress = (num * 100) / maximumHipPoints; // Scale value to 0-100 range
        m_progressBar->setValue(progress);
        m_progressBar->update();

        if (progress == 100) {
                    emit progressbarCollectionComplete();   // emit signal
                    //isNewReg = false;
                }
    }

}

void RegUIImageless::loadTableViewMenu(QTableView *tableView, QStandardItemModel *model,
                                       const QVector<QString> &tableItem)
{
    SPDLOG_INFO("loadTableViewMenu");
    model->setRowCount(5);
    model->setColumnCount(1);

    QStandardItem* item1  = new QStandardItem("Checkpoint");
    QStandardItem* item2  = new QStandardItem("Registration");
    QStandardItem* item3  = new QStandardItem("Verification");

    model->setItem(0,0,item1);
    model->setItem(2,0,item2);
    model->setItem(4,0,item3);

    //parvathy
    for (int i=1; i<5 ;i=i+2)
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

void RegUIImageless::onTableMenuSelectionChanged(const QModelIndex &current,
                                                 const QModelIndex &previous)
{
    SPDLOG_INFO("onTableMenuSelectionChanged");
    Q_UNUSED(previous);

    int index = current.row();
    qDebug()<<"onTableMenuSelectionChanged" <<index;
    SPDLOG_INFO("onTableMenuSelectionChanged:{}",index);


    // Check for dummy rows
    if (index == 1 || index == 3)
    {
        qDebug()<<" Revert to previous selection";
        SPDLOG_INFO(" Revert to previous selection");
        QItemSelectionModel *selectionModel = qobject_cast<QItemSelectionModel *>(sender());
        if (previous.isValid())
        {
            selectionModel->setCurrentIndex(previous,QItemSelectionModel::Select | QItemSelectionModel::Current);
        }
        return; // Don't emit signal for dummy rows
    }

    QItemSelectionModel *selectionModel = qobject_cast<QItemSelectionModel *>(sender());

    if (selectionModel == m_qtableviewFemurReg->selectionModel())
    {
        emit signalTableSelection("Femur", index);
    }
    else if (selectionModel == m_qtableviewTibiaReg->selectionModel())
    {
        emit signalTableSelection("Tibia", index);
    }




}

void RegUIImageless::onCaptureClicked()
{
    SPDLOG_INFO("onCaptureClicked");

    if (!m_blThmbStatus)// || m_blThmbSurface)
        return;


    if(m_anatomy == "Femur" && m_windowID == 1)
    {
        changeThumbnailItemColour(m_qtableviewRegFemur, modelRegFemur,m_currentPage1);
    }
    else if(m_anatomy == "Femur" && m_windowID == 2)
    {
        changeThumbnailItemColour(m_qtableviewVerFemur, modelVerFemur, m_currentPage2);
    }
    else if(m_anatomy == "Tibia" && m_windowID == 1)
    {
        changeThumbnailItemColour(m_qtableviewRegTibia, modelRegTibia, m_currentPage3);
    }
    else if(m_anatomy == "Tibia" && m_windowID == 2)
    {
        changeThumbnailItemColour(m_qtableviewVerTibia, modelVerTibia, m_currentPage4);
    }
}

void RegUIImageless::onSurfaceCaptured()
{
    SPDLOG_INFO("onSurfaceCaptured");
    //    qDebug()<<"onSurfaceCaptured in reg ui"<<"m_blThmbSurface"<<m_blThmbSurface;
    //qDebug()<<"m_landmarkIndex :"<<m_landmarkIndex;

    if (m_blThmbSurface)
        return;

    if(m_anatomy == "Femur" && m_windowID == 1)
    {
        //        qDebug()<<"onSurfaceCaptured in reg ui --------- here "<<m_blThmbSurface;
        changeThumbnailItemColour(m_qtableviewRegFemur, modelRegFemur,m_currentPage1);
    }
    else if(m_anatomy == "Femur" && m_windowID == 2)
    {
        changeThumbnailItemColour(m_qtableviewVerFemur, modelVerFemur, m_currentPage2);
    }
    else if(m_anatomy == "Tibia" && m_windowID == 1)
    {
        changeThumbnailItemColour(m_qtableviewRegTibia, modelRegTibia, m_currentPage3);
    }
    else if(m_anatomy == "Tibia" && m_windowID == 2)
    {
        changeThumbnailItemColour(m_qtableviewVerTibia, modelVerTibia, m_currentPage4);
    }
}

void RegUIImageless::slotThumbnailStatus(int m_windowID, int m_landmarkIndex, QString anatomy, bool done)
{
    SPDLOG_INFO("slotThumbnailStatus");
    m_blThmbStatus = done;
    m_iWinId = m_windowID;
    m_qstrAnatomy = anatomy;
    qDebug()<<"slotThumbnailStatus in regui-imageless"<<m_blThmbStatus<<m_iWinId<<m_qstrAnatomy;
    m_blThmbStatus = done;
    m_iWinId = m_windowID;
    m_qstrAnatomy = anatomy;

    SPDLOG_INFO("slotThumbnailStatus in regui-imageless {} {} {}", m_blThmbStatus,m_iWinId, m_qstrAnatomy.toUtf8().constData()); // if anatomy is QString


    onCaptureClicked();
}

void RegUIImageless::slotSurfaceThumbnailStatus(bool surfaceDone)
{
    SPDLOG_INFO("slotSurfaceThumbnailStatus");
    qDebug()<<"slotSurfaceThumbnailStatus"<<m_blThmbSurface;
    m_blThmbSurface = surfaceDone;
    onSurfaceCaptured();
}

void RegUIImageless::setTableViewAppearance(QTableView *tableView)
{
    SPDLOG_INFO("setTableViewAppearance");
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

void RegUIImageless::changeTableItemColour(QTableView *tableView, QStandardItemModel* model)
{
    SPDLOG_INFO("changeTableItemColour");
    //qDebug()<<"changeTableItemColour";
    QModelIndex selectedIndex = tableView->selectionModel()->currentIndex();
    if(selectedIndex.isValid())
    {
        m_objCustomTableView->setCaptureIndex(selectedIndex);

        int nextRow = selectedIndex.row()+1;
        if(nextRow <= model1->rowCount())
        {
            QModelIndex nextIndex = model1->index(nextRow,0);
            //disabled for now
            //tableView->selectionModel()->setCurrentIndex(nextIndex, QItemSelectionModel::SelectCurrent);
        }
    }
}

void RegUIImageless::changeThumbnailItemColour(QListView *tableView, QStandardItemModel *model, int pgnumber)
{
    SPDLOG_INFO("changeThumbnailItemColour");
    QItemSelectionModel* selectionModel = tableView->selectionModel();
    QModelIndex selectedIndex = tableView->selectionModel()->currentIndex();

    if(selectedIndex.isValid())
    {
        QString baseName = selectedIndex.data(Qt::UserRole + 2).toString();  // Get the base file name (e.g., "R5")
        bool ok;
        int itemNumber = baseName.mid(1).toInt(&ok);  // Extract the integer part after "R"
        if (selectionModel == m_qtableviewVerTibia->selectionModel())
        {
            if (AllselectedIndexesVerTibia.contains(pgnumber))
            {
                // If it exists, append the new indexes
                AllselectedIndexesVerTibia[pgnumber].append(itemNumber);
            }
            else
            {
                // If it doesn't exist, create a new QList and insert it
                QList<int> newList;
                newList.append(itemNumber);
                AllselectedIndexesVerTibia.insert(pgnumber, newList);
            }
        }
        if (selectionModel == m_qtableviewRegTibia->selectionModel())
        {
            if (AllselectedIndexesRegTibia.contains(pgnumber)) {
                // If it exists, append the new indexes
                AllselectedIndexesRegTibia[pgnumber].append(itemNumber);
            } else {
                // If it doesn't exist, create a new QList and insert it
                QList<int> newList;
                newList.append(itemNumber);
                AllselectedIndexesRegTibia.insert(pgnumber, newList);
            }
        }
        if (selectionModel == m_qtableviewVerFemur->selectionModel())
        {
            if (AllselectedIndexesVerFemur.contains(pgnumber)) {
                // If it exists, append the new indexes
                AllselectedIndexesVerFemur[pgnumber].append(itemNumber);
            } else {
                // If it doesn't exist, create a new QList and insert it
                QList<int> newList;
                newList.append(itemNumber);
                AllselectedIndexesVerFemur.insert(pgnumber, newList);
            }
        }
        if (selectionModel == m_qtableviewRegFemur->selectionModel())
        {
            if (AllselectedIndexesRegFemur.contains(pgnumber)) {
                // If it exists, append the new indexes
                AllselectedIndexesRegFemur[pgnumber].append(itemNumber);
            } else {
                // If it doesn't exist, create a new QList and insert it
                QList<int> newList;
                newList.append(itemNumber);
                AllselectedIndexesRegFemur.insert(pgnumber, newList);
            }
        }

        m_objThumbnailView->setCaptureIndex(selectedIndex);

        // Emit dataChanged for the selected index so it triggers a repaint of the row
        model->dataChanged(selectedIndex, selectedIndex);

        // Force repaint of the view to update the colors instantly
        tableView->viewport()->update();

        int nextRow = selectedIndex.row() + 1;
        int column = selectedIndex.column(); // Keep the same column

        if(nextRow <= model->rowCount())
        {
            //qDebug()<<"index next row";
            QModelIndex nextIndex = model->index(nextRow,0);
            QVariant nextData = model->data(nextIndex, Qt::UserRole + 2);
            //            //disabled for now
            //            if (nextData.toString() != "")
            //            {
            //                tableView->selectionModel()->setCurrentIndex(nextIndex, QItemSelectionModel::SelectCurrent);
            //            }
        }

        else
        {
            SPDLOG_INFO("changeThumbnailItemColour, thumbnail index not valid");
            qDebug()<<"thumbnail index not valid";
        }
    }
}

void RegUIImageless::retainThumbnailItemColour(QListView* tableView,QMap<int, QList<int>>& Allselindex,
                                               QStandardItemModel *model, int pgnumber)
{
    SPDLOG_INFO("retainThumbnailItemColour");
    QStandardItemModel *newmodel = new QStandardItemModel(10, 1); // 10 rows, 2 columns
    QItemSelectionModel* selectionModel = tableView->selectionModel();
    int retainindex;
    if (pgnumber==0)
    {
        const QList<int>& list = Allselindex[0];
        for (int selindex : list)
        {
            retainindex = selindex-1;
            //qDebug() << "Value in the list:" << selindex<<retainindex;
            QModelIndex selectedIndex = model->index(retainindex, 0);
            //qDebug()<<"selectedIndex"<<selectedIndex;
            if(selectedIndex.isValid())
            {
                m_objThumbnailView->setCaptureIndex(selectedIndex);
                // Emit dataChanged for the selected index so it triggers a repaint of the row
                model->dataChanged(selectedIndex, selectedIndex);
                // Force repaint of the view to update the colors instantly
                tableView->viewport()->update();
            }
        }


    }
    else if (pgnumber==1)
    {
        const QList<int>& list = Allselindex[1];
        for (int selindex : list)
        {
            retainindex = selindex-1;
            if (selindex==5 )
            {
                retainindex=1;
            }
            if (selindex==6)
            {
                retainindex=2;
            }
            if (selindex==7  )
            {
                retainindex=3;
            }
            //qDebug() << "Value in the list:" << selindex<<retainindex;
            QModelIndex selectedIndex = model->index(retainindex, 0);
            //qDebug()<<"selectedIndex"<<selectedIndex;
            if(selectedIndex.isValid())
            {
                m_objThumbnailView->setCaptureIndex(selectedIndex);
                // Emit dataChanged for the selected index so it triggers a repaint of the row
                model->dataChanged(selectedIndex, selectedIndex);
                // Force repaint of the view to update the colors instantly
                tableView->viewport()->update();
            }
        }
    }
    else if (pgnumber==2)
    {
        const QList<int>& list = Allselindex[2];
        for (int selindex : list)
        {
            retainindex = selindex-1;
            if (selindex==8 )
            {
                retainindex=1;
            }
            if (selindex==9 )
            {
                retainindex=2;
            }
            if (selindex==10   )
            {
                retainindex=3;
            }
            //qDebug() << "Value in the list:" << selindex<<retainindex;
            QModelIndex selectedIndex = model->index(retainindex, 0);
            //qDebug()<<"selectedIndex"<<selectedIndex;
            if(selectedIndex.isValid())
            {
                m_objThumbnailView->setCaptureIndex(selectedIndex);
                // Emit dataChanged for the selected index so it triggers a repaint of the row
                model->dataChanged(selectedIndex, selectedIndex);
                // Force repaint of the view to update the colors instantly
                tableView->viewport()->update();
            }
        }
    }
    else  if (pgnumber==3) {
        const QList<int>& list = Allselindex[3];
        for (int selindex : list)
        {
            retainindex = selindex-1;
            if (selindex==11)
            {
                retainindex=1;
            }
            if (selindex==12 )
            {
                retainindex=2;
            }
            if (selindex==13  )
            {
                retainindex=3;
            }
            QModelIndex selectedIndex = model->index(retainindex, 0);
            if(selectedIndex.isValid())
            {
                m_objThumbnailView->setCaptureIndex(selectedIndex);
                // Emit dataChanged for the selected index so it triggers a repaint of the row
                model->dataChanged(selectedIndex, selectedIndex);
                // Force repaint of the view to update the colors instantly
                tableView->viewport()->update();
            }
        }
    }


    else  if (pgnumber==4) {
        const QList<int>& list = Allselindex[3];
        for (int selindex : list)
        {
            retainindex = selindex-1;
            if (selindex==14)
            {
                retainindex=1;
            }

            QModelIndex selectedIndex = model->index(retainindex, 0);
            if(selectedIndex.isValid())
            {
                m_objThumbnailView->setCaptureIndex(selectedIndex);
                // Emit dataChanged for the selected index so it triggers a repaint of the row
                model->dataChanged(selectedIndex, selectedIndex);
                // Force repaint of the view to update the colors instantly
                tableView->viewport()->update();
            }
        }
    }

    qDebug()<<"retainindex"<<retainindex;
    SPDLOG_INFO("retainindex:{}",retainindex);

}

void RegUIImageless::markItemDone()
{
    //qDebug()<< "Entered markItemDone";
    if(m_qtbwRegistration->currentIndex() == 0){
        QModelIndex index = m_qtableviewFemurReg->selectionModel()->currentIndex();
        m_objCustomTableView->setCaptureIndex(index);
        m_qtableviewFemurReg->viewport()->update();
    }else if(m_qtbwRegistration->currentIndex() == 1){
        QModelIndex index = m_qtableviewTibiaReg->selectionModel()->currentIndex();
        m_objCustomTableView->setCaptureIndex(index);
        m_qtableviewTibiaReg->viewport()->update();
    }
}

void RegUIImageless::slotMissingElementSelection(QString anatomy, QStringList missing)
{
    qDebug() << "Entered slotMissingElementSelection";
    QString firstElement = missing.first();
    if(anatomy == "Femur"){
        QModelIndex index = m_qtableviewRegFemur->model()->index(firstElement.toInt()-1,0);
        m_qtableviewRegFemur->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        emit(m_qtableviewRegFemur->clicked(index));
    }else {
        QModelIndex index = m_qtableviewRegTibia->model()->index(firstElement.toInt()-1,0);
        m_qtableviewRegTibia->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        emit(m_qtableviewRegTibia->clicked(index));
    }
}

void RegUIImageless::onSelectionChanged(const QModelIndex &current, const QModelIndex &previous)
{

    SPDLOG_INFO("onSelectionChanged");
    QItemSelectionModel *selectionModel = qobject_cast<QItemSelectionModel *>(sender());
    if (selectionModel == m_qtableviewRegFemur->selectionModel())
    {
        if (previous.isValid())
        {
            // Emit dataChanged for the previous index to revert to white if not captured
            emit modelRegFemur->dataChanged(previous, previous);
        }
        if (current.isValid())
        {
            // Emit dataChanged for the current index to update the selection
            emit modelRegFemur->dataChanged(current, current);
        }
    }

    else if (selectionModel == m_qtableviewVerFemur->selectionModel())
    {
        if (previous.isValid())
        {
            // Emit dataChanged for the previous index to revert to white if not captured
            emit modelVerFemur->dataChanged(previous, previous);
        }

        if (current.isValid())
        {
            // Emit dataChanged for the current index to update the selection
            emit modelVerFemur->dataChanged(current, current);
        }
    }

    else if (selectionModel == m_qtableviewRegTibia->selectionModel())
    {
        if (previous.isValid())
        {
            // Emit dataChanged for the previous index to revert to white if not captured
            emit modelRegTibia->dataChanged(previous, previous);
        }
        if (current.isValid())
        {
            // Emit dataChanged for the current index to update the selection
            emit modelRegTibia->dataChanged(current, current);
        }
    }

    else if (selectionModel == m_qtableviewVerTibia->selectionModel())
    {
        if (previous.isValid())
        {
            // Emit dataChanged for the previous index to revert to white if not captured
            emit modelVerTibia->dataChanged(previous, previous);
        }
        if (current.isValid())
        {
            // Emit dataChanged for the current index to update the selection
            emit modelVerTibia->dataChanged(current, current);
        }
    }
}

void RegUIImageless::slotSurfacePtCount(int num)
{
    SPDLOG_INFO("slotSurfacePtCount, {}", num);
    int maxPts = /*2000*/minSurfacepts; // read from config
    // slider
    int progress = (num * 100) / maxPts; // Scale value to 0-100 range
    m_progressBar->setValue(progress);
    m_progressBar->update();

}

void RegUIImageless::slotClearProgress()
{
    qDebug()<<" clearing progress ;";
    isNewReg = true;
}


void RegUIImageless::visualiseProgressBar_imgless( int index)
{
    SPDLOG_INFO("visualiseProgressBar_imgless");
    if(index == 1){
        qDebug()<<" visualiseinf slider ";
        SPDLOG_INFO("visualiseinf slider");
        m_progressBar->setValue(0);
        m_progressBar->setVisible(true);
        m_progressBar->update();
    }
    else{
        qDebug()<<" visualiseinf slider false ";
        SPDLOG_INFO(" visualiseinf slider false");
        m_progressBar->setVisible(false);
        m_progressBar->update();
    }
}
void RegUIImageless::visualiseboneopacity( int index)
{
    SPDLOG_INFO("visualiseboneopacity");
    if(index == 1){

        m_boneopacBtnToggle->setVisible(true);


    }
    else{

        m_boneopacBtnToggle->setVisible(false);

    }
}



void RegUIImageless::onFemurNextSlot(int indexRow, int page, int thumbnail)
{
    SPDLOG_INFO("In RegistratioUI class onFemurNextSlot, {} {} {}", indexRow, page, thumbnail);
    qDebug() << "In RegistratioUI class onFemurNextSlot: " << indexRow << page << thumbnail;

    if(indexRow == 2 && page == 0 && thumbnail == 0){
        QModelIndex index = m_qtableviewFemurReg->model()->index(2,0);
        m_qtableviewFemurReg->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
    }
    else if(indexRow == 2 && thumbnail>0){
        QModelIndex index = m_qtableviewRegFemur->model()->index(thumbnail,0);
        m_qtableviewRegFemur->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        emit(m_qtableviewRegFemur->clicked(index));
    }
    else if(indexRow == 4 && thumbnail == 0) {
        QModelIndex index = m_qtableviewFemurReg->model()->index(4,0);
        m_qtableviewFemurReg->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
    }
    else if(indexRow == 4 && thumbnail>0) {
        m_qtbwRegistration->currentChanged(1);
        return;
    }
}

void RegUIImageless::onTibiaNextSlot(int indexRow, int page, int thumbnail)
{
    SPDLOG_INFO("In RegistratioUI class onTibiaNextSlot, {} {} {}", indexRow, page, thumbnail);
    qDebug() << "In RegistratioUI class onTibiaNextSlot: " << indexRow << page << thumbnail;
    if(indexRow == 2 && page == 0 && thumbnail == 0){
        QModelIndex index = m_qtableviewTibiaReg->model()->index(2,0);
        m_qtableviewTibiaReg->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
    } else if(indexRow == 2 && thumbnail>0){
        QModelIndex index = m_qtableviewRegTibia->model()->index(thumbnail,0);
        m_qtableviewRegTibia->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        emit(m_qtableviewRegTibia->clicked(index));
    } else if(indexRow == 4 && thumbnail == 0){
        QModelIndex index = m_qtableviewTibiaReg->model()->index(4,0);
        m_qtableviewTibiaReg->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
    }else if(indexRow == 4 && thumbnail>0){
        emit goToInitialGapAssessment();
    }
}

void RegUIImageless::onFemurBackSlot(int indexRow, int page, int thumbnail)
{
    SPDLOG_INFO("In RegistratioUI class onFemurBackSlot, {} {} {}", indexRow, page, thumbnail);
    qDebug() << "In RegistratioUI class onFemurBackSlot: " << indexRow << page << thumbnail;
    if(indexRow == 0 && thumbnail == 3) {emit(goToPatient());}
    else if(indexRow == 0 && thumbnail == -1){
        QModelIndex index = m_qtableviewFemurReg->model()->index(0,0);
        m_qtableviewFemurReg->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
    } else if (indexRow == 2 && page == 0 && thumbnail == 14) {
        QModelIndex index = m_qtableviewFemurReg->model()->index(2,0);
        m_qtableviewFemurReg->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        index = m_qtableviewRegFemur->model()->index(thumbnail,0);
        m_qtableviewRegFemur->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        emit(m_qtableviewRegFemur->clicked(index));
    } else if (indexRow == 2 && thumbnail >= 0) {
        QModelIndex index = m_qtableviewRegFemur->model()->index(thumbnail,0);
        m_qtableviewRegFemur->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        emit(m_qtableviewRegFemur->clicked(index));
    } else if (indexRow == 4 && thumbnail >= 0) {
        QModelIndex index = m_qtableviewVerFemur->model()->index(thumbnail,0);
        m_qtableviewVerFemur->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        emit(m_qtableviewVerFemur->clicked(index));
    }
}

void RegUIImageless::onTibiaBackSlot(int indexRow, int page, int thumbnail)
{
    SPDLOG_INFO("In RegistratioUI class onTibiaBackSlot, {} {} {}", indexRow, page, thumbnail);
    qDebug() << "In RegistratioUI class onTibiaBackSlot: " << indexRow << page << thumbnail;
    if(indexRow == 0){
        m_qtbwRegistration->currentChanged(0);
        onFemurBackSlot(4,0,0);
        isCapture = false;
        return;
    } else if(indexRow == 2 && thumbnail == -1){
        QModelIndex index = m_qtableviewTibiaReg->model()->index(0,0);
        m_qtableviewTibiaReg->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
    } else if (indexRow == 2 && page == 0 && thumbnail == 10) {
        QModelIndex index = m_qtableviewTibiaReg->model()->index(2,0);
        m_qtableviewTibiaReg->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        index = m_qtableviewRegTibia->model()->index(thumbnail,0);
        m_qtableviewRegTibia->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        emit(m_qtableviewRegTibia->clicked(index));
    } else if (indexRow == 2 && thumbnail >= 0) {
        QModelIndex index = m_qtableviewRegTibia->model()->index(thumbnail,0);
        m_qtableviewRegTibia->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        emit(m_qtableviewRegTibia->clicked(index));
    } else if (indexRow == 4 && thumbnail == 0) {
        m_qtbwRegistration->currentChanged(1);
        QModelIndex index = m_qtableviewTibiaReg->model()->index(4,0);
        m_qtableviewTibiaReg->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
    }
}

void RegUIImageless::showDeleteButton() {
    //    m_qpbDeleteReg->setVisible(true);
}
void RegUIImageless::hideDeleteButton() {
    //    m_qpbDeleteReg->setVisible(false);
}
