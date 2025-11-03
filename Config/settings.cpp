#include "settings.h"

settings::settings(QWidget *parent) : QDialog(parent)
{    
    setWindowTitle("Settings");
    QScreen *screen = QGuiApplication::primaryScreen();
    screenGeometry = screen->geometry();
    resize(screenGeometry.width() * 0.43, screenGeometry.height() * 0.6);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    tabWidget = new QTabWidget(this);
    tabWidget->tabBar()->setObjectName("m_objSettingsTabWidget");
    tabWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    tabWidget->addTab(createGeneralTab(), "GENERAL");
    tabWidget->addTab(createToolTab(), "TOOL");
    tabWidget->addTab(createCameraTab(), "CAMERA");
    tabWidget->addTab(createUserTab(), "USER");

    connect(m_btnGeneralSave, &QPushButton::clicked, this, &settings::saveGeneralSettings);
    connect(m_btnToolSave, &QPushButton::clicked, this, &settings::saveToolSettings);
    connect(m_btnCameraSave, &QPushButton::clicked, this, &settings::saveCameraSettings);
    connect(m_btnUserSave, &QPushButton::clicked, this, &settings::saveUserSettings);

    mainLayout->addWidget(tabWidget);
}

void settings::showEvent(QShowEvent *event){
    QDialog::showEvent(event);

    m_qrbtnProbe->setChecked(true);
    updateToolComboBox(1);

    m_qrbtnAdmin->setChecked(true);
    updateUserComboBox(1);
}

void settings::slotGetConfigData(QMap<QString, QVariant> configurationData){
    configData=configurationData;

    if (!configData.isEmpty()) {

        QString key = configData.firstKey();
        QVariantList values = configData[key].toList();
        if(!values.at(1).isNull())
            lineEditDicom->setText(values.at(1).toString());
        if(!values.at(2).isNull())
            lineEditSegmentation->setText(values.at(2).toString());
        if(!values.at(3).isNull())
            lineEditStlImplant->setText(values.at(3).toString());
    }
}

void settings::slotGetCameraData(QMap<QString, QVariant> camData){
    cameraData=camData;

    if (!cameraData.isEmpty()) {

        QString key = cameraData.firstKey();
        QVariantList values = cameraData[key].toList();
        if(!values.at(1).isNull())
            lineEditIP->setText(values.at(1).toString());
        if(!values.at(2).isNull())
            lineEditPort->setText(values.at(2).toString());
    }
}

void settings::slotGetToolData(QMap<QString, QVariant> toolsData){
    toolData=toolsData;
    qDebug()<<"slotToolData"<<toolData;

    updateToolComboBox();
}

void settings::slotGetUserData(QMap<QString, QVariant> usersData){
    userData=usersData;
    qDebug()<<"slotUserData"<<userData;

    updateUserComboBox();
}

void settings::updateToolComboBox(int toolTypeFilter)
{
    cboxTools->clear();
    cboxTools->addItem("Add New Tool"); // First default item

    // qDebug()<<"updateToolComboBox";
    // qDebug()<<"toolTypeFilter"<<toolTypeFilter;

    for (auto it = toolData.begin(); it != toolData.end(); ++it)
    {
        QVariantList values = it.value().toList();
        if (values.size() >= 4) // Ensure there are at least 4 values
        {
            //commented by anagha
            //int toolType = values[3].toInt();//4th column

            // If a filter is applied, only add matching items
            // if (toolTypeFilter == -1 || toolType == toolTypeFilter)
            //            {
            //                cboxTools->addItem(values[2].toString(), QVariant(it.key())); // Third value -> Tool Name
            //            }

            //added by anagha
            int tool_det_id = values[0].toInt();
            if(toolTypeFilter == 1 && tool_det_id == 1)
            {
                qDebug()<<"tool_det_id"<<tool_det_id;
                cboxTools->addItem(values[2].toString(), QVariant(it.key())); // Third value -> Tool Name
            }
            else if(toolTypeFilter == 2 && tool_det_id == 2)
            {
                qDebug()<<"tool_det_id"<<tool_det_id;
                cboxTools->addItem(values[2].toString(), QVariant(it.key())); // Third value -> Tool Name
            }
            else if(toolTypeFilter == 3 && tool_det_id == 3)
            {
                qDebug()<<"tool_det_id"<<tool_det_id;
                cboxTools->addItem(values[2].toString(), QVariant(it.key())); // Third value -> Tool Name
            }
        }
    }
}

void settings::updateUserComboBox(int userFilter)
{
    cboxUser->clear();
    cboxUser->addItem("Add New User"); // First default item

    for (auto it = userData.begin(); it != userData.end(); ++it)
    {
        QVariantList values = it.value().toList();
        if (values.size() >= 4) // Ensure there are at least 4 values
        {
            int user = values[3].toInt(); // Fourth value in toolData

            // If a filter is applied, only add matching items
            if (userFilter == -1 || user == userFilter)
            {
                cboxUser->addItem(values[1].toString(), QVariant(it.key())); // Third value -> Tool Name
            }
        }
    }
}

void settings::onToolSelectionChanged(int index)
{
    if (index == 0)
    {
        lineEditToolName->clear();
        lineEditToolId->clear();
        return;
    }

    QString selectedKey = cboxTools->itemData(index).toString();
    if (toolData.contains(selectedKey))
    {
        QVariantList values = toolData[selectedKey].toList();
        lineEditToolId->setText(values[1].toString());
        lineEditToolName->setText(values[2].toString());
    }
}

void settings::onUserSelectionChanged(int index)
{
    if (index == 0)
    {
        lineEditUsername->clear();
        lineEditPassword->clear();
        lineEditConfirmPassword->clear();
        return;
    }

    QString selectedKey = cboxUser->itemData(index).toString();
    if (userData.contains(selectedKey))
    {
        QVariantList values = userData[selectedKey].toList();
        lineEditUsername->setText(values[1].toString());
        lineEditPassword->setText(values[2].toString());
    }
}

QWidget* settings::createGeneralTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->addSpacing(50);

    QFormLayout *formLayout = new QFormLayout;
    formLayout->setVerticalSpacing(40);
    formLayout->setHorizontalSpacing(60);

    // Create line edits for paths
    lineEditDicom = createLineEdit("Enter Dicom path", false);
    lineEditSegmentation = createLineEdit("Enter Segmentation Path", false);
    lineEditStlImplant = createLineEdit("Enter Stl Implant Path", false);

    // Create Browse buttons for each line edit
    QPushButton *btnBrowseDicom = new QPushButton("Browse");
    QPushButton *btnBrowseSegmentation = new QPushButton("Browse");
    QPushButton *btnBrowseStlImplant = new QPushButton("Browse");

    // Connect Browse buttons to the corresponding slot
    connect(btnBrowseDicom, &QPushButton::clicked, this, &settings::browseDicom);
    connect(btnBrowseSegmentation, &QPushButton::clicked, this, &settings::browseSegmentation);
    connect(btnBrowseStlImplant, &QPushButton::clicked, this, &settings::browseStlImplant);

    // Create layouts to place line edits and browse buttons side by side
    QHBoxLayout *hLayoutDicom = new QHBoxLayout();
    hLayoutDicom->addWidget(lineEditDicom);
    hLayoutDicom->addSpacing(10);  // Add some space before the Browse button
    hLayoutDicom->addWidget(btnBrowseDicom);

    QHBoxLayout *hLayoutSegmentation = new QHBoxLayout();
    hLayoutSegmentation->addWidget(lineEditSegmentation);
    hLayoutSegmentation->addSpacing(10);  // Add some space before the Browse button
    hLayoutSegmentation->addWidget(btnBrowseSegmentation);

    QHBoxLayout *hLayoutStlImplant = new QHBoxLayout();
    hLayoutStlImplant->addWidget(lineEditStlImplant);
    hLayoutStlImplant->addSpacing(10);  // Add some space before the Browse button
    hLayoutStlImplant->addWidget(btnBrowseStlImplant);

    // Add rows to form layout
    formLayout->addRow(new QLabel("Dicom Path"), hLayoutDicom);
    formLayout->addRow(new QLabel("Segmentation Path"), hLayoutSegmentation);
    formLayout->addRow(new QLabel("STL Implant Path"), hLayoutStlImplant);

    layout->addLayout(centerFormWithButton(formLayout, m_btnGeneralSave));
    layout->addStretch();

    return tab;
}

// Slot for browsing the DICOM file
void settings::browseDicom()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Select DICOM File", "", "All Files (*)");
    if (!filePath.isEmpty()) {
        lineEditDicom->setText(filePath);  // Set the file path to the QLineEdit
    }
}

// Slot for browsing the segmentation file
void settings::browseSegmentation()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Select Segmentation File", "", "All Files (*)");
    if (!filePath.isEmpty()) {
        lineEditSegmentation->setText(filePath);  // Set the file path to the QLineEdit
    }
}

// Slot for browsing the STL Implant file
void settings::browseStlImplant()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Select STL Implant File", "", "All Files (*)");
    if (!filePath.isEmpty()) {
        lineEditStlImplant->setText(filePath);  // Set the file path to the QLineEdit
    }
}

QWidget* settings::createToolTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->addSpacing(50);

    QFormLayout *formLayout = new QFormLayout;
    formLayout->setVerticalSpacing(40);
    formLayout->setHorizontalSpacing(60);

    // Radio buttons
    m_qrbtnProbe = new QRadioButton("Probe");
    m_qrbtnProbe->setStyleSheet("font-size:18px; font-family:Inter;");

    m_qrbtnFemur = new QRadioButton("Femur Reference Marker");
    m_qrbtnFemur->setStyleSheet("font-size:18px; font-family:Inter;");
    m_qrbtnTibia = new QRadioButton("Tibia Reference Marker");
    m_qrbtnTibia->setStyleSheet("font-size:18px; font-family:Inter;");

    toolGroup = new QButtonGroup(this);
    toolGroup->setExclusive(true);
    toolGroup->addButton(m_qrbtnProbe);
    toolGroup->addButton(m_qrbtnFemur);
    toolGroup->addButton(m_qrbtnTibia);

    QHBoxLayout *radioLayout = new QHBoxLayout;
    radioLayout->addWidget(m_qrbtnProbe,1);
    radioLayout->addWidget(m_qrbtnFemur,1);
    radioLayout->addWidget(m_qrbtnTibia,1);
    radioLayout->setSpacing(30);

    lineEditToolName = createLineEdit("Enter Tool Name",false);
    lineEditToolId = createLineEdit("Enter Tool Id",false);

    cboxTools = new QComboBox;
    cboxTools->setObjectName("kneecomboBox");
    cboxTools->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    cboxTools->setFixedWidth(screenGeometry.width() * 0.2);
    cboxTools->setStyleSheet({"padding:0px; border-radius:0px;font-size:18px; font-family:Inter;"});

    m_qrbtnProbe->setChecked(true);
    QTimer::singleShot(0, this, [this] { updateToolComboBox(1); });
    connect(m_qrbtnProbe, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) updateToolComboBox(1);
    });
    connect(m_qrbtnFemur, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) updateToolComboBox(2);
    });
    connect(m_qrbtnTibia, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) updateToolComboBox(3);
    });

    connect(cboxTools, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &settings::onToolSelectionChanged);

    formLayout->addRow(radioLayout);
    formLayout->addRow(new QLabel("Tools"), cboxTools);
    formLayout->addRow(new QLabel("Tool Name"), lineEditToolName);
    formLayout->addRow(new QLabel("Tool ID"), lineEditToolId);

    //    m_btnToolEdit = new QPushButton;
    //    QHBoxLayout *qhblsaveedit = new QHBoxLayout;
    //    qhblsaveedit->addWidget(m_btnToolEdit);
    //    qhblsaveedit->addWidget(m_btnToolSave);
    //    QWidget* qwsaveedit = new QWidget;
    //    qwsaveedit->setLayout(qhblsaveedit);

    layout->addLayout(centerFormWithButton(formLayout, m_btnToolSave));
    layout->addStretch();
    return tab;
}

QWidget* settings::createCameraTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->addSpacing(50);

    QFormLayout *formLayout = new QFormLayout;
    formLayout->setVerticalSpacing(40);
    formLayout->setHorizontalSpacing(60);

    lineEditIP = createLineEdit("Enter IP Address",false);
    lineEditPort = createLineEdit("Enter Port Number",false);

    formLayout->addRow(new QLabel("IP Address"), lineEditIP);
    formLayout->addRow(new QLabel("Port Number"), lineEditPort);

    layout->addLayout(centerFormWithButton(formLayout, m_btnCameraSave));
    layout->addStretch();
    return tab;
}

QWidget* settings::createUserTab()
{
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->addSpacing(50);

    QFormLayout *formLayout = new QFormLayout;
    formLayout->setVerticalSpacing(40);
    formLayout->setHorizontalSpacing(60);

    m_qrbtnAdmin = new QRadioButton("Admin");
    m_qrbtnAdmin->setStyleSheet("font-size:18px; font-family:Inter;");
    m_qrbtnTech = new QRadioButton("Technician");
    m_qrbtnTech->setStyleSheet("font-size:18px; font-family:Inter;");
    m_qrbtnServiceEng = new QRadioButton("Service Engineer");
    m_qrbtnServiceEng->setStyleSheet("font-size:18px; font-family:Inter;");

    userGroup = new QButtonGroup(this);
    userGroup->setExclusive(true);
    userGroup->addButton(m_qrbtnProbe);
    userGroup->addButton(m_qrbtnFemur);
    userGroup->addButton(m_qrbtnTibia);

    QHBoxLayout *radioLayout = new QHBoxLayout;
    radioLayout->addWidget(m_qrbtnAdmin,1);
    radioLayout->addWidget(m_qrbtnTech,1);
    radioLayout->addWidget(m_qrbtnServiceEng,1);
    radioLayout->setSpacing(30);


    lineEditUsername = createLineEdit("Enter username",false);
    lineEditPassword = createLineEdit("Enter password", true);
    lineEditConfirmPassword = createLineEdit("Re-enter password", true);

    cboxUser = new QComboBox;
    cboxUser->setObjectName("kneecomboBox");
    cboxUser->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    cboxUser->setFixedWidth(screenGeometry.width() * 0.2);
    cboxUser->setStyleSheet({"padding:0px; border-radius:0px;font-size:18px; font-family:Inter;"});

    m_qrbtnAdmin->setChecked(true);
    QTimer::singleShot(0, this, [this] { updateUserComboBox(1); });

    connect(m_qrbtnAdmin, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) updateUserComboBox(1);
    });
    connect(m_qrbtnTech, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) updateUserComboBox(2);
    });
    connect(m_qrbtnServiceEng, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) updateUserComboBox(3);
    });

    connect(cboxUser, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &settings::onUserSelectionChanged);

    formLayout->addRow(radioLayout);
    formLayout->addRow(new QLabel("Users"), cboxUser);
    formLayout->addRow(new QLabel("Username"), lineEditUsername);
    formLayout->addRow(new QLabel("Password"), lineEditPassword);
    formLayout->addRow(new QLabel("Confirm Password"), lineEditConfirmPassword);

    layout->addLayout(centerFormWithButton(formLayout, m_btnUserSave));
    layout->addStretch();
    return tab;
}

QLineEdit* settings::createLineEdit(const QString &placeholder, bool isPassword)
{
    QLineEdit *lineEdit = new QLineEdit;
    lineEdit->setPlaceholderText(placeholder);
    lineEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    lineEdit->setFixedWidth(screenGeometry.width() * 0.2);

    if (isPassword) {
        lineEdit->setEchoMode(QLineEdit::Password);


        QToolButton *toggleButton = new QToolButton(lineEdit);
        toggleButton->setIcon(QIcon(":/icons/eye_closed.png"));
        toggleButton->setCursor(Qt::PointingHandCursor);
        toggleButton->setObjectName("eyeicon");
        toggleButton->setFixedSize(32, lineEdit->height());
        toggleButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);


        QHBoxLayout *layout = new QHBoxLayout(lineEdit);
        layout->setContentsMargins(0, 0, 5, 0);
        layout->setSpacing(0); // Remove spacing
        layout->addStretch();
        layout->addWidget(toggleButton);
        layout->setAlignment(Qt::AlignRight | Qt::AlignVCenter); // Center it properly
        lineEdit->setLayout(layout);

        // Connect button click to toggle password visibility
        connect(toggleButton, &QToolButton::clicked, [=]() {
            if (lineEdit->echoMode() == QLineEdit::Password) {
                lineEdit->setEchoMode(QLineEdit::Normal);
                toggleButton->setIcon(QIcon(":/icons/eye_opened.png"));
            } else {
                lineEdit->setEchoMode(QLineEdit::Password);
                toggleButton->setIcon(QIcon(":/icons/eye_closed.png"));
            }
        });
    }

    return lineEdit;
}

QLayout* settings::centerFormWithButton(QFormLayout *formLayout, QPushButton *&button)
{
    button = new QPushButton("SAVE");
    button->setObjectName("patsaveclearupdate");
    button->setCheckable(true);

    QWidget *formContainer = new QWidget();
    QVBoxLayout *containerLayout = new QVBoxLayout(formContainer);
    containerLayout->addLayout(formLayout);
    containerLayout->addSpacing(80);
    containerLayout->addWidget(button, 0, Qt::AlignCenter);
    formContainer->setLayout(containerLayout);

    QHBoxLayout *horizLayout = new QHBoxLayout();
    horizLayout->addStretch();
    horizLayout->addWidget(formContainer);
    horizLayout->addStretch();

    return horizLayout;
}
void settings::saveGeneralSettings() {
    QStringList generalSettings;

    generalSettings.append(lineEditDicom->text());
    generalSettings.append(lineEditSegmentation->text());
    generalSettings.append(lineEditStlImplant->text());
    emit signalGeneralSettingsSave(generalSettings);
    //    lineEditDicom->clear();
    //    lineEditSegmentation->clear();
    //    lineEditStlImplant->clear();
}

void settings::saveToolSettings() {
    QStringList toolSettings;
    if (m_qrbtnProbe->isChecked())
        m_strToolType = "1";
    else if (m_qrbtnFemur->isChecked())
        m_strToolType = "2";
    else if (m_qrbtnTibia->isChecked())
        m_strToolType = "3";
    else {
        //QMessageBox::warning(this, "Warning", "Please select a Tool type.");
        QString msg = "Please select a Tool type." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Tool type not selected", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();

        return;
    }

    toolSettings.append(lineEditToolId->text());
    toolSettings.append(lineEditToolName->text());
    toolSettings.append(m_strToolType);

    emit signalToolSettingsSave(toolSettings);

    //commented
    // Clear fields
    //    lineEditToolId->clear();
    //    lineEditToolName->clear();

    // Update combo box to show only the tools of the selected type
    updateToolComboBox(m_strToolType.toInt());

    // Reset selection to the first item
    cboxTools->setCurrentIndex(0);
}

void settings::saveCameraSettings() {
    QStringList cameraSettings;

    cameraSettings.append(lineEditIP->text());
    cameraSettings.append(lineEditPort->text());

    emit signalCameraSettingsSave(cameraSettings);

    //commented
    //    lineEditIP->clear();
    //    lineEditPort->clear();
    //        lineEditIP->setEnabled(false);
    //        lineEditPort->setEnabled(false);
}

void settings::saveUserSettings() {
    QStringList userSettings;
    QString username = lineEditUsername->text();
    QString password = lineEditPassword->text();
    QString confirmPassword = lineEditConfirmPassword->text();

    if (password != confirmPassword) {
        //QMessageBox::warning(this, "Warning", "Passwords do not match.");

        QString msg = "Passwords do not match." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Invalid", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();

        return;
    }

    if(m_qrbtnAdmin->isChecked())
        m_strUser='1';
    else if(m_qrbtnTech->isChecked())
        m_strUser='2';
    else if(m_qrbtnServiceEng->isChecked())
        m_strUser='3';
    else {
        //QMessageBox::warning(this, "Warning", "Please select a user role.");
        QString msg = "Please select a user role." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Error", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();

        return;
    }

    userSettings.append(username);
    userSettings.append(password);
    userSettings.append(m_strUser);
    emit signalUserSettingsSave(userSettings);
    lineEditUsername->clear();
    lineEditPassword->clear();
    lineEditConfirmPassword->clear();
    updateUserComboBox(m_strUser.toInt());

    cboxUser->setCurrentIndex(0);
}
