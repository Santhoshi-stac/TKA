#include "finalgappanelui.h"

FinalGapPanelUI::FinalGapPanelUI(QWidget *parent) : QWidget(parent)
{
    SPDLOG_INFO("Final Gap Assesssment Right Side Panel");

    m_objCustomTableView = new CustomTableView(CustomTableView::TypeB);
    m_qtableviewFinalGap = new QTableView;
    m_qtableviewFinalGap->setStyleSheet("QTableView { background-color: transparent; font-size:20px; font-family-Inter; font-weight:normal; border-color:transparent;}"
                                              "QTableView::item:hover { "
                                              "  background-color:transparent;  border-color:transparent;" // Hover color
                                              "} "
                                              "QTableView::item {  margin-top:2px; margin-bottom:2px;  background-color: transparent; border-color:transparent;} "
                                              "QTableView::item:selected { "
                                              "    background-color: transparent;  border-color:transparent;"  // Selection color
                                              "}");
    m_qtableviewFinalGap->setFixedHeight(250);

    QVBoxLayout* qvblInitalGap = new QVBoxLayout;
   // qvblInitalGap->addSpacing(35); //15
    qvblInitalGap->addWidget(m_qtableviewFinalGap);
    QWidget* m_qwFemurAnnot = new QWidget;
    m_qwFemurAnnot->setLayout(qvblInitalGap);
    m_qwFemurAnnot->setStyleSheet("QWidget:hover{background-transparent;}");



    m_qpCaptureFinalGap = new QPushButton("Capture Point");
    m_qpCaptureFinalGap->setObjectName("capturepoint");

    m_qpbNext = new QPushButton("Next");
    m_qpbNext->setObjectName("backnextButton");

    m_qpbBack = new QPushButton("Back");
    m_qpbBack->setObjectName("backnextButton");

    m_qpbBack->setCheckable(true);
    m_qpbNext->setCheckable(true);

    QHBoxLayout* qhblBackNext = new QHBoxLayout;
    qhblBackNext->addWidget(m_qpbBack);
    qhblBackNext->addWidget(m_qpbNext);

    qvblMain = new QVBoxLayout;
    qvblMain->addWidget(m_qtableviewFinalGap,40);
    qvblMain->addWidget(m_qpCaptureFinalGap,10);

    qvblMain->addLayout(qhblBackNext);
    qvblMain->addSpacing(100);
    qvblMain->setContentsMargins(29,80,29,29);


    QFrame* frame_initialGap = new QFrame;
    frame_initialGap->setFixedWidth(480);
    frame_initialGap->setObjectName("frame_registration");
    frame_initialGap->setLayout(qvblMain);

   //------------------ main layout-----------------//
    QVBoxLayout* qvblframeinitialGap = new QVBoxLayout;
    qvblframeinitialGap->addWidget(frame_initialGap);

    this->setLayout(qvblframeinitialGap);




    m_objCustomTableView->setTableView(m_qtableviewFinalGap);
    m_qtableviewFinalGap->setItemDelegate(m_objCustomTableView);


    m_qsimgmodel= new QStandardItemModel;
    // Populate the table with items
    loadTableViewMenu(m_qtableviewFinalGap, m_qsimgmodel);

    //adding custom row height to table
    m_qtableviewFinalGap->setRowHeight(0,46);
    m_qtableviewFinalGap->setRowHeight(1,1);
    m_qtableviewFinalGap->setRowHeight(2,46);
    m_qtableviewFinalGap->setRowHeight(3,1);
    m_qtableviewFinalGap->setRowHeight(4,46);
    m_qtableviewFinalGap->setRowHeight(5,1);
    m_qtableviewFinalGap->setRowHeight(6,46);


     //tableview appearance
     setTableViewAppearance(m_qtableviewFinalGap);


     connect(m_qpCaptureFinalGap, &QPushButton::clicked,
             this, &FinalGapPanelUI::OnCaptureClicked);
    connect(m_qpbNext, &QPushButton::clicked, this, &FinalGapPanelUI::changeSelectedItem);
    connect(m_qpbBack, &QPushButton::clicked, this, &FinalGapPanelUI::slotBackEvent);
}

void FinalGapPanelUI::OnCaptureClicked()
{
    SPDLOG_INFO("OnCaptureClicked");
    QModelIndex selectedIndex = m_qtableviewFinalGap->selectionModel()->currentIndex();
    if(selectedIndex.isValid())
    {
        m_objCustomTableView->setCaptureIndex(selectedIndex);
    }
}

void FinalGapPanelUI::loadTableViewMenu(QTableView *tableView, QStandardItemModel *model)
{

    SPDLOG_INFO("Load Table View Menu");
    model->setRowCount(2);
    model->setColumnCount(1);


    QStandardItem* item1  = new QStandardItem("Extension Laxity");
    QStandardItem* item2  = new QStandardItem("Flexion Laxity");

    model->setItem(0,0,item1);
    model->setItem(2,0,item2);



    //parvathy
    for (int i=1; i<2 ;i=i+2)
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


void FinalGapPanelUI::setTableViewAppearance(QTableView *tableView)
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




void FinalGapPanelUI::onTableItemClicked(const QModelIndex &index)
{
    SPDLOG_INFO("onTableItemClicked");
    qDebug()<<"final gap ontableitemclicked ";
    if (!index.isValid())
        return;

    int row = index.row();

    qDebug() << "Clicked row:" << row;

    if (row % 2 == 0)
    {
        m_currentItem = row / 2;
        emit signalItemSelected(m_currentItem);
    }

}

void FinalGapPanelUI::changeSelectedItem()
{
    SPDLOG_INFO("changeSelectedItem");
    qDebug()<<" change item "<<m_currentItem;

    QModelIndex index = m_qsimgmodel->index((m_currentItem+1)*2, 0); // n+1th row, first column

    if (index.isValid())
    {
        qDebug()<<"InitialGapPanelUI:: index changed to -> "<<index.row() / 2;

        m_qtableviewFinalGap->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);

        m_currentItem = index.row() / 2;
        emit signalItemSelected(m_currentItem);
        m_qpbNext->setVisible(false);
    }

}

void FinalGapPanelUI::slotBackEvent()
{
    SPDLOG_INFO("slotBackEvent");
    if(m_currentItem == 1){
        QModelIndex index = m_qsimgmodel->index(0, 0);
        m_qtableviewFinalGap->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);
        m_currentItem = index.row() / 2;
        emit signalItemSelected(m_currentItem);
        m_qpbNext->setVisible(true);
    }
    else {
        emit goToResection();
    }
}
