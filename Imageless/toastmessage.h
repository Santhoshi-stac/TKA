#ifndef TOASTMESSAGE_H
#define TOASTMESSAGE_H

#include <QWidget>
#include <QLabel>
#include <QTimer>

class ToastMessage : public QWidget {
    Q_OBJECT

public:
    explicit ToastMessage(QWidget *parent = nullptr);
    void showToast(const QString &message, int duration = 2000);

private:
    QLabel *label;
    QTimer *timer;
};

#endif // TOASTMESSAGE_H
