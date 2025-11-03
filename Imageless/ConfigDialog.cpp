#include "configdialog.h"
#include <QHBoxLayout>
#include <QSettings>
#include <QRegularExpression>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>

ConfigDialog::ConfigDialog(QWidget *parent) : QDialog(parent), toast(new ToastMessage(this)), config(ConfigManager::instance())
{
    setWindowTitle("Configuration");

    resize(600, 500);
    setMinimumSize(500, 400);

    // Style for push buttons
    QString buttonStyle = "QPushButton {"
                          "background-color: gray;"
                          "border-radius: 10px;"
                          "padding: 10px 20px;"
                          "font-weight: bold;"
                          "font-size: 12px;"
                          "color: white;"
                          "}"
                          "QPushButton:hover {"
                          "background-color: cyan;"
                          "color : black;"
                          "}";


    // Top buttons
    generalButton = new QPushButton("General");
    markerButton = new QPushButton("Marker");
    userButton = new QPushButton("User");

    generalButton->setStyleSheet(buttonStyle);
    markerButton->setStyleSheet(buttonStyle);
    userButton->setStyleSheet(buttonStyle);
    // femurDropdown->setStyleSheet(buttonStyle);
    // tibiaDropdown->setStyleSheet(buttonStyle);
    // markerDropdown->setStyleSheet(buttonStyle);
    // probeDropdown->setStyleSheet(buttonStyle);

    connect(generalButton, &QPushButton::clicked, this, &ConfigDialog::showGeneralFields);
    connect(markerButton, &QPushButton::clicked, this, &ConfigDialog::showMarkerFields);
    connect(userButton, &QPushButton::clicked, this, &ConfigDialog::showUserFields);

    QHBoxLayout *topButtonLayout = new QHBoxLayout;
    topButtonLayout->addWidget(generalButton);
    topButtonLayout->addWidget(markerButton);
    topButtonLayout->addWidget(userButton);

    // General Fields
    ipLabel = new QLabel("IP Address:");
    ipLineEdit = new QLineEdit;
    ipLineEdit->setPlaceholderText("Enter IP Address");

    portLabel = new QLabel("Port:");
    portLineEdit = new QLineEdit;
    portLineEdit->setPlaceholderText("Enter Port");

    // Marker Fields
    markerLabel = new QLabel("Guard Marker:");
    markerDropdown = new QComboBox;
    femurLabel = new QLabel("Femur:");
    femurDropdown = new QComboBox;
    tibiaLabel = new QLabel("Tibia:");
    tibiaDropdown = new QComboBox;
    probeLabel = new QLabel("Probe:");
    probeDropdown = new QComboBox;

    // Initially hidden marker fields
    markerLabel->setVisible(false);
    markerDropdown->setVisible(false);
    femurLabel->setVisible(false);
    femurDropdown->setVisible(false);
    tibiaLabel->setVisible(false);
    tibiaDropdown->setVisible(false);
    probeLabel->setVisible(false);
    probeDropdown->setVisible(false);

    // User Fields
    userLabel = new QLabel("Username:");
    userLineEdit = new QLineEdit;
    userLineEdit->setPlaceholderText("Enter Username");
    userLabel->setVisible(false);
    userLineEdit->setVisible(false);

    // Save Button
    saveButton = new QPushButton("Save");
    saveButton->setFixedWidth(100);
    saveButton->setStyleSheet(buttonStyle);
    connect(saveButton, &QPushButton::clicked, this, &ConfigDialog::saveConfig);


    saveButton->setStyleSheet("QPushButton {"
                              "    background-color: #00FF00;"  // Bright Green
                              "    border-radius: 10px;"
                              "    padding: 10px 20px;"
                              "    font-weight: bold;"
                              "    font-size: 12px;"
                              "    color: black;"
                              "}"
                              "QPushButton:hover {"
                              "    background-color: #008000;"  // Dark Green on Hover
                              "    color: white;"
                              "}"
);
    // Main Layout
    mainLayout = new QVBoxLayout;
    mainLayout->addLayout(topButtonLayout);
    mainLayout->addWidget(ipLabel);
    mainLayout->addWidget(ipLineEdit);
    mainLayout->addWidget(portLabel);
    mainLayout->addWidget(portLineEdit);
    mainLayout->addWidget(markerLabel);
    mainLayout->addWidget(markerDropdown);
    mainLayout->addWidget(femurLabel);
    mainLayout->addWidget(femurDropdown);
    mainLayout->addWidget(tibiaLabel);
    mainLayout->addWidget(tibiaDropdown);
    mainLayout->addWidget(probeLabel);
    mainLayout->addWidget(probeDropdown);
    mainLayout->addWidget(userLabel);
    mainLayout->addWidget(userLineEdit);
    mainLayout->addStretch();
    mainLayout->addWidget(saveButton, 0, Qt::AlignCenter);

    setLayout(mainLayout);
    showGeneralFields();
}

void ConfigDialog::showMarkerFields()
{



    generalButton->setStyleSheet( "QPushButton {"
                                 "background-color: grey;"
                                 "border-radius: 10px;"
                                 "padding: 10px 20px;"
                                 "font-weight: bold;"
                                 "font-size: 12px;"
                                 "color: white;"
                                 "}"
                                 "QPushButton:hover {"
                                 "background-color: cyan;"
                                  "color : black;"
                                 "}"
                                 );


    markerButton->setStyleSheet( "QPushButton {"
                                "background-color: cyan;"
                                "border-radius: 10px;"
                                "padding: 10px 20px;"
                                "font-weight: bold;"
                                "font-size: 12px;"
                                "color: black;"
                                "}"
                                "QPushButton:hover {"
                                "background-color: cyan;"
                                 "color : black;"
                                "}"
                                );

    userButton->setStyleSheet( "QPushButton {"
                              "background-color: grey;"
                              "border-radius: 10px;"
                              "padding: 10px 20px;"
                              "font-weight: bold;"
                              "font-size: 12px;"
                              "color: white;"
                              "}"
                              "QPushButton:hover {"
                              "background-color: cyan;"
                              "color : black;"
                              "}"
                              );

    ipLabel->setVisible(false);
    ipLineEdit->setVisible(false);
    portLabel->setVisible(false);
    portLineEdit->setVisible(false);
    saveButton->setVisible(true);
    userLabel->setVisible(false);
    userLineEdit->setVisible(false);

    markerLabel->setVisible(true);
    markerDropdown->setVisible(true);
    femurLabel->setVisible(true);
    femurDropdown->setVisible(true);
    tibiaLabel->setVisible(true);
    tibiaDropdown->setVisible(true);
    probeLabel->setVisible(true);
    probeDropdown->setVisible(true);

    fetchMarkerNames();
}

void ConfigDialog::saveConfig()
{
    //    QSettings settings("C:/Users/athiy/OneDrive/Desktop/config.ini", QSettings::IniFormat);
    QSettings settings(QDir(QDir::currentPath()).filePath("Paths/config.ini"), QSettings::IniFormat);

    if (ipLabel->isVisible()) {
        QString ip = ipLineEdit->text().trimmed();
        QString port = portLineEdit->text().trimmed();

        QRegularExpression ipRegex("^([0-9]{1,3}\\.){3}[0-9]{1,3}$");
        QRegularExpressionMatch match = ipRegex.match(ip);
        if (!match.hasMatch()) {
            toast->showToast("Invalid IP Address format.", 2000);
            return;
        }

        settings.setValue("Camera/Ip", ip);
        settings.setValue("Camera/Port", port);
    }
    else if (femurLabel->isVisible()) {
        QString femurMarker = femurDropdown->currentText().trimmed();
        QString tibiaMarker = tibiaDropdown->currentText().trimmed();
        QString probeMarker = probeDropdown->currentText().trimmed();

        if (femurMarker.isEmpty() || tibiaMarker.isEmpty() || probeMarker.isEmpty()) {
            toast->showToast("Please select all marker values.", 2000);
            return;
        }

        settings.setValue("Marker/FemurMarkerName", femurMarker);
        settings.setValue("Marker/TibiaMarkerName", tibiaMarker);
        settings.setValue("Probe/ProbeName", probeMarker);
    }
    else if (userLabel->isVisible()) {
        QString username = userLineEdit->text().trimmed();
        if (username.isEmpty()) {
            toast->showToast("Username cannot be empty.", 2000);
            return;
        }
        //settings.setValue("User/Username", username);
    }

    settings.remove("Camera/Marker");
    settings.remove("Camera/FemurMarker");
    settings.remove("Camera/TibiaMarker");
    settings.remove("Camera/ProbeMarker");

    toast->showToast("Configuration Saved!", 2000);

    config.reloadSettings();
}


void ConfigDialog::fetchMarkerNames()
{
    QNetworkAccessManager manager;
    QNetworkRequest request(QUrl(config.getCameraDataURL()));
    QNetworkReply *reply = manager.get(request);
    QEventLoop loop;
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError) return;
    QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
    reply->deleteLater();
    if (!doc.isObject()) return;

    QJsonArray markers = doc.object().value("RegisteredMarkersList").toArray();
    QStringList markerNames;
    for (const QJsonValue &marker : markers) {
        QString markerName = marker.toObject().value("MarkerName").toString();
        if (markerName == "FiducialGoodness" || markerName == "GuardMarker" ||
            markerName == "FemurCheckPoint" || markerName == "TibiaCheckPoint") {
            continue;
        } else {
            markerNames.append(markerName);
        }

    }

    markerDropdown->clear();
    femurDropdown->clear();
    tibiaDropdown->clear();
    probeDropdown->clear();
    markerDropdown->addItems(markerNames);
    femurDropdown->addItems(markerNames);
    tibiaDropdown->addItems(markerNames);
    probeDropdown->addItems(markerNames);


}

ConfigDialog::~ConfigDialog() {}

void ConfigDialog::showGeneralFields()
{

    generalButton->setStyleSheet( "QPushButton {"
                                 "background-color: cyan;"
                                 "border-radius: 10px;"
                                 "padding: 10px 20px;"
                                 "font-weight: bold;"
                                 "font-size: 12px;"
                                 "color: black;"
                                 "}"
                                 "QPushButton:hover {"
                                 "background-color: cyan;"
                                  "color: black;"
                                 "}"
                                 );


    markerButton->setStyleSheet( "QPushButton {"
                                 "background-color: grey;"
                                 "border-radius: 10px;"
                                 "padding: 10px 20px;"
                                 "font-weight: bold;"
                                 "font-size: 12px;"
                                 "color: white;"
                                 "}"
                                 "QPushButton:hover {"
                                 "background-color: cyan;"
                                 "color: black;"
                                 "}"
                                 );

    userButton->setStyleSheet( "QPushButton {"
                                "background-color: grey;"
                                "border-radius: 10px;"
                                "padding: 10px 20px;"
                                "font-weight: bold;"
                                "font-size: 12px;"
                                "color: white;"
                                "}"
                                "QPushButton:hover {"
                                "background-color: cyan;"
                               "color: black;"
                                "}"
                                );


    saveButton->setVisible(true);
    femurLabel->setVisible(false);
    femurDropdown->setVisible(false);
    tibiaLabel->setVisible(false);
    tibiaDropdown->setVisible(false);
    probeLabel->setVisible(false);
    probeDropdown->setVisible(false);
    markerLabel->setVisible(false);
    markerDropdown->setVisible(false);
    userLabel->setVisible(false);
    userLineEdit->setVisible(false);


    ipLabel->setVisible(true);
    ipLineEdit->setVisible(true);
    portLabel->setVisible(true);
    portLineEdit->setVisible(true);
}

void ConfigDialog::showUserFields()
{


    generalButton->setStyleSheet( "QPushButton {"
                                 "background-color: grey;"
                                 "border-radius: 10px;"
                                 "padding: 10px 20px;"
                                 "font-weight: bold;"
                                 "font-size: 12px;"
                                 "color: white;"
                                 "}"
                                 "QPushButton:hover {"
                                 "background-color: cyan;"
                                 "color : black;"
                                 "}"
                                 );


    markerButton->setStyleSheet( "QPushButton {"
                                "background-color: grey;"
                                "border-radius: 10px;"
                                "padding: 10px 20px;"
                                "font-weight: bold;"
                                "font-size: 12px;"
                                "color: white;"
                                "}"
                                "QPushButton:hover {"
                                "background-color: cyan;"
                                "color : black;"
                                "}"
                                );

    userButton->setStyleSheet( "QPushButton {"
                              "background-color: cyan;"
                              "border-radius: 10px;"
                              "padding: 10px 20px;"
                              "font-weight: bold;"
                              "font-size: 12px;"
                              "color: white;"
                              "}"
                              "QPushButton:hover {"
                              "background-color: cyan;"
                              "color : black;"
                              "}"
                              );


    ipLabel->setVisible(false);
    ipLineEdit->setVisible(false);
    portLabel->setVisible(false);
    portLineEdit->setVisible(false);
    markerLabel->setVisible(false);
    markerDropdown->setVisible(false);
    femurLabel->setVisible(false);
    femurDropdown->setVisible(false);
    tibiaLabel->setVisible(false);
    tibiaDropdown->setVisible(false);
    probeLabel->setVisible(false);
    probeDropdown->setVisible(false);

    userLabel->setVisible(true);
    userLineEdit->setVisible(true);
    saveButton->setVisible(true);
}

