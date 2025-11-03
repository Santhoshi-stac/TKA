#ifndef LOGINUI_H
#define LOGINUI_H

#include <QWidget>
#include <QDebug>
#include <QHBoxLayout>
#include <QPushButton>
#include <QObject>
#include <QMessageBox>
#include <QLineEdit>
#include <QLabel>
#include <QAction>
#include <QRegularExpressionValidator>
#include <QTimer>

#include <Login/virtualkeyboard.h>

//class created 09-09-2025

class LoginUI : public QWidget
{
    Q_OBJECT
public:
    explicit LoginUI(QWidget *parent = nullptr);

    VirtualKeyboard* m_objKeyboard;

    QPushButton* m_qpbSignIn;
    QString m_qstrUserID;
    QLineEdit *m_qplineEditUserName;
    QLineEdit *m_qplineEditUserPw;

signals:
    void signalLoginRequested(QString user, QString pass);  //  Emit to database class

private slots:
    void onEnterKeyPressed();
    void onSignInClicked();

private:
    void validateUsername();
    bool m_blVirtualEnterPressed = false; //flag to check if onscreen enter is pressed

protected:
    //uncomment
    bool eventFilter(QObject *obj, QEvent *event) override;
};

#endif // LOGINUI_H
