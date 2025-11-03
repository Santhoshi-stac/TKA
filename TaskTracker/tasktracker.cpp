/*
    File Name       : tasktracker.cpp
    Project Name    : RTKA
    Created         : 31-01-2025
    Description     : Source file for tracking the flow of the application
                      for the functionality of back next buttons
    Author(s)       : Parvathy R
    Version Number  : v0.1
*/


#include "tasktracker.h"

TaskTracker::TaskTracker(QWidget *parent) : QWidget(parent)
{
    qDebug()<<"Task Tracker";
    SPDLOG_INFO("Inside Task tracker");
    file.setFileName(filepath);

    //read the config file
    configfile.setFileName(configfilepath);

    // Open the XML file
    if (!configfile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Failed to open the file!";
    }
    // Load the XML content into the document
    if (!doc.setContent(&configfile)) {
        qWarning() << "Failed to parse the XML file!";
    }

    configfile.close(); // Close the config file after parsing
}

void TaskTracker::slotnextevent()
{
    checkForNewLines();
    qDebug()<<"slotnextevent";
    // Traverse the XML document and search for the result string
    QDomNodeList nodeList = doc.elementsByTagName("name");  // Get all elements in the XML

    // Iterate through the nodes
    for (int i = 0; i < nodeList.size(); ++i) {
        QDomNode node = nodeList.at(i);

        // If the node is an element and contains text
        if (node.isElement()) {
            QString nodeText = node.toElement().text().trimmed();  // Get the text content
            // Check if the node text matches the search string
            if (nodeText == lastlogstring) {
                qDebug()<<"found the last log string"<<lastlogstring<<nodeText;

                // Traverse the parent <config> element and find <rowid>
                QDomElement configElement = node.parentNode().toElement();  // The parent is <config>
                QDomElement rowidElement = configElement.firstChildElement("rowid");
                QDomElement moduleNameELement = rowidElement.nextSiblingElement("module");
                QDomElement tabNameElement = moduleNameELement.nextSiblingElement("tab");

                QString rowidText = rowidElement.text().trimmed();
                QString moduleNameText = moduleNameELement.text().trimmed();
                QString tabNameText = tabNameElement.text().trimmed();

                if(moduleNameText == "Annotation"){
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int rowid = rowidText.toInt();
                        rowid=rowid+2;
                        if(tabNameText == "Femur"){
                            qDebug()<<"inside Femur";

                            emit(signalNextAnnotationFemurEvent(rowid));
                            return;
                        }
                        else {
                            emit(signalNextAnnotationTibiaEvent(rowid));
                            return;

                        }
                    }
                }
                else if(moduleNameText == "Registration"){
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int thumbnailid = 0;
                        int pageid = 0;
                        int rowid = rowidText.toInt();
                        if(rowid ==0) { rowid+=2;}

                        if(tabNameText == "Femur"){
                            if(rowid == 2) {
                                QRegularExpression regexF("F(\\d+)");
                                QRegularExpressionMatch matchF = regexF.match(nodeText);
                                if(matchF.hasMatch()) {pageid = matchF.captured(1).toInt();}
                                QRegularExpression regexR("R(\\d+)");
                                QRegularExpressionMatch matchR = regexR.match(nodeText);
                                if(matchR.hasMatch()) {thumbnailid = matchR.captured(1).toInt(); thumbnailid++;}
                                if(thumbnailid>14){
                                    rowid+=2;
                                    pageid = 0;
                                    thumbnailid=0;
                                }
                            }

                            if(rowid == 4){
                                QRegularExpression regexF("F(\\d+)");
                                QRegularExpressionMatch matchF = regexF.match(nodeText);
                                if(matchF.hasMatch()) {pageid = matchF.captured(1).toInt();}
                                QRegularExpression regex("V(\\d+)");
                                QRegularExpressionMatch match = regex.match(nodeText);
                                if(match.hasMatch()) {thumbnailid = match.captured(1).toInt(); thumbnailid++;}
                            }
                            emit(signalNextRegistrationFemurEvent(rowid, pageid, thumbnailid));
                            return;
                        } else{
                            if(rowid == 2){
                                QRegularExpression regexT("T(\\d+)");
                                QRegularExpressionMatch matchT = regexT.match(nodeText);
                                if(matchT.hasMatch()) {pageid = matchT.captured(1).toInt();}
                                QRegularExpression regexR("R(\\d+)");
                                QRegularExpressionMatch matchR = regexR.match(nodeText);
                                if(matchR.hasMatch()) {thumbnailid = matchR.captured(1).toInt(); thumbnailid++;}
                                if(thumbnailid>10){
                                    rowid+=2;
                                    pageid = 0;
                                    thumbnailid=0;
                                }
                            }
                            if(rowid == 4){
                                QRegularExpression regexF("T(\\d+)");
                                QRegularExpressionMatch matchF = regexF.match(nodeText);
                                if(matchF.hasMatch()) {pageid = matchF.captured(1).toInt();}
                                QRegularExpression regex("V(\\d+)");
                                QRegularExpressionMatch match = regex.match(nodeText);
                                if(match.hasMatch()) {thumbnailid = match.captured(1).toInt(); thumbnailid++;}
                            }
                            emit(signalNextRegistrationTibiaEvent(rowid, pageid, thumbnailid));
                        }
                    }
                }
				else if(moduleNameText == "InitialGapAssessment") {
                    qDebug() <<"Entered initialGapassement in slotnextevent in tasktracker";
                    int i;
                    QModelIndex nextIndex;
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int rowid = rowidText.toInt();
                        rowid=rowid+2;
                        emit signalNextInitialGapEvent(rowid);
                    }
                }
                else if(moduleNameText == "GapBalancing") {
                    qDebug() <<"Entered GapBalancing in slotnextevent in tasktracker";
                    int i;
                    QModelIndex nextIndex;
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int rowid = rowidText.toInt();
                        rowid=rowid+2;
                        emit signalNextGapBalEvent(rowid);
                    }
                }
                else if(moduleNameText == "Resection") {
                    qDebug() <<"Entered Resection in slotnextevent in tasktracker";
                    int i;
                    QModelIndex nextIndex;
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int rowid = rowidText.toInt();
                        rowid=rowid+2;
                        emit signalNextResectionEvent(rowid);
                    }
                }
            }
        }
    }
}

void TaskTracker::slotpreviousevent()
{
    checkForNewLines();
    qDebug()<<"slotpreviousevent";

    QDomNodeList nodeList = doc.elementsByTagName("name");  // Get all elements in the XML

    // Iterate through the nodes
    for (int i = 0; i < nodeList.size(); ++i) {
        QDomNode node = nodeList.at(i);

        // If the node is an element and contains text
        if (node.isElement()) {
            QString nodeText = node.toElement().text().trimmed();  // Get the text content
            // Check if the node text matches the search string
            if (nodeText == lastlogstring) {
                qDebug()<<"found the last log string"<<lastlogstring<<nodeText;

                // Traverse the parent <config> element and find <rowid>
                QDomElement configElement = node.parentNode().toElement();  // The parent is <config>
                QDomElement rowidElement = configElement.firstChildElement("rowid");
                QDomElement moduleNameELement = rowidElement.nextSiblingElement("module");
                QDomElement tabNameElement = moduleNameELement.nextSiblingElement("tab");

                QString rowidText = rowidElement.text().trimmed();
                QString moduleNameText = moduleNameELement.text().trimmed();
                QString tabNameText = tabNameElement.text().trimmed();

                if(moduleNameText == "Annotation"){
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int rowid = rowidText.toInt();
                        rowid=rowid-2;
                        if(tabNameText == "Femur"){
                            emit(signalPreviousAnnotationFemurEvent(rowid));
                            return;
                        }
                        else {
                            emit(signalPreviousAnnotationTibiaEvent(rowid));
                            return;

                        }
                    }
                } else  if(moduleNameText == "Registration"){
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int rowid = rowidText.toInt();
                        int pageid = 0;
                        int thumbnailid = 3;
                        if(tabNameText == "Femur"){
                            if(rowid == 4){
                                QRegularExpression regexF("F(\\d+)");
                                QRegularExpressionMatch matchF = regexF.match(nodeText);
                                if(matchF.hasMatch()) {pageid = matchF.captured(1).toInt();}
                                QRegularExpression regexR("V(\\d+)");
                                QRegularExpressionMatch matchR = regexR.match(nodeText);
                                if(matchR.hasMatch()) {thumbnailid = matchR.captured(1).toInt(); thumbnailid--;}
                                if (pageid == 0 && thumbnailid == -1) {
                                    rowid-=2;
                                    pageid = 0;
                                    thumbnailid = 14;
                                    emit(signalPreviousRegistrationFemurEvent(rowid, pageid, thumbnailid));
                                    return;
                                }
                            }
                            if(rowid == 2){
                                QRegularExpression regexF("F(\\d+)");
                                QRegularExpressionMatch matchF = regexF.match(nodeText);
                                if(matchF.hasMatch()) {pageid = matchF.captured(1).toInt();}
                                QRegularExpression regexR("R(\\d+)");
                                QRegularExpressionMatch matchR = regexR.match(nodeText);
                                if(matchR.hasMatch()) {thumbnailid = matchR.captured(1).toInt(); thumbnailid--;}
                                if(pageid == 0 && thumbnailid == -1){
                                    rowid-=2;
                                }
                            }
                            emit(signalPreviousRegistrationFemurEvent(rowid, pageid, thumbnailid));
                        } else {
                            if(rowid == 4){
                                QRegularExpression regexT("T(\\d+)");
                                QRegularExpressionMatch matchT = regexT.match(nodeText);
                                if(matchT.hasMatch()) {pageid = matchT.captured(1).toInt();}
                                QRegularExpression regexR("V(\\d+)");
                                QRegularExpressionMatch matchR = regexR.match(nodeText);
                                if(matchR.hasMatch()) {thumbnailid = matchR.captured(1).toInt(); thumbnailid--;}
                                if(thumbnailid ==-1) {
                                    rowid-=2;
                                    pageid = 0;
                                    thumbnailid = 10;
                                }
                            } else  if(rowid == 2) {
                                QRegularExpression regexT("T(\\d+)");
                                QRegularExpressionMatch matchT = regexT.match(nodeText);
                                if(matchT.hasMatch()) {pageid = matchT.captured(1).toInt();}
                                QRegularExpression regexR("R(\\d+)");
                                QRegularExpressionMatch matchR = regexR.match(nodeText);
                                if(matchR.hasMatch()) {thumbnailid = matchR.captured(1).toInt(); thumbnailid--;}
                            }
                            emit(signalPreviousRegistrationTibiaEvent(rowid, pageid, thumbnailid));
                        }
                    }
                }
				else if(moduleNameText == "InitialGapAssessment") {
                    qDebug() <<"Entered initialGapassement in slotpreviousevent in tasktracker";
                    int i;
                    QModelIndex nextIndex;
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int rowid = rowidText.toInt();
                        rowid=rowid-2;
                        emit signalPreviousInitialGapEvent(rowid);
                    }
                }
                else if(moduleNameText == "GapBalancing") {
                    qDebug() <<"Entered GapBalancing in slotpreviousevent in tasktracker";
                    int i;
                    QModelIndex nextIndex;
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int rowid = rowidText.toInt();
                        rowid=rowid-2;
                        emit signalPreviousGapBalEvent(rowid);
                    }
                }
                else if(moduleNameText == "Resection") {
                    qDebug() <<"Entered Resection in slotpreviousevent in tasktracker";
                    int i;
                    QModelIndex nextIndex;
                    if (!rowidElement.isNull()) {
                        // Extract rowid value
                        int rowid = rowidText.toInt();
                        rowid=rowid-2;
                        emit signalPreviousResectionEvent(rowid);
                    }
                }
            }
        }
    }
}

void TaskTracker::checkForNewLines() {

    if (!file.exists()) {
        qWarning() << "File does not exist!";

    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Unable to open file!";

    }

    QTextStream in(&file);
    QString lastLine;

    // Read through all lines, updating lastLine with the current line
    while (!in.atEnd()) {
        lastLine = in.readLine();
    }

    file.close();

    // Now, use QRegularExpression to extract the part after [info]
    QRegularExpression regex(R"(\[info\](.*))");  // Regex to match the part after [info]
    QRegularExpressionMatch match = regex.match(lastLine);

    if (match.hasMatch()) {
        // Return the part after [info] (the matched group 1)
        lastlogstring = match.captured(1).trimmed();
        qDebug()<<"lastline"<< lastlogstring;
    } else {
        qWarning() << "No [info] found in the last line!";
        // return QString();
    }
}

void TaskTracker::onNewLogLine(const QString& line) {

}
