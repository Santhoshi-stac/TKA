#include "initialgappanelui.h"

InitialGapPanelUI::InitialGapPanelUI(QWidget *parent) : QWidget(parent)
{
    SPDLOG_INFO("Inital Gap Assesssment Right Side Panel");

    m_objCustomTableView = new CustomTableView(CustomTableView::TypeB);
    m_qtableviewInitalGap = new QTableView;
    m_qtableviewInitalGap->setStyleSheet("QTableView { background-color: transparent; font-size:20px; font-family-Inter; font-weight:normal; border-color:transparent;}"
                                         "QTableView::item:hover { "
                                         "  background-color:transparent;  border-color:transparent;" // Hover color
                                         "} "
                                         "QTableView::item {  margin-top:2px; margin-bottom:2px;  background-color: transparent; border-color:transparent;} "
                                         "QTableView::item:selected { "
                                         "    background-color: transparent;  border-color:transparent;"  // Selection color
                                         "}");
    m_qtableviewInitalGap->setFixedHeight(300);

    QVBoxLayout* qvblInitalGap = new QVBoxLayout;
    // qvblInitalGap->addSpacing(35); //15
    qvblInitalGap->addWidget(m_qtableviewInitalGap);
    QWidget* m_qwFemurAnnot = new QWidget;
    m_qwFemurAnnot->setLayout(qvblInitalGap);
    m_qwFemurAnnot->setStyleSheet("QWidget:hover{background-transparent;}");



    m_qpCaptureInitalGap = new QPushButton("Capture Point");
    m_qpCaptureInitalGap->setObjectName("capturepoint");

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
    qvblMain->addSpacing(50);
    qvblMain->addWidget(m_qtableviewInitalGap,40);
    qvblMain->addSpacing(40);
    qvblMain->addWidget(m_qpCaptureInitalGap,10);
    qvblMain->addSpacing(24);
    qvblMain->addLayout(qhblBackNext);
    qvblMain->setContentsMargins(29,0,29,29);

    //    toolwindowui* toolwindow = new toolwindowui;
    //    qvblMain->addWidget(toolwindow,35);

    QFrame* frame_initialGap = new QFrame;
    frame_initialGap->setFixedWidth(480);
    frame_initialGap->setObjectName("frame_registration");
    frame_initialGap->setLayout(qvblMain);

    //------------------ main layout-----------------//
    QVBoxLayout* qvblframeinitialGap = new QVBoxLayout;
    qvblframeinitialGap->addWidget(frame_initialGap);

    this->setLayout(qvblframeinitialGap);




    m_objCustomTableView->setTableView(m_qtableviewInitalGap);
    m_qtableviewInitalGap->setItemDelegate(m_objCustomTableView);


    m_qsimgmodel= new QStandardItemModel;
    // Populate the table with items
    loadTableViewMenu(m_qtableviewInitalGap, m_qsimgmodel);

    //adding custom row height to table
    m_qtableviewInitalGap->setRowHeight(0,46);
    m_qtableviewInitalGap->setRowHeight(1,1);
    m_qtableviewInitalGap->setRowHeight(2,46);
    m_qtableviewInitalGap->setRowHeight(3,1);
    m_qtableviewInitalGap->setRowHeight(4,46);
    m_qtableviewInitalGap->setRowHeight(5,1);
    m_qtableviewInitalGap->setRowHeight(6,46);


    //tableview appearance
    setTableViewAppearance(m_qtableviewInitalGap);

    connect(m_qpCaptureInitalGap, &QPushButton::clicked,
            this, &InitialGapPanelUI::OnCaptureClicked);

}

void InitialGapPanelUI::loadTableViewMenu(QTableView *tableView, QStandardItemModel *model)
{
    SPDLOG_INFO("Load Table View");

    model->setRowCount(6);
    model->setColumnCount(1);

    QStandardItem* item1  = new QStandardItem("Native Deformity");
    QStandardItem* item2  = new QStandardItem("Correctable Deformity");
    QStandardItem* item3  = new QStandardItem("Extension Laxity");
    QStandardItem* item4  = new QStandardItem("Flexion Laxity");

    model->setItem(0,0,item1);
    model->setItem(2,0,item2);
    model->setItem(4,0,item3);
    model->setItem(6,0,item4);


    //parvathy
    for (int i=1; i<6 ;i=i+2)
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

    //setting first button as default selected items for F/T
    QModelIndex firstIndex = model->index(0, 0); // First row, first column
    if (firstIndex.isValid())
    {
        QItemSelectionModel *selectionModel = tableView->selectionModel();
        selectionModel->setCurrentIndex(firstIndex, QItemSelectionModel::Select);
    }

    m_currentItem = 0;
    emit signalItemSelected(m_currentItem);
}


void InitialGapPanelUI::setTableViewAppearance(QTableView *tableView)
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


void InitialGapPanelUI::changeSelectedItem()
{

    SPDLOG_INFO("changeSelectedItem");
    QModelIndex index = m_qsimgmodel->index((m_currentItem+1)*2, 0); // n+1th row, first column

    if (index.isValid())
    {
        qDebug()<<"InitialGapPanelUI:: index changed to -> "<<index.row() / 2;

        m_qtableviewInitalGap->selectionModel()->setCurrentIndex(index, QItemSelectionModel::SelectCurrent);

        m_currentItem = index.row() / 2;
        emit signalItemSelected(m_currentItem);
    }

}

void InitialGapPanelUI::OnCaptureClicked()
{
    SPDLOG_INFO("OnCaptureClicked");
    QModelIndex selectedIndex = m_qtableviewInitalGap->selectionModel()->currentIndex();
    if(selectedIndex.isValid())
    {
        m_objCustomTableView->setCaptureIndex(selectedIndex);
    }
}


void InitialGapPanelUI::onTableItemClicked(const QModelIndex &index)
{
    SPDLOG_INFO("onTableItemClicked");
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
void InitialGapPanelUI::slotNextEvent(const int &indexRow)
{
    SPDLOG_INFO("slotNextEvent");
    qDebug() <<"Entered slotNextEvent in IniytialGap";
    int i;
    QModelIndex nextIndex;
    for(i=indexRow;i<=6;i+=2){
        nextIndex = m_qsimgmodel->index(i,0);
        if(!m_objCustomTableView->m_captureIndexes.contains(nextIndex)){
            break;
        }
    }
    if(i == 8){
        emit goToGapBalancing();
    }else {
        m_qtableviewInitalGap->selectionModel()->setCurrentIndex(nextIndex, QItemSelectionModel::SelectCurrent);
        emit m_qtableviewInitalGap->clicked(m_qtableviewInitalGap->selectionModel()->currentIndex());
    }
}

void InitialGapPanelUI::slotBackEvent(const int &indexRow)
{
    SPDLOG_INFO("slotBackEvent");
    int i;
    QModelIndex nextIndex;
    for(i=indexRow;i>=0;i-=2){
        nextIndex = m_qsimgmodel->index(i,0);
        if(!m_objCustomTableView->m_captureIndexes.contains(nextIndex)){
            break;
        }
    }
    if(i < 0){
        emit goToRegistration();
    }else{
        m_qtableviewInitalGap->selectionModel()->setCurrentIndex(nextIndex, QItemSelectionModel::SelectCurrent);
        emit m_qtableviewInitalGap->clicked(m_qtableviewInitalGap->selectionModel()->currentIndex());
    }
}
