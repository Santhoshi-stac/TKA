#ifndef MANUALSEGUI_H
#define MANUALSEGUI_H

#include "qspinbox.h"
#include "vtkDICOMImageReader.h"
#include <QWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QVTKOpenGLNativeWidget.h>
#include <QTabWidget>

class ManualSegUI : public QWidget {
    Q_OBJECT

public:
    ManualSegUI(QWidget *parent = nullptr);


    //    QTabWidget*   m_qtbwAnnotation ;
    //    QWidget* m_qwFemurAnnot;
    //    QWidget* m_qwTibiaAnnot;
    //    QPushButton* btnSegmentFemur;
    //    QPushButton* btnSegmentTibia;

    //    QHBoxLayout *axialViewWithSlider;
    //    QHBoxLayout *coronalViewWithSlider;
    //    QHBoxLayout *sagittalViewWithSlider;
    //    QHBoxLayout *view3DWithSlider;

    void setupUI();
    // QGridLayout *gridLayout;



    double m_brushRadius = 2.0;
    const double minRadius = 0.0;
    const double maxRadius = 9.0;
    const double step = 0.3;

    QPushButton *increaseBrushButton;
    QPushButton *decreaseBrushButton;
    QLabel *brushValueLabel;

    QPushButton *manualOutput;
    QPushButton *aiOutput;

    QPushButton *femurButton;
    QPushButton *tibiaButton;


    QPushButton *segmentButton;
     QPushButton *undoButton;


private:
    //    QVTKOpenGLNativeWidget *transverseView;
    //    QVTKOpenGLNativeWidget *coronalView;
    //    QVTKOpenGLNativeWidget *sagittalView;
    //    QVTKOpenGLNativeWidget *render3DView;

    QLabel *brushRadiusLabel;
    QLabel *manualSegLabel;

    void loadDICOMData(const QString& folderPath);
    void increaseBrushRadius();
    void decreaseBrushRadius();
    void updateBrushRadiusLabel();

    //    vtkSmartPointer<vtkDICOMImageReader> reader;
    //    vtkSmartPointer<vtkRenderer> axialRenderer;
    //    vtkSmartPointer<vtkRenderer> coronalRenderer;
    //    vtkSmartPointer<vtkRenderer> sagittalRenderer;
    //    vtkSmartPointer<vtkRenderer> render3DRenderer;

    int brushRadius = 5; // initial value in mm

    //    QPushButton *segmentButtonF;
    //    QPushButton *segmentButtonT;

};

#endif // MANUALSEGUI_H
