#include "aisegment.h"

aiSegment::aiSegment(QObject *parent) : QObject(parent)
{

}

void aiSegment::doSAKS()
{
    qDebug()<<" SAKS WORKER THREAD :: STARTED ";

    /// using qprocess approach to run asynchronously
    // QProcess process;

    process = new QProcess;

    //ML
    QString batFilePath = QDir::currentPath() + "/MLSegmentation_v4/MLBatFile.bat"; //
    qDebug()<<" Testing ML Segmentation 0 ..";
    QString workingDirectory = QDir::currentPath() + "/MLSegmentation_v4";
    qDebug()<<" Testing ML Segmentation 1 ..";


    process->setWorkingDirectory(workingDirectory);


    outputPath = QDir::currentPath() + "/MLSegmentation_v4/output"; //replace the v2 folder
    qDebug() << "Batch File Path: " << batFilePath;
    qDebug() << "Working Directory: " << workingDirectory;
    qDebug() << "Input Path (dcmPath): " << dcmPath;
    qDebug() << "Output Path: " << outputPath;



    //arguments
    // input folder
    //   out folder
    //-800 phntm -200 patient
    //  0 (no cropping for phnatm) 1 (cropping for patient)

    // Start the batch file asynchronously

    process->start(batFilePath, QStringList() << dcmPath <<outputPath<<"1"<<m_qstrVal); //ML
    qDebug()<<" Testing ML Segmentation 2 .."<<dcmPath<<outputPath<<m_qstrVal;

    if (!process->waitForStarted()) {
        qDebug() << "Error: Failed to start batch file.";
        return;
    }

    // Wait for the process to finish
    process->waitForFinished(-1); //use for deployment


    qDebug()<<" Testing ML Segmentation 3 ..";

    //    if (process->exitStatus() == QProcess::NormalExit) {
    //        qDebug() << "Batch file executed successfully.";
    //    } else {
    //        qDebug() << "Error: Batch file execution failed.";
    //    }

    qDebug()<<" Testing ML Segmentation 4 ..";


    //    // Create a QDir object for the given directory path
    //    QDir dir(outputPath);

    //    // Check if the directory exists
    //    if (!dir.exists()) {
    //        qDebug() << "Directory does not exist:" << outputPath;
    //        return;
    //    }

    //    // Set the filter to list directories only (excluding "." and "..")
    //    dir.setFilter(QDir::Dirs | QDir::NoDotAndDotDot);

    //    // Get the list of directories
    //    QStringList folders = dir.entryList();

    //    // Output the list of folders
    //    qDebug() << "Folders inside" << outputPath << ":";
    //    for (const QString& folder : folders) {
    //        qDebug() << folder;
    //    }

    emit signalSaksDone();

    qDebug()<<" SAKS WORKER THREAD :: ENDED ";
}


void aiSegment::slotdcmDir(QString st){

    qDebug()<<" SIGNAL RECIEVED :: Dicom path"<<st;

    dcmPath = st;
}

void aiSegment::slotPhantomPat(int value)
{
    m_qstrVal = QString::number(value);
    qDebug()<<" slotPhantomPat"<<m_qstrVal;

}
