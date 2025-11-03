/*
    File Name       : tasktracker.h
    Project Name    : RTKA
    Created         : 31-01-2025
    Description     : Header file for tracking the flow of the application
                      for the functionality of back next buttons
    Author(s)       : Parvathy R
    Version Number  : v0.1
*/



#ifndef TASKTRACKER_H
#define TASKTRACKER_H

#include <QWidget>
#include <QDebug>
#include "spdlog.h"
#include <QFile>
#include <QDir>
#include <QFileSystemWatcher>
#include <QTimer>
#include <QXmlStreamReader>
#include <QDomDocument>
#include <QRegularExpression>
#include <QStandardItemModel>

class TaskTracker : public QWidget
{
    Q_OBJECT
public:
    explicit TaskTracker(QWidget *parent = nullptr);


    QMap<int, int> *userstate;
   // void startReading();
   void searchConfig(const QString &searchString);


signals:
     void newLogLine(const QString& line);
     void signalNextAnnotationFemurEvent(int indexRow);
     void signalNextAnnotationTibiaEvent(int indexRow);
     void signalPreviousAnnotationFemurEvent(int indexRow);
     void signalPreviousAnnotationTibiaEvent(int indexRow);
     void signalNextRegistrationFemurEvent(int indexRow, int page, int thumbail);
     void signalNextRegistrationTibiaEvent(int indexRow, int pae, int thumbnail);
     void signalPreviousRegistrationFemurEvent(int indexRow, int page, int thumbail);
     void signalPreviousRegistrationTibiaEvent(int indexRow, int page, int thumbail);
	 void signalNextInitialGapEvent(int indexRow);
     void signalPreviousInitialGapEvent(int indexRow);
     void signalNextGapBalEvent(int indexRow);
     void signalPreviousGapBalEvent(int indexRow);
     void signalNextResectionEvent(int indexRow);
     void signalPreviousResectionEvent(int indexRow);

public slots:
     void slotnextevent();
     void slotpreviousevent();

private slots:
   // void onFileChanged(const QString& path);
    void onNewLogLine(const QString& line);  //parvathy
    void checkForNewLines();



 private:
      QString filepath = QDir::currentPath() + "/Event_log/eventlog.txt";
      QString configfilepath = QDir::currentPath() + "/Config_TKA/config_applicationevents.xml";
      QFile file;
      QFile configfile;
      qint64 m_lastReadPos;   // Keep track of the last read position in the file
      QTimer *m_timer;
      QFileSystemWatcher m_watcher;
      QDomDocument doc;
      QString searchlogstring;
      QString lastlogstring;


};

#endif // TASKTRACKER_H
