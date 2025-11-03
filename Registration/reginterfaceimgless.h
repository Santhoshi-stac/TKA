#ifndef REGINTERFACEIMGLESS_H
#define REGINTERFACEIMGLESS_H

#include <QWidget>
#include <QObject>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDebug>
#include <QFile>
#include <QFileDialog>
#include <QStackedWidget>

#include "spdlog.h"


#include "Registration/checkpointimgless.h"
#include "Registration/reguiimageless.h"
#include "Registration/regimplimageless.h"
#include "Registration/verificationimageless.h"

#include <QKeyEvent>

// Internal event filter class added by mehnaz for footswitch implementation
class KeyCEventFilter : public QObject {
    Q_OBJECT
public:
    explicit KeyCEventFilter(QObject *parent = nullptr) : QObject(parent) {}

signals:
    void keyCPressed();
    void keyCReleased();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override {
        if (event->type() == QEvent::KeyPress) {
            QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
            //qDebug() << "[Key Event]" << "Type:" << event->type()
                     //<< "Key:" << keyEvent->key()
                     //<< "AutoRepeat:" << keyEvent->isAutoRepeat()
                     //<< "Target Object:" << obj->objectName();
            if (keyEvent->key() == Qt::Key_N && !keyEvent->isAutoRepeat()) {
                emit keyCPressed();
                return false;
            }
        } else if (event->type() == QEvent::KeyRelease) {
            QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
            //qDebug() << "[Key Event]" << "Type:" << event->type()
                     //<< "Key:" << keyEvent->key()
                     //<< "AutoRepeat:" << keyEvent->isAutoRepeat()
                     //<< "Target Object:" << obj->objectName();
            // For release, autoRepeat is usually false, but just in case:
            if (keyEvent->key() == Qt::Key_N && !keyEvent->isAutoRepeat()) {
                emit keyCReleased();
                return false;
            }
        }
        return QObject::eventFilter(obj, event);
    }
};


class RegInterfaceImgless : public QWidget
{
    Q_OBJECT
public:
    explicit RegInterfaceImgless(QWidget *parent = nullptr);

    //create class objects

    RegUIImageless* m_objRegUIImgless;
    RegImplImageless* m_objRegImplmtImgless;
    VerificationImageless* m_objVerifImgless;
    CheckpointImgless* m_objCheckptImgless;

    bool boolV = false;
    bool boolR = false;

    QStackedWidget* m_qswDisplay;
    void startRender();
    void stopRender();
    int static_clicked;

    KeyCEventFilter *keyFilter;
    int minSurfacepts;



signals:
    void signalimagelessreg(bool verclicked);
    void signalSelectedAnatomy( QString anatomy);
    void signalSelVer(bool verStatus, QString anatomy, int tableitem); //anagha


public slots:
    void itemSelectedInTable(const QString &anatomy, int tableIndex);
    void regTabChanged(int index);
    
    void onStaticClicked();
    void slotCurrentURL(QString currentUrl, QString m_anatomy, int m_landmarkIndex);

    void slotWorkflowMode(QString qstrImageMode);

    void slotResetData();
    void onBoneOpacityButtonClicked();


private:
    QString m_currentUrlINTRFC;
    QString m_anatomyINTRFC;
    int m_landmarkIndexINTRFC;
    QString m_currentItem;
    QString m_qstrImageMode;//added
    bool m_isVerSel = false; //anagha //bool to check if Verif is selected or not


};

#endif // REGINTERFACEIMGLESS_H
