#ifndef PRODUCTCATALOGUEUI_H
#define PRODUCTCATALOGUEUI_H

#include <QWidget>
#include <QDebug>
#include <QHBoxLayout>
#include <QPushButton>
#include <QObject>
#include <QMessageBox>
#include <QLineEdit>
#include <QLabel>
#include <QGridLayout>

class ProductCatalogueUI : public QWidget
{
    Q_OBJECT
public:
    explicit ProductCatalogueUI(QWidget *parent = nullptr);

    QPushButton *m_qpbProductTKA;

signals:

public slots:
};

#endif // PRODUCTCATALOGUEUI_H
