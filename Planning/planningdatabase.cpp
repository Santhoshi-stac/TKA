#include "planningdatabase.h"

planningDatabase::planningDatabase(QWidget* parent) : QWidget(parent) {
    qDebug()<<"planningdatabase initialized";
}

void planningDatabase::dbAcess(QMap<QString, QVariant> tibiaImplantData,
                               QMap<QString, QVariant> femurImplantData,
                               QMap<QString, QVariant> implantMatchingData)
{



    qDebug()<<"data base ..................";
    tibiaImplantData1 = tibiaImplantData;
    femurImplantData1 = femurImplantData;
    implantMatchingData1 = implantMatchingData;

    for (auto it = femurImplantData1.begin(); it != femurImplantData1.end(); ++it) {
        qDebug() << "Key:" << it.key() << "Data:" << it.value();


        // qDebug() <<"@@@@@@@@@@@@@@";
    }


    //    QString defaultFemurSize = "B"; // Target size
    //        double femurAP = 0.0;
    //        double femurML = 0.0;


    //        for (const auto& key : femurImplantData1.keys()) {
    //            QVariantList rowData = femurImplantData1.value(key).toList();
    //            qDebug() << "Key:" << key << ", Row Data:" << rowData;

    //            if (rowData.size() >= 4 && rowData[1].toString() == defaultFemurSize) {
    //                femurAP = rowData[2].toDouble();
    //                femurML = rowData[3].toDouble();
    //                qDebug() << "Match Found: Femur_AP =" << femurAP << ", Femur_ML =" << femurML;
    //                break;
    //            }
    //        }
    //emit defaultLabel();
}

void planningDatabase::bonesizeFind(double w1Tibia, double l1Tibia, double w2Femur, double l2Femur)
{
    qDebug()<<"l2Femur"<<l2Femur;
    qDebug()<<"W2Femur"<<w2Femur;

    qDebug()<<"bonesizeFind"<<w1Tibia<<l1Tibia;

    QString size ;
    double wid,len;
    for (auto it = femurImplantData1.begin(); it != femurImplantData1.end(); ++it)
    {
        qDebug()<<"bonesizeFind 0";
        QVariant value = it.value();

        if (value.canConvert<QVariantList>())
        {
            QVariantList rowData = value.toList();

            if (rowData.size() >= 4)
            {
                qDebug()<<"bonesizeFind 1";

                double width = rowData[2].toDouble();
                double length = rowData[3].toDouble();

                qDebug()<<"bonesizeFind 2"<<width<<length;

                qDebug() << "Checking row: Length =" << length << ", Width =" << width;
                if (w2Femur <= 51.50 && l2Femur <= 59)
                {
                    qDebug()<<"1";
                    double w1=49.5; double l1 = 58;
                    if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1))
                    {

                        size = rowData[1].toString();
                        wid =w1;
                        len =l1;

                        qDebug() << "Matching Femur Size Found:" << size;
                        //return;
                    }
                }
                if (w2Femur > 51.50 && w2Femur <= 55.50 &&  l2Femur> 59 && l2Femur ==60)
                {
                    qDebug()<<"2";
                    double w1=53.5; double l1 = 60;
                    if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1))
                    {

                        size = rowData[1].toString();
                        wid =w1;
                        len =l1;
                        qDebug() << "Matching Femur Size Found:" << size;
                        // return;
                    }
                }
                if (w2Femur > 55.50 && w2Femur <= 59.50 && l2Femur > 60 && l2Femur <= 64 )
                {
                    qDebug()<<"3";
                    double w1=57.5; double l1 = 60;
                    if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1))
                    {

                        size = rowData[1].toString();
                        wid =w1;
                        len =l1;
                        qDebug() << "Matching Femur Size Found:" << size;
                        //  return;
                    }
                }
                if (w2Femur > 59.50 && w2Femur <= 63.50 && l2Femur > 64.00 && l2Femur <=70 )
                {
                    qDebug()<<"4";
                    double w1=61.5; double l1 = 68;
                    if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1))
                    {

                        size = rowData[1].toString();
                        wid =w1;
                        len =l1;
                        qDebug() << "Matching Femur Size Found:" << size;
                        //  return;
                    }
                }
                if (w2Femur > 63.50  && l2Femur > 70  )
                {
                    qDebug()<<"5";
                    double w1=65.5; double l1 = 72;
                    if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1))
                    {

                        size = rowData[1].toString();
                        wid =w1;
                        len =l1;
                        //qDebug() << "Matching Femur Size Found:" << size;
                        // return;

                    }
                }


            }

        }
    }
    qDebug() << "Matching Femur Size Found:" << size;
    qDebug() << "AP:" << wid<<" ML:"<<len;






    if (qstrKnee =="L")
    {
        FemurStringFolder = QString("Femur implants_left");
    }
    else if (qstrKnee =="R")
    {
        FemurStringFolder = QString("Femur implants_right");
    }



    FemurString = QString("Femur_%1_%2.stl").arg(size, qstrKnee);
    qDebug() << "FemurString"<<FemurString;

    QList<QString> matchingTibiaSizes;
    for (const auto& key :implantMatchingData1.keys()) {
        QVariantList rowData = implantMatchingData1.value(key).toList();
        if (rowData.size() >= 2 && rowData[1].toString() == size) {
            matchingTibiaSizes.append(rowData[2].toString());
        }
    }
    for (int i = 0; i < matchingTibiaSizes.size(); ++i) {
        qDebug() << "Index" << i << ":" << matchingTibiaSizes.at(i);
    }


    if (!matchSizeMap.isEmpty()) {
        matchSizeMap.clear();
    } else {
        qDebug() << "Map empty.";
    }
    QList<int> requiredRows = {1, 5 ,9, 13, 17, 21};

    int index = 1;
    for (int i : requiredRows) {
        QString key = QString::number(i);
        if (tibiaImplantData1.contains(key)) {
            QVariantList valueList;
            QList<QVariant> value = tibiaImplantData1.value(key).toList();
            for (const QVariant &v : value) {
                valueList.append(v);
            }
            uniqueTibiaData.insert(QString::number(index), valueList);
            index++;
        }
    }
    for (const QString& key : matchingTibiaSizes) {
        if (uniqueTibiaData.contains(key)) {
            matchSizeMap.insert(key, uniqueTibiaData.value(key));
        } else {
            qDebug() << "Key not found in matchSizeMap:" << key;
        }
    }
    for (auto it =matchSizeMap.begin(); it != matchSizeMap.end(); ++it) {
        qDebug() << "keymatch:" << it.key() << "Data:" << it.value();

    }

    QString tibiaSize;
    double wid2,len2;
    for (auto it = matchSizeMap.begin(); it != matchSizeMap.end(); ++it) {
        QVariantList rowData = it.value();

        if (rowData.size() >= 4) {  // Ensure rowData has enough elements
            double width = rowData[2].toDouble();
            double length = rowData[3].toDouble();

            qDebug() << "Checking Tibia row: Length =" << length << ", Width =" << width;

            // Matching conditions for Tibia (adjust values accordingly)
            if (w1Tibia <= 42.27 && l1Tibia <= 60.40) {
                double w1 = 42.04, l1 = 58.4;
                if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1)) {
                    tibiaSize = rowData[1].toString();
                    wid2 =w1;
                    len2 =l1;
                    qDebug() << "Matching Tibia Size Found:" << tibiaSize;
                }
            }
            if (w1Tibia > 42.27 && w1Tibia <= 43.25 && l1Tibia > 60.40 && l1Tibia <= 64.0) {
                double w1 = 42.5, l1 = 62.1;
                if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1)) {
                    tibiaSize = rowData[1].toString();
                    wid2 =w1;
                    len2 =l1;
                    qDebug() << "Matching Tibia Size Found:" << tibiaSize;
                }
            }
            if (w1Tibia > 43.25 && w1Tibia <= 45.8 && l1Tibia > 64.0 && l1Tibia <= 66.39) {
                double w1 = 44, l1 = 66.38;
                if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1)) {
                    tibiaSize = rowData[1].toString();
                    wid2 =w1;
                    len2 =l1;
                    qDebug() << "Matching Tibia Size Found:" << tibiaSize;
                }
            }
            if (w1Tibia > 45.8 && w1Tibia <= 48.4 && l1Tibia > 66.39 && l1Tibia <= 70.40) {
                double w1 = 47.6, l1 = 66.4;
                if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1)) {
                    tibiaSize = rowData[1].toString();
                    wid2 =w1;
                    len2 =l1;
                    qDebug() << "Matching Tibia Size Found:" << tibiaSize;
                }
            }
            if (w1Tibia > 48.4 && w1Tibia <= 49.75 && l1Tibia > 70.40 && l1Tibia <= 74.42) {
                double w1 = 48, l1 = 74.4;
                if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1)) {
                    tibiaSize = rowData[1].toString();
                    wid2 =w1;
                    len2 =l1;
                    qDebug() << "Matching Tibia Size Found:" << tibiaSize;
                }
            }
            if (w1Tibia > 49.75 && l1Tibia > 74.42) {
                double w1 = 51.5, l1 = 74.44;
                if (qFuzzyCompare(length, l1) && qFuzzyCompare(width, w1)) {
                    tibiaSize = rowData[1].toString();
                    wid2 =w1;
                    len2 =l1;
                    qDebug() << "Matching Tibia Size Found:" << tibiaSize;
                }
            }
        }
    }

    // Final check for found Tibia size
    if (!tibiaSize.isEmpty()) {
        qDebug() << "Final Tibia Size Matched from matchSizeMap:" << tibiaSize;
    } else {
        qDebug() << "No matching Tibia size found in matchSizeMap.";
    }
    TibiaString = QString("Tibia_%1").arg(tibiaSize);
    qDebug() << "TibiaString"<<TibiaString;
    TibiaStringPoly =QString("Tibia_%1_17mm Poly.stl").arg(tibiaSize);

    emit defaultLabel(wid,len,size,wid2,len2,tibiaSize);
    emit implantName(FemurString,TibiaString,FemurStringFolder,TibiaStringPoly);
}

void planningDatabase::KneeSelect(const QString qstrselKnee)
{


    qstrKnee=qstrselKnee;
    qDebug()<<"Knee string planning"<<qstrKnee;

}

void planningDatabase::slotFemTibPol(QString femurSize, QString tibiaSize, QString polySize)
{
    qDebug()<<"1.fem"<<femurSize;
    qDebug()<<"2.tib"<<tibiaSize;
    qDebug()<<"3.pol"<<polySize;
    QString FemurStringPassed = QString("Femur_%1_%2.stl").arg(femurSize, qstrKnee);
    qDebug() << "FemurString"<<FemurStringPassed;
    QString TibiaStringPassed = QString("Tibia_%1_%2mm Poly.stl").arg(tibiaSize, polySize);
    qDebug() << "TibiaString"<<TibiaStringPassed;


    QString TibiaStringnew = QString("Tibia_%1").arg(tibiaSize);
    /*QString*/ m_femoralimplant =QDir::currentPath()+"/Implants/"+FemurStringFolder+"/" +FemurStringPassed;  // "C:/Users/cdac/Desktop/DHANYA/Dataset/Implant files_CDAC_28_11_24/"+FemurStringFolder+"/" +qstrFem;
    qDebug()<<"Femoral implant path!!!!"<<m_femoralimplant;
    QString m_tibialimplant=QDir::currentPath()+"/Implants/Tibia with Poly/"+TibiaStringnew+"/"+TibiaStringPassed;
    qDebug()<<"Tibial Implant path!!!"<<m_tibialimplant;


    for (const auto& key :femurImplantData1.keys()) {
        QVariantList rowData = femurImplantData1.value(key).toList();
        if (rowData.size() >= 9 && rowData[1].toString() == femurSize) {

            Anterior_condyle = rowData[4].toDouble();
            Anterior_chamfer = rowData[5].toDouble();
            Distal_condyle   = rowData[6].toDouble();
            Posterior_chamfer = rowData[7].toDouble();
            Posterior_condyle = rowData[8].toDouble();
            break;

        }
    }

    emit implantstlchanged(m_femoralimplant,m_tibialimplant ); //emit signal with implant path
    qDebug()<<"Anterior_condyle"<<Anterior_condyle<<"    Anterior_chamfer"<<Anterior_chamfer<<"     Distal_condyle"<<Distal_condyle<<"      Posterior_chamfer"<<Posterior_chamfer<<"    Posterior_condyle"<<Posterior_condyle;
}
void planningDatabase::slotTibPol(QString tibiaSize, QString polySize)
{
    qDebug()<<"4.tib"<<tibiaSize;
    qDebug()<<"5.pol"<<polySize;
    QString TibiaStringPassed2 = QString("Tibia_%1_%2mm Poly.stl").arg(tibiaSize, polySize);
    qDebug() << "TibiaString"<<TibiaStringPassed2;


    QString TibiaStringnew = QString("Tibia_%1").arg(tibiaSize);
    QString m_tibialimplant=QDir::currentPath()+"/Implants/Tibia with Poly/"+TibiaStringnew+"/"+TibiaStringPassed2;
    qDebug()<<"Tibial Implant path!!!"<<m_tibialimplant;
    emit implantstlchanged(m_femoralimplant,m_tibialimplant ); //emit signal with implant path

}



