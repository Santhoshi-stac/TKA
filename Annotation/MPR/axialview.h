#ifndef AXIALVIEW_H
#define AXIALVIEW_H

#include <QObject>
#include <QWidget>
#include <QMenuBar>
#include <QToolButton>
#include <QSize>
#include <QDir>
#include <QVBoxLayout>
#include <QDebug>
#include <QGraphicsEllipseItem>
#include <QPushButton>
#include <QGraphicsView>
#include <QGraphicsScene>

#include "Annotation/MPR/classaxialview.h"





class axialView : public QWidget
{
    Q_OBJECT
public:
    explicit axialView(QWidget *parent = nullptr);

//    QAction *m_qacHide;
//    QAction *m_qacMaxim;
//    QMenuBar* m_qmenubarAxial;

    QPushButton* m_qpbMax;
    QPushButton* m_qpbResetWlWw;

    ClassAxialView *m_objClassAxialView;

    void Initialize();
    static axialView* objaxialViewInstance;
    bool boolMaxStatus=false;

signals:
    void hideAxial();
    void maxAxial();

public slots:
    void hideThis();
    void maxThis();
    void maxFromBut();

public:

    // deleting copy constructor
    axialView(const axialView& obj)
    = delete;

    static axialView* getInstance()
    {
        if (objaxialViewInstance == NULL)
        {
            objaxialViewInstance = new axialView();
            return objaxialViewInstance;
        }
        else
        {
            return objaxialViewInstance;
        }
    }

};

#endif // AXIALVIEW_H
