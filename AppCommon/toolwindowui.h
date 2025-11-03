#ifndef TOOLWINDOWUI_H
#define TOOLWINDOWUI_H

#include <QObject>
#include <QWidget>
#include <QLabel>
#include <QSlider>
#include <QPainter>
#include <iostream>
#include "AppCommon/fiducialswindow.h"

class CustomSliderBone : public QSlider {
public:
    CustomSliderBone(Qt::Orientation orientation, QWidget* parent = nullptr)
        : QSlider(orientation, parent) {}

protected:
    void paintEvent(QPaintEvent* event) override {
        QSlider::paintEvent(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        // Define the green line color
        QPen pen(Qt::green);
        pen.setWidth(3);
        painter.setPen(pen);

        // Get slider geometry
        int minVal = 200;
        int maxVal = 2300;
        int sliderMin = this->minimum();
        int sliderMax = this->maximum();

        if (sliderMax == sliderMin) return;  // Avoid division by zero

        // Map 200 to 2000 range to pixel positions
        int x1 = ((minVal - sliderMin) / (double)(sliderMax - sliderMin)) * width();
        int x2 = ((maxVal - sliderMin) / (double)(sliderMax - sliderMin)) * width();

        int y = height() / 2;  // Draw at the middle of the slider

        // Draw the green line
        painter.drawLine(x1, y, x2, y);
    }
};

class CustomSliderTool : public QSlider {
public:
    CustomSliderTool(Qt::Orientation orientation, QWidget* parent = nullptr)
        : QSlider(orientation, parent) {}

protected:
    void paintEvent(QPaintEvent* event) override {
        QSlider::paintEvent(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        // Define the green line color
        QPen pen(Qt::green);
        pen.setWidth(3);
        painter.setPen(pen);

        // Get slider geometry
        int minVal = 700;
        int maxVal = 2800;
        int sliderMin = this->minimum();
        int sliderMax = this->maximum();

        if (sliderMax == sliderMin) return;  // Avoid division by zero

        // Map 200 to 2000 range to pixel positions
        int x1 = ((minVal - sliderMin) / (double)(sliderMax - sliderMin)) * width();
        int x2 = ((maxVal - sliderMin) / (double)(sliderMax - sliderMin)) * width();

        int y = height() / 2;  // Draw at the middle of the slider

        // Draw the green line
        painter.drawLine(x1, y, x2, y);
    }
};

class toolwindowui : public QWidget
{
    Q_OBJECT
public:
    explicit toolwindowui(QWidget *parent = nullptr);

//    QVTKOpenGLNativeWidget* m_qvtkToolwin;
    fiducialswindow* m_objfiducialsWindow;

    QLabel* qlblF;
    QLabel* qlblP;
    QLabel* qlblT;

    QSlider* qsliderF;
    QSlider* qsliderT;
    QSlider* qsliderTool;


    template <typename T>
    T clamp(T value, T min, T max) {
        return (value < min) ? min : (value > max) ? max : value;
    }

signals:
    void signalRemoveToolActors(bool status);
    void signalRemoveFRefActors(bool status);
    void signalRemoveTRefActors(bool status);

public slots:
    void slotToolNotFound(bool status);
    void slotFemurRefNotFound(bool status);
    void slotTibiaRefNotFound(bool status);

    void slotFRefZ(double z);
    void slotToolZ(double z);
    void slotTRefZ(double z);

    void signalSliderPos(double fem, double tib, double tool);

};

#endif // TOOLWINDOWUI_H
