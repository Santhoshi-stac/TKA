#include "databaseclass.h"

DatabaseClass* DatabaseClass::m_instance = nullptr; // Initialize static instance

DatabaseClass* DatabaseClass::getInstance()
{
    if (m_instance == nullptr) {
        m_instance = new DatabaseClass();
    }
    return m_instance;
}

DatabaseClass::DatabaseClass(QObject *parent) : QObject(parent) {
    SPDLOG_INFO("DatabaseClass");
    getDatabaseIP();

    initializeDatabase();
}

void DatabaseClass::getDatabaseIP()
{
    qDebug() << "getDatabaseIP"; SPDLOG_INFO("getDatabaseIP from /Config_TKA/config_SQLServer.ini , {}", m_qstrSqlIP.toUtf8().constData());
    QSettings settings(QDir::currentPath() +"/Config_TKA/config_SQLServer.ini", QSettings::IniFormat);
    m_qstrSqlIP = settings.value("Network/IP").toString();
    //qDebug()<<"SQL server ip"<<m_qstrSqlIP;
}

DatabaseClass::~DatabaseClass()
{
    if (m_qsqlPatientDb.isOpen()) {
        m_qsqlPatientDb.close();
        qDebug() << "Database connection closed.";
        SPDLOG_INFO("Database connection closed.");
    }
}

void DatabaseClass::initializeDatabase() {
    qDebug() << "*********Initializing Database Connection";
    SPDLOG_INFO("Initializing Database Connection");
    //QString serverName = "10.176.15.182,1433"; //cdac ip
    //QString serverName = "10.21.3.189,1433"; //htic ip

    QString serverName = m_qstrSqlIP;
    qDebug()<<"SQL server IP "<<serverName;

    QString dbName = "RTKA_DB";

    m_qsqlPatientDb = QSqlDatabase::addDatabase("QODBC"); // Use ODBC driver
    QString dsn = QString("Driver={SQL Server};Server=%1;Database=%2;UID=RTKA;PWD=Rtka@123;")
            .arg(serverName)
            .arg(dbName);
    //m_qsqlPatientDb.setConnectOptions("SQL_ATTR_CONNECTION_TIMEOUT=10");

    m_qsqlPatientDb.setDatabaseName(dsn);

    SPDLOG_INFO("Attempting to open database...");
    qDebug() << "Attempting to open database...";
    if (!m_qsqlPatientDb.open())
    {
        qDebug() << "Connection to SQL Server database failed: " << m_qsqlPatientDb.lastError().text();
        SPDLOG_INFO("Connection to SQL Server database failed: {}" , m_qsqlPatientDb.lastError().text().toUtf8().constData());

        //        QMessageBox::critical(nullptr, "Cannot open database",
        //                              "Unable to establish a database connection. "
        //                              "Click Cancel to exit.", QMessageBox::Cancel);
        //this is not showing
        //        QMessageBox msgBox(QMessageBox::Critical,
        //                           "Cannot open database",
        //                           "Unable to establish a database connection. "
        //                           "Click Cancel to exit.",
        //                           QMessageBox::Cancel);

        //        msgBox.setWindowFlags(msgBox.windowFlags() | Qt::WindowStaysOnTopHint);
        //        msgBox.exec();

        //        int ret = QMessageBox::critical(QApplication::activeWindow(),
        //                                        tr("Cannot open database"),
        //                                        tr("Unable to establish a database connection.\n"
        //                                           "Click Cancel to exit."),
        //                                        QMessageBox::Cancel /*| QMessageBox::Retry*/);

        //        if (ret == QMessageBox::Cancel)
        //        {
        //            qDebug() << "CANCELED";

        //            emit exitRequested();   // send signal to close application
        //        }


        QString msg = "Unable to establish a database connection.\n Click Cancel to exit.";
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Critical, "Cannot open database", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();
        msgBox->setWindowFlags(Qt::WindowStaysOnTopHint);
        //msgBox->raise();
        //msgBox->activateWindow();
    }
    else
    {
        qDebug() << "Connected to SQL Server database:  " << m_qsqlPatientDb.databaseName();
        SPDLOG_INFO("Connected to SQL Server database: {}" , m_qsqlPatientDb.databaseName().toUtf8().constData());
    }

    tibiaImplantData = fetchTableData("tibia_implant");
    femurImplantData = fetchTableData("femur_implant");
    implantMatchingData = fetchTableData("implant_matching");
    configData = fetchTableData("config_details");
    toolData = fetchTableData("tool_details");
    cameraData = fetchTableData("camera_details");
    userData = fetchTableData("user_details");
    femurPlaneDetails = fetchTableData("femur_planes_details");
}

int DatabaseClass::slotgetLastPatId()
{
    int lastId = -1; // Default value if the table is empty
    QSqlQuery query(m_qsqlPatientDb);

    if (query.exec("SELECT TOP 1 Patient_id FROM patient ORDER BY Patient_id DESC"))
    {
        if (query.next())
        {
            lastId = query.value(0).toInt();

        }
    }
    else
    {  SPDLOG_INFO("Error executing query to get the last ID:" );
        qDebug() << "Error executing query to get the last ID:" << query.lastError().text();
    }
    qDebug() << "patID inside function:" <<lastId; SPDLOG_INFO("patID inside function: : {}" , lastId);
    m_lastPatID=lastId;
    return m_lastPatID;

    //  emit getLastId(m_lastPatID);
}

QSqlDatabase DatabaseClass::getDatabase()
{
    return m_qsqlPatientDb;
}

void DatabaseClass::SetDBTableModel(QStringList strLstPatientDetails)
{
    qDebug() << "setDBTableModel";
    m_qpstrLstPatientDetails = strLstPatientDetails;
    qDebug() << "str values in setDBTableModel : " << m_qpstrLstPatientDetails;

    QSqlQuery sqlqry(m_qsqlPatientDb);
    sqlqry.prepare("INSERT INTO Patient(NAME, GENDER, Age, DOB, ADDRESS, REFPHYSICIAN, Aadhaar) VALUES(?,?,?,?,?,?,?);");

    sqlqry.addBindValue(m_qpstrLstPatientDetails.at(1));
    sqlqry.addBindValue(m_qpstrLstPatientDetails.at(2));
    sqlqry.addBindValue(m_qpstrLstPatientDetails.at(3));
    sqlqry.addBindValue(m_qpstrLstPatientDetails.at(4));
    sqlqry.addBindValue(m_qpstrLstPatientDetails.at(5));
    sqlqry.addBindValue(m_qpstrLstPatientDetails.at(6));
    sqlqry.addBindValue(m_qpstrLstPatientDetails.at(7));

    if (sqlqry.exec()) {
        SPDLOG_INFO("Patient details inserted successfully");
        qDebug() << "Patient details inserted successfully.";
        emit signalOnInsertPatient();  // Emit the signal after successful insertion
    } else {
        SPDLOG_INFO("Failed to insert patient details:");
        qDebug() << "Failed to insert patient details: " << sqlqry.lastError().text();

        //QMessageBox::warning(nullptr, "Patient data","Failed to insert patient details. Please try again");
        QString msg = "Failed to insert patient details. Please try again." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Patient Data", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();
    }
}

void DatabaseClass::updatePatientDetails(const QStringList &updatedDetails, QString patientId)
{
    qDebug() << "Updating patient details in database class for ID: " << patientId;
    SPDLOG_INFO("Updating patient details for ID: {} ", patientId.toUtf8().constData());
    qDebug() << "Updated patient details: " << updatedDetails;

    QSqlQuery sqlqry(m_qsqlPatientDb);
    sqlqry.prepare("UPDATE Patient SET NAME = ?, GENDER = ?, Age = ?, DOB = ?, ADDRESS = ?, REFPHYSICIAN = ?, Aadhaar = ? WHERE Patient_id = ?;");

    sqlqry.addBindValue(updatedDetails.at(1)); // NAME
    sqlqry.addBindValue(updatedDetails.at(2)); // GENDER
    sqlqry.addBindValue(updatedDetails.at(3)); // Age
    sqlqry.addBindValue(updatedDetails.at(4)); // DOB
    sqlqry.addBindValue(updatedDetails.at(5)); // ADDRESS
    sqlqry.addBindValue(updatedDetails.at(6)); // REFPHYSICIAN
    sqlqry.addBindValue(updatedDetails.at(7)); // Aadhar
    sqlqry.addBindValue(updatedDetails.at(0));            // ID

    if (sqlqry.exec()) {
        qDebug() << "qry to update Patient details execuetd successfully.";
        SPDLOG_INFO("Patient details updated successfully");
        emit signalOnPatientUpdated();  // Notify other components that update is done
    } else {
        SPDLOG_INFO("Error updating patient details");
        qDebug() << "Error updating patient details: " << sqlqry.lastError().text();
        //QMessageBox::warning(nullptr, "Patient Details","Error updating patient details");

        QString msg = "Error updating patient details." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Patient Details", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();
    }
}

QMap<QString, QVariant> DatabaseClass::fetchTableData(const QString& tableName)
{
    QMap<QString, QVariant> dataMap;

    if (!m_qsqlPatientDb.isOpen()) {
        qDebug() << "Database is not open!";
        SPDLOG_INFO("Database is not open");
        // QMessageBox::warning(nullptr, "Patient Details","Database is not open");
        //        QMessageBox msgBox(QMessageBox::Critical,
        //                           "Accessing database..",
        //                           "Database is not open!. ",
        //                           //                           "Click OK to",
        //                           QMessageBox::Ok);

//        QString msg = "Cannot fetch patient details!" ;
//        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Database is not open", msg);
//        msgBox->setStandardButtons(QMessageBox::Ok);
//        msgBox->setAttribute(Qt::WA_DeleteOnClose);
//        msgBox->show();

        return dataMap;
    }

    QString queryStr = QString("SELECT * FROM %1").arg(tableName);
    QSqlQuery query(m_qsqlPatientDb);

    if (!query.exec(queryStr)) {
        qDebug() << "Failed to execute query on table:" << tableName;
        qDebug() << "Error:" << query.lastError().text();
        SPDLOG_INFO("Failed to execute query on table");
        return dataMap;
    }

    while (query.next()) {
        QString key = query.value(0).toString();
        QVariantList rowData;
        for (int i = 0; i < query.record().count(); ++i) {
            rowData.append(query.value(i));
        }
        dataMap[key] = rowData;
    }

    // qDebug() << "Data from table" << tableName << ":" << dataMap;
    return dataMap;
}

void DatabaseClass::slotGeneralSettingsSave(QStringList generalSettings)
{
    SPDLOG_INFO("slotGeneralSettingsSave");
    m_qpstrgeneralSettings = generalSettings;

    QSqlQuery sqlqry(m_qsqlPatientDb);
    sqlqry.prepare("SELECT COUNT(*) FROM config_details;");

    if (sqlqry.exec() && sqlqry.next()) {
        int rowCount = sqlqry.value(0).toInt();  // Get the count of rows

        if (rowCount > 0) {
            // Row exists, perform an UPDATE
            sqlqry.prepare("UPDATE config_details SET Dicom_path = ?, Seg_path = ?, Stl_implant_path = ?;");
            sqlqry.addBindValue(m_qpstrgeneralSettings.at(0));
            sqlqry.addBindValue(m_qpstrgeneralSettings.at(1));
            sqlqry.addBindValue(m_qpstrgeneralSettings.at(2));

            if (sqlqry.exec()) {
                qDebug() << "Configuration details Updated successfully.";
                SPDLOG_INFO("Configuration details Updated successfully");
                //QMessageBox::information(nullptr, "Success", "Details updated successfully.");
                QString msg = "Details updated successfully.";
                QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "Success", msg);
                msgBox->setStandardButtons(QMessageBox::Ok);
                msgBox->setAttribute(Qt::WA_DeleteOnClose);
                msgBox->show();
            } else {
                SPDLOG_INFO("Failed to update Configuration details");
                qDebug() << "Failed to update Configuration details: " << sqlqry.lastError().text();
                //QMessageBox::warning(nullptr, "Failed","Failed to update Configuration details:");
                QString msg = "Failed to update configuration details.";
                QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Failed", msg);
                msgBox->setStandardButtons(QMessageBox::Ok);
                msgBox->setAttribute(Qt::WA_DeleteOnClose);
                msgBox->show();
            }
            configData = fetchTableData("config_details");
            qDebug()<<"configData inside database"<<configData;
            emit signalConfigData(configData);

        }else{
            sqlqry.prepare("INSERT INTO config_details(Dicom_path, Seg_path, Stl_implant_path) VALUES(?,?,?);");

            sqlqry.addBindValue(m_qpstrgeneralSettings.at(0));
            sqlqry.addBindValue(m_qpstrgeneralSettings.at(1));
            sqlqry.addBindValue(m_qpstrgeneralSettings.at(2));
            if (sqlqry.exec()) {
                qDebug() << "Configuration details saved successfully.";
                SPDLOG_INFO("Configuration details saved successfully");
                //QMessageBox::information(nullptr, "Success", "Details saved successfully.");
                QString msg = "Details saved successfully.";
                QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "Success", msg);
                msgBox->setStandardButtons(QMessageBox::Ok);
                msgBox->setAttribute(Qt::WA_DeleteOnClose);
                msgBox->show();
            } else {
                qDebug() << "Failed to save Configuration details: " << sqlqry.lastError().text();
                SPDLOG_INFO("Failed to save Configuration details");
                //QMessageBox::warning(nullptr, "Failed","Failed to save Configuration details");
                QString msg = "Failed to save Configuration details.";
                QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Failed", msg);
                msgBox->setStandardButtons(QMessageBox::Ok);
                msgBox->setAttribute(Qt::WA_DeleteOnClose);
                msgBox->show();
            }
            configData = fetchTableData("config_details");
            emit signalConfigData(configData);
        }
    }
}

void DatabaseClass::slotToolSettingsSave(QStringList toolSettings)
{
    SPDLOG_INFO("slotToolSettingsSave");
    m_qpstrtoolSettings = toolSettings;
    QSqlQuery sqlqry(m_qsqlPatientDb);

    sqlqry.prepare("SELECT Tool_id FROM tool_details WHERE Tool_name = ?;");
    sqlqry.addBindValue(m_qpstrtoolSettings.at(1));

    if (sqlqry.exec() && sqlqry.next()) {
        // If the tool exists, update it

        sqlqry.prepare("UPDATE tool_details SET Tool_id = ? WHERE Tool_name = ?;");
        sqlqry.addBindValue(m_qpstrtoolSettings.at(0));
        sqlqry.addBindValue(m_qpstrtoolSettings.at(1));

        if (sqlqry.exec()) {
            SPDLOG_INFO("Tool details updated successfully");
            qDebug() << "Tool details updated successfully.";
            //QMessageBox::information(nullptr, "Success", "Tool details updated successfully.");

            QString msg = "Tool details updated successfully." ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "Success", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        }
        else {
            SPDLOG_INFO("Failed to update tool details");
            qDebug() << "Failed to update tool details: " << sqlqry.lastError().text();
            //QMessageBox::warning(nullptr, "Failed","Failed to update tool details ");
            QString msg = "Failed to update tool details." ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Failed", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        }
        toolData = fetchTableData("tool_details");
        emit signalToolData(toolData);
    } else {
        // If the tool doesn't exist, insert it

        sqlqry.prepare("INSERT INTO tool_details (Tool_id, Tool_name, Tool_type) VALUES (?, ?, ?);");
        sqlqry.addBindValue(m_qpstrtoolSettings.at(0));
        sqlqry.addBindValue(m_qpstrtoolSettings.at(1));
        sqlqry.addBindValue(m_qpstrtoolSettings.at(2));

        if (sqlqry.exec()) {
            SPDLOG_INFO("Tool details saved successfully");
            qDebug() << "Tool details saved successfully.";
            //QMessageBox::information(nullptr, "Success", "Tool details saved successfully.");
            QString msg = "Tool details saved successfully." ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "Success", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        } else {
            SPDLOG_INFO("Failed to save tool details");
            qDebug() << "Failed to save tool details: " << sqlqry.lastError().text();
            //QMessageBox::warning(nullptr, "Failed","Failed to save tool details");
            QString msg = "Failed to save tool details." ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Failed", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        }
        toolData = fetchTableData("tool_details");
        emit signalToolData(toolData);
    }
}


void DatabaseClass::slotUserSettingsSave(QStringList userSettings)
{
    //commented 10-09-2025 //updation not working, new user created
    //    SPDLOG_INFO("slotUserSettingsSave");
    //    m_qpstruserSettings = userSettings;
    //    qDebug() << "inside slotUserSettingsSave"<<m_qpstruserSettings;
    //    QSqlQuery sqlqry(m_qsqlPatientDb);
    //    //    sqlqry.prepare("SELECT User_id FROM user_details WHERE User_name = ?;");
    //    sqlqry.prepare("SELECT User_id FROM user_details WHERE Username = ?;");
    //    sqlqry.addBindValue(m_qpstruserSettings.at(1));

    //    if (sqlqry.exec() && sqlqry.next()) {
    //        // If the user exists, update it

    //        sqlqry.prepare("UPDATE user_details SET Password = ? WHERE Username = ?;");
    //        sqlqry.addBindValue(m_qpstruserSettings.at(1));

    //        sqlqry.addBindValue(m_qpstruserSettings.at(0));

    //        if (sqlqry.exec()) {
    //            qDebug() << "User details updated successfully.";
    //            SPDLOG_INFO("User details updated successfully");
    //            QMessageBox::information(nullptr, "Success", "User details updated successfully.");
    //        } else {
    //            SPDLOG_INFO("Failed to update User details");
    //            qDebug() << "Failed to update User details: " << sqlqry.lastError().text();
    //            QMessageBox::warning(nullptr, "Failed","Failed to update User details");
    //        }
    //        userData = fetchTableData("user_details");
    //        emit signalUserData(userData);
    //    } else {
    //        // If the user doesn't exist, insert it
    //        sqlqry.prepare("INSERT INTO user_details(Username, Password, User_role) VALUES(?,?,?);");

    //        sqlqry.addBindValue(m_qpstruserSettings.at(0));
    //        sqlqry.addBindValue(m_qpstruserSettings.at(1));
    //        sqlqry.addBindValue(m_qpstruserSettings.at(2));

    //        if (sqlqry.exec()) {
    //            SPDLOG_INFO("User details saved successfully");
    //            qDebug() << "User details saved successfully.";
    //            QMessageBox::information(nullptr, "Success", "User details saved successfully.");
    //        } else {
    //            SPDLOG_INFO("Failed to save User details");
    //            qDebug() << "Failed to save User details: " << sqlqry.lastError().text();
    //            QMessageBox::warning(nullptr, "Failed","Failed to save User details");
    //        }
    //        userData = fetchTableData("user_details");
    //        emit signalUserData(userData);
    //    }

    //if username exist, then password can be updated
    m_qpstruserSettings = userSettings;
    qDebug() << "inside slotUserSettingsSave" << m_qpstruserSettings;

    QSqlQuery sqlqry(m_qsqlPatientDb);

    // First check if the user already exists
    sqlqry.prepare("SELECT User_id FROM user_details WHERE Username = ?;");
    sqlqry.addBindValue(m_qpstruserSettings.at(0)); // Username

    if (sqlqry.exec() && sqlqry.next()) {
        // ✅ User exists → update password
        sqlqry.prepare("UPDATE user_details SET Password = ? WHERE Username = ?;");
        sqlqry.addBindValue(m_qpstruserSettings.at(1)); // Password
        sqlqry.addBindValue(m_qpstruserSettings.at(0)); // Username

        if (sqlqry.exec()) {
            SPDLOG_INFO("User password updated successfully");
            qDebug() << "User password updated successfully.";
            //QMessageBox::information(nullptr, "Success", "Password updated successfully.");
            QString msg = "Password updated successfully." ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "Success", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();

        } else {
            SPDLOG_INFO("Failed to update password");
            qDebug() << "Failed to update password:" << sqlqry.lastError().text();
            //QMessageBox::warning(nullptr, "Failed","Failed to update password.");
            QString msg = "Failed to update password." ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Failed", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        }
    } else {
        sqlqry.prepare("INSERT INTO user_details(Username, Password, User_role) VALUES(?,?,?);");
        sqlqry.addBindValue(m_qpstruserSettings.at(0)); // Username
        sqlqry.addBindValue(m_qpstruserSettings.at(1)); // Password
        sqlqry.addBindValue(m_qpstruserSettings.at(2)); // Role

        if (sqlqry.exec()) {
            SPDLOG_INFO("User created successfully");
            qDebug() << "User created successfully.";
            //QMessageBox::information(nullptr, "Success", "User created successfully.");
            QString msg = "User created successfully." ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "Success", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        } else {
            SPDLOG_INFO("Failed to create user");
            qDebug() << "Failed to create user:" << sqlqry.lastError().text();
            //QMessageBox::warning(nullptr, "Failed","Failed to create user.");
            QString msg = "Failed to create user." ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Failed", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();
        }
    }

    // Refresh table after update/insert
    userData = fetchTableData("user_details");
    emit signalUserData(userData);
}

void DatabaseClass::slotCameraSettingsSave(QStringList cameraSettings)
{
    SPDLOG_INFO("slotCameraSettingsSave");
    m_qpstrcameraSettings = cameraSettings;

    QSqlQuery sqlqry(m_qsqlPatientDb);
    sqlqry.prepare("SELECT COUNT(*) FROM camera_details;");

    if (sqlqry.exec() && sqlqry.next()) {
        int rowCount = sqlqry.value(0).toInt();  // Get the count of rows

        if (rowCount > 0) {
            // Row exists, perform an UPDATE
            sqlqry.prepare("UPDATE camera_details SET Ip = ?, Port = ?;");
            sqlqry.addBindValue(m_qpstrcameraSettings.at(0));
            sqlqry.addBindValue(m_qpstrcameraSettings.at(1));

            if (sqlqry.exec()) {
                SPDLOG_INFO("Camera details Updated successfully");
                qDebug() << "Camera details Updated successfully.";
                //QMessageBox::information(nullptr, "Success", "Details updated successfully.");
                QString msg = "Details updated successfully." ;
                QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "Success", msg);
                msgBox->setStandardButtons(QMessageBox::Ok);
                msgBox->setAttribute(Qt::WA_DeleteOnClose);
                msgBox->show();


            } else {
                SPDLOG_INFO("Failed to update camera details");
                qDebug() << "Failed to update camera details: " << sqlqry.lastError().text();
                //QMessageBox::warning(nullptr, "Failed","Failed to update Camera details");
                QString msg = "Failed to update Camera details" ;
                QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Failed", msg);
                msgBox->setStandardButtons(QMessageBox::Ok);
                msgBox->setAttribute(Qt::WA_DeleteOnClose);
                msgBox->show();
            }
            cameraData = fetchTableData("camera_details");
            emit signalCameraData(cameraData);
        }
        else
        {
            sqlqry.prepare("INSERT INTO camera_details(Ip, Port) VALUES(?,?);");

            sqlqry.addBindValue(m_qpstrcameraSettings.at(0));
            sqlqry.addBindValue(m_qpstrcameraSettings.at(1));

            if (sqlqry.exec()) {
                SPDLOG_INFO("Camera details saved successfully");
                qDebug() << "Camera details saved successfully.";
                //QMessageBox::information(nullptr, "Success", "Camera details saved successfully.");
                QString msg = "Camera details saved successfully." ;
                QMessageBox *msgBox = new QMessageBox(QMessageBox::Information, "Success", msg);
                msgBox->setStandardButtons(QMessageBox::Ok);
                msgBox->setAttribute(Qt::WA_DeleteOnClose);
                msgBox->show();
            } else {
                SPDLOG_INFO("Failed to save Camera details:");
                qDebug() << "Failed to save Camera details: " << sqlqry.lastError().text();
                //QMessageBox::warning(nullptr, "Failed","Failed to save Camera details");
                QString msg = "Failed to save Camera details" ;
                QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Failed", msg);
                msgBox->setStandardButtons(QMessageBox::Ok);
                msgBox->setAttribute(Qt::WA_DeleteOnClose);
                msgBox->show();
            }
            cameraData = fetchTableData("camera_details");
            emit signalCameraData(cameraData);
        }
    }
}

void DatabaseClass::onPatientSelected(const QString& patientId)
{
    qDebug() << "onPatientSelected"<<patientId<<"pat id ------------";
    SPDLOG_INFO("onPatientSelected signalToResetGapbalancing");
    m_selectedPatientId=patientId;
    emit signalPID(m_selectedPatientId);  //added by athiyaman - 18/07/25
    emit signalToResetGapbalancing();
}

void DatabaseClass::slotSaveFinalSurgeryDetails(QStringList qstrlistFinal)
{
    //qDebug() << "slotSaveFinalSurgeryDetails";
    SPDLOG_INFO("slotSaveFinalSurgeryDetails , {}", m_selectedPatientId.toUtf8().constData());
    qDebug() << "slotSaveFinalSurgeryDetails"<<qstrlistFinal;
    qDebug() << "m_selectedPatientId"<<m_selectedPatientId;
    m_qstrlistFinalDetails = qstrlistFinal;

    QSqlQuery sqlqry(m_qsqlPatientDb);
    sqlqry.prepare("INSERT INTO final_surgery_details(Patient_id, Bs_extlaxity_m,Bs_extlaxity_l,Bs_flexlaxity_m,Bs_flexlaxity_l,"
                   "Bs_natdeform_var,Bs_natdeform_ang,Bs_corrdeform_var,Bs_corrdeform_ang, "
                   "As_distfem_m_depth,As_distfem_l_depth,As_proxtib_m_depth,As_proxtib_l_depth,As_postfem_m_depth,As_postfem_l_depth,As_extlaxity_m, As_extlaxity_l, As_flexlaxity_m, As_flexlaxity_l) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?);");
    sqlqry.addBindValue(m_selectedPatientId);
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(0));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(1));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(2));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(3));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(4));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(5));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(6));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(7));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(8));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(9));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(10));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(11));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(12));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(13));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(14));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(15));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(16));
    sqlqry.addBindValue(m_qstrlistFinalDetails.at(17));

    if (sqlqry.exec()) {
        SPDLOG_INFO("Final Surgery details saved successfully , {}", m_selectedPatientId.toUtf8().constData());
        qDebug() << "Final Surgery details saved successfully.";
        //        QMessageBox::information(nullptr, "Success", "Final surgery details saved successfully.");

        //        QString msg = "Final surgery details saved successfully." ;
        //               QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Success", msg);
        //               msgBox->setStandardButtons(QMessageBox::Ok);
        //               msgBox->setAttribute(Qt::WA_DeleteOnClose);
        //               msgBox->show();

    }
    else
    {
        SPDLOG_INFO("Failed to save final surgery details", m_selectedPatientId.toUtf8().constData());
        qDebug() << "Failed to save final surgery details: " << sqlqry.lastError().text();
        //        QString msg = "Failed to save final surgery details." ;
        //               QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Failed", msg);
        //               msgBox->setStandardButtons(QMessageBox::Ok);
        //               msgBox->setAttribute(Qt::WA_DeleteOnClose);
        //               msgBox->show();
    }
}

void DatabaseClass::slotSurgeryDetailsSave(QStringList selectedPatientDetails)
{
    SPDLOG_INFO("slotSurgeryDetailsSaveg , {}", m_selectedPatientId.toUtf8().constData());
    qDebug() << "slotSurgeryDetailsSave"<<selectedPatientDetails;
    qDebug() << "m_selectedPatientId"<<m_selectedPatientId;
    m_qpstrSelectedPatDetails = selectedPatientDetails;

    QSqlQuery sqlqry(m_qsqlPatientDb);
    sqlqry.prepare("INSERT INTO surgery_details(Patient_id, Image_mode, Knee_side, Dicom_path, Dcm_mask_femur_path, Dcm_mask_tibia_path, Mask_femur_path, Mask_Tibia_path) VALUES(?,?,?,?,?,?,?,?);");
    sqlqry.addBindValue(m_selectedPatientId);
    sqlqry.addBindValue(m_qpstrSelectedPatDetails.at(0));
    sqlqry.addBindValue(m_qpstrSelectedPatDetails.at(1));
    sqlqry.addBindValue(m_qpstrSelectedPatDetails.at(2));
    sqlqry.addBindValue(m_qpstrSelectedPatDetails.at(3));
    sqlqry.addBindValue(m_qpstrSelectedPatDetails.at(4));
    sqlqry.addBindValue(m_qpstrSelectedPatDetails.at(5));
    sqlqry.addBindValue(m_qpstrSelectedPatDetails.at(6));

    if (sqlqry.exec()) {
        SPDLOG_INFO("Surgery details saved successfully , {}", m_selectedPatientId.toUtf8().constData());
        qDebug() << "Surgery details saved successfully.";
        //        QMessageBox::information(nullptr, "Success", "User details saved successfully.");
    }
    else
    {
        SPDLOG_INFO("Failed to save surgery details", m_selectedPatientId.toUtf8().constData());
        qDebug() << "Failed to save surgery details: " << sqlqry.lastError().text();
    }
}

void DatabaseClass::slotLoginRequested(QString user, QString pw)
{
    qDebug()<<"login details"<<user<<pw;

    QSqlQuery sqlqry(m_qsqlPatientDb);
    // sqlqry.prepare("SELECT COUNT(*) FROM user_details WHERE Username = :username AND Password = :password");

    //this query is case insensitive
    //sqlqry.prepare("SELECT User_id FROM user_details WHERE Username = :username AND Password = :password");

    //case sensitive query
    sqlqry.prepare(R"(
                   SELECT User_id
                   FROM user_details
                   WHERE Username = :username COLLATE SQL_Latin1_General_CP1_CS_AS
                   AND Password = :password COLLATE SQL_Latin1_General_CP1_CS_AS
                   )");
    //CS - case sensitive, AS - accent sensitive
    sqlqry.bindValue(":username", user);
    sqlqry.bindValue(":password", pw);

    if (!sqlqry.exec()) {
        //QMessageBox::critical(nullptr, "Query Error", sqlqry.lastError().text());
        QString msg = "Query not executed" ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Critical, "Query Error", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();

        return;
    }

    if (sqlqry.next() && sqlqry.value(0).toInt() > 0) {

        m_qstrUsername = user; //to access from mainwindow
        m_qstrUserID = sqlqry.value(0).toString();
        qDebug()<<"retrieved user id"<<m_qstrUserID;

        //QMessageBox::information(nullptr, "Login Successful", "Welcome " + user + "!");

        QString msg = "Welcome " + user + "!                                " ;
        QMessageBox * msgBox = new QMessageBox(QMessageBox::Information, "Login Successful", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);

        // Get screen geometry
        //        QRect screenGeometry = QGuiApplication::primaryScreen()->geometry();
        //        msgBox->adjustSize();

        //        // Center but shifted left
        //        int x = screenGeometry.center().x() - msgBox->width() / 2 - 50; // 50px left shift
        //        int y = screenGeometry.center().y() - msgBox->height() / 2;
        //        msgBox->move(x, y);

        msgBox->show();
        qDebug()<<"retri";
        // Connect the button click to your signal
        connect(msgBox, &QMessageBox::buttonClicked, this, [=](QAbstractButton *button){
            if (msgBox->buttonRole(button) == QMessageBox::AcceptRole) {
                emit signalSignedIn();
            }
        });
        qDebug()<<"retri  2";
    }
    else
    {
        //QMessageBox::warning(nullptr, "Login Failed", "Invalid Username or Password.");
        QString msg = "Invalid Username or Password." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Login Failed", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();
    }

    //    // 2) Admin override login
    //    if (user == "Admin" && pw == "Admin123") {
    //        m_qstrUsername = "Admin";
    //        m_qstrUserID = "-1"; // special marker for admin
    //        QMessageBox::information(nullptr, "Admin Login successful", "Please go to settings to register a new user!");
    //        emit signalSignedIn();
    //        return;
    //    }

    //    // 3) If neither of the above conditions matched → invalid login
    //    QMessageBox::warning(nullptr, "Login Failed", "Invalid Username or Password.");
}
