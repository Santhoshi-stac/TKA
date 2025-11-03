#include "logininterface.h"

LoginInterface::LoginInterface(QWidget *parent) : QWidget(parent)
{
    m_objLoginUI = new LoginUI;
    m_objLoginProc = new LoginProcessing;

    m_objProductCat = new ProductCatalogueUI;

    QHBoxLayout* qhblMain = new QHBoxLayout;
    qhblMain->addWidget(m_objLoginUI);
    this->setLayout(qhblMain);








}
