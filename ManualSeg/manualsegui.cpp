//Class created by Athiyaman - 13/06/2025

#include "ManualSegUI.h"
#include "vtkColorTransferFunction.h"
#include "vtkGPUVolumeRayCastMapper.h"
#include "vtkImageData.h"
#include "vtkImageMapper3D.h"
#include "vtkMatrix4x4.h"
#include "vtkOpenGLGPUVolumeRayCastMapper.h"
#include "vtkPiecewiseFunction.h"

#include <vtkDICOMImageReader.h>
#include <vtkImageReslice.h>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkImageMapToWindowLevelColors.h>
#include <vtkImageActor.h>
#include <vtkSmartPointer.h>
#include <vtkCamera.h>
#include <vtkVolume.h>
#include <vtkVolumeProperty.h>
#include <vtkFixedPointVolumeRayCastMapper.h>
#include <vtkSmartVolumeMapper.h>

ManualSegUI::ManualSegUI(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

//QVBoxLayout* createVerticalSliderWithArrows(QSlider* &outSlider, QWidget* parent = nullptr) {
//    QVBoxLayout *layout = new QVBoxLayout;
//    layout->setSpacing(0);
//    layout->setAlignment(Qt::AlignCenter);

//    QLabel *arrowUp = new QLabel("▲", parent);
//    arrowUp->setStyleSheet("color: white; font-size: 14px;");
//    arrowUp->setAlignment(Qt::AlignCenter);

//    QLabel *arrowDown = new QLabel("▼", parent);
//    arrowDown->setStyleSheet("color: white; font-size: 14px;");
//    arrowDown->setAlignment(Qt::AlignCenter);

//    QSlider *slider = new QSlider(Qt::Vertical, parent);
//    slider->setRange(0, 100);
//    slider->setValue(50);
//    slider->setInvertedAppearance(true);
//    slider->setStyleSheet(R"(
//                          QSlider {
//                          background: #000000;
//                          padding: 20px 0;
//                          }
//                          QSlider::groove:vertical {
//                          background: #3a3a3a;
//                          width: 4px;
//                          border-radius: 2px;
//                          margin: 20px 0;
//                          }
//                          QSlider::handle:vertical {
//                          background: #ffffff;
//                          border-radius: 4px;
//                          height: 20px;
//                          width: 12px;
//                          margin: -10px -4px;
//                          }
//                          QSlider::add-page:vertical {
//                          background: transparent;
//                          }
//                          QSlider::sub-page:vertical {
//                          background: transparent;
//                          }
//                          )");

//    layout->addWidget(arrowUp);
//    layout->addWidget(slider);
//    layout->addWidget(arrowDown);

//    outSlider = slider; // return the slider to caller

//    return layout;
//}

void ManualSegUI::setupUI()
{
    //    QSlider *axialSlider = new QSlider(Qt::Vertical, this);
    //    QSlider *coronalSlider = new QSlider(Qt::Vertical, this);
    //    QSlider *sagittalSlider = new QSlider(Qt::Vertical, this);
    //    QSlider *view3DSlider = new QSlider(Qt::Vertical, this);

    //    QSlider *slider = new QSlider(Qt::Vertical, this);
    //    slider->setRange(0, 100);
    //    slider->setValue(50);
    //    slider->setInvertedAppearance(true); // Makes upward movement = increasing

    //    // Exact style matching the provided image
    //    slider->setStyleSheet(R"(
    //                          QSlider {
    //                          background: #000000;
    //                          padding: 20px 0;
    //                          }
    //                          QSlider::groove:vertical {
    //                          background: #3a3a3a;
    //                          width: 4px;
    //                          border-radius: 2px;
    //                          margin: 20px 0;
    //                          }
    //                          QSlider::handle:vertical {
    //                          background: #ffffff;
    //                          border-radius: 4px;
    //                          height: 20px;
    //                          width: 12px;
    //                          margin: -10px -4px;
    //                          }
    //                          QSlider::add-page:vertical {
    //                          background: transparent;
    //                          }
    //                          QSlider::sub-page:vertical {
    //                          background: transparent;
    //                          }
    //                          )");

    //    QVBoxLayout *sliderWithArrows = new QVBoxLayout;
    //    sliderWithArrows->setSpacing(0);
    //    sliderWithArrows->setAlignment(Qt::AlignCenter);

    //    QLabel *arrowUp = new QLabel("▲", this);
    //    arrowUp->setStyleSheet("color: white; font-size: 14px;");
    //    arrowUp->setAlignment(Qt::AlignCenter);

    //    QLabel *arrowDown = new QLabel("▼", this);
    //    arrowDown->setStyleSheet("color: white; font-size: 14px;");
    //    arrowDown->setAlignment(Qt::AlignCenter);

    //    sliderWithArrows->addWidget(arrowUp);
    //    sliderWithArrows->addWidget(slider);
    //    sliderWithArrows->addWidget(arrowDown);


    //    // Create 4 VTK views
    //    transverseView = new QVTKOpenGLNativeWidget(this); // Axial
    //    coronalView = new QVTKOpenGLNativeWidget(this);    // Coronal
    //    sagittalView = new QVTKOpenGLNativeWidget(this);   // Sagittal
    //    render3DView = new QVTKOpenGLNativeWidget(this);   // 3D View

    //    // Set size policy to expanding
    //    transverseView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //    coronalView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //    sagittalView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //    render3DView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    //    // Layout for 4 views in a 2x2 grid
    //    /*QGridLayout **/gridLayout = new QGridLayout;

    //    // Top-left: Axial (Transverse)
    //    QVBoxLayout *axialLayout = new QVBoxLayout;
    //    axialLayout->addWidget(new QLabel("Transverse", this));

    //    /*QHBoxLayout **/axialViewWithSlider = new QHBoxLayout;
    //    //axialViewWithSlider->addWidget(/*transverseView*/);
    //    //axialViewWithSlider->addWidget(new QWidget);
    //    QVBoxLayout *axialSliderLayout = createVerticalSliderWithArrows(axialSlider, this);
    //    axialViewWithSlider->addLayout(axialSliderLayout);
    //    axialLayout->addLayout(axialViewWithSlider);
    //    //gridLayout->addLayout(axialLayout, 0, 0);

    //    // Top-right: Coronal
    //    QVBoxLayout *coronalLayout = new QVBoxLayout;
    //    coronalLayout->addWidget(new QLabel("Coronal", this));

    //    QHBoxLayout *coronalViewWithSlider = new QHBoxLayout;
    //    //coronalViewWithSlider->addWidget(coronalView);
    //    //coronalViewWithSlider->addWidget(new QWidget);

    //    QVBoxLayout *coronalSliderLayout = createVerticalSliderWithArrows(coronalSlider, this);
    //    coronalViewWithSlider->addLayout(coronalSliderLayout);
    //    coronalLayout->addLayout(coronalViewWithSlider);
    //    //gridLayout->addLayout(coronalLayout, 0, 1);


    //    // Bottom-left: Sagittal
    //    QVBoxLayout *sagittalLayout = new QVBoxLayout;
    //    sagittalLayout->addWidget(new QLabel("Sagittal", this));

    //    /*QHBoxLayout **/sagittalViewWithSlider = new QHBoxLayout;
    //    //sagittalViewWithSlider->addWidget(sagittalView);
    //    //sagittalViewWithSlider->addWidget(new QWidget);
    //    QVBoxLayout *sagittalSliderLayout = createVerticalSliderWithArrows(sagittalSlider, this);
    //    sagittalViewWithSlider->addLayout(sagittalSliderLayout);
    //    sagittalLayout->addLayout(sagittalViewWithSlider);
    //    //gridLayout->addLayout(sagittalLayout, 1, 0);


    //    // Bottom-right: 3D View
    //    QVBoxLayout *view3DLayout = new QVBoxLayout;
    //    view3DLayout->addWidget(new QLabel("3D View", this));

    //    /*QHBoxLayout **/view3DWithSlider = new QHBoxLayout;
    //    //view3DWithSlider->addWidget(render3DView);
    //    //view3DWithSlider->addWidget(new QWidget);
    //    QVBoxLayout *view3dSliderLayout = createVerticalSliderWithArrows(view3DSlider, this);
    //    view3DWithSlider->addLayout(view3dSliderLayout);
    //    view3DLayout->addLayout(view3DWithSlider);
    //    //gridLayout->addLayout(view3DLayout, 1, 1);




    // QGridLayout* viewerGrid = new QGridLayout;
    //    gridLayout->addWidget(m_objaxialView->m_VTKWidgetAxial, 0, 0);
    //    gridLayout->addWidget(m_objcoronalView->m_VTKWidgetCoronal, 0, 1);
    //    gridLayout->addWidget(m_objsagittalView->m_VTKWidgetSagittal, 1, 0);
    //    gridLayout->addWidget(m_objthreeD->m_VTK3DWidget, 1, 1);

    //QWidget* viewerWidget = new QWidget;//(this);
    //viewerWidget->setLayout(viewerGrid);









    // === Sidebar (Control Panel) ===
    manualSegLabel = new QLabel("Manual Segmentation", this);
    manualSegLabel->setAlignment(Qt::AlignCenter);
    manualSegLabel->setStyleSheet("font-weight: bold; font-size: 20px; color: white;");
    manualSegLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    // Femur & Tibia buttons with toggle effect
    femurButton = new QPushButton("Femur", this);
    tibiaButton = new QPushButton("Tibia", this);
    manualOutput = new QPushButton("Manual Output", this);
    aiOutput = new QPushButton("AI Output", this);

    // Segment button (big and lower center)
    segmentButton = new QPushButton("Segment", this);
    segmentButton->setFixedHeight(50);
    segmentButton->setStyleSheet("background-color: #444; color: white; font-size: 20px; border-radius: 10px;");
    segmentButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    femurButton->setCheckable(true);
    tibiaButton->setCheckable(true);
    manualOutput->setCheckable(true);
    aiOutput->setCheckable(true);
    segmentButton->setCheckable(true);

    // Set common dark button style
    QString unselectedStyle = "QPushButton { background-color: #2d2d2d; color: white; border: 1px solid #444; border-radius: 8px; padding: 8px; font-size: 20px; }"
                              "QPushButton:checked { background-color: #555; color: white; }";

    femurButton->setStyleSheet(unselectedStyle);
    tibiaButton->setStyleSheet(unselectedStyle);
    manualOutput->setStyleSheet(unselectedStyle);
    aiOutput->setStyleSheet(unselectedStyle);
    segmentButton->setStyleSheet(unselectedStyle);

    femurButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    tibiaButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    manualOutput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    aiOutput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    femurButton->setFixedHeight(40);
    tibiaButton->setFixedHeight(40);
    manualOutput->setFixedHeight(40);
    aiOutput->setFixedHeight(40);
    segmentButton->setFixedHeight(40);
    segmentButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    femurButton->setChecked(true);

    //-----------------------------tab--------------------------//
    //    // --- Right Panel: Tabbed Control ---
    //    m_qtbwAnnotation = new QTabWidget;
    //    //m_qtbwAnnotation->setObjectName("AnnotationTabWidget");
    //    // m_qtbwAnnotation->tabBar()->setObjectName("AnnotationTabBar"); //AnnotationTabBar //SegTabBar

    //    // --- Femur Tab ---
    //    m_qwFemurAnnot = new QWidget;
    //    QHBoxLayout* femurLayout = new QHBoxLayout(m_qwFemurAnnot);
    //    btnSegmentFemur = new QPushButton("Segment Femur");
    //    femurLayout->addWidget(btnSegmentFemur);
    //    //m_qwFemurAnnot->setStyleSheet("QWidget:hover{background-transparent;}");

    //    // --- Tibia Tab ---
    //    m_qwTibiaAnnot = new QWidget;
    //    QHBoxLayout* tibiaLayout = new QHBoxLayout(m_qwTibiaAnnot);
    //    btnSegmentTibia = new QPushButton("Segment Tibia");
    //    tibiaLayout->addWidget(btnSegmentTibia);

    //    //        btnSegmentFemur->setObjectName("backnextButton");
    //    //        btnSegmentTibia->setObjectName("backnextButton");

    //    //    btnSegmentFemur->setStyleSheet("background-color: #444; color: white; font-size: 16px; font-weight: bold; border-radius: 10px; padding: 10px;");
    //    //    btnSegmentTibia->setStyleSheet("background-color: #444; color: white; font-size: 16px; font-weight: bold; border-radius: 10px; padding: 10px;");
    //    btnSegmentFemur->setStyleSheet(unselectedStyle);
    //    btnSegmentTibia->setStyleSheet(unselectedStyle);

    //    m_qtbwAnnotation->addTab(m_qwFemurAnnot, "Femur");
    //    m_qtbwAnnotation->addTab(m_qwTibiaAnnot, "Tibia");
    //    m_qtbwAnnotation->setCurrentIndex(0);
    //--------------------------------------------------------------------------------

    QHBoxLayout *boneButtonLayout = new QHBoxLayout;
    boneButtonLayout->addWidget(femurButton);
    boneButtonLayout->addWidget(tibiaButton);
    //boneButtonLayout->addWidget(m_qtbwAnnotation);

    QHBoxLayout *outputButtonLayout = new QHBoxLayout;
    outputButtonLayout->addWidget(manualOutput);
    outputButtonLayout->addWidget(aiOutput);

    // Segment button (big and lower center)
    //    segmentButtonF = new QPushButton("Segment Femur", this);
    //    segmentButtonF->setFixedHeight(50);
    //    segmentButtonF->setStyleSheet("background-color: #444; color: white; font-size: 15px; border-radius: 10px;");
    //    segmentButtonF->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    //    segmentButtonT = new QPushButton("Segment Tibia", this);
    //    segmentButtonT->setFixedHeight(50);
    //    segmentButtonT->setStyleSheet("background-color: #444; color: white; font-size: 15px; border-radius: 10px;");
    //    segmentButtonT->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    //    // Brush Radius Label
    brushRadiusLabel = new QLabel("Brush Radius", this);
    brushRadiusLabel->setAlignment(Qt::AlignCenter);
    brushRadiusLabel->setStyleSheet("color: white; font-size: 20px;");

    // Brush size value (number between + and -)
    brushValueLabel = new QLabel("2 px", this);
    brushValueLabel->setAlignment(Qt::AlignCenter);
    brushValueLabel->setStyleSheet("color: white; font-size: 18px; font-weight: bold;");
    brushValueLabel->setFixedWidth(100);

    // + and - buttons
    increaseBrushButton = new QPushButton("+", this);
    decreaseBrushButton = new QPushButton("-", this);
    increaseBrushButton->setFixedSize(40, 40);
    decreaseBrushButton->setFixedSize(40, 40);
    increaseBrushButton->setStyleSheet("background-color: #2d2d2d; color: white; font-size: 18px; border-radius: 6px;");
    decreaseBrushButton->setStyleSheet("background-color: #2d2d2d; color: white; font-size: 18px; border-radius: 6px;");

    QHBoxLayout *brushControlLayout = new QHBoxLayout;
    brushControlLayout->addStretch();
    brushControlLayout->addWidget(brushRadiusLabel);
    brushControlLayout->addStretch();
    brushControlLayout->addWidget(decreaseBrushButton);
    brushControlLayout->addSpacing(10);
    brushControlLayout->addWidget(brushValueLabel);
    brushControlLayout->addSpacing(10);
    brushControlLayout->addWidget(increaseBrushButton);
    brushControlLayout->addStretch();

    // === Middle layout to hold and center the segment button ===
    QHBoxLayout *segmentButtonLayout = new QHBoxLayout;
    segmentButtonLayout->addStretch(); // push down
    segmentButtonLayout->addWidget(segmentButton);
    segmentButtonLayout->addStretch(); // push up

    // Right sidebar layout
    QVBoxLayout *rightPanel = new QVBoxLayout;
    rightPanel->setAlignment(Qt::AlignTop);
    rightPanel->addWidget(manualSegLabel);
    rightPanel->addSpacing(20);
    rightPanel->addLayout(boneButtonLayout);
    rightPanel->addSpacing(100);
    rightPanel->addLayout(segmentButtonLayout);
    rightPanel->addSpacing(100);
    rightPanel->addLayout(outputButtonLayout);
    rightPanel->addSpacing(100);
    rightPanel->addLayout(brushControlLayout);
    //rightPanel->addStretch();  // push remaining space to the bottom
    undoButton = new QPushButton("Undo", this);
    //undoButton->setFixedHeight(40);
    undoButton->setFixedSize(70, 30);
    undoButton->setStyleSheet(unselectedStyle);
    undoButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QHBoxLayout* undoButtonLayout = new QHBoxLayout;
    undoButtonLayout->addStretch();            // left spacer
    undoButtonLayout->addWidget(undoButton);   // the button
    undoButtonLayout->addStretch();            // right spacer
    rightPanel->addSpacing(5);  // Optional spacing between brush and undo
    //rightPanel->addWidget(undoButton);
    rightPanel->addLayout(undoButtonLayout);
    undoButton->setChecked(true);
    //rightPanel->addStretch();

    // Sidebar container to ensure full height
    QWidget *sidebarWidget = new QWidget(this);
    sidebarWidget->setLayout(rightPanel);
    sidebarWidget->setStyleSheet("background-color: black;");  // Full dark background
    sidebarWidget->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);

    // Final layout
    //    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    //    mainLayout->addLayout(gridLayout, 3);       // large area for VTK views
    //    mainLayout->addWidget(sidebarWidget, 1);    // sidebar on the right
    //    setLayout(mainLayout);

    QHBoxLayout *sideBarLayout = new QHBoxLayout;
    sideBarLayout->addWidget(sidebarWidget);
    this->setLayout(sideBarLayout);

    //    connect(increaseBrushButton, &QPushButton::clicked, this, &ManualSegUI::increaseBrushRadius);
    //    connect(decreaseBrushButton, &QPushButton::clicked, this, &ManualSegUI::decreaseBrushRadius);

    //        connect(femurButton, &QPushButton::clicked, [=]() {
    //            tibiaButton->setChecked(false);
    //        });
    //        connect(tibiaButton, &QPushButton::clicked, [=]() {
    //            femurButton->setChecked(false);
    //        });

    connect(manualOutput, &QPushButton::clicked, [=]() {
        aiOutput->setChecked(false);
    });
    connect(aiOutput, &QPushButton::clicked, [=]() {
        manualOutput->setChecked(false);
    });

    // Initialize label text with default radius
    //updateBrushRadiusLabel();
}

void ManualSegUI::increaseBrushRadius()
{
    brushRadius += 1;
    updateBrushRadiusLabel();
}

void ManualSegUI::decreaseBrushRadius()
{
    if (brushRadius > 1) {
        brushRadius -= 1;
        updateBrushRadiusLabel();
    }
}

void ManualSegUI::updateBrushRadiusLabel()
{
    brushValueLabel->setText(QString("%1 mm").arg(brushRadius));
}

void ManualSegUI::loadDICOMData(const QString& folderPath)
{
    //    // Step 1: Setup the DICOM reader
    //    reader = vtkSmartPointer<vtkDICOMImageReader>::New();
    //    reader->SetDirectoryName(folderPath.toStdString().c_str());
    //    reader->Update();

    //    // Step 2: Get center of volume
    //    double bounds[6];
    //    reader->GetOutput()->GetBounds(bounds);
    //    double center[3] = {
    //        (bounds[0] + bounds[1]) / 2.0,
    //        (bounds[2] + bounds[3]) / 2.0,
    //        (bounds[4] + bounds[5]) / 2.0
    //    };

    //    // Step 3: Lambda to setup MPR view
    //    auto setupResliceView = [&](const double orientation[3][3],
    //            QVTKOpenGLNativeWidget* widget,
    //            vtkSmartPointer<vtkRenderer>& renderer)
    //    {
    //        vtkSmartPointer<vtkImageReslice> reslice = vtkSmartPointer<vtkImageReslice>::New();
    //        reslice->SetInputConnection(reader->GetOutputPort());
    //        reslice->SetOutputDimensionality(2);

    //        vtkSmartPointer<vtkMatrix4x4> resliceAxes = vtkSmartPointer<vtkMatrix4x4>::New();
    //        for (int i = 0; i < 3; ++i)
    //            for (int j = 0; j < 3; ++j)
    //                resliceAxes->SetElement(i, j, orientation[i][j]);
    //        resliceAxes->SetElement(0, 3, center[0]);
    //        resliceAxes->SetElement(1, 3, center[1]);
    //        resliceAxes->SetElement(2, 3, center[2]);
    //        resliceAxes->SetElement(3, 3, 1.0);

    //        reslice->SetResliceAxes(resliceAxes);
    //        reslice->SetInterpolationModeToLinear();

    //        vtkSmartPointer<vtkImageMapToWindowLevelColors> colorMap =
    //                vtkSmartPointer<vtkImageMapToWindowLevelColors>::New();
    //        colorMap->SetInputConnection(reslice->GetOutputPort());
    //        colorMap->SetWindow(1500);  // wider for better bone/soft-tissue separation
    //        colorMap->SetLevel(500);    // center for bone range

    //        vtkSmartPointer<vtkImageActor> actor = vtkSmartPointer<vtkImageActor>::New();
    //        actor->GetMapper()->SetInputConnection(colorMap->GetOutputPort());

    //        renderer = vtkSmartPointer<vtkRenderer>::New();
    //        renderer->AddActor(actor);
    //        renderer->SetBackground(0.0, 0.0, 0.0); // black background
    //        renderer->ResetCamera();

    //        widget->GetRenderWindow()->AddRenderer(renderer);
    //        widget->GetRenderWindow()->Render();
    //    };

    //    // Step 4: Orientation matrices
    //    const double axial[3][3] = {
    //        {1, 0, 0},
    //        {0, 1, 0},
    //        {0, 0, 1}
    //    };
    //    const double coronal[3][3] = {
    //        {1, 0, 0},
    //        {0, 0, 1},
    //        {0,-1, 0}
    //    };
    //    const double sagittal[3][3] = {
    //        {0, 0, 1},
    //        {1, 0, 0},
    //        {0,-1, 0}
    //    };

    //    // Step 5: Setup MPR views
    //    //setupResliceView(axial, transverseView, axialRenderer);
    //    //setupResliceView(coronal, coronalView, coronalRenderer);
    //    //setupResliceView(sagittal, sagittalView, sagittalRenderer);

    //    // Step 6: Volume rendering (whole bone in grayscale)
    //    vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper> volumeMapper = vtkSmartPointer<vtkOpenGLGPUVolumeRayCastMapper>::New();
    //    volumeMapper->SetInputConnection(reader->GetOutputPort());

    //    vtkSmartPointer<vtkColorTransferFunction> colorFunction = vtkSmartPointer<vtkColorTransferFunction>::New();
    //    colorFunction->AddRGBPoint(0, 0.0, 0.0, 0.0);       // background
    //    colorFunction->AddRGBPoint(200, 0.8, 0.8, 0.8);     // soft tissue
    //    colorFunction->AddRGBPoint(400, 1.0, 1.0, 1.0);     // bone white

    //    vtkSmartPointer<vtkPiecewiseFunction> opacityFunction = vtkSmartPointer<vtkPiecewiseFunction>::New();
    //    opacityFunction->AddPoint(0, 0.0);
    //    opacityFunction->AddPoint(200, 0.05);  // soft tissue faint
    //    opacityFunction->AddPoint(400, 1.0);   // bone strong

    //    vtkSmartPointer<vtkVolumeProperty> volumeProperty = vtkSmartPointer<vtkVolumeProperty>::New();
    //    volumeProperty->SetColor(colorFunction);
    //    volumeProperty->SetScalarOpacity(opacityFunction);
    //    volumeProperty->SetInterpolationTypeToLinear();
    //    volumeProperty->ShadeOff();

    //    vtkSmartPointer<vtkVolume> volume = vtkSmartPointer<vtkVolume>::New();
    //    volume->SetMapper(volumeMapper);
    //    volume->SetProperty(volumeProperty);

    //    render3DRenderer = vtkSmartPointer<vtkRenderer>::New();
    //    render3DRenderer->AddVolume(volume);
    //    render3DRenderer->SetBackground(0.1, 0.1, 0.1); // dark gray
    //    render3DRenderer->ResetCamera();

    //    render3DView->GetRenderWindow()->AddRenderer(render3DRenderer);
    //    render3DView->GetRenderWindow()->Render();
}
