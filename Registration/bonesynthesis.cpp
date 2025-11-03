#include "bonesynthesis.h"

BoneSynthesis::BoneSynthesis(QObject *parent) : QObject(parent)
{
    qDebug()<<" bone syn class ";
    SPDLOG_INFO(" bone syn class ");
}



void BoneSynthesis::runMatlabEXE( QString m_anatomy)
{
      SPDLOG_INFO("runMatlabEXE , {} ", m_anatomy.toUtf8().constData());

    qDebug() << "runMatlabEXE*** Main thread ID:" << QThread::currentThreadId();

    if(m_anatomy== "Femur"){
        SPDLOG_INFO("executing femur exe , {} ", m_anatomy.toUtf8().constData());
        qDebug()<<" executing femur exe ..";

        QProcess process;

        // Path to your MATLAB compiled EXE
        QString program = QDir::currentPath() + "/BoneGenExe/dir/Femur/femur.exe";

        QElapsedTimer timer;
        timer.start();

        // Start and wait for it to finish
        process.start(program);

        if (!process.waitForStarted()) {
            qDebug() << "Start failed:" << process.errorString();
              SPDLOG_ERROR("executing femur exe ::Start failed ");
        }

        // Send the directory path automatically (simulate user typing)
        QString dirPath = QDir::currentPath() + "/BoneGenExe/dir\n";   // <-- path you want to give
        process.write(dirPath.toUtf8());
        process.waitForBytesWritten();

        process.waitForFinished(-1); // -1 means wait indefinitely

        qint64 elapsedMs = timer.elapsed();
        // Get standard output and error
        QString output = process.readAllStandardOutput();
        QString error = process.readAllStandardError();

        qDebug() << "Output:" << output;
        qDebug() << "Error:" << error;

        SPDLOG_INFO("executing femur exe: Output: , {} ", output.toUtf8().constData());
        SPDLOG_ERROR("executing femur exe: Error: , {} ", error.toUtf8().constData());

        qDebug() << "Execution time (ms):" << elapsedMs;
        SPDLOG_INFO("executing femur exe: Execution time (ms):: , {} ", elapsedMs);
        qDebug() << "Execution time (s):" << (elapsedMs / 1000.0);

        emit finishedFem();
    }
    else {
         SPDLOG_INFO("executing Tibia exe , {} ", m_anatomy.toUtf8().constData());
        qDebug()<<" executing tibia exe ..";

        QProcess process;

        // Path to your MATLAB compiled EXE
        QString program = QDir::currentPath() + "/BoneGenExe/dir/Tibia/tibia.exe";

        QElapsedTimer timer;
        timer.start();

        // Start and wait for it to finish
        process.start(program);

        if (!process.waitForStarted()) {
            qDebug() << "Start failed:" << process.errorString();
               SPDLOG_ERROR("executing tibia exe ::Start failed ");
        }

        // Send the directory path automatically (simulate user typing)
        QString dirPath = QDir::currentPath() + "/BoneGenExe/dir\n";   // <-- path you want to give
        process.write(dirPath.toUtf8());
        process.waitForBytesWritten();

        process.waitForFinished(-1); // -1 means wait indefinitely

        qint64 elapsedMs = timer.elapsed();
        // Get standard output and error
        QString output = process.readAllStandardOutput();
        QString error = process.readAllStandardError();

        qDebug() << "Output:" << output;
        qDebug() << "Error:" << error;
        SPDLOG_INFO("executing tibia exe: Output: , {} ", output.toUtf8().constData());
        SPDLOG_ERROR("executing tibia exe: Error: , {} ", error.toUtf8().constData());

        qDebug() << "Execution time (ms):" << elapsedMs;
        SPDLOG_INFO("executing tibi exe: Execution time (ms):: , {} ", elapsedMs);
        qDebug() << "Execution time (s):" << (elapsedMs / 1000.0);
        emit finishedTib();
    }

}
