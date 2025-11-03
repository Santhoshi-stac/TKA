#ifndef CONFIGDIALOG_H
#define CONFIGDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QVBoxLayout>
#include <QNetworkAccessManager>
#include "toastmessage.h"
#include "configmanager.h"

class ConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ConfigDialog(QWidget *parent = nullptr);
    ~ConfigDialog();

public slots:
    void showGeneralFields();
    void showMarkerFields();
    void showUserFields();
    void saveConfig();
    void fetchMarkerNames();

private:
    QLabel *ipLabel;
    QLineEdit *ipLineEdit;
    QLabel *portLabel;
    QLineEdit *portLineEdit;
    QLabel *markerLabel;
    QComboBox *markerDropdown;
    QLabel *femurLabel;
    QComboBox *femurDropdown;
    QLabel *tibiaLabel;
    QComboBox *tibiaDropdown;
    QLabel *probeLabel;
    QComboBox *probeDropdown;
    QLabel *userLabel;
    QLineEdit *userLineEdit;

    QPushButton *generalButton;
    QPushButton *markerButton;
    QPushButton *userButton;
    QPushButton *saveButton;

    QVBoxLayout *mainLayout;

    ToastMessage *toast;
    ConfigManager &config;
};

#endif // CONFIGDIALOG_H
