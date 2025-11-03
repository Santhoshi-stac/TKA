#ifndef DATABASECLASS_H
#define DATABASECLASS_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QMap>
#include <QDir>
#include <QSettings>
#include <QApplication>
#include <QAbstractButton>
#include <QGuiApplication>
#include <QRect>
#include <QScreen>
#include "spdlog.h"

class DatabaseClass : public QObject
{
    Q_OBJECT

public:
    static DatabaseClass* getInstance();  // Singleton access method
    ~DatabaseClass(); // Destructor

    int m_lastPatID;

    QSqlDatabase getDatabase(); // Method to access the database connection
    QSqlDatabase m_qsqlPatientDb;
    QStringList  m_qpstrLstPatientDetails;
    QString m_selectedPatientId;
    QStringList  m_qpstrgeneralSettings;
    QStringList  m_qpstrtoolSettings;
    QStringList  m_qpstrcameraSettings;
    QStringList  m_qpstruserSettings;
    QStringList m_qpstrSelectedPatDetails;
    //    bool insertPatient(const QString& name, const QString& gender, int age,
    //                           const QString& dob, const QString& address,
    //                           const QString& refPhysician, const QString& aadhar);

    QMap<QString, QVariant> fetchTableData(const QString& tableName);
    QMap<QString, QVariant> tibiaImplantData ;
    QMap<QString, QVariant> femurImplantData;
    QMap<QString, QVariant> implantMatchingData;
    QMap<QString, QVariant> configData;
    QMap<QString, QVariant> toolData;
    QMap<QString, QVariant> cameraData;
    QMap<QString, QVariant> userData;
    QMap<QString, QVariant> femurPlaneDetails ;
    void saveGeneralSettings(const QStringList &settingsData);
    void saveToolSettings(const QStringList &settingsData);
    void saveCameraSettings(const QStringList &settingsData);
    void saveUserSettings(const QStringList &settingsData);
    void getGeneralSettings();

    QString m_qstrUserID;
    QString m_qstrUsername;

public slots:
    int slotgetLastPatId();
    void SetDBTableModel( QStringList strdbList);
    void updatePatientDetails(const QStringList &updatedDetails, QString patientId);
    void slotGeneralSettingsSave(QStringList generalSettings);
    void slotToolSettingsSave(QStringList toolSettings);
    void slotUserSettingsSave(QStringList userSettings);
    void slotCameraSettingsSave(QStringList cameraSettings);
    void slotSurgeryDetailsSave(QStringList selectedPatientDetails);
    void onPatientSelected(const QString& patientId);
    void slotSaveFinalSurgeryDetails(QStringList qstrlistFinal);
    void slotLoginRequested(QString user, QString pw);

signals:
    void signalOnInsertPatient();
    void signalConfigData(QMap<QString, QVariant> configData);
    void signalCameraData(QMap<QString, QVariant> cameraData);
    void signalToolData(QMap<QString, QVariant> toolData);
    void signalUserData(QMap<QString, QVariant> userData);
    void signalOnPatientUpdated();  // Signal to notify update completion
    void implantDatabase(QMap<QString, QVariant> tibiaImplantData,
                         QMap<QString, QVariant> femurImplantData,
                         QMap<QString, QVariant> implantMatchingData);
    void implantPlaneDatabase(QMap<QString, QVariant> femurPlaneData);//Parvathy
    void signalToolDatafromDB(QMap<QString, QVariant> toolData);     //bhavya
    void signalCameraDatafromDB(QMap<QString, QVariant> cameraData);     //bhavya
    void signalToResetGapbalancing();
    void signalPID(QString m_selectedPatientId);  //added by athiyaman - 18/07/25
    void signalSignedIn();
    void exitRequested();   // if db not open, send signal to close the application //anagha

private:
    explicit DatabaseClass(QObject *parent = nullptr);  // Private Constructor
    DatabaseClass(const DatabaseClass&) = delete;       // Delete copy constructor
    DatabaseClass& operator=(const DatabaseClass&) = delete; // Delete assignment operator

    static DatabaseClass* m_instance;  // Static instance pointer

    void getDatabaseIP(); //anagha; get server ip from config file
    QString m_qstrSqlIP;
    void initializeDatabase();   // Private method to initialize the connection
    QStringList m_qstrlistFinalDetails;
};

#endif // DATABASECLASS_H
