#ifndef FINALGAPPANELUI_H
#define FINALGAPPANELUI_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QStandardItemModel>
#include <QHeaderView>

#include "AppCommon/customtableview.h"
#include "AppCommon/spdlog/spdlog.h"

class FinalGapPanelUI : public QWidget
{
    Q_OBJECT
public:
    explicit FinalGapPanelUI(QWidget *parent = nullptr);


    CustomTableView* m_objCustomTableView;

    QTableView* m_qtableviewFinalGap;
    QPushButton* m_qpCaptureFinalGap;
    QPushButton* m_qpbNext;
    QPushButton* m_qpbBack;

    QVBoxLayout* qvblMain;

    QStandardItemModel *m_qsimgmodel;
     void loadTableViewMenu(QTableView *tableView, QStandardItemModel *model);
     void setTableViewAppearance(QTableView *tableView);


signals:
     void signalItemSelected(int m_currentItem);
     void goToResection();

public slots:
     void onTableItemClicked(const QModelIndex &index);
     void changeSelectedItem();
     void OnCaptureClicked();
     void slotBackEvent();


private:
     int m_currentItem = 0;



};

#endif // FINALGAPPANELUI_H
