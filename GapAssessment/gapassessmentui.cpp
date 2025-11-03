#include "gapassessmentui.h"

GapAssessmentUI::GapAssessmentUI(QWidget *parent) : QWidget(parent)
{
    SPDLOG_INFO("Gap Assesssment Left Side Panel");

    m_objBoneTracking = new BoneTracking ();

    //Left side STL and label layout
    m_qlabelM= new QLabel("M");
    m_qlabelM->setObjectName("labelMLGreen");
    m_qlabelMVal = new QLabel("0 ");
    m_qlabelMVal->setObjectName("label_VarValValue");
    m_qlabelMVal->setMinimumWidth(80);
    m_qlabelMVal->setMinimumHeight(30);
    m_qlabelMVal->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_qlabelMLaxity = new QLabel("Laxity");
    m_qlabelMGreenRect = new QLabel();
    m_qlabelMGreenRect->setObjectName("labelMLGreenRect");
    m_qlabelMGreenRect->setMinimumWidth(80);
    QVBoxLayout *m_qvblLabelM = new QVBoxLayout;
    m_qvblLabelM->setSpacing(10);
    m_qvblLabelM->addWidget(m_qlabelM, 0, Qt::AlignCenter);
    m_qvblLabelM->addWidget(m_qlabelMVal, 0, Qt::AlignCenter);
    m_qvblLabelM->addWidget(m_qlabelMLaxity, 0, Qt::AlignCenter);
    m_qvblLabelM->addWidget(m_qlabelMGreenRect, 0, Qt::AlignCenter);

    m_qlabelL= new QLabel("L");
    m_qlabelL->setObjectName("labelMLGreen");
    m_qlabelLVal = new QLabel("0 ");
    m_qlabelLVal->setObjectName("label_VarValValue");
    m_qlabelLVal->setMinimumWidth(80);
    m_qlabelLVal->setMinimumHeight(30);
    m_qlabelLVal->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_qlabelLLaxity = new QLabel("Laxity");
    m_qlabelLGreenRect = new QLabel();
    m_qlabelLGreenRect->setObjectName("labelMLGreenRect");
    m_qlabelLGreenRect->setMinimumWidth(80);
    QVBoxLayout *m_qvblLabelL = new QVBoxLayout;
    m_qvblLabelL->setSpacing(10);
    m_qvblLabelL->addWidget(m_qlabelL, 0, Qt::AlignCenter);
    m_qvblLabelL->addWidget(m_qlabelLVal, 0, Qt::AlignCenter);
    m_qvblLabelL->addWidget(m_qlabelLLaxity, 0, Qt::AlignCenter);
    m_qvblLabelL->addWidget(m_qlabelLGreenRect, 0, Qt::AlignCenter);

    m_qlVarValL= new QLabel("Angle");
    m_qlVarValL->setContentsMargins(15,0,15,0);
    m_qlVarValL->setObjectName("label_VarValValue");
    m_qlVarValL->setMinimumWidth(80);
    m_qlVarValL->setMinimumHeight(30);
    m_qlVarValL->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_qlVarValLVal = new QLabel("0.0\302\260");
    m_qlVarValLVal->setContentsMargins(15,0,15,0);
    QHBoxLayout *m_qhbAngleLeft = new QHBoxLayout;
    m_qhbAngleLeft->setSpacing(10);
    m_qhbAngleLeft->addWidget(m_qlVarValL, 0, Qt::AlignRight);
    m_qhbAngleLeft->addWidget(m_qlVarValLVal, 0, Qt::AlignLeft);

//    m_qlVarValRes= new QLabel("Resection Depth");
//    m_qlVarValRes->setContentsMargins(15,0,15,0);
//    m_qlVarValRes->setObjectName("label_VarValValue");
//    m_qlVarValRes->setMinimumWidth(80);
//    m_qlVarValRes->setMinimumHeight(30);
//    m_qlVarValRes->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
//    m_qlVarValResVal = new QLabel("10.0 ");
//    m_qlVarValResVal->setContentsMargins(15,0,15,0);
//    QHBoxLayout *m_qhbResDepth = new QHBoxLayout;
//    m_qhbResDepth->setSpacing(10);
//    m_qhbResDepth->addWidget(m_qlVarValRes, 0, Qt::AlignRight);
//    m_qhbResDepth->addWidget(m_qlVarValResVal, 0, Qt::AlignLeft);

    //ROM Layout
    m_qvbgraphLayout= new QVBoxLayout;
    m_qhbsecondLayout= new QHBoxLayout;
    m_qglGraphGrid= new QGridLayout;
    m_qglGraphGrid->setSpacing(0);
    m_qglGraphGrid->setContentsMargins(0, 0, 0, 0);

    // max felx ext values. (not used)
    m_qlabelExtGraph= new QLabel("Exten");
    m_qlabelFlexGraph= new QLabel("Flex");
    m_qlabelExtGraphVal= new QLabel("0.0\302\260");
    m_qlabelExtGraphVal->setObjectName("label_VarValValue");
    m_qlabelFlexGraphVal= new QLabel("0.0\302\260");
    m_qlabelFlexGraphVal->setObjectName("label_VarValValue");

    // rom angle
    m_qlabelAngle = new QLabel("Angle");
    m_qlabelAngle->setObjectName("label_VarValValue");
    m_qlabelAngle->setMinimumWidth(80);
    m_qlabelAngle->setMinimumHeight(30);
    m_qlabelAngle->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_qlabelAngleVal =  new  QLabel("0.0\302\260");

    m_qhbsecondLayout->setSpacing(20);
    m_qhbsecondLayout->addWidget(m_qlabelAngle);
    m_qhbsecondLayout->addWidget(m_qlabelAngleVal);

    //vtk widget for showing the graph
    m_qvtkgraphWidget = new QVTKOpenGLWidget;
    m_qvtkgraphWidget->setMinimumSize(QSize(500, 420));

    m_qvtkBoneTrackingWidget = new QVTKOpenGLWidget ();
    m_qvtkBoneTrackingWidget->SetRenderWindow(m_objBoneTracking->m_qvtkRendererWin);
    m_qvtkBoneTrackingWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_qvtkBoneTrackingWidget->setMinimumSize(500, 700);

    QWidget* container = new QWidget();
    container->setLayout(new QVBoxLayout());
    container->layout()->addWidget(m_qvtkBoneTrackingWidget);

    m_qglLeftGrid= new QGridLayout;
    m_qglLeftGrid->setContentsMargins(0, 0, 0, 0);
    m_qglLeftGrid->addLayout(m_qhbAngleLeft,0,1,1,1,Qt::AlignTop);
    m_qglLeftGrid->addLayout(m_qvblLabelM,2,0,1,1,Qt::AlignLeft | Qt::AlignVCenter);
    m_qglLeftGrid->addWidget(container,1,1,3,1,Qt::AlignCenter);
    m_qglLeftGrid->addLayout(m_qvblLabelL,2,2,1,1,Qt::AlignRight | Qt::AlignVCenter);
//    m_qglLeftGrid->addLayout(m_qhbResDepth,4,1,1,1,Qt::AlignBottom);

    m_qglGraphGrid->addLayout(m_qhbsecondLayout,0,0,1,1,Qt::AlignLeft | Qt::AlignTop);
    m_qglGraphGrid->addWidget(m_qvtkgraphWidget,1,0,1,1,Qt::AlignCenter | Qt::AlignTop);



    //Right Bottom Layout
    m_qlabelBoneImgLeft = new QLabel;
    QPixmap image1(":/resources/icons/Lateral_Flexion-removebg-preview.png");
    m_qlabelBoneImgLeft->setPixmap(image1);
    m_qlabelBoneImgLeft->setScaledContents(true);
    m_qlabelBoneImgLeft->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    m_qlabelBoneImgLeft->setAlignment(Qt::AlignCenter);

    // native deformity grid
    m_qlabelNativeDef = new QLabel("Native Deformity");
    m_qlabelNativeDef->setObjectName("labelMLGreen");
    m_qlabelVarusLeft = new QLabel("Varus");
    m_qlabelVarusLeft->setObjectName("label_VarValValue");
    m_qlabelVarusLeft->setMinimumWidth(80);
    m_qlabelVarusLeft->setMaximumHeight(30);
    m_qlabelVarusLeftVal = new QLabel("0.0\302\260");
    m_qlabelAngleLeft = new QLabel("Angle");
    m_qlabelAngleLeft->setObjectName("label_VarValValue");
    m_qlabelAngleLeft->setMinimumWidth(80);
    m_qlabelAngleLeft->setMaximumHeight(30);
    m_qlabelAngleLeftVal = new QLabel("0.0\302\260");


    // flexion laxity grid
    m_qlabelFlexionLax = new QLabel("Extension Laxity");
    m_qlabelFlexionLax->setObjectName("labelMLGreen");
    m_qlabelMedialLeft = new QLabel("Medial");
    m_qlabelMedialLeft->setObjectName("label_VarValValue");
    m_qlabelMedialLeft->setMinimumWidth(80);
    m_qlabelMedialLeft->setMaximumHeight(30);
    m_qlabelMedialLeftVal = new QLabel("0 ");
    m_qlabelLateralLeft = new QLabel("Lateral");
    m_qlabelLateralLeft->setObjectName("label_VarValValue");
    m_qlabelLateralLeft->setMinimumWidth(80);
    m_qlabelLateralLeft->setMaximumHeight(30);
    m_qlabelLateralLeftVal = new QLabel("0 ");


    m_qlabelBoneImgRight = new QLabel;
    QPixmap image2(":/resources/icons/Lateral_View-removebg-preview.png");
    m_qlabelBoneImgRight->setPixmap(image2);
    m_qlabelBoneImgRight->setScaledContents(true);
    m_qlabelBoneImgRight->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    m_qlabelBoneImgRight->setAlignment(Qt::AlignCenter);



    // corrected deformity grid
    m_qlabelCorrectedDef = new QLabel("Correctable Deformity");
    m_qlabelCorrectedDef->setObjectName("labelMLGreen");
    m_qlabelVarusRight = new QLabel("Varus");
    m_qlabelVarusRight->setObjectName("label_VarValValue");
    m_qlabelVarusRight->setMinimumWidth(80);
    m_qlabelVarusRight->setMaximumHeight(30);
    m_qlabelVarusRightVal = new QLabel("0.0\302\260");
    m_qlabelAngleRight = new QLabel("Angle");
    m_qlabelAngleRight->setObjectName("label_VarValValue");
    m_qlabelAngleRight->setMinimumWidth(80);
    m_qlabelAngleRight->setMaximumHeight(30);
    m_qlabelAngleRightVal = new QLabel("0.0\302\260");

    // extension laxity
    m_qlabelExtensionLax = new QLabel("Flexion Laxity");
    m_qlabelExtensionLax->setObjectName("labelMLGreen");
    m_qlabelMedialRight = new QLabel("Medial");
    m_qlabelMedialRight->setObjectName("label_VarValValue");
    m_qlabelMedialRight->setMinimumWidth(80);
    m_qlabelMedialRight->setMaximumHeight(30);
    m_qlabelMedialRightVal = new QLabel("0 ");
    m_qlabelLateralRight = new QLabel("Lateral");
    m_qlabelLateralRight->setObjectName("label_VarValValue");
    m_qlabelLateralRight->setMinimumWidth(80);
    m_qlabelLateralRight->setMaximumHeight(30);
    m_qlabelLateralRightVal = new QLabel("0 ");


    m_qglRightBottom= new QGridLayout;
    m_qglRightBottom->setContentsMargins(0, 0, 0, 0);
    m_qglRightBottom->setHorizontalSpacing(20);
    m_qglRightBottom->addWidget(m_qlabelBoneImgLeft,1,0,5,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelNativeDef,0,1,1,2,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelVarusLeft,1,1,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelAngleLeft,2,1,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelVarusLeftVal,1,2,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelAngleLeftVal,2,2,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelFlexionLax,3,1,1,2,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelMedialLeft,4,1,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelLateralLeft,5,1,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelMedialLeftVal,4,2,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelLateralLeftVal,5,2,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelBoneImgRight,1,4,5,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelCorrectedDef,0,5,1,2,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelVarusRight,1,5,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelAngleRight,2,5,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelVarusRightVal,1,6,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelAngleRightVal,2,6,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelExtensionLax,3,5,1,2,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelMedialRight,4,5,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelLateralRight,5,5,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelMedialRightVal,4,6,1,1,Qt::AlignLeft);
    m_qglRightBottom->addWidget(m_qlabelLateralRightVal,5,6,1,1,Qt::AlignLeft);

    QWidget *m_qwRightBottom = new QWidget();
    m_qwRightBottom->setFixedSize(600,300);
    m_qwRightBottom->setLayout(m_qglRightBottom);

    QVBoxLayout *q_vblayout = new QVBoxLayout;
    q_vblayout->addLayout(m_qglGraphGrid, Qt::AlignCenter);
    q_vblayout->addWidget(m_qwRightBottom, Qt::AlignTop);

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->setSpacing(10);
    mainLayout->addLayout(m_qglLeftGrid, Qt::AlignCenter);
    mainLayout->addLayout(q_vblayout, Qt::AlignTop);

    this->setLayout(mainLayout);

    // Create a render window for ROM
    m_qvtkgraphWidget->SetRenderWindow(m_pvtkRenderWin);
    m_pvtkRenderWin->AddRenderer(m_pvtkRenderer);
    //        m_pvtkRenderWin->GetInteractor()->SetInteractorStyle(nullptr);

    drawROMoutline(); // draw outline first
    DrawROMUI(); // draw color segments second


    startRenderingTimerGA_UI = new QTimer(this);
    connect(startRenderingTimerGA_UI, &QTimer::timeout, this, &GapAssessmentUI::updateRender);
    startRenderingTimerGA_UI->setInterval(5); // 5 ms



}


void GapAssessmentUI::DrawROMUI()
{

    SPDLOG_INFO("DrawROMUI");
    // Define the grid dimensions (X, Y, Z)
    int dims[3] = {2, 180+1, 1};  // 2 rows, 16 columns, 1 layer (2D grid in 3D space)

    romGrid->SetDimensions(dims);

    // Create points
    vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();

    // Arc parameters
    double baseRadius = 10.0;  // Base radius of the arc
    double startAngle = 0.0; // Start angle in degrees
    double endAngle = -180.0;  // End angle in degrees
    double angleStep = (endAngle - startAngle) / (dims[1] - 1); // Larger step = bigger cells
    double rowSpacing = 8.0; // Increased row spacing for larger cells

    // Generate grid points in an arc shape
    for (int j = 0; j < dims[1]; j++) { // Loop over Y-dimension (columns)
        double theta = startAngle + j * angleStep; // Compute current angle
        double thetaRad = vtkMath::RadiansFromDegrees(theta); // Convert to radians

        for (int i = 0; i < dims[0]; i++) { // Loop over X-dimension (rows)
            double r = baseRadius + (i * rowSpacing); // Spread rows outward
            double x = -r * cos(thetaRad);
            double y = r * sin(thetaRad);//flip the arc
            double z = 0.0; // Keep it flat

            points->InsertNextPoint(x, y, z);
        }
    }

    // Assign points to the structured grid
    romGrid->SetPoints(points);

    /*long long*/ numberOfCells =romGrid->GetNumberOfCells();
    cellValues->SetNumberOfTuples(romGrid->GetNumberOfCells());

    qDebug()<<" numberOfCells"<<numberOfCells;
    for (size_t i = 0; i < numberOfCells; ++i)
    {
        cellValues->SetValue(i,0);
    }

    romGrid->GetCellData()->SetScalars(cellValues);

    // Convert the structured grid to polydata (for visualization)
    vtkSmartPointer<vtkStructuredGridGeometryFilter> geometryFilter = vtkSmartPointer<vtkStructuredGridGeometryFilter>::New();
    geometryFilter->SetInputData(romGrid);
    geometryFilter->Update();

    // Mapper
    vtkSmartPointer<vtkNamedColors> colors = vtkSmartPointer<vtkNamedColors>::New();
    lut->SetNumberOfTableValues(numberOfCells);
    lut->Build();
    lut->SetTableValue(0, 0.2, 0.2, 0.2);//set fill color Grey
    lut->SetTableValue(30, colors->GetColor4d("Green").GetData());// cell with value 20 takes yellow color

    ROMmapper->SetInputConnection(geometryFilter->GetOutputPort());
    ROMmapper->SetScalarModeToUseCellData();
    ROMmapper->ScalarVisibilityOn();
    ROMmapper->SetLookupTable(lut);
    ROMmapper->SetScalarRange(0, 100); // Make sure this range includes all scalar values

    fillActor->SetMapper(ROMmapper);
    fillActor->SetPosition(0,0,0);
    fillActor->GetProperty()->SetRepresentationToSurface(); // Set representation to surface
    fillActor->GetProperty()->EdgeVisibilityOff();

    m_pvtkRenderer->AddActor(fillActor);

}


// colored region --> hip center zero degree, maximum extension = 180 degree
void GapAssessmentUI::colorROMgrid(double targetAngle)
{
    SPDLOG_INFO("colorROMgrid");
    m_flexExtCurrentVal = targetAngle;

    // change label for current angle
//    m_qlabelAngleVal->setText(QString::number(targetAngle, 'f', 2));
    double displayAngle = (targetAngle < -30.0) ? -30.0 : targetAngle;
        m_qlabelAngleVal->setText(QString::number(displayAngle, 'f', 2));


    int dims[3] = {2, 180+1, 1};
    double startAngle = 0.0; // Start angle in degrees
    double endAngle = -180.0;  // End angle in degrees

    targetAngle = -(targetAngle);

    double angleStep = (endAngle - startAngle) / (dims[1] - 1); // Larger step = bigger cells

    int targetColumn = static_cast<int>((targetAngle - startAngle) / angleStep + 0.5); // +0.5 for rounding

    int targetRow = 0; // Always 0, since only 1 cell in row-direction

    int cellId = targetRow * (dims[1] - 1) + targetColumn;

    // First, reset all cell values to 0 (or your default value)
    for (vtkIdType i = 0; i < numberOfCells; ++i)
    {
        cellValues->SetValue(i, 0);  // Reset color
    }

    for (vtkIdType i = 0; i < numberOfCells; ++i)
    {
        if (i <= cellId)
            cellValues->SetValue(i, 30);  // Yellow region (now: inactive)
        else
            cellValues->SetValue(i, 0);   // Grey region (now: active)
    }

    cellValues->Modified();
}

void GapAssessmentUI::slotVarusValgusAngle(double angle, std::string type)
{

    m_varValCurrentVal = angle;
    m_varValCurrentType = QString::fromStdString(type);

//    if (m_flexExtCurrentVal <= 90)
//    {
        m_qlVarValL->setText(m_varValCurrentType);
        m_qlVarValLVal->setText(QString::number(m_varValCurrentVal, 'f', 2));
//    }
//    else {
//         m_qlVarValL->setText(m_varValCurrentType);
//        m_qlVarValLVal->setText(QString::number(180 - m_varValCurrentVal, 'f', 2));
//    }

}

void GapAssessmentUI::slotItemSelected(int currentItem)
{
    SPDLOG_INFO("slotItemSelected - {}", currentItem);
    m_currentItem = currentItem;
	QString currentItemText = "";
    switch(currentItem){
    case 0:{
        currentItemText = "Native Deformity";
        break;
    }
    case 1:{
        currentItemText = "Corrected Deformity";
        break;
    }
    case 2:{
        currentItemText = "Extension Laxity";
        break;
    }
    case 3:{
        currentItemText = "Flexion Laxity";
        break;
    }
    }
    eventlogger->info("InitialGapAssessment - {}",  currentItemText.toStdString());
    eventlogger->flush();
}

void GapAssessmentUI::slotItemSelectedFinal(int currentItem)
{
    SPDLOG_INFO("slotItemSelectedFinal - {}", currentItem);
    m_currentItemFinal = currentItem;
}

void GapAssessmentUI::slotHideTable()
{
    SPDLOG_INFO("slotHideTable");
    // native deformity grid
    m_qlabelNativeDef->setVisible(false);
    m_qlabelVarusLeft->setVisible(false);
    m_qlabelVarusLeftVal->setVisible(false);
    m_qlabelAngleLeft->setVisible(false);
    m_qlabelAngleLeftVal->setVisible(false);

    // corrected deformity grid
    m_qlabelCorrectedDef->setVisible(false);
    m_qlabelVarusRight->setVisible(false);
    m_qlabelVarusRightVal->setVisible(false);
    m_qlabelAngleRight->setVisible(false);
    m_qlabelAngleRightVal->setVisible(false);
}

void GapAssessmentUI::slotShowTable()
{
    SPDLOG_INFO("slotShowTable");
    // native deformity grid
    m_qlabelNativeDef->setVisible(true);
    m_qlabelVarusLeft->setVisible(true);
    m_qlabelVarusLeftVal->setVisible(true);
    m_qlabelAngleLeft->setVisible(true);
    m_qlabelAngleLeftVal->setVisible(true);

    // corrected deformity grid
    m_qlabelCorrectedDef->setVisible(true);
    m_qlabelVarusRight->setVisible(true);
    m_qlabelVarusRightVal->setVisible(true);
    m_qlabelAngleRight->setVisible(true);
    m_qlabelAngleRightVal->setVisible(true);
}

void GapAssessmentUI::slotSelKnee(const QString qstrSelKnee)
{
    SPDLOG_INFO("slotSelKnee - {}", qstrSelKnee.toUtf8().constData());
    qDebug()<<"slotSelKnee in gapassmui"<<qstrSelKnee;
    m_objBoneTracking->m_objCalculationsWorker->m_objCalculations->kneeSide = qstrSelKnee;

    if(qstrSelKnee == "R")
    {
        m_qlabelM->setText("L");
        m_qlabelL->setText("M");
    }
    else
    {
        m_qlabelM->setText("M");
        m_qlabelL->setText("L");
    }
}

void GapAssessmentUI::oncaptureboolchange()
{
    SPDLOG_INFO("oncaptureboolchange");
    m_bool_changed = false;
}


void GapAssessmentUI::slotLaxity(double med, double lat)
{
    SPDLOG_INFO("slotLaxity - medial:{}, lateral:{}", med, lat);
    m_medLaxity = med;
    m_latLaxity = lat;

    m_qlabelMVal->setText(QString::number(med, 'f', 2));
    m_qlabelLVal->setText(QString::number(lat, 'f', 2));

    if(m_latLaxity >= 0)
    {
        m_qlabelLGreenRect->setMinimumHeight(m_latLaxity*10);
    }
    if(m_medLaxity >= 0)
    {
        m_qlabelMGreenRect->setMinimumHeight(m_medLaxity*10);
    }


}

void GapAssessmentUI::onCaptureClickedInitialGap()
{
    SPDLOG_INFO("onCaptureClickedInitialGap");
    qDebug()<< " onCaptureClickedInitialGap ";
    m_bool_changed = true;
    emit resetTransformsinBalancing();


        if(m_currentItem == 0)
        {
            m_varus_deg = m_varValCurrentVal;
            m_flexion_angle = m_flexExtCurrentVal;

            m_qlabelVarusLeft->setText(m_varValCurrentType);
            m_qlabelVarusLeftVal->setText(QString::number(m_varValCurrentVal, 'f', 2));
            m_qlabelAngleLeftVal->setText(QString::number(m_flexExtCurrentVal, 'f', 2));


            if(m_varValCurrentType == "Valgus"){
             CommonStorage::instance().setValues_native_deformity(m_varus_deg , m_flexion_angle);
             CommonStorage::instance().setValues_tibia_deformity(m_varus_deg , m_flexion_angle);
            }else{
            CommonStorage::instance().setValues_native_deformity(m_varus_deg , m_flexion_angle);
            CommonStorage::instance().setValues_tibia_deformity(m_varus_deg , m_flexion_angle);
}

            CommonStorage::instance().setVarusValgusTypeFemur(m_varValCurrentType);
            CommonStorage::instance().setVarusValgusTypeTibia(m_varValCurrentType);



        }

        // correctable deformity
        else if (m_currentItem == 1)
        {


            m_varus_deg_corrected = m_varValCurrentVal;
            m_flexion_angle_corrected = m_flexExtCurrentVal;

            m_qlabelVarusRight->setText(m_varValCurrentType);
            m_qlabelVarusRightVal->setText(QString::number(m_varValCurrentVal, 'f', 2));
            m_qlabelAngleRightVal->setText(QString::number(m_flexExtCurrentVal, 'f', 2));

            CommonStorage::instance().setValues_corrected_deformity(m_varus_deg_corrected ,m_flexion_angle_corrected );
        }

        // extension laxity
        else if (m_currentItem == 2)
        {
            tibiaExtension = alignSTLtib;
            //        WriteMatrixToFile(tibiaExtension, "extension");

    //        m_varus_deg = m_varValCurrentVal;
            qDebug()<<" uncomment this --------- <<--------------------------";
            m_medial_laxity = m_medLaxity;
            m_lateral_laxity = m_latLaxity;
            m_qlabelMedialLeftVal->setText(QString::number(m_medLaxity, 'f', 2));
            m_qlabelLateralLeftVal->setText(QString::number(m_latLaxity, 'f', 2));

            CommonStorage::instance().setValues_extension_laxity(m_medial_laxity , m_lateral_laxity);
        }

        // flexion laxity
        else
        {
            tibiaFlexion = alignSTLtib;
            //        WriteMatrixToFile(tibiaFlexion, "flexion");

            m_medial_laxity_flex = m_medLaxity;
            m_lateral_laxity_flex = m_latLaxity;
            m_qlabelMedialRightVal->setText(QString::number(m_medLaxity, 'f', 2));
            m_qlabelLateralRightVal->setText(QString::number(m_latLaxity, 'f', 2));

            CommonStorage::instance().setValues_flexion_laxity(m_medial_laxity_flex , m_lateral_laxity_flex);
        }


        m_varus_deg       = std::round(m_varus_deg * 100.0) / 100.0;
        m_medial_laxity   = std::round(m_medial_laxity * 100.0) / 100.0;
        m_lateral_laxity  = std::round(m_lateral_laxity * 100.0) / 100.0;
        m_medial_laxity_flex   = std::round(m_medial_laxity_flex * 100.0) / 100.0;
        m_lateral_laxity_flex  = std::round(m_lateral_laxity_flex * 100.0) / 100.0;

        qDebug() << "reading sent"<<m_varus_deg<<m_medial_laxity<<m_lateral_laxity;

}


void GapAssessmentUI::onCaptureClickedFinalGap()
{
    SPDLOG_INFO("onCaptureClickedFinalGap");
    qDebug()<< " onCaptureClickedFinalGap ";


        // extension laxity
        if (m_currentItemFinal == 0)
        {
            tibiaExtension = alignSTLtib;

            m_medial_laxity_final = m_medLaxity;
            m_lateral_laxity_final = m_latLaxity;
            m_qlabelMedialLeftVal->setText(QString::number(m_medLaxity, 'f', 2));
            m_qlabelLateralLeftVal->setText(QString::number(m_latLaxity, 'f', 2));

            CommonStorage::instance().setValues_extension_laxity_finalgap(m_medial_laxity_final ,m_lateral_laxity_final);
        }
        // flexion laxity
        else
        {
            tibiaFlexion = alignSTLtib;

            m_medial_laxity_flex_final = m_medLaxity;
            m_lateral_laxity_flex_final = m_latLaxity;

            m_qlabelMedialRightVal->setText(QString::number(m_medLaxity, 'f', 2));
            m_qlabelLateralRightVal->setText(QString::number(m_latLaxity, 'f', 2));

            CommonStorage::instance().setValues_flexion_laxity_finalgap(m_medial_laxity_flex_final , m_lateral_laxity_flex_final);
	         emit signalCaptureFinalGap(); //call save to xml func;




        }
}

//added by athiyaman - 18/07/25
void GapAssessmentUI::slotPID(QString PID){
    patientID = PID;

    qDebug()<< " patientID in gapassmui"<<patientID;

    // Extract number part for internal use, e.g., P123 → 123
    QString numericPart;
    for (QChar ch : PID)
    {
        if (ch.isDigit())
            numericPart.append(ch);
    }
    double numericPID = numericPart.toDouble();
    //qDebug()<< " numericPID in gapassmui"<<numericPID;

    CommonStorage::instance().set_PID(numericPID);
}

//added by athiyaman - 18/07/25
//void GapAssessmentUI::slotFemResDepVal(
//    double femurMedDist,
//    double femurLatDist,
//    double femurMedPost,
//    double femurLatPost)
//{
//    m_resection_femur_medial_distal = femurMedDist;
//    m_resection_femur_lateral_distal = femurLatDist;
//    m_resection_femur_medial_posterior = femurMedPost;
//    m_resection_femur_lateral_posterior = femurLatPost;

//    CommonStorage::instance().setValues_femur_resection(m_resection_femur_medial_distal , m_resection_femur_lateral_distal,
//                                                        m_resection_femur_medial_posterior,m_resection_femur_lateral_posterior);

//    qDebug() << "resection femur values set in ss..";
//}

////added by athiyaman - 18/07/25
//void GapAssessmentUI::slotTibResDepVal(
//    double tibiaMedDist,
//    double tibiaLatDist)
//{
//    m_resection_tibia_medial = tibiaMedDist;
//    m_resection_tibia_lateral = tibiaLatDist;

//    CommonStorage::instance().setValues_tibia_resection(m_resection_tibia_medial,m_resection_tibia_lateral);

//    qDebug() << "resection tibia values set in ss..";
//}

//added by athiyaman - 18/07/25
void GapAssessmentUI::writeData()
{
    qDebug() << "-------Save Imageless surgery details to XML------";

    QMap<QString, QString> data;

    double patient_ID;
    patient_ID =   CommonStorage::instance().get_PID();
    qDebug() << "patient_ID in writeData"<<patient_ID;


    //athiyaman
    //    double nativeVarus, nativeAngle;
    //    CommonStorage::instance().getValues_native_deformity(nativeVarus, nativeAngle);
    //    qDebug() << "nativeVarus"<<nativeVarus<<nativeAngle;


    //    double correctedVarus, correctedAngle;
    //    CommonStorage::instance().getValues_corrected_deformity(correctedVarus, correctedAngle);
    //    qDebug() << "correctedVarus"<<correctedVarus<<correctedAngle;


    //    double preExtMedial, preExtLateral;
    //    CommonStorage::instance().getValues_extension_laxity(preExtMedial, preExtLateral);
    //    qDebug() << "preExtMedial"<<preExtMedial<<preExtLateral;

    //    double preFlexMedial, preFlexLateral;
    //    CommonStorage::instance().getValues_flexion_laxity(preFlexMedial, preFlexLateral);
    //    qDebug() << "preFlexMedial"<<preFlexMedial<<preFlexLateral;

    //    double femurMedDist, femurLatDist, femurMedPost, femurLatPost;
    //    CommonStorage::instance().getValues_resection_depth_femur(femurMedDist, femurLatDist, femurMedPost, femurLatPost);
    //    qDebug() << "femurMedDist"<<femurMedDist<<femurLatDist<<femurMedPost<<femurLatPost;

    //    double tibiaMed, tibiaLat;
    //    CommonStorage::instance().getValues_resection_depth_tibia(tibiaMed, tibiaLat);
    //    qDebug() << "tibiaMed"<<tibiaMed<<tibiaLat;

    //    double postExtMedial, postExtLateral;
    //    CommonStorage::instance().getValues_extension_laxity_finalgap(postExtMedial, postExtLateral);
    //    qDebug() << "postExtMedial"<<postExtMedial<<postExtLateral;

    //    double postFlexMedial, postFlexLateral;
    //    CommonStorage::instance().getValues_flexion_laxity_finalgap(postFlexMedial, postFlexLateral);
    //    qDebug() << "postFlexMedial"<<postFlexMedial<<postFlexLateral;


    //anagha
    double nativeVarus, nativeAngle;
    nativeVarus = CommonStorage::instance().get_native_varus();
    nativeAngle = CommonStorage::instance().get_native_angle();
    qDebug() << "nativeVarus"<<nativeVarus<<nativeAngle;

    double correctedVarus, correctedAngle;
    correctedVarus = CommonStorage::instance().get_corrected_varus();
    correctedAngle = CommonStorage::instance().get_corrected_angle();
    qDebug() << "correctedVarus"<<correctedVarus<<correctedAngle;

    double preExtMedial, preExtLateral;
    preExtMedial = CommonStorage::instance().get_ext_med();
    preExtLateral = CommonStorage::instance().get_ext_lat();
    qDebug() << "preExtMedial"<<preExtMedial<<preExtLateral;

    double preFlexMedial, preFlexLateral;
    preFlexMedial = CommonStorage::instance().get_flex_med();
    preFlexLateral = CommonStorage::instance().get_flex_lat();
    qDebug() << "preFlexMedial"<<preFlexMedial<<preFlexLateral;

    double femurMedDist, femurLatDist, femurMedPost, femurLatPost;
    femurMedDist = CommonStorage::instance().get_femur_med_distal_depth();
    femurLatDist = CommonStorage::instance().get_femur_lat_distal_depth();
    femurMedPost = CommonStorage::instance().get_femur_med_post_depth();
    femurLatPost = CommonStorage::instance().get_femur_lat_post_depth();
    qDebug() << "femur res depth"<<femurMedDist<<femurLatDist<<femurMedPost<<femurLatPost;

    double tibiaMed, tibiaLat;
    tibiaMed = CommonStorage::instance().get_tib_med_distal_depth();
    tibiaLat = CommonStorage::instance().get_tib_lat_distal_depth();
    qDebug() << "tibia res depth"<<tibiaMed<<tibiaLat;

    double postExtMedial, postExtLateral;
    postExtMedial = CommonStorage::instance().get_ext_med_final();
    postExtLateral = CommonStorage::instance().get_ext_lat_final();
    qDebug() << "postExtMedial"<<postExtMedial<<postExtLateral;

    double postFlexMedial, postFlexLateral;
    postFlexMedial = CommonStorage::instance().get_flex_med_final();
    postFlexLateral = CommonStorage::instance().get_flex_lat_final();
    qDebug() << "postFlexMedial"<<postFlexMedial<<postFlexLateral;

    // Create output directory if needed
    QString outputDir = QDir::currentPath() + "/SurgeryDetails/Imgless";
    QDir dir(outputDir);
    if (!dir.exists())
        dir.mkpath(".");

    // File name based on patient ID
    QString fileName = outputDir + QString("/%1.xml").arg(patient_ID);
    qDebug() << "XML file saved with patient_ID:" << patient_ID;

    // Write XML with proper order
    QDomDocument doc;
    QDomElement root = doc.createElement("ImagelessData");
    doc.appendChild(root);

    auto addElement = [&](const QString& key, const QString& value) {
        QDomElement element = doc.createElement(key);
        QDomText text = doc.createTextNode(value);
        element.appendChild(text);
        root.appendChild(element);
    };

    addElement("PatientID", QString::number(patient_ID));

    addElement("PreExtensionLaxityMedial", QString::number(preExtMedial, 'f', 2));
    addElement("PreExtensionLaxityLateral", QString::number(preExtLateral, 'f', 2));
    addElement("PreFlexionLaxityMedial", QString::number(preFlexMedial, 'f', 2));
    addElement("PreFlexionLaxityLateral", QString::number(preFlexLateral, 'f', 2));

    addElement("NativeDeformityVarus",  QString::number(nativeVarus, 'f', 2));
    addElement("NativeDeformityAngle", QString::number(nativeAngle, 'f', 2));
    addElement("CorrectableDeformityVarus", QString::number(correctedVarus, 'f', 2));
    addElement("CorrectableDeformityAngle", QString::number(correctedAngle, 'f', 2));

    addElement("ResectionDepthFemurMedialDistal", QString::number(femurMedDist, 'f', 2));
    addElement("ResectionDepthFemurLateralDistal", QString::number(femurLatDist, 'f', 2));
    addElement("ResectionDepthTibiaMedial", QString::number(tibiaMed, 'f', 2));
    addElement("ResectionDepthTibiaLateral", QString::number(tibiaLat, 'f', 2));
    addElement("ResectionDepthFemurMedialPosterior", QString::number(femurMedPost, 'f', 2));
    addElement("ResectionDepthFemurLateralPosterior", QString::number(femurLatPost, 'f', 2));

    addElement("PostExtensionLaxityMedial", QString::number(postExtMedial, 'f', 2));
    addElement("PostExtensionLaxityLateral", QString::number(postExtLateral, 'f', 2));
    addElement("PostFlexionLaxityMedial", QString::number(postFlexMedial, 'f', 2));
    addElement("PostFlexionLaxityLateral", QString::number(postFlexLateral, 'f', 2));

    // Save to file
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream stream(&file);
        stream << doc.toString(4); // Pretty print
        file.close();
        qDebug() << "XML saved to:" << fileName;
    }
    else
    {
        qWarning() << "Failed to open file for writing:" << fileName;
    }


    QStringList qstrFinalDetails;

    qstrFinalDetails.append(QString::number(patient_ID));
    qstrFinalDetails.append(QString::number(preExtMedial));
    qstrFinalDetails.append(QString::number(preExtLateral));
    qstrFinalDetails.append(QString::number(preFlexMedial));
    qstrFinalDetails.append(QString::number(preFlexLateral));
    qstrFinalDetails.append(QString::number(nativeVarus));
    qstrFinalDetails.append(QString::number(nativeAngle));
    qstrFinalDetails.append(QString::number(correctedVarus));
    qstrFinalDetails.append(QString::number(correctedAngle));
    qstrFinalDetails.append(QString::number(femurMedDist));
    qstrFinalDetails.append(QString::number(femurLatDist));
    qstrFinalDetails.append(QString::number(tibiaMed));
    qstrFinalDetails.append(QString::number(tibiaLat));
    qstrFinalDetails.append(QString::number(femurMedPost));
    qstrFinalDetails.append(QString::number(femurLatPost));
    qstrFinalDetails.append(QString::number(postExtMedial));
    qstrFinalDetails.append(QString::number(postExtLateral));
    qstrFinalDetails.append(QString::number(postFlexMedial));
    qstrFinalDetails.append(QString::number(postFlexLateral));

    emit signalSaveFinalDetails(qstrFinalDetails);
}								 



void GapAssessmentUI::drawROMoutline()
{
    SPDLOG_INFO("drawROMoutline");
    // draw lines in grid
    int dimsLInes[3] = {2, 18, 1};  // 2 rows, 18 columns, 1 layer (2D grid in 3D space)

    vtkSmartPointer<vtkStructuredGrid> structuredGridLine = vtkSmartPointer<vtkStructuredGrid>::New();
    structuredGridLine->SetDimensions(dimsLInes);

    vtkSmartPointer<vtkPoints> pointsLine = vtkSmartPointer<vtkPoints>::New();

    // Arc parameters
    double baseRadiusLine = 10.0;  // Base radius of the arc
    double startAngleLine = 0.0; // Start angle in degrees
    double endAngleLine = -180.0;  // End angle in degrees
    double angleStepLine = (endAngleLine - startAngleLine) / (dimsLInes[1] - 1); // Larger step = bigger cells
    double rowSpacingLine = 8.0; // Increased row spacing for larger cells

    // Generate grid points in an arc shape
    for (int j = 0; j < dimsLInes[1]; j++) { // Loop over Y-dimension (columns)
        double thetaL = startAngleLine + j * angleStepLine; // Compute current angle
        double thetaRadL = vtkMath::RadiansFromDegrees(thetaL); // Convert to radians

        for (int i = 0; i < dimsLInes[0]; i++) { // Loop over X-dimension (rows)
            double r = baseRadiusLine + (i * rowSpacingLine); // Spread rows outward
            double x = -r * cos(thetaRadL);
            double y = r * sin(thetaRadL);//flip the arc
            double z = 0.0; // Keep it flat

            pointsLine->InsertNextPoint(x, y, z);
        }
    }

    // Assign points to the structured grid
    structuredGridLine->SetPoints(pointsLine);

    // Convert the structured grid to polydata (for visualization)
    vtkSmartPointer<vtkStructuredGridGeometryFilter> geometryFilterL = vtkSmartPointer<vtkStructuredGridGeometryFilter>::New();
    geometryFilterL->SetInputData(structuredGridLine);
    geometryFilterL->Update();

    // Mapper
    vtkSmartPointer<vtkPolyDataMapper> mapperL = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapperL->SetInputConnection(geometryFilterL->GetOutputPort());

    outlineActor->SetMapper(mapperL);
    outlineActor->SetPosition(0,0,0);
    outlineActor->GetProperty()->SetRepresentationToSurface(); // Set representation to surface
    outlineActor->GetProperty()->SetEdgeColor(0.0, 0.0, 0.0);
    outlineActor->GetProperty()->EdgeVisibilityOn();
    outlineActor->GetProperty()->SetLineWidth(2);
    outlineActor->GetProperty()->SetColor(0,0,0);

    m_pvtkRenderer->AddActor(outlineActor);
}




void GapAssessmentUI::LoadBoneSTl()
{
    SPDLOG_INFO("LoadBoneSTl");
    vtkSmartPointer<vtkTransform> scale = vtkSmartPointer<vtkTransform>::New();
    scale->Scale(scaleFactor, scaleFactor, scaleFactor);


    //Read the STL Femur
    m_vtkstlReaderFemur->SetFileName(m_direc_femur.toStdString().c_str());
    m_vtkstlReaderFemur->Update();

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrixf= vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        //        std::cout << m_objBoneTracking->ptRegmatrixF.inverse().row(i)<<endl;
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrixf->SetElement(i, j, m_objBoneTracking->ptRegmatrixF.inverse()(i, j));
        }
    }

    vtkSmartPointer<vtkTransform> t1 = vtkSmartPointer<vtkTransform>::New();
    t1->Identity();
    t1->SetMatrix(newVtkMatrixf);

    vtkSmartPointer<vtkTransformPolyDataFilter> tf1 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    tf1->SetInputConnection(m_vtkstlReaderFemur->GetOutputPort());
    tf1->SetTransform(t1);
    tf1->Update();

    m_vtksmoothFilterFemur->SetInputConnection(tf1->GetOutputPort());
    m_vtksmoothFilterFemur->SetNumberOfIterations(50);   // Increase for more smoothing
    m_vtksmoothFilterFemur->SetRelaxationFactor(0.1);    // Controls how strong the smoothing is (0-1)
    m_vtksmoothFilterFemur->FeatureEdgeSmoothingOff();   // To avoid smoothing sharp edges
    m_vtksmoothFilterFemur->BoundarySmoothingOn();       // Smooth boundaries
    m_vtksmoothFilterFemur->Update();   // Apply the filter

    vtkSmartPointer<vtkTransformPolyDataFilter> transformFilterFemur = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    transformFilterFemur->SetTransform(scale);
    transformFilterFemur->SetInputConnection(m_vtksmoothFilterFemur->GetOutputPort());
    transformFilterFemur->Update();


    m_vtkmapperfemur->SetInputConnection(transformFilterFemur->GetOutputPort());
    m_vtkmapperfemur->ScalarVisibilityOff();
    m_vtkmapperfemur->Update();

    m_vtkfemurActor->SetMapper(m_vtkmapperfemur);


    //Read the STL Tibia
    m_vtkstlReaderTibia->SetFileName(m_direc_tibia.toStdString().c_str());
    m_vtkstlReaderTibia->Update();

    vtkSmartPointer<vtkMatrix4x4> newVtkMatrixt = vtkSmartPointer<vtkMatrix4x4>::New();
    for (int i = 0; i < 4; ++i)
    {
        //        std::cout << m_objBoneTracking->ptRegmatrixT.inverse().row(i)<<endl;
        for (int j = 0; j < 4; ++j)
        {
            newVtkMatrixt->SetElement(i, j, m_objBoneTracking->ptRegmatrixT.inverse()(i, j));
        }
    }

    vtkSmartPointer<vtkTransform> t2 = vtkSmartPointer<vtkTransform>::New();
    t2->Identity();
    t2->SetMatrix(newVtkMatrixt);

    vtkSmartPointer<vtkTransformPolyDataFilter> tf2 = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    tf2->SetInputConnection(m_vtkstlReaderTibia->GetOutputPort());
    tf2->SetTransform(t2);
    tf2->Update();


    m_vtksmoothFilterTibia->SetInputConnection(tf2->GetOutputPort());
    m_vtksmoothFilterTibia->SetNumberOfIterations(50);   // Increase for more smoothing
    m_vtksmoothFilterTibia->SetRelaxationFactor(0.1);    // Controls how strong the smoothing is (0-1)
    m_vtksmoothFilterTibia->FeatureEdgeSmoothingOff();   // To avoid smoothing sharp edges
    m_vtksmoothFilterTibia->BoundarySmoothingOn();       // Smooth boundaries
    m_vtksmoothFilterTibia->Update();   // Apply the filter

    vtkSmartPointer<vtkTransformPolyDataFilter> transformFilterTibia = vtkSmartPointer<vtkTransformPolyDataFilter>::New();
    transformFilterTibia->SetTransform(scale);
    transformFilterTibia->SetInputConnection(m_vtksmoothFilterTibia->GetOutputPort());
    transformFilterTibia->Update();

    m_vtkmappertibia->SetInputConnection(transformFilterTibia->GetOutputPort());
    m_vtkmappertibia->ScalarVisibilityOff();
    m_vtkmappertibia->Update();

    m_vtktibiaActor->SetMapper(m_vtkmappertibia);

    //    m_pvtkRenderer->AddActor(m_vtkfemurActor);
    //    m_pvtkRenderer->AddActor(m_vtktibiaActor);

    // Get the active camera
    vtkSmartPointer<vtkCamera> camera = m_pvtkRenderer->GetActiveCamera();
    camera->SetPosition(0, 0, 100);  // Move camera high along +Z axis
    camera->SetFocalPoint(0, 0, 0);  // Focus on the object
    camera->SetViewUp(0, 1, 0);  // Y-axis remains up
    camera->Zoom(2.5);

    // Apply the camera settings
    m_pvtkRenderer->ResetCamera();

}





void GapAssessmentUI::slotTrackTibiaBone(Eigen::Matrix4d tib_tfMat)
{
    SPDLOG_INFO("slotTrackTibiaBone");
    alignSTLtib = tib_tfMat;
}



void GapAssessmentUI::resetUI()
{
    SPDLOG_INFO("resetUI");
    m_objBoneTracking->m_qvtkRenderer->RemoveAllViewProps();
    m_objBoneTracking->m_qvtkRenderer->GetRenderWindow()->Render();

    m_qlabelMVal->setText("0 ");
    m_qlabelLVal->setText("0 ");
    m_qlVarValLVal->setText("0.0\302\260");
//    m_qlVarValResVal->setText("0 ");
    m_qlabelAngleVal->setText("0.0\302\260");
    m_qlabelVarusLeftVal->setText("0.0\302\260");
    m_qlabelAngleLeftVal->setText("0.0\302\260");
    m_qlabelMedialLeftVal->setText("0 ");
    m_qlabelLateralLeftVal->setText("0 ");
    m_qlabelVarusRightVal->setText("0.0\302\260");
    m_qlabelAngleRightVal->setText("0.0\302\260");
    m_qlabelMedialRightVal->setText("0 ");
    m_qlabelLateralRightVal->setText("0 ");

}

