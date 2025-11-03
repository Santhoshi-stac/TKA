#include "productcatalogueui.h"

ProductCatalogueUI::ProductCatalogueUI(QWidget *parent) : QWidget(parent)
{

    QGridLayout* qglProducts = new QGridLayout;

    m_qpbProductTKA = new QPushButton;//(this);
    m_qpbProductTKA->setIcon(QIcon(":/icons/theme.png"));
    //        btn1->setIconSize(QSize(100, 100));
    //        btn1->setFixedSize(120, 120);
    qglProducts->addWidget(m_qpbProductTKA, 0, 0);

    QPushButton *m_qpbProductSpine = new QPushButton;//(this);
    m_qpbProductSpine->setIcon(QIcon(":/icons/theme.png"));
    //        btn2->setIconSize(QSize(100, 100));
    //        btn2->setFixedSize(120, 120);
    qglProducts->addWidget(m_qpbProductSpine, 0, 1);

    QPushButton *m_qpbProductPKA = new QPushButton;//(this);
    m_qpbProductPKA->setIcon(QIcon(":/icons/theme.png"));
    //        btn3->setIconSize(QSize(100, 100));
    //        btn3->setFixedSize(120, 120);
    qglProducts->addWidget(m_qpbProductPKA, 0, 2);

    // --- Second row: names under buttons ---
    QLabel *label1 = new QLabel("TKA");//, this);
    label1->setAlignment(Qt::AlignCenter);
    qglProducts->addWidget(label1, 1, 0);

    QLabel *label2 = new QLabel("Spine");//, this);
    label2->setAlignment(Qt::AlignCenter);
    qglProducts->addWidget(label2, 1, 1);

    QLabel *label3 = new QLabel("PKA");//, this);
    label3->setAlignment(Qt::AlignCenter);
    qglProducts->addWidget(label3, 1, 2);

    QPushButton *m_qpbProductHip = new QPushButton;//(this);
    m_qpbProductHip->setIcon(QIcon(":/icons/theme.png"));
    //        btn4->setIconSize(QSize(100, 100));
    //        btn4->setFixedSize(120, 120);
    qglProducts->addWidget(m_qpbProductHip, 2, 0);

    QPushButton *m_qpbProductOther1 = new QPushButton;//(this);
    m_qpbProductOther1->setIcon(QIcon(":/icons/theme.png"));
    //        btn5->setIconSize(QSize(100, 100));
    //        btn5->setFixedSize(120, 120);
    qglProducts->addWidget(m_qpbProductOther1, 2, 1);

    QPushButton *m_qpbProductOther2 = new QPushButton;//(this);
    m_qpbProductOther2->setIcon(QIcon(":/icons/theme.png"));
    //        btn6->setIconSize(QSize(100, 100));
    //        btn6->setFixedSize(120, 120);
    qglProducts->addWidget(m_qpbProductOther2, 2, 2);

    QLabel *label4 = new QLabel("Hip");//, this);
    label4->setAlignment(Qt::AlignCenter);
    qglProducts->addWidget(label4, 3, 0);

    QLabel *label5 = new QLabel("Other 1");//, this);
    label5->setAlignment(Qt::AlignCenter);
    qglProducts->addWidget(label5, 3, 1);

    QLabel *label6 = new QLabel("Other 2");//, this);
    label6->setAlignment(Qt::AlignCenter);
    qglProducts->addWidget(label6, 3, 2);

    //    QHBoxLayout* qhblMain = new QHBoxLayout;
    //    this->setLayout(qhblMain);
    //    qhblMain->addLayout(qglProducts);

    this->setLayout(qglProducts);
}
