#include "loginui.h"

LoginUI::LoginUI(QWidget *parent) : QWidget(parent)
{


    m_qpbSignIn = new QPushButton("Sign In");
    m_qpbSignIn->setObjectName("m_objUserSignInBtn");
    m_qpbSignIn->setEnabled(true);
    m_qpbSignIn->setCheckable(true);
    m_qpbSignIn->setDefault(true);
    m_qpbSignIn->setAutoDefault(false);
    m_qpbSignIn->setShortcut(QKeySequence(Qt::Key_Return)); //trigger sigin in button on "Enter" key press

    QHBoxLayout * qhblSignIn = new QHBoxLayout;
    qhblSignIn->addStretch();
    qhblSignIn->addWidget(m_qpbSignIn);
    qhblSignIn->addStretch();

    QLabel* qlblSwName = new QLabel("TKA");
    qlblSwName->setObjectName("objlblTKA");

    m_qplineEditUserName = new QLineEdit;
    m_qplineEditUserPw = new QLineEdit ;
    m_qplineEditUserName->setPlaceholderText("Username");
    m_qplineEditUserPw->setPlaceholderText("Password");
    m_qplineEditUserName->setClearButtonEnabled(true);
    m_qplineEditUserPw->setClearButtonEnabled(true);
    m_qplineEditUserName->setObjectName("objLineEditUser");
    m_qplineEditUserPw->setObjectName("objLineEditUser");
    m_qplineEditUserName->setAlignment(Qt::AlignVCenter);
    m_qplineEditUserPw->setAlignment(Qt::AlignVCenter);
    m_qplineEditUserName->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_qplineEditUserPw->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_qplineEditUserPw->setEchoMode(QLineEdit::Password); // default hidden

    QRegularExpression rx("^[a-zA-Z]{0,100}$"); //allowed characters
    QValidator *validator = new QRegularExpressionValidator(rx, this);
    m_qplineEditUserName->setValidator(validator);

    QVBoxLayout* qvblUserSignIn = new QVBoxLayout;
    qvblUserSignIn->addStretch();
    qvblUserSignIn->addWidget(m_qplineEditUserName);
    qvblUserSignIn->addStretch();
    qvblUserSignIn->addWidget(m_qplineEditUserPw);
    qvblUserSignIn->addStretch();
    qvblUserSignIn->addLayout(qhblSignIn);
    qvblUserSignIn->addStretch();
    qvblUserSignIn->setContentsMargins(20,20,20,20);

    QFrame* qframeUserSigIn = new QFrame;
    qframeUserSigIn->setLayout(qvblUserSignIn);
    qframeUserSigIn->setObjectName("frame_patientreg");
    qframeUserSigIn->setFixedWidth(480);

    QHBoxLayout* qhblMiddle = new QHBoxLayout;
    qhblMiddle->addStretch();
    qhblMiddle->addWidget(qlblSwName);
    qhblMiddle->addSpacing(200);
    qhblMiddle->addWidget(qframeUserSigIn);
    qhblMiddle->addStretch();


    QWidget *middleContainer = new QWidget;
    middleContainer->setLayout(qhblMiddle);
//    middleContainer->setFixedSize(800, 800); // Width: 800px, Height: 100px

    //uncomment for keyboard
    m_objKeyboard = new VirtualKeyboard;
    m_objKeyboard->setWindowFlags(Qt::Tool | Qt::FramelessWindowHint /*| Qt::WindowDoesNotAcceptFocus*/);
    m_objKeyboard->hide();
    m_objKeyboard->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    QHBoxLayout* qhblKb = new QHBoxLayout;
//    qhblKb->addStretch();
    qhblKb->addWidget(m_objKeyboard);
//    qhblKb->addStretch();

    QVBoxLayout* qvblMain = new QVBoxLayout;
//    qvblMain->addStretch();
    qvblMain->addSpacing(150);
    qvblMain->addWidget(middleContainer);
    qvblMain->addSpacing(40);
    qvblMain->addLayout(qhblKb);
    qvblMain->addSpacing(150);
//    qvblMain->addStretch();
    this->setLayout(qvblMain);


    QSizePolicy sp_retain = this->sizePolicy();
    sp_retain.setRetainSizeWhenHidden(true);
    this->setSizePolicy(sp_retain);

    //connect(m_qplineEditUserName, &QLineEdit::textChanged, this, &LoginUI::validateUsername);

    //onscreen "enter" key connect
    connect(m_objKeyboard, &VirtualKeyboard::signalEnterPressed, this, &LoginUI::onEnterKeyPressed); //uncomment
    //actual keyboard "enter" connect
    connect(m_qpbSignIn, &QPushButton::clicked, this, &LoginUI::onSignInClicked);

    // Show/Hide password
    QAction *toggleAction = m_qplineEditUserPw->addAction(
                QIcon(":/icons/eye_closed.png"),
                QLineEdit::TrailingPosition);

    connect(toggleAction, &QAction::triggered, this, [=]() mutable {
        if (m_qplineEditUserPw->echoMode() == QLineEdit::Password) {
            m_qplineEditUserPw->setEchoMode(QLineEdit::Normal);
            toggleAction->setIcon(QIcon(":/icons/eye_opened.png")); // eye with slash
        } else {
            m_qplineEditUserPw->setEchoMode(QLineEdit::Password);
            toggleAction->setIcon(QIcon(":/icons/eye_closed.png"));
        }
    });

    ////m_qplineEditUserName->grabKeyboard(); //will set focus on that widget until release event is triggered

    m_qplineEditUserName->installEventFilter(this);
    m_qplineEditUserPw->installEventFilter(this);
    m_qplineEditUserName->clearFocus(); //otherwise keyboard will show on startup itself
    m_qplineEditUserPw->clearFocus();
    m_qplineEditUserName->setFocusPolicy(Qt::ClickFocus); //manually set focus on click(keyboard will appear)
    m_qplineEditUserPw->setFocusPolicy(Qt::ClickFocus);
} 

//func not used
void LoginUI::validateUsername()
{
    //    QRegularExpression regexRefPhy("^[a-zA-Z .]*$"); //character+singlespace+period
    QRegularExpression regexUsername("^[a-zA-Z .]{0,100}$"); //character+singlespace+period+character length limit
    //QRegularExpression regexUsername("^[a-zA-Z .]{0,100}$"); //character+character length limit

    qDebug()<<"*** username"<<m_qplineEditUserName->text();

    if (!regexUsername.match(m_qplineEditUserName->text()).hasMatch())
    {
        QMessageBox::warning(this, "Warning", "Please enter a valid Username.");
        QString validTextUsername;
        for (const QChar &ch1 : m_qplineEditUserName->text())
        {
            if (ch1.isLetter() || ch1 == ' ')
            {
                validTextUsername.append(ch1);
            }
            else
            {
                break;  // Stop appending if an invalid character is found
            }
        }
        m_qplineEditUserName->setText(validTextUsername);
    }
}

//onscreen keyboard
void LoginUI::onEnterKeyPressed()
{
    qDebug()<<"*** onEnterKeyPressed";

    m_blVirtualEnterPressed = true;

    m_qpbSignIn->setChecked(true);
    QString user = m_qplineEditUserName->text();
    QString pass = m_qplineEditUserPw->text();

    if (user.isEmpty() || pass.isEmpty()) {
        //       QMessageBox::warning(this, "Input Error", "Please enter both username and password.");

        QString msg = "Please enter both username and password." ;
        QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Input Error", msg);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);
        msgBox->show();

        return;
    }
    emit signalLoginRequested(user, pass);  //  Emit to database class
}

void LoginUI::onSignInClicked()
{
    if(!m_blVirtualEnterPressed)
    {
        qDebug()<<"User sign-in button clicked(keyboard)";
        //m_qpbSignIn->setDisabled(true);

        QString user = m_qplineEditUserName->text();
        QString pass = m_qplineEditUserPw->text();

        if (user.isEmpty() || pass.isEmpty()) {
            //QMessageBox::warning(this, "Input Error", "Please enter both username and password.");
            QString msg = "Please enter both username and password." ;
            QMessageBox *msgBox = new QMessageBox(QMessageBox::Warning, "Input Error", msg);
            msgBox->setStandardButtons(QMessageBox::Ok);
            msgBox->setAttribute(Qt::WA_DeleteOnClose);
            msgBox->show();

            return;
        }
        //m_qpbSignIn->setDisabled(false);
        emit signalLoginRequested(user, pass);  //  Emit to database class
    }

    m_blVirtualEnterPressed = false; //reset flag
}

//uncomment for kb
bool LoginUI::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == m_qplineEditUserName || obj == m_qplineEditUserPw)
    {
        //show keyboard only if linedit is in focus
        if (event->type() == QEvent::FocusIn || event->type() == QEvent::MouseButtonPress)
        {
            m_objKeyboard->show();
        }

        else if (event->type() == QEvent::FocusOut)
        {
            QTimer::singleShot(0, this, [this]()
            {
                QWidget *newFocus = QApplication::focusWidget();

                // If no widget has focus OR focus is outside line edits + keyboard
                if (!newFocus ||
                        (!m_objKeyboard->isAncestorOf(newFocus) &&
                         newFocus != m_qplineEditUserName &&
                         newFocus != m_qplineEditUserPw))
                {
                    m_objKeyboard->hide();
                }
            });
        }
    }

    return QWidget::eventFilter(obj, event);
}
