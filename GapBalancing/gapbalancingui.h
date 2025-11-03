#ifndef GAPBALANCINGUI_H
#define GAPBALANCINGUI_H

#include <QObject>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QDebug>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QListView>
#include <QStringListModel>
#include <QStandardItemModel>
#include <QTableView>
#include <QDir>
#include <QVariantList>
#include <QGridLayout>
#include <QFrame>
#include <QHeaderView>
#include <QFrame>
#include <QLabel>
#include <QItemSelectionModel>

#include <QVTKOpenGLWidget.h>
#include <vtkSTLReader.h>
#include <vtkSmoothPolyDataFilter.h>
#include <vtkOpenGLPolyDataMapper.h>
#include <vtkRenderer.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include "spdlog.h"

#include "AppCommon/customtableview.h"

class GapBalancingUI : public QWidget
{
    Q_OBJECT
public:
    explicit GapBalancingUI(QWidget *parent = nullptr);

    //create class objects
    CustomTableView* m_objCustomTableView;
	QTableView *m_qtableviewGapBal;
    QStandardItemModel *model_gapbal;

    QPushButton* m_qpbBack;
    QPushButton* m_qpbNext;
    QPushButton* m_qpbCapturePt;

    QPushButton *m_qpbfemurin;
    QPushButton *m_qpbfemurde;
    QPushButton *m_qpbtibiain;
    QPushButton *m_qpbtibiade;
    QPushButton *m_qpbpolyin ;
    QPushButton *m_qpbpolyde;

    QString defaultFemurSize = "B";
    QString defaulttibiaSize = "1";

    QVector<QString> m_qstrGapBalMenu;
//    QLabel *qlblF; //commented
//    QLabel *qlblT;

    QVector<QPushButton*> hiddenButtonsInHeader;
    QVector<QPushButton*> hiddenButtonsInHeaderCol3;
    QVector<QPushButton*> hiddenButtonsInFooterCol3;
    QVector<QPushButton*> hiddenButtonsInFooter;




QLabel *qlblvalueMedLax_Ext;
QLabel *qlblvalueLatLax_Ext;
QLabel *qlblvalueMedLax_Flex;
QLabel *qlblvalueLatLax_Flex;



//col3
QLabel *m_qlblFlexExt;
QLabel *m_qlblPosteriorSlope;
QLabel *m_qlblValueFlexExt;
QLabel *m_qlblValuePosteriorSlope;

//col2
QLabel *m_qlblIntExtFemur;
QLabel *m_qlblIntExtTibia;
QLabel *m_qlblValueIntExtFemur;
QLabel *m_qlblValueIntExtTibia;

//col1
QLabel *m_qlblVarusValgusFemur;
QLabel *m_qlblVarusValgusTibia;
QLabel *m_qlblValueVarusValgusFemur;
QLabel *m_qlblValueVarusValgusTibia;



QLabel *label_col1_left1;// = new QLabel("0 ");
QLabel *label_col1_left2;// = new QLabel("0 ");
QLabel *label_col1_left3;// = new QLabel("0 ");

QLabel *label_col1_right1;// = new QLabel("0 ");
QLabel *label_col1_right2;// = new QLabel("0 ");
QLabel *label_col1_right3;// = new QLabel("0 ");


QLabel *label_col2_left1;// = new QLabel("0 ");
QLabel *label_col2_left2;// = new QLabel("0 ");
QLabel *label_col2_left3 ;//= new QLabel("0 ");

QLabel *label_col2_right1;// = new QLabel("0 ");
QLabel *label_col2_right2;// = new QLabel("0 ");
QLabel *label_col2_right3;// = new QLabel("0 ");






    bool buttonsVisible = true;


    QVTKOpenGLWidget* m_pvtkwExtension; //m_openglwidgetExt
    QVTKOpenGLWidget* m_pvtkwFlexion;
    QVTKOpenGLWidget* m_pvtkwLateral;

    QPushButton* ctrl_btn;
    QPushButton* m_qpbshowcut;


    //[change button names later]
    QPushButton* col1top_btn_up;
    QPushButton* col1top_btn_up_right;
    QPushButton* col1top_btn_up_left;
    QPushButton* col1top_btn_left;
    QPushButton* col1top_btn_right;
    QPushButton* col1top_btn_down;


    QPushButton* col1btm_btn_up;
    QPushButton* col1btm_btn_left;
    QPushButton* col1btm_btn_right;
    QPushButton* col1btm_btn_down;
    QPushButton* col1btm_btn_down_right;
    QPushButton* col1btm_btn_down_left;


    QPushButton* col2top_btn_up;
    QPushButton* col2top_btn_up_right;
    QPushButton* col2top_btn_up_left;
    QPushButton* col2top_btn_left;
    QPushButton* col2top_btn_right;
    QPushButton* col2top_btn_down;


    QPushButton* col2btm_btn_up;
    QPushButton* col2btm_btn_left;
    QPushButton* col2btm_btn_right;
    QPushButton* col2btm_btn_down;
    QPushButton* col2btm_btn_down_right;
    QPushButton* col2btm_btn_down_left;



    QPushButton* col3_btn_left;
    QPushButton* col3_btn_right;
    QPushButton* col3btm_btn_left;
    QPushButton* col3btm_btn_right;






    QLabel *m_qlfemursize;
    QLabel *m_qlpolysize;
    QLabel  *m_qltibiasize;


    int index_cut = 1;
	
    //athiyaman
    QPushButton *pushButton_implant;
    QPushButton *pushButton_cut;
    QPushButton *pushButton_axis;
    QPushButton *pushButton_AnotPoint;




signals:

    void signalGapBalModeSelection(int index);
    void signal_forCut_toInterface(int index_cut);
	void goToResection();
    void goToInitialGap();

public slots:

    void on_cutIcon_clicked();
	void onTableClicked(const QModelIndex &index1);
	void slotNextEvent(const int &indexRow);
    void slotBackEvent(const int &indexRow);

private:    

    QFrame *frame_rightpanel;
    QVBoxLayout *m_qvbrightpanel;

    QLabel *label_TibiaSize;


    QMap<QString, QVariantList> uniqueTibiaData;
    QMap<QString, QVariantList> polySize;
    QMap<QString, QVariantList> matchSizeMap;


    QString currentFemurSize /*="1"*/ ;
    QString currentTibiaSize /*="1"*/ ;
    QString currentPolySize="1";
    QString femurSize;

    void loadTableViewMenu(QTableView *tableView, QStandardItemModel *model,
                           const QVector<QString> &tableItem);
    void setTableViewAppearance(QTableView *tableView);
    void displayButtons();
    void makeInvisible(QPushButton* qpb);
    //void setGridLayoutInHeader(QGridLayout* g,int x,int y);
    //void setGridLayoutInFooter(QGridLayout* g,int x,int y);
//    void setGridLayoutInHeaderCol3(QGridLayout* g,int x,int y);
//    void setGridLayoutInFooterCol3(QGridLayout* g,int x,int y);

    //not used; delete later
    void view1();
    void view2();
    void view3();

std::shared_ptr<spdlog::logger> eventlogger= spdlog::get("Event_logger");//mehnaz

};

#endif // GAPBALANCINGUI_H
