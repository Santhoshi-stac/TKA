/*
    File Name       : dbmanager.h
    Project Name    : VTPS
    Created         : 12-03-2024
    Description     : Header file for connecting to Database, query, retrieval, etc
                      and displaying the database model to GUI.
    Author(s)       : Anagha M. Gandha
    Version Number  : v0.1
*/

#ifndef PATIENTTABLEUI_H
#define PATIENTTABLEUI_H

#include <QWidget>
#include <QDebug>
#include <QHBoxLayout>
#include <QPushButton>
#include <QRadioButton>
#include <QTableView>
#include <QTableWidget>
#include <QHeaderView>
#include <QDir>
#include <QMessageBox>
#include <QApplication>
#include <QLineEdit>
#include <QLabel>
#include <QDate>
#include <QDateTime>
#include <QCalendarWidget>
#include <QDateEdit>
#include <QComboBox>
#include <QStackedWidget>
#include <QStandardItemModel>
#include <QFileDialog>
#include <QString>

//sql headers
#include "AppCommon/sqlite3/sqlite3.h"
#include "QSqlDatabase"
#include "QSqlQuery"
#include "QSortFilterProxyModel"
#include "QSqlError"
#include "QSqlQueryModel"
#include "QSqlTableModel"
#include "QListView"
#include "QStringListModel"
#include "QAction"
#include <QSqlRecord>
#include "Login/virtualkeyboard.h"

#include "PDM/PatientData/patientdata.h"

#include "PDM/PatientRegistration/imageselectioninterface.h"

#pragma once
#include <QDateEdit>
#include <QFocusEvent>
#include <QDebug>

//bhavya
class CustomDateEdit : public QDateEdit
{
    Q_OBJECT
public:
    using QDateEdit::QDateEdit;  // Inherit constructors

signals:
    void focusGained();
    void focusLost();

protected:
    void focusInEvent(QFocusEvent *event) override
    {
        QDateEdit::focusInEvent(event);
        emit focusGained();
    }

    void focusOutEvent(QFocusEvent *event) override
    {
        QDateEdit::focusOutEvent(event);
        emit focusLost();
    }
};


class PatienttableUI : public QWidget
{
    Q_OBJECT
public:
    explicit PatienttableUI(QWidget *parent = nullptr);

    void InitializeWin();
    void GoToPatRegstr(/*const*/ QStringList &qstrList);


    //create class objects
    patientdata *m_objPatientData;
    ImageSelectionInterface *m_objImageSelectionInterface;


    QPushButton* m_qbtnSearchByKeyword;
    QPushButton* m_qbtnSearchByDate; 
	QPushButton* m_qbtnRefresh;
    //QPushButton* m_qbtnSelectPatient;
    QPushButton* m_qbtnBrowseImage;
    QRadioButton* m_qrbtnImageLessBtn;
    QRadioButton* m_qrbtnImageBasedBtn;
    QLineEdit* m_qlineditKeyword;
    QTableView* m_qptableView ;
    QString m_qsimagePath;
    CustomDateEdit* dateEditFrom;//bhavya
     CustomDateEdit* dateEditTo;//bhavya
     void setKeyboard(VirtualKeyboard* keyboard) { m_objKeyboard = keyboard; }
QWidget* m_activeInput;
    //void TempSlot(QString id, QStringList qstrlistDet); //


signals:
    void requestPatientUpdate(const QStringList &updatedDetails, QString patientId);
    void SignalString(QStringList qstrEdit);

    void SignalSendKeyword(const QString keyword);
    void SignalSendDate(const QString fromDate,const QString toDate);

    void SignalEnableNewReg();
    void getLastId(int lastPatID);
    void patientSelected(const QString& patientId);

    void refreshsignal();


    void signalImagelessPatReg(); //anagha
    void signalButtonEnable(bool);
    void signalEnableReg_Cdvr(bool);
    void signalPatientGender(QString qstrPatGender);

    void signalNewPatient();

public slots:

    void slotOnPatientInserted();
    void GetRowContents();

        void slotOnPatientUpdated();  // Slot to handle UI update

    //added on 12-07-2024
    void FilterByKeyword(const QString keyword);
    void FilterByDate(const QString fromDate,const QString fromTo);
    void StartKeywordSearch();
    void StartDateSearch();

    void UpdateDBTable(QString patientid,QStringList qstrUpdate);
    void RefreshTable(); //on clikcing Update button
    void PatientUpdate(); //on clikcing Update button
    void ClearFilter();
    void SelectedPatientDetails();

    void switchMode(const QString& qstrImageMode);

    void onSelectButtonClicked();
    void slotSelKnee(const QString qstrSelKnee);
   // void slotClickNext();

private:

    QSqlDatabase m_qsqlPatientDb;
VirtualKeyboard* m_objKeyboard = nullptr;
    QString m_pName;
    QString m_pGender;
    QString m_pDob;
    QString m_pAge;
    QString m_pId;
    QString m_pAddress;
    QString m_refPhysician;

    QSqlTableModel* m_qpsqlTblModel ;
    QStringList  m_qpstrLstPatientDetails;
    QStringList m_qstrEdit;

    QVBoxLayout *m_qpvblMain;
    QVBoxLayout *m_qpvblSearchLayout;
    QVBoxLayout *m_qpvblBrowseLayout;
    QVBoxLayout *m_qhblRadioBtnLayout;
    QHBoxLayout *m_hblMainPage;

    QFrame *m_qfbrowseframe;

    QStringList  m_qpstrLstUpdatedDetails;
    QString m_pid;


    QWidget* m_qwPatient;// = new  QWidget;



    QStackedWidget* m_qswMode;

    bool m_blPatientSel = false; //flag to check if patient is selected/new reg is done
QString m_qstrKneeSide;
QString m_qstrGender;
//anagha 25-08-2025
    bool m_blNewPatient = false;
    void checkSelectionStatus(bool status);
  //bool eventFilter(QObject* obj, QEvent* event);


};

#endif // PATIENTTABLEUI_H
