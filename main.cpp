#include "Main/mainwindow.h"

#include <QApplication>
#include <QSurfaceFormat>
#include <QFont>
#include <QFile>
#include <QDir>
#include <QSplashScreen>
#include <QPixmap>
#include <QTimer>
#include <QDebug>
#include <QMetaType>
#include <QWindow>
#include <Eigen/Dense>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //    a.setAttribute(Qt::WA_NativeWindow, true);
    //    a.setAttribute(Qt::AA_DontCreateNativeWidgetSiblings);
    QApplication::setOrganizationName("CDAC");
    QApplication::setOrganizationDomain("cdac.in");
    QApplication::setApplicationName(/*"TKA"*/ "Total Knee Arthroplasty Software");
    QApplication::setApplicationVersion("v1.0");
    QApplication::setWindowIcon(QIcon(":/icons/applogo.png"));
    //QApplication::beep();

    qRegisterMetaType<QList<QVariantMap>>("QList<QVariantMap>");
    qRegisterMetaType<Eigen::Vector4d>("Eigen::Vector4d");
    qRegisterMetaType<vtkSmartPointer<vtkTransform>>("vtkSmartPointer<vtkTransform>");
    qRegisterMetaType<Eigen::Matrix4d>("Eigen::Matrix4d");
    qRegisterMetaType<Eigen::MatrixXd>("Eigen::MatrixXd");
    qRegisterMetaType<Eigen::Quaterniond>("Eigen::Quaterniond");

    //siva
    qRegisterMetaType<Eigen::Matrix3d>("Eigen::Matrix3d");
    qRegisterMetaType<Eigen::Vector3d>("Eigen::Vector3d");
    qRegisterMetaType<QList<double>>("QList<double>");
    //siva

    QFile styleFile(QDir::currentPath()+"/Theme/OldDark.qss");
    styleFile.open( QFile::ReadWrite );
    QString style(styleFile.readAll());
    a.setStyleSheet(style);
    QFont newFont("Arial", 8, QFont::Bold, false);
    a.setFont(newFont);

    //image as splashscreen
//            QPixmap splashPixmap(":/icons/loadingSplash.png");
//            QSplashScreen splash(splashPixmap);
//            splash.show();
//            MainWindow w;
//            w.show();
//            //w.showFullScreen();
//            splash.finish(&w);



    //video/gif/imageframe as splashscreen
    QString splashFolder = QDir::currentPath() + "/Images/SplashScreen_000";
    QDir dir(splashFolder);

    QStringList filters;
    filters << "*.png" << "*.jpg" << "*.jpeg";
    QStringList frameList = dir.entryList(filters, QDir::Files, QDir::Name);

    for (int i = 0; i < frameList.size(); i++) {
        frameList[i] = splashFolder + "/" + frameList[i];
    }

    if (frameList.isEmpty()) {
        qWarning() << "No images found in" << splashFolder;
        return -1;
    }

    //skip the first 2 (black) frames
    if (frameList.size() > 2) {
        frameList = frameList.mid(2);
    }

    //  Create splash screen
    QSplashScreen *splash = new QSplashScreen(QPixmap(frameList.first()), Qt::WindowStaysOnTopHint);
    //QSplashScreen *splash = new QSplashScreen(QPixmap(frameList.first()));//, Qt::WindowStaysOnTopHint);
    splash->show();
    // QApplication::processEvents();  // forces the GUI to update immediately

    MainWindow* w = new MainWindow;
    //[first show,hide mw and then once the splash is done, unhide it, otherwise flickering occurs]
    w->showFullScreen();
    w->hide();

    //sethasborderinfullscreen  //thsi corrects glitching apparently

    // first find total initialisation time of mainwndw and set frame duration accordingly
    // Determine the total initialization time
    int totalInitTimeMs = 3000;
    int numFrames = frameList.size();
    int frameDuration = totalInitTimeMs / numFrames;  // each frame duration
    qDebug()<<"frameduration"<<frameDuration<<numFrames;

    // Animate splash in sync with MainWindow loading
    int currentFrame = 0;
    QTimer *frameTimer = new QTimer(splash);

    //works but flickering after last frame
    //        QObject::connect(frameTimer, &QTimer::timeout, [&]() {
    //            splash->setPixmap(QPixmap(frameList[currentFrame]));
    //            splash->repaint();
    //            currentFrame++;
    //            if (currentFrame >= numFrames) {
    //                frameTimer->stop();      // stop timer
    //                splash->finish(w);       // close splash, raise main window
    //                delete splash;
    //                w->show();               // show main window
    //                w->showFullScreen();
    //            }
    //        });

    //        frameTimer->start(frameDuration);

    //used version
    QObject::connect(frameTimer, &QTimer::timeout, [&]()
    {
        splash->setPixmap(QPixmap(frameList[currentFrame]));
        splash->repaint();  // force redraw
        currentFrame++;
        if (currentFrame >= numFrames)
        {
            frameTimer->stop();

            // Delay finishing splash slightly to allow last frame to render
            QTimer::singleShot(50, [=]()
            {
                //splash->finish(w);
                //delete splash;
                //splash->deleteLater();
                w->show();
                w->showFullScreen();
                splash->finish(w);
                splash->deleteLater();
            });
        }
    });

    frameTimer->start(frameDuration);

    //    QString qstrSplashGif = QDir::currentPath() + "/Images/SplashGif" + ".gif";
    //    qDebug()<<"Splash gif path"<<qstrSplashGif;
    // QMovie*   gifMovie = new QMovie(qstrSplashGif);
    // QLabel* qlblSplashGif = new QLabel;//(this);
    // qlblSplashGif->setMovie(gifMovie);
    // qlblSplashGif->setAlignment(Qt::AlignCenter);
    // gifMovie->start();
    // qlblSplashGif->show();

    // QString qstrSplashGif = QDir::currentPath() + "/Images/SplashGif.gif";
    //   QLabel splash;
    //   QMovie *gifMovie = new QMovie(qstrSplashGif, QByteArray(), &splash);
    //   splash.setMovie(gifMovie);
    //   splash.setAlignment(Qt::AlignCenter);
    //   splash.show();
    //   gifMovie->start();

    //QApplication::processEvents();

    // QTimer::singleShot(0, [&]() {
    //         MainWindow w;
    //         w.show();
    //         //gifMovie->stop();
    //        // .splash.close();
    //         spl.close();
    //     });

    return a.exec();
}
