#ifndef RESECTIONUI_H
#define RESECTIONUI_H

#include <QObject>
#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QStandardItemModel>
#include "AppCommon/vtkincludes.h"
#include "AppCommon/customtableview.h"
#include "Imageless/CommonDataStorage.h"
#include "spdlog.h"
#include <qmessagebox.h>
#include <qtimer.h>

class ResectionUI : public QWidget
{
    Q_OBJECT
public:
    explicit ResectionUI(QWidget *parent = nullptr);


    QLabel *m_qlabelMRight;
    QLabel *m_qlabelLRight;
    QLabel *m_qlabelVarus;
    QLabel *m_qlabelDynamicVarus;
//    QLabel *m_qlabelMRightVal;
//    QLabel *m_qlabelLRightVal;
    QLabel *m_qlabelVarusVal;
    QLabel *m_qlabelDynamicVarusVal;
    QLabel *m_qlabelMLeft;
    QLabel *m_qlabelLLeft;
    QLabel *m_qlabelFlexion;
    QLabel *m_qlabelDynamicFlexion;
//    QLabel *m_qlabelMLeftVal;
//    QLabel *m_qlabelLLeftVal;
    QLabel *m_qlabelFlexionVal;
    QLabel *m_qlabelDynamicFlexionVal;

    QLabel *m_qlabelMTLeftVal;
    QLabel *m_qlabelLTLeftVal;
    QLabel *m_qlabelMTRightVal;
    QLabel *m_qlabelLTRightVal;

    QLabel *m_qlabelRMSE;

    QHBoxLayout *m_qhblMLeft;
    QHBoxLayout *m_qhblLLeft;
    QHBoxLayout *m_qhblMRight;
    QHBoxLayout *m_qhblLRight;

    QVTKOpenGLWidget *m_qvtkLeftWidget;
    QVTKOpenGLWidget *m_qvtkRightWidget;

    QGridLayout *m_qglLeftGrid;
    QGridLayout *m_qglRightGrid;

    CustomTableView* m_objCustomTableView;
    QTableView* m_qtableviewResection;
    QStandardItemModel* model;

    QPushButton* m_qpbBack;
    QPushButton* m_qpbNext;
    QPushButton* m_resectionVerifyBtn;
    QPushButton* m_resectionResetBtn;

    QVBoxLayout* qvblRes;

    QPushButton* m_resectionCheckpointBtn;
    QLabel* m_rmseLabel;

    double femurMedialDistalDepth = 0;
    double femurLateralDistalDepth = 0;
    double tibiaMedialDepth = 0;
    double tibiaLateralDepth = 0;
    double femurMedialPosteriorDepth = 0;
    double femurLateralPosteriorDepth = 0;
    double varusValgusVal = 0;
    double flexionExtensionVal = 0;
    double internalexternalval = 0;
    double pSlopeVal = 0;

    double dynamicFemurMedialDistalDepth = 0;
    double dynamicFemurLateralDistalDepth = 0;
    double dynamicTibiaMedialDepth = 0;
    double dynamicTibiaLateralDepth = 0;
    double dynamicFemurMedialPosteriorDepth = 0;
    double dynamicFemurLateralPosteriorDepth = 0;
    double dynamicDistalVarusValgusVal = 0;
    double dynamicTibiaVarusValgusVal = 0;
    double dynamicPosteriorVarusValgusVal = 0;
    double dynamicFlexionExtensionVal = 0;
    double dynamicInternalexternalval = 0;
    double dynamicpSlopeVal = 0;

    bool planeCutDone = false;
    bool enablePlaneCut = false;
    QPushButton* m_axisBtntoggle;
    QPushButton* m_boneopacBtnToggle;
    QString m_qstrSelKnee;
QHBoxLayout* qhblInputBox;
QWidget *inputBoxContainer;
    QLineEdit* m_inputLine;

     void checkpointWarning();

signals:
    void showFemurSTL(QString pos);
    void showTibiaSTL();
    void toolOrientFemur();
    void toolOrientTibia();
    void goToFinalGap();
    void goToGapBalancing();
    void signalChangeFiducial(int indexRow);
    void signalItem(int );
    void signalResAnatomy(QString);
    void signalPosGap(QString);

public slots:
    void onSelectionChanged(const QModelIndex &index1);
    void receiveResDepths(const double &femurMedialDistalResDepth, const double &femurLateralDistalResDepth, const double &tibiaMedialResDepth, const double &tibiaLateralResDepth, const double &femurMedialPosteriorResDepth, const double &femurLateralPosteriorResDepth, const double &varusValgusResVal, const double &flexionExtensionResVal, const double &internalExternalResVal, const double &pSlopeResVal);
    void slotNextEvent(const int &indexRow);
    void slotBackEvent(const int &indexRow);
    void updateDistance(QString bone, double medial, double lateral, double vv, double fep);
    void updateRMSEText(double rmse);
    void slotSelKnee(const QString qstrSelKnee);
    void onVerifyClicked();

private:
    void loadTableViewMenu(QTableView *tableView, QStandardItemModel *model);
    void setTableViewAppearance(QTableView *tableView);

    std::shared_ptr<spdlog::logger> eventlogger= spdlog::get("Event_logger");//mehnaz


   // QString m_qstrSelKnee;
};

#endif // RESECTIONUI_H
