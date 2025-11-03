#ifndef REGINTERFACECLASS_H
#define REGINTERFACECLASS_H

#include <QWidget>
#include <QObject>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDebug>
#include <QFile>
#include <QFileDialog>
#include <QStackedWidget>

#include "spdlog.h"
#include "Registration/registrationui.h"
#include "Registration/checkpointimg.h"
#include "Registration/verificationui.h"
#include "Registration/regimplementation.h"
//#include "Registration/fiducialswindow.h"
#include "spdlog.h"

class RegInterfaceClass : public QWidget
{
    Q_OBJECT
public:
    explicit RegInterfaceClass(QWidget *parent = nullptr);

    //create class objects
    RegistrationUI* m_objRegUI; //ui layout class
    CheckpointImg* m_objCheckpt;
    RegImplementation* m_objRegImplmt;
    verificationui* m_objVerificationUi;

    bool boolV = false;
    bool boolR = false;
    //    fiducialswindow* m_objfiducialsWindow;
    void startRender();
    void stopRender();
    int static_clicked_image;



signals:
    void signalSelVer(bool verStatus, QString anatomy, int tableitem); //anagha


public slots:
    void itemSelectedInTable(const QString &anatomy, int tableIndex);
    void regTabChanged(int index);

    void onStaticClicked();
    void slotCurrentURL(QString currentUrl, QString m_anatomy, int m_landmarkIndex);


private:
    QString m_currentUrlINTRFC;
    QString m_anatomyINTRFC;
    int m_landmarkIndexINTRFC;

    QStackedWidget* m_qswDisplay;
    QString m_currentItem;

    bool m_isVerSel = false; //anagha //bool to check if Verif is selected or not

};

#endif // REGINTERFACECLASS_H
