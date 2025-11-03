#ifndef PLANNINGDATABASE_H
#define PLANNINGDATABASE_H

#include <QObject>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>
#include <QMap>
#include <QString>
#include <QVariant>
#include <QDir>

class planningDatabase: public QWidget {
    Q_OBJECT

public:
    explicit planningDatabase(QWidget *parent = nullptr);

    QMap<QString, QVariant> tibiaImplantData1 ;
    QMap<QString, QVariant> femurImplantData1;
    QMap<QString, QVariant> implantMatchingData1;
    QMap<QString, QVariantList> matchSizeMap;
    QMap<QString, QVariantList> uniqueTibiaData;
    QString qstrKnee;
    double Anterior_condyle;
    double Anterior_chamfer;
    double Distal_condyle;
    double Posterior_chamfer;
    double Posterior_condyle;

    QString FemurStringFolder;
    QString FemurString ;
    QString TibiaString;
    QString TibiaStringPoly;
    QString m_femoralimplant;




public slots:
    void dbAcess(QMap<QString, QVariant> tibiaImplantData,
                 QMap<QString, QVariant> femurImplantData,
                 QMap<QString, QVariant> implantMatchingData);

    void bonesizeFind(double w1Tibia, double l1Tibia,   double w2Femur,double l2Femur);
    void KneeSelect(const QString qstrselKnee);
    void slotFemTibPol(QString femurSize,QString tibiaSize,QString polySize);
    void slotTibPol(QString tibiaSize,QString polySize);

private :
    QSqlDatabase m_qsqlPatientDb;
signals:
    //void defaultLabel();
    void defaultLabel(double ap, double ml, QString fsize,double ap2, double ml2, QString tsize );
    void implantName(const QString qstrFem,const QString qstrTib,const QString FemurStringFolder,const QString TibiaStringPoly);

    void implantstlchanged(QString m_femoralimplant, QString m_tibialimplant); //signal for emitting the path of tibia and femoral implant when the implant is changed
};

#endif // PLANNINGDATABASE_H
