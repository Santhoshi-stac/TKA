#ifndef LOGININTERFACE_H
#define LOGININTERFACE_H

#include <QWidget>
#include <QHBoxLayout>
#include <QObject>

#include "Login/loginui.h"
#include "Login/loginprocessing.h"
#include "Login/productcatalogueui.h"

class LoginInterface : public QWidget
{
    Q_OBJECT
public:
    explicit LoginInterface(QWidget *parent = nullptr);


    LoginUI* m_objLoginUI;
    LoginProcessing* m_objLoginProc;
    ProductCatalogueUI* m_objProductCat;


signals:

public slots:
};

#endif // LOGININTERFACE_H
