#ifndef VIRTUALKEYBOARD_H
#define VIRTUALKEYBOARD_H

#include <QWidget>
#include <QPushButton>
#include <QGridLayout>
#include <QEvent>
#include <QApplication>
#include <QTextCursor>

#include <QLineEdit>
#include <QWidget>
#include <QTextEdit>
#include <QKeyEvent>
#include <QDebug>
#include <QDateEdit>

class VirtualKeyboard : public QWidget
{
    Q_OBJECT
public:
    explicit VirtualKeyboard(QWidget *parent = nullptr);

signals:

    void signalEnterPressed();

public slots:    

private slots:

private:



    void addButton(QGridLayout *grid, const QString &text, int row, int col, int rowspan, int colspan )
    {
        QPushButton *btn = new QPushButton(text);
        btn->setFixedSize(80, 80);
        grid->addWidget(btn, row, col, rowspan, colspan);
        btn->setFocusPolicy(Qt::NoFocus); //so that focus is on the lineedit
        //btn->setStyleSheet("background-color: white; color: white;");
        btn->setStyleSheet("font-size: 15pt; font-weight: normal;");

//        connect(btn, &QPushButton::clicked, this, [=]() {
//            QWidget *focusW = QApplication::focusWidget();

//            if (QLineEdit *edit = qobject_cast<QLineEdit*>(focusW))


//            {
//                // static variable keeps state between button clicks
//                static bool shiftActive = false;

//                if (text == "Space") {
//                    edit->insert(" ");
//                }
//                else if (text == "←") {
//                    edit->backspace();
//                }
//                else if (text == "Enter") {
//                    QKeyEvent enterPress(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
//                    QApplication::sendEvent(edit, &enterPress);
//                    //btn->setDisabled(true);
//                    emit signalEnterPressed();
//                }
//                else if (text == "Shift") {
//                    shiftActive = !shiftActive;  // toggle shift
//                }
//                else {
//                    QString insertText = shiftActive ? text.toUpper() : text.toLower();
//                    edit->insert(insertText);
//                    qDebug()<<"text---"<<insertText;
//                    //have to click each time for each character
//                    if (shiftActive) {
//                        shiftActive = false;
//                    }
//                }
//            }
//        });

//    }
//};

        ///bhavya
        connect(btn, &QPushButton::clicked, this, [=]() {
                   QWidget *focusW = QApplication::focusWidget();
                   QLineEdit *edit = nullptr;

                   // Case 1: normal QLineEdit
                   if (QLineEdit *le = qobject_cast<QLineEdit*>(focusW))
                       edit = le;
                   // Case 2: QDateEdit -> use internal line edit
                   else if (QDateEdit *de = qobject_cast<QDateEdit*>(focusW))
                       edit = de->findChild<QLineEdit*>();

                   if (!edit)
                       return;

                   // Handle buttons
                   static bool shiftActive = false;

                   if (text == "Space") {
                       edit->insert(" ");
                   }
                   else if (text == "←") {
                       edit->backspace();
                   }
                   else if (text == "Enter") {
                       QKeyEvent enterPress(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
                       QApplication::sendEvent(edit, &enterPress);
                       emit signalEnterPressed();
                   }
                   else if (text == "Shift") {
                       shiftActive = !shiftActive;
                   }
                   else {
                       QString insertText = shiftActive ? text.toUpper() : text.toLower();

                       // Restrict input for QDateEdit
                       if (qobject_cast<QDateEdit*>(focusW)) {
                           if (!insertText.contains(QRegExp("[0-9/]")))  // only numbers and /
                               return;
                       }

                       edit->insert(insertText);
                       if (shiftActive)
                           shiftActive = false;
                   }
               });
           }
       };


#endif // VIRTUALKEYBOARD_H
