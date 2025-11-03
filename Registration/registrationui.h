/*
    File Name       : RegistrationUI.h
    Project Name    : TKA Robotic Surgery
    Created         : 16-08-2024
    Description     : Header file containing implementation for
                      Registration UI layout
    Author(s)       : Anagha M. Gandha
    Version Number  : v0.1
*/

#ifndef REGISTRATIONUI_H
#define REGISTRATIONUI_H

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
#include <QSlider>
#include <QVTKOpenGLWidget.h>
#include <QMessageBox>
#include <qtimer.h>
#include <QAbstractItemModel>

#include "AppCommon/customtableview.h"
#include "Registration/customthumbnailview.h"
#include "spdlog.h"
//#include <Registration/customqvtkopenglwidget.h>



//class CustomSliderBone : public QSlider {
//public:
//    CustomSliderBone(Qt::Orientation orientation, QWidget* parent = nullptr)
//        : QSlider(orientation, parent) {}

//protected:
//    void paintEvent(QPaintEvent* event) override {
//        QSlider::paintEvent(event);
//        QPainter painter(this);
//        painter.setRenderHint(QPainter::Antialiasing);

//        // Define the green line color
//        QPen pen(Qt::green);
//        pen.setWidth(3);
//        painter.setPen(pen);

//        // Get slider geometry
//        int minVal = 700;
//        int maxVal = 2800;
//        int sliderMin = this->minimum();
//        int sliderMax = this->maximum();

//        if (sliderMax == sliderMin) return;  // Avoid division by zero

//        // Map 200 to 2000 range to pixel positions
//        int x1 = ((minVal - sliderMin) / (double)(sliderMax - sliderMin)) * width();
//        int x2 = ((maxVal - sliderMin) / (double)(sliderMax - sliderMin)) * width();

//        int y = height() / 2;  // Draw at the middle of the slider

//        // Draw the green line
//        painter.drawLine(x1, y, x2, y);
//    }
//};

//class CustomSliderTool : public QSlider {
//public:
//    CustomSliderTool(Qt::Orientation orientation, QWidget* parent = nullptr)
//        : QSlider(orientation, parent) {}

//protected:
//    void paintEvent(QPaintEvent* event) override {
//        QSlider::paintEvent(event);
//        QPainter painter(this);
//        painter.setRenderHint(QPainter::Antialiasing);

//        // Define the green line color
//        QPen pen(Qt::green);
//        pen.setWidth(3);
//        painter.setPen(pen);

//        // Get slider geometry
//        int minVal = 0;
//        int maxVal = 2800 - 700;
//        int sliderMin = this->minimum();
//        int sliderMax = this->maximum();

//        if (sliderMax == sliderMin) return;  // Avoid division by zero

//        // Map 200 to 2000 range to pixel positions
//        int x1 = ((minVal - sliderMin) / (double)(sliderMax - sliderMin)) * width();
//        int x2 = ((maxVal - sliderMin) / (double)(sliderMax - sliderMin)) * width();

//        int y = height() / 2;  // Draw at the middle of the slider

//        // Draw the green line
//        painter.drawLine(x1, y, x2, y);
//    }
//};


class RegistrationUI : public QWidget
{
    Q_OBJECT
public:
    explicit RegistrationUI(QWidget *parent = nullptr);


    //create class objects
    CustomTableView* m_objCustomTableView;
    CustomThumbnailView* m_objThumbnailView;

    QStackedWidget* m_qswThumbnail;
    QTabWidget* m_qtbwRegistration;
    QProgressBar* m_progressBar;
//    QVTKOpenGLWidget* m_qvtkToolwin;

    QPushButton* m_qpbBack;
    QPushButton* m_qpbNext;
    QPushButton* m_qpbCaptureReg;
    QPushButton* m_qpbDeleteReg;
    QPushButton* m_qpbCaptureRegStatic;


    //tableview for right panel
    QTableView* m_qtableviewFemurReg;
    QTableView* m_qtableviewTibiaReg;
    QStandardItemModel *model1;
    QStandardItemModel *model2;


    //int m_landmarkIndex = 1;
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
    bool iscaptured = false;


//    QLabel* qlblF;
//    QLabel* qlblP;
//    QLabel* qlblT;
	
	std::shared_ptr<spdlog::logger> eventlogger= spdlog::get("Event_logger"); //added by mehnaz

//    QSlider* qsliderF ;
//    QSlider* qsliderT ;
//    QSlider* qsliderTool ;

    QVBoxLayout* qvblReg;

signals:
    //signal to specify whether Femur/Tibia selected ; checkpoint/registration/verification
    void signalTableSelection(QString from,int tableItem);
    //signal to specify thumbnails selected
    void signalThumbnailSelection(QString from, QString item,int tableItem);

//    void signalRemoveToolActors(bool status);
//    void signalRemoveFRefActors(bool status);
//    void signalRemoveTRefActors(bool status);

    void goToPlanning();
    void goToInitialGapAssessment();

public slots:
    void onCaptureClicked();
    void onSelectionChanged(const QModelIndex &current, const QModelIndex &previous);
    void slotThumbnailStatus(int m_windowID, int m_landmarkIndex, QString anatomy, bool done);


//    void slotToolNotFound(bool status);
//    void slotFemurRefNotFound(bool status);
//    void slotTibiaRefNotFound(bool status);


//private slots:
    void onItemClicked1(const QModelIndex &index);
    void onItemClicked2(const QModelIndex &index);
    void onItemClicked3(const QModelIndex &index);
    void onItemClicked4(const QModelIndex &index);

    void slotNumHipPtsCollected(int num);
    void visualiseProgressBar(int);

//    void slotFRefZ(double z);
//    void slotToolZ(double z);
//    void slotTRefZ(double z);

 void onFemurNextSlot(int indexRow, int page, int thumbnail);
    void onTibiaNextSlot(int indexRow, int page, int thumbnail);

    void onFemurBackSlot(int indexRow, int page, int thumbnail);
    void onTibiaBackSlot(int indexRow, int page, int thumbnail);
    void showDeleteButton();
    void hideDeleteButton();


    void slotSelKnee(const QString qstrSelKnee);

    void slotSurfaceThumbnailStatus(bool surfaceDone);


private:




//    //tableview for right panel
//    QTableView* m_qtableviewFemurReg;
//    QTableView* m_qtableviewTibiaReg;
//    QStandardItemModel *model1;
//    QStandardItemModel *model2;

//    //tableview for thumbnail
//    QListView* m_qtableviewRegFemur;
//    QListView* m_qtableviewVerFemur;
//    QStandardItemModel *modelRegFemur;
//    QStandardItemModel *modelVerFemur;

//    QListView* m_qtableviewRegTibia;
//    QListView* m_qtableviewVerTibia;
//    QStandardItemModel *modelRegTibia;
//    QStandardItemModel *modelVerTibia;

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

#endif // REGISTRATIONUI_H
