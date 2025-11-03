#ifndef REGUIIMAGELESS_H
#define REGUIIMAGELESS_H

#include <QWidget>
#include <QObject>
#include <QWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QIcon>
#include <QDebug>
#include <QGroupBox>
#include <QComboBox>
#include <QLabel>
#include <QFile>
#include <QFileDialog>
#include <QRadioButton>
#include <QTableView>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QFont>
#include <QSizePolicy>
#include <QSlider>
#include <QStackedWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QShortcut>
#include <QSlider>
#include <QVTKOpenGLWidget.h>
#include <QMessageBox>
#include <qtimer.h>
#include <QCoreApplication>
#include "AppCommon/customtableview.h"
#include "Registration/customthumbnailview.h"
#include "spdlog.h"
#include "QSettings"
#include "QScroller"
#include <AppCommon/fiducialstruct.h>


class RegUIImageless : public QWidget
{
    Q_OBJECT
public:
    explicit RegUIImageless(QWidget *parent = nullptr);

    double maximumHipPoints;
    //create class objects
    CustomTableView* m_objCustomTableView;
    CustomThumbnailView* m_objThumbnailView;

    QStackedWidget* m_qswThumbnail;
    QTabWidget* m_qtbwRegistration;
    QProgressBar* m_progressBar;

    QPushButton* m_qpbBack;
    QPushButton* m_qpbNext;
    QPushButton* m_qpbCaptureReg;
    //    QPushButton* m_qpbDeleteReg;
    QPushButton* m_qpbCaptureRegStatic;
    QPushButton* m_qpbVerifCheckpoint;



    //tableview for right panel
    QTableView* m_qtableviewFemurReg;
    QTableView* m_qtableviewTibiaReg;
    QStandardItemModel *model1;
    QStandardItemModel *model2;


    QString m_anatomy = "Femur";
    int m_windowID = 0;

    QModelIndex initialThumbIndex; //set first thumbnail as selected
    //first time flag to set first thumbnail as selected
    bool m_blFRindex1 = true;
    bool m_blFVindex1 = true;
    bool m_blTRindex1 = true;
    bool m_blTVindex1 = true;

    //tableview for thumbnail
    QListView* m_qtableviewRegFemur;
    QListView* m_qtableviewVerFemur;
    QStandardItemModel *modelRegFemur;
    QStandardItemModel *modelVerFemur;

    QListView* m_qtableviewRegTibia;
    QListView* m_qtableviewVerTibia;
    QStandardItemModel *modelRegTibia;
    QStandardItemModel *modelVerTibia;

    bool isFemurSelected;
    bool isFirstTime = true; //added by mehnaz


    void loadNewData();

    std::shared_ptr<spdlog::logger> eventlogger= spdlog::get("Event_logger"); //added by mehnaz
    bool isNewReg = true;

    QVBoxLayout* qvblReg;
    QString type_knee;

    QPushButton* m_axisBtntoggle;
    QPushButton* m_boneopacBtnToggle;
    int minSurfacepts;

    bool isCapture = true;

signals:
    //signal to specify whether Femur/Tibia selected ; checkpoint/registration/verification
    void signalTableSelection(QString from,int tableItem);
    //signal to specify thumbnails selected
    void signalThumbnailSelection(QString from, QString item,int tableItem);


    void goToPatient();
    void goToInitialGapAssessment();
    void typeofknee_signal(QString type_knee);
    void progressbarCollectionComplete();

public slots:
    void onCaptureClicked();
    void onSelectionChanged(const QModelIndex &current, const QModelIndex &previous);
    void slotSurfacePtCount(int );


    void slotClearProgress();
    //private slots:
    void onItemClicked1(const QModelIndex &index);
    void onItemClicked2(const QModelIndex &index);
    void onItemClicked3(const QModelIndex &index);
    void onItemClicked4(const QModelIndex &index);

    void slotNumHipPtsCollected(int num, bool isdone);
    void visualiseProgressBar_imgless(int);


    void onFemurNextSlot(int indexRow, int page, int thumbnail);
    void onTibiaNextSlot(int indexRow, int page, int thumbnail);

    void onFemurBackSlot(int indexRow, int page, int thumbnail);
    void onTibiaBackSlot(int indexRow, int page, int thumbnail);

    void showDeleteButton();
    void hideDeleteButton();

    //anagha
    void slotSelKnee(const QString qstrSelKnee);
    void slotThumbnailStatus(int m_windowID, int m_landmarkIndex, QString anatomy, bool done);
    void slotSurfaceThumbnailStatus(bool surfaceDone);
    void markItemDone();

    void slotMissingElementSelection(QString anatomy, QStringList missing);
   void visualiseboneopacity( int index);


private:
    QString qstrRegFemurThumbnail;
    QString qstrVerFemurThumbnail;
    QString qstrRegTibiaThumbnail;
    QString qstrVerTibiaThumbnail;

    int m_currentPage1;
    int m_currentPage2;
    int m_currentPage3;
    int m_currentPage4;


    int m_pageSize;

    QFileInfoList m_fileList1;
    QFileInfoList m_fileList2;
    QFileInfoList m_fileList3;
    QFileInfoList m_fileList4;



    void loadFilesForList(const QString &path, QFileInfoList &fileList);
    void displayPage(int page, QListView* listView, QString path, QStandardItemModel* model, QFileInfoList &fileList, int &currentPage);

    QVector<QString> m_qstrFemurMenu;
    QVector<QString> m_qstrTibiaMenu;






    //parvathy
    QModelIndex m_femurAllSelectedIndex;
    QMap<int, QList<int>> AllselectedIndexesRegFemur;
    QMap<int, QList<int>> AllselectedIndexesVerFemur;
    QMap<int, QList<int>> AllselectedIndexesRegTibia;
    QMap<int, QList<int>> AllselectedIndexesVerTibia;
    QAbstractItemModel* Allmodel;


    //anagha
    //for changing thumbnail colour
    bool m_blThmbStatus;
    int m_iWinId;
    QString m_qstrAnatomy;
    bool m_blThmbSurface;
    void onSurfaceCaptured();

    void loadTableViewMenu(QTableView *tableView, QStandardItemModel *model,
                           const QVector<QString> &tableItem);
    //load thumbnail with reg and ver thumbnail icons loaded from folder
    void  populateTableViewWithItems(QTableView *tableView, QStandardItemModel *model,
                                     const QString& folderPath);
    void onTableMenuSelectionChanged(const QModelIndex &current, const QModelIndex &previous);
    void onThumbnailSelectedChanged(const QModelIndex &current, const QModelIndex &previous);
    void setTableViewAppearance(QTableView *tableView);
    void changeTableItemColour(QTableView* tableView,QStandardItemModel* model);

    void changeThumbnailItemColour(QListView* tableView,QStandardItemModel* model, int pgnumber);
    void retainThumbnailItemColour(QListView* tableView, QMap<int, QList<int>>& AllselectedIndexes ,QStandardItemModel *model, int pgnumber);
};

#endif // REGUIIMAGELESS_H
