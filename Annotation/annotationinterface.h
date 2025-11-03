#ifndef ANNOTATIONINTERFACE_H
#define ANNOTATIONINTERFACE_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QStackedWidget>

#include "Annotation/mprinterface.h"
#include "Annotation/annotationui.h"

class AnnotationInterface : public QWidget
{
    Q_OBJECT
public:
    explicit AnnotationInterface(QWidget *parent = nullptr);
    AnnotationUI* m_objannotation; //annotation ui class
    MPRInterface *m_objmdiHolderMPR;

    QStackedWidget *m_qswPlanUI;
    QWidget *dummyForDelet;

    QHBoxLayout *qhblTabHold;

    void Initialize();
    bool blFirstTime = true;
    QString m_typeSelection;

signals:
    void annotationtabselectionsignal();

public slots:
    //void selectMPR();
    void newDataPath(QString path,QString fullpath, QString selKnee);
    void slotChkboxSelected(QString qstrselectedType);
    void slotWinLevelWinWidth(int winlevel, int winwidth);

private:
    int m_imgwinLevel;
    int m_imgwinWidth;
};

#endif // ANNOTATIONINTERFACE_H
