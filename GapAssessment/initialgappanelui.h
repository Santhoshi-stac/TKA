#ifndef INITIALGAPPANELUI_H
#define INITIALGAPPANELUI_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QStandardItemModel>
#include <QHeaderView>

#include "AppCommon/customtableview.h"
#include "AppCommon/toolwindowui.h"
#include "AppCommon/spdlog/spdlog.h"

class InitialGapPanelUI : public QWidget
{
    Q_OBJECT
public:
    explicit InitialGapPanelUI(QWidget *parent = nullptr);


    CustomTableView* m_objCustomTableView;

    QTableView* m_qtableviewInitalGap;
    QPushButton* m_qpCaptureInitalGap;
    QPushButton* m_qpbNext;
    QPushButton* m_qpbBack;

    QVBoxLayout* qvblMain;

    QStandardItemModel *m_qsimgmodel;
     void loadTableViewMenu(QTableView *tableView, QStandardItemModel *model);
     void setTableViewAppearance(QTableView *tableView);

signals:
     void signalItemSelected(int i);
	 void goToGapBalancing();
     void goToRegistration();


public slots:
     void changeSelectedItem();
     void OnCaptureClicked();
	void onTableItemClicked(const QModelIndex &index);    
	void slotNextEvent(const int &indexRow);
    void slotBackEvent(const int &indexRow);

private:
     int m_currentItem;

};

#endif // INITIALGAPPANELUI_H
