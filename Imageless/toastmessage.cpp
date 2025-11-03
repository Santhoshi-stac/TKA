#include "ToastMessage.h"
#include <QVBoxLayout>

ToastMessage::ToastMessage(QWidget *parent) : QWidget(parent) {
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);

    label = new QLabel(this);
    label->setStyleSheet("background-color: rgba(0, 0, 0, 180); color: white; "
                         "border-radius: 8px; padding: 10px; font-size: 14px;");
    label->setAlignment(Qt::AlignCenter);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(label);
    setLayout(layout);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &QWidget::hide);
}


void ToastMessage::showToast(const QString &message, int duration) {
        label->setText(message);
        adjustSize();

        // Apply QMessageBox-like style
        setStyleSheet("background-color: white; color: black; border: 1px solid gray; "
                      "border-radius: 5px; padding: 10px; font-size: 14px; "
                      );

        // Add a title bar effect (fake message box header)
        setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | Qt::Tool);

        // Position at the bottom center of the parent window
        if (parentWidget()) {
            int x = (parentWidget()->width() - width()) / 2;
            int y = parentWidget()->height() - 100;
            move(x, y);
        }

        show();
        timer->start(duration);  // Auto-hide after `duration` milliseconds
}
