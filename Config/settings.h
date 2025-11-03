#ifndef SETTINGS_H
#define SETTINGS_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QTabBar>
#include <QFormLayout>
#include <QFileDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScreen>
#include <QGuiApplication>
#include <QComboBox>
#include <QAbstractItemView>
#include <QListView>
#include <QDebug>
#include <QRadioButton>
#include <QButtonGroup>
#include <QMessageBox>
#include <QAction>
#include <QToolButton>
#include <QTimer>

class settings : public QDialog
{
    Q_OBJECT

public:
    explicit settings(QWidget *parent = nullptr);

protected:
    void showEvent(QShowEvent *event) override;


private slots:
    void browseDicom();
    void browseSegmentation();
    void browseStlImplant();


private:
    QTabWidget *tabWidget;
    QRect screenGeometry;

    // General tab elements
    QLineEdit *lineEditDicom;
    QLineEdit *lineEditSegmentation;
    QLineEdit *lineEditStlImplant;
    QPushButton *m_btnGeneralSave;

    // Tool tab elements
    QLineEdit *lineEditToolId;
    QLineEdit *lineEditToolName;
    QComboBox *cboxTools;
    QComboBox *cboxUser;
    QPushButton *m_btnToolSave;
    //QPushButton *m_btnToolEdit;


    // Camera tab elements
    QLineEdit *lineEditIP;
    QLineEdit *lineEditPort;
    QPushButton *m_btnCameraSave;

    // User tab elements
    QLineEdit *lineEditUsername;
    QLineEdit *lineEditUserRole;
    QLineEdit *lineEditPassword;
    QLineEdit *lineEditConfirmPassword;
    QPushButton *m_btnUserSave;
    QRadioButton *m_qrbtnProbe;
    QButtonGroup *toolGroup;
    QButtonGroup *userGroup;
    QRadioButton *m_qrbtnFemur;
    QRadioButton *m_qrbtnTibia;
    QRadioButton *m_qrbtnAdmin;
    QRadioButton *m_qrbtnTech;
    QRadioButton *m_qrbtnServiceEng;
    QString m_strToolType;
    QString  m_strUser;

    QWidget* createGeneralTab();
    QWidget* createToolTab();
    QWidget* createCameraTab();
    QWidget* createUserTab();
    QLineEdit* createLineEdit(const QString &placeholder, bool isPassword);
    QLayout* centerFormWithButton(QFormLayout *formLayout, QPushButton *&button);
    void saveGeneralSettings();
    void saveToolSettings();
    void saveCameraSettings();
    void saveUserSettings();
    void updateToolComboBox(int toolTypeFilter = -1);
    void updateUserComboBox(int userFilter= -1);

    void onToolSelectionChanged(int index);
    void onUserSelectionChanged(int index);

    QMap<QString, QVariant> configData;
    QMap<QString, QVariant> cameraData;
    QMap<QString, QVariant> toolData;
    QMap<QString, QVariant> userData;

signals:
    void signalGeneralSettingsSave(QStringList &settingsList);
    void signalToolSettingsSave(QStringList &settingsList);
    void signalCameraSettingsSave(QStringList &settingsList);
    void signalUserSettingsSave(QStringList &settingsList);

public slots:
    void slotGetConfigData(QMap<QString, QVariant> configurationData);
    void slotGetCameraData(QMap<QString, QVariant> camData);
    void slotGetToolData(QMap<QString, QVariant> toolsData);
    void slotGetUserData(QMap<QString, QVariant> usersData);
};

#endif // SETTINGS_H
