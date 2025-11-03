#-------------------------------------------------
#
# Project created by QtCreator 2024-09-05T14:41:09
#
#-------------------------------------------------

QT       += core gui sql network xml svg concurrent multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = TKA
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
    AISegmentation/aisegment.cpp \
    Annotation/MPR/CrossHair.cpp \
    AppCommon/imageconfiguration.cpp \
    Config/settings.cpp \
    DataStorage/commondataclass.cpp \
    PDM/PatientRegistration/imageselectioninterface.cpp \
    PDM/PatientRegistration/imageselectionprocess.cpp \
    PDM/PatientRegistration/patientreginterface.cpp \
    PDM/PatientRegistration/patienttableui.cpp \
    Registration/bonesizecalculation.cpp \
    TaskTracker/tasktracker.cpp \
    main.cpp \
    Main/mainwindow.cpp \
    PDM/PatientData/patientdata.cpp \
    PDM/PatientRegistration/imageselection.cpp \
    PDM/PatientRegistration/patientregistrationui.cpp \
    AppCommon/sqlite3/shell.c \
    AppCommon/sqlite3/sqlite3.c \
    Registration/registrationui.cpp \
    Registration/regtransformation.cpp \
    AtracsysAPI/jsondatafetchotherdetails.cpp \
    AtracsysAPI/restapicontroller.cpp \
    AtracsysAPI/cameradata.cpp \
    AtracsysAPI/registerdatacollected.cpp \
    Registration/verificationui.cpp \
    Registration/customthumbnailview.cpp \
    Registration/hipcenterapi.cpp \
    Registration/hipcenterapipoints.cpp \
    AtracsysAPI/camipconfig.cpp \
    Registration/reginterfaceclass.cpp \
    Registration/regimplementation.cpp \
    AtracsysAPI/lasercaller.cpp \
    Database/databaseclass.cpp \
    AppCommon/customtableview.cpp \
    DataStorage/savelandmark.cpp \
    DataStorage/landmarkpoints.cpp \
    Annotation/annotationui.cpp \
    Annotation/subwindowcust.cpp \
    Annotation/MPR/classaxialview.cpp \
    Annotation/MPR/classcoronalview.cpp \
    Annotation/MPR/classsagittalview.cpp \
    Annotation/MPR/coronalview.cpp \
    Annotation/MPR/sagitalview.cpp \
    Annotation/MPR/threedrender.cpp \
    Annotation/MPR/threedview.cpp \
    Annotation/MPR/axialview.cpp \
    DataStorage/commondataclass.cpp \
    AtracsysAPI/checkpointcaller.cpp \
    AtracsysAPI/jsondatasurface.cpp \
    Planning/axisdisplayview.cpp \
    Planning/bonesize.cpp \
    Planning/planningdatabase.cpp \
    Planning/planninginterface.cpp \
    Planning/planningthreedview.cpp \
    Planning/sliceview.cpp \
    Planning/visaliseaxis.cpp \
    PlanningCommon/implantload.cpp \
    PlanningCommon/implanttransformations.cpp \
    PlanningCommon/kinematicsclass.cpp \
    PlanningCommon/planningdata.cpp \
    Annotation/annotationinterface.cpp \
    Annotation/mprinterface.cpp \
#    Imageless/BottomBaseClass.cpp \
#    Imageless/checkpoint.cpp \
    Imageless/ConfigDialog.cpp \
#    Imageless/finalGapPage.cpp \
#    Imageless/gapAssisPage.cpp \
#    Imageless/GapassisWorker.cpp \
#    Imageless/hippage.cpp \
#    Imageless/kinematicscomputation.cpp \
#    Imageless/noopinteractorstyle.cpp \
#    Imageless/ProgressBarWidget.cpp \
#    Imageless/regPage.cpp \
#    Imageless/SurfaceWorker.cpp \
#    Imageless/testing.cpp \
    Imageless/toastmessage.cpp \
#    Imageless/VerificationWorker.cpp \
#    Imageless/verpage.cpp \
#    Imageless/vtkWidget.cpp \
    GapBalancing/gapbalancingui.cpp \
    GapBalancing/gapbalprocessing.cpp \
    GapBalancing/gapbalinterface.cpp \
    Registration/checkpointimg.cpp \
    AppCommon/fiducialswindow.cpp \
    AppCommon/toolwindowui.cpp \
    GapBalancing/gapbalvisualisation.cpp \
    Resection/resectioninterface.cpp \
    Resection/resectionui.cpp \
    Resection/resectionvisualization.cpp \
#    Imageless/implantplanesload.cpp \
#    Imageless/bonescaling.cpp \
    GapBalancing/ImplantPlanesLoader.cpp \
    GapBalancing/ImplantTransformers.cpp \
    GapBalancing/KinematicsGapBal.cpp \
    GapAssessment/bonetracking.cpp \
    GapAssessment/finalgappanelui.cpp \
    GapAssessment/GapAssessmentInterface.cpp \
    GapAssessment/gapassessmentui.cpp \
    GapAssessment/initialgappanelui.cpp \
    GapAssessment/calculations.cpp \
    GapAssessment/calculationsworker.cpp \
    Registration/regimplimageless.cpp \
    Registration/verificationimageless.cpp \
    Registration/reginterfaceimgless.cpp \
    Registration/checkpointimgless.cpp \
    Registration/reguiimageless.cpp \
    Registration/hipcenterui.cpp \
    Registration/bonescaling.cpp \
#    ManualSeg/mainpage.cpp \
    ManualSeg/segclassaxialview.cpp \
    ManualSeg/segclasscoronalview.cpp \
    ManualSeg/segclasssagittalview.cpp \
    ManualSeg/segclassthreed.cpp \
    Resection/dynamicresection.cpp \
    Resection/dynamicresworker.cpp \
    Registration/rmsevcalculation.cpp \
    Registration/rmseworker.cpp \
    PDM/PatientRegistration/computehuvalue.cpp \
    ManualSeg/manualinterfaceclass.cpp \
#    ManualSeg/manualsegproc.cpp \
    ManualSeg/manualsegui.cpp \
    ManualSeg/manualsegfemurproc.cpp \
    ManualSeg/manualsegtibiaproc.cpp \
    ManualSeg/testcallback.cpp \
    Registration/Hipcenter.cpp \
    Registration/hipcenterui_imgless.cpp \
    Registration/bonesynthesis.cpp \
    Registration/bonesynthesisthread.cpp \
    Login/logininterface.cpp \
    Login/loginprocessing.cpp \
    Login/loginui.cpp \
    Login/productcatalogueui.cpp \
    Login/virtualkeyboard.cpp

HEADERS += \
    AISegmentation/aisegment.h \
    Annotation/MPR/CrossHair.h \
    AppCommon/imageconfiguration.h \
    Config/settings.h \
    DataStorage/commondataclass.h \
    PDM/PatientRegistration/imageselectioninterface.h \
    PDM/PatientRegistration/imageselectionprocess.h \
    PDM/PatientRegistration/patientreginterface.h \
    PDM/PatientRegistration/patienttableui.h \
    Registration/bonesizecalculation.h \
    TaskTracker/tasktracker.h \
    Main/mainwindow.h \
    PDM/PatientData/patientdata.h \
    PDM/PatientRegistration/imageselection.h \
    PDM/PatientRegistration/patientregistrationui.h \
    AppCommon/sqlite3/sqlite3.h \
    AppCommon/sqlite3/sqlite3ext.h \
    AppCommon/vtkincludes.h \
    Registration/registrationui.h \
    Registration/regtransformation.h \
    AtracsysAPI/jsondatafetchotherdetails.h \
    AtracsysAPI/restapicontroller.h \
    AtracsysAPI/cameradata.h \
    AtracsysAPI/registerdatacollected.h \
    Registration/verificationui.h \
    Registration/customthumbnailview.h \
    Registration/hipcenterapi.h \
    Registration/hipcenterapipoints.h \
    AtracsysAPI/camipconfig.h \
    Registration/reginterfaceclass.h \
    Registration/regimplementation.h \
    AtracsysAPI/lasercaller.h \
    Database/databaseclass.h \
    AppCommon/itkincludes.h \
    AppCommon/customtableview.h \
    DataStorage/savelandmark.h \
    DataStorage/landmarkpoints.h \
    Annotation/annotationui.h \
    Annotation/subwindowcust.h \
    Annotation/Interactors/CustomInteractorStyle.h \
    Annotation/Interactors/d3CustomInteractorStyle.h \
    Annotation/MPR/axialview.h \
    Annotation/MPR/classaxialview.h \
    Annotation/MPR/classcoronalview.h \
    Annotation/MPR/classsagittalview.h \
    Annotation/MPR/coronalview.h \
    Annotation/MPR/sagitalview.h \
    Annotation/MPR/threedrender.h \
    Annotation/MPR/threedview.h \
    DataStorage/commondataclass.h \
    AtracsysAPI/checkpointcaller.h \
    AtracsysAPI/jsondatasurface.h \
    Planning/axisdisplayview.h \
    Planning/bonesize.h \
    Planning/HeaderIncludes.h \
    Planning/planningdatabase.h \
    Planning/planninginterface.h \
    Planning/planningthreedview.h \
    Planning/sliceview.h \
    Planning/visaliseaxis.h \
    PlanningCommon/implantload.h \
    PlanningCommon/implanttransformations.h \
    PlanningCommon/kinematicsclass.h \
    PlanningCommon/planningdata.h \
    Annotation/annotationinterface.h \
    Annotation/mprinterface.h \
#    Imageless/BottomBaseClass.h \
#    Imageless/checkpoint.h \
#    Imageless/commonheader.h \
    Imageless/ConfigDialog.h \
    Imageless/configmanager.h \
#    Imageless/finalGapPage.h \
#    Imageless/gapAssisPage.h \
#    Imageless/GapassisWorker.h \
#    Imageless/hippage.h \
#    Imageless/kinematicscomputation.h \
#    Imageless/noopinteractorstyle.h \
#    Imageless/ProgressBarWidget.h \
#    Imageless/registrationui.h \
#    Imageless/regPage.h \
#    Imageless/SurfaceWorker.h \
    Imageless/toastmessage.h \
#    Imageless/ui_checkpoint.h \
#    Imageless/ui_finalGapPage.h \
#    Imageless/ui_gapAssisPage.h \
#    Imageless/ui_hippage.h \
#    Imageless/ui_regPage.h \
#    Imageless/ui_verpage.h \
#    Imageless/VerificationWorker.h \
#    Imageless/verpage.h \
#    Imageless/vtkWidget.h \
    Imageless/CommonDataStorage.h \
    GapBalancing/gapbalancingui.h \
    GapBalancing/gapbalprocessing.h \
    GapBalancing/gapbalinterface.h \
    Registration/checkpointimg.h \
    AppCommon/fiducialstruct.h \
    AppCommon/fiducialswindow.h \
    AppCommon/toolwindowui.h \
    GapBalancing/gapbalvisualisation.h \
    Resection/resectioninterface.h \
    Resection/resectionui.h \
    Resection/resectionvisualization.h \
#    Imageless/implantplanesload.h \
#    Imageless/bonescaling.h \
    GapBalancing/ImplantPlanesLoader.h \
    GapBalancing/ImplantTransformers.h \
    GapBalancing/KinematicsGapBal.h \
    GapAssessment/bonetracking.h \
    GapAssessment/finalgappanelui.h \
    GapAssessment/GapAssessmentInterface.h \
    GapAssessment/gapassessmentui.h \
    GapAssessment/initialgappanelui.h \
    GapAssessment/calculations.h \
    GapAssessment/calculationsworker.h \
    Registration/regimplimageless.h \
    Registration/verificationimageless.h \
    Registration/reginterfaceimgless.h \
    Registration/checkpointimgless.h \
    Registration/reguiimageless.h \
    Registration/hipcenterui.h \
    Registration/bonescaling.h \
#    ManualSeg/mainpage.h \
    ManualSeg/segclassaxialview.h \
    ManualSeg/segclasscoronalview.h \
    ManualSeg/segclasssagittalview.h \
    ManualSeg/segclassthreed.h \
    Resection/dynamicresection.h \
    Resection/dynamicresworker.h \
    Registration/rmsevcalculation.h \
    Registration/rmseworker.h \
    PDM/PatientRegistration/computehuvalue.h \
    ManualSeg/manualinterfaceclass.h \
#    ManualSeg/manualsegproc.h \
    ManualSeg/manualsegui.h \
    ManualSeg/manualsegfemurproc.h \
    ManualSeg/manualsegtibiaproc.h \
    ManualSeg/testcallback.h \
    Registration/Hipcenter.h \
    Registration/hipcenterui_imgless.h \
    Registration/bonesynthesis.h \
    Registration/bonesynthesisthread.h \
    Login/logininterface.h \
    Login/loginprocessing.h \
    Login/loginui.h \
    Login/productcatalogueui.h \
    Login/virtualkeyboard.h

#vtk8.2
# Release configuration
CONFIG(release, debug|release):
{
INCLUDEPATH += $$PWD/../../lib/VTK8.2/Release/include/vtk-8.2
QMAKE_LIBDIR += $$PWD/../../lib/VTK8.2/Release/lib
        LIBS += -lvtkChartsCore-8.2\
-lvtkCommonColor-8.2\
-lvtkCommonComputationalGeometry-8.2\
-lvtkCommonCore-8.2\
-lvtkCommonDataModel-8.2\
-lvtkCommonExecutionModel-8.2\
-lvtkCommonMath-8.2\
-lvtkCommonMisc-8.2\
-lvtkCommonSystem-8.2\
-lvtkCommonTransforms-8.2\
-lvtkDICOMParser-8.2\
-lvtkDomainsChemistry-8.2\
-lvtkDomainsChemistryOpenGL2-8.2\
-lvtkdoubleconversion-8.2\
-lvtkexodusII-8.2\
-lvtkexpat-8.2\
-lvtkFiltersAMR-8.2\
-lvtkFiltersCore-8.2\
-lvtkFiltersExtraction-8.2\
-lvtkFiltersFlowPaths-8.2\
-lvtkFiltersGeneral-8.2\
-lvtkFiltersGeneric-8.2\
-lvtkFiltersGeometry-8.2\
-lvtkFiltersHybrid-8.2\
-lvtkFiltersHyperTree-8.2\
-lvtkFiltersImaging-8.2\
-lvtkFiltersModeling-8.2\
-lvtkFiltersParallel-8.2\
-lvtkFiltersParallelImaging-8.2\
-lvtkFiltersPoints-8.2\
-lvtkFiltersProgrammable-8.2\
-lvtkFiltersSelection-8.2\
-lvtkFiltersSMP-8.2\
-lvtkFiltersSources-8.2\
-lvtkFiltersStatistics-8.2\
-lvtkFiltersTexture-8.2\
-lvtkFiltersTopology-8.2\
-lvtkFiltersVerdict-8.2\
-lvtkfreetype-8.2\
-lvtkGeovisCore-8.2\
-lvtkgl2ps-8.2\
-lvtkglew-8.2\
-lvtkGUISupportQt-8.2\
-lvtkGUISupportQtOpenGL-8.2\
-lvtkGUISupportQtSQL-8.2\
-lvtkhdf5-8.2\
-lvtkhdf5_hl-8.2\
-lvtkImagingColor-8.2\
-lvtkImagingCore-8.2\
-lvtkImagingFourier-8.2\
-lvtkImagingGeneral-8.2\
-lvtkImagingHybrid-8.2\
-lvtkImagingMath-8.2\
-lvtkImagingMorphological-8.2\
-lvtkImagingSources-8.2\
-lvtkImagingStatistics-8.2\
-lvtkImagingStencil-8.2\
-lvtkInfovisCore-8.2\
-lvtkInfovisLayout-8.2\
-lvtkInteractionImage-8.2\
-lvtkInteractionStyle-8.2\
-lvtkInteractionWidgets-8.2\
-lvtkIOAMR-8.2\
-lvtkIOAsynchronous-8.2\
-lvtkIOCityGML-8.2\
-lvtkIOCore-8.2\
-lvtkIOEnSight-8.2\
-lvtkIOExodus-8.2\
-lvtkIOExport-8.2\
-lvtkIOExportOpenGL2-8.2\
-lvtkIOExportPDF-8.2\
-lvtkIOGeometry-8.2\
-lvtkIOImage-8.2\
-lvtkIOImport-8.2\
-lvtkIOInfovis-8.2\
-lvtkIOLegacy-8.2\
-lvtkIOLSDyna-8.2\
-lvtkIOMINC-8.2\
-lvtkIOMovie-8.2\
-lvtkIONetCDF-8.2\
-lvtkIOParallel-8.2\
-lvtkIOParallelXML-8.2\
-lvtkIOPLY-8.2\
-lvtkIOSegY-8.2\
-lvtkIOSQL-8.2\
-lvtkIOTecplotTable-8.2\
-lvtkIOVeraOut-8.2\
-lvtkIOVideo-8.2\
-lvtkIOXML-8.2\
-lvtkIOXMLParser-8.2\
-lvtkjpeg-8.2\
-lvtkjsoncpp-8.2\
-lvtklibharu-8.2\
-lvtklibxml2-8.2\
-lvtklz4-8.2\
-lvtklzma-8.2\
-lvtkmetaio-8.2\
-lvtkNetCDF-8.2\
-lvtkogg-8.2\
-lvtkParallelCore-8.2\
-lvtkpng-8.2\
-lvtkproj-8.2\
-lvtkpugixml-8.2\
-lvtkRenderingAnnotation-8.2\
-lvtkRenderingContext2D-8.2\
-lvtkRenderingContextOpenGL2-8.2\
-lvtkRenderingCore-8.2\
-lvtkRenderingFreeType-8.2\
-lvtkRenderingGL2PSOpenGL2-8.2\
-lvtkRenderingImage-8.2\
-lvtkRenderingLabel-8.2\
-lvtkRenderingLOD-8.2\
-lvtkRenderingOpenGL2-8.2\
-lvtkRenderingParallel-8.2\
-lvtkRenderingQt-8.2\
-lvtkRenderingVolume-8.2\
-lvtkRenderingVolumeOpenGL2-8.2\
-lvtksqlite-8.2\
-lvtksys-8.2\
-lvtktheora-8.2\
-lvtktiff-8.2\
-lvtkverdict-8.2\
-lvtkViewsContext2D-8.2\
-lvtkViewsCore-8.2\
-lvtkViewsInfovis-8.2\
-lvtkViewsQt-8.2\
-lvtkzlib-8.2\

}

# Debug configuration
CONFIG(debug, debug|release):
{
INCLUDEPATH += $$PWD/../../lib/VTK8.2/Debug/include/vtk-8.2
QMAKE_LIBDIR += $$PWD/../../lib/VTK8.2/Debug/lib
        LIBS += -lvtkChartsCore-8.2\
-lvtkCommonColor-8.2\
-lvtkCommonComputationalGeometry-8.2\
-lvtkCommonCore-8.2\
-lvtkCommonDataModel-8.2\
-lvtkCommonExecutionModel-8.2\
-lvtkCommonMath-8.2\
-lvtkCommonMisc-8.2\
-lvtkCommonSystem-8.2\
-lvtkCommonTransforms-8.2\
-lvtkDICOMParser-8.2\
-lvtkDomainsChemistry-8.2\
-lvtkDomainsChemistryOpenGL2-8.2\
-lvtkdoubleconversion-8.2\
-lvtkexodusII-8.2\
-lvtkexpat-8.2\
-lvtkFiltersAMR-8.2\
-lvtkFiltersCore-8.2\
-lvtkFiltersExtraction-8.2\
-lvtkFiltersFlowPaths-8.2\
-lvtkFiltersGeneral-8.2\
-lvtkFiltersGeneric-8.2\
-lvtkFiltersGeometry-8.2\
-lvtkFiltersHybrid-8.2\
-lvtkFiltersHyperTree-8.2\
-lvtkFiltersImaging-8.2\
-lvtkFiltersModeling-8.2\
-lvtkFiltersParallel-8.2\
-lvtkFiltersParallelImaging-8.2\
-lvtkFiltersPoints-8.2\
-lvtkFiltersProgrammable-8.2\
-lvtkFiltersSelection-8.2\
-lvtkFiltersSMP-8.2\
-lvtkFiltersSources-8.2\
-lvtkFiltersStatistics-8.2\
-lvtkFiltersTexture-8.2\
-lvtkFiltersTopology-8.2\
-lvtkFiltersVerdict-8.2\
-lvtkfreetype-8.2\
-lvtkGeovisCore-8.2\
-lvtkgl2ps-8.2\
-lvtkglew-8.2\
-lvtkGUISupportQt-8.2\
-lvtkGUISupportQtOpenGL-8.2\
-lvtkGUISupportQtSQL-8.2\
-lvtkhdf5-8.2\
-lvtkhdf5_hl-8.2\
-lvtkImagingColor-8.2\
-lvtkImagingCore-8.2\
-lvtkImagingFourier-8.2\
-lvtkImagingGeneral-8.2\
-lvtkImagingHybrid-8.2\
-lvtkImagingMath-8.2\
-lvtkImagingMorphological-8.2\
-lvtkImagingSources-8.2\
-lvtkImagingStatistics-8.2\
-lvtkImagingStencil-8.2\
-lvtkInfovisCore-8.2\
-lvtkInfovisLayout-8.2\
-lvtkInteractionImage-8.2\
-lvtkInteractionStyle-8.2\
-lvtkInteractionWidgets-8.2\
-lvtkIOAMR-8.2\
-lvtkIOAsynchronous-8.2\
-lvtkIOCityGML-8.2\
-lvtkIOCore-8.2\
-lvtkIOEnSight-8.2\
-lvtkIOExodus-8.2\
-lvtkIOExport-8.2\
-lvtkIOExportOpenGL2-8.2\
-lvtkIOExportPDF-8.2\
-lvtkIOGeometry-8.2\
-lvtkIOImage-8.2\
-lvtkIOImport-8.2\
-lvtkIOInfovis-8.2\
-lvtkIOLegacy-8.2\
-lvtkIOLSDyna-8.2\
-lvtkIOMINC-8.2\
-lvtkIOMovie-8.2\
-lvtkIONetCDF-8.2\
-lvtkIOParallel-8.2\
-lvtkIOParallelXML-8.2\
-lvtkIOPLY-8.2\
-lvtkIOSegY-8.2\
-lvtkIOSQL-8.2\
-lvtkIOTecplotTable-8.2\
-lvtkIOVeraOut-8.2\
-lvtkIOVideo-8.2\
-lvtkIOXML-8.2\
-lvtkIOXMLParser-8.2\
-lvtkjpeg-8.2\
-lvtkjsoncpp-8.2\
-lvtklibharu-8.2\
-lvtklibxml2-8.2\
-lvtklz4-8.2\
-lvtklzma-8.2\
-lvtkmetaio-8.2\
-lvtkNetCDF-8.2\
-lvtkogg-8.2\
-lvtkParallelCore-8.2\
-lvtkpng-8.2\
-lvtkproj-8.2\
-lvtkpugixml-8.2\
-lvtkRenderingAnnotation-8.2\
-lvtkRenderingContext2D-8.2\
-lvtkRenderingContextOpenGL2-8.2\
-lvtkRenderingCore-8.2\
-lvtkRenderingFreeType-8.2\
-lvtkRenderingGL2PSOpenGL2-8.2\
-lvtkRenderingImage-8.2\
-lvtkRenderingLabel-8.2\
-lvtkRenderingLOD-8.2\
-lvtkRenderingOpenGL2-8.2\
-lvtkRenderingParallel-8.2\
-lvtkRenderingQt-8.2\
-lvtkRenderingVolume-8.2\
-lvtkRenderingVolumeOpenGL2-8.2\
-lvtksqlite-8.2\
-lvtksys-8.2\
-lvtktheora-8.2\
-lvtktiff-8.2\
-lvtkverdict-8.2\
-lvtkViewsContext2D-8.2\
-lvtkViewsCore-8.2\
-lvtkViewsInfovis-8.2\
-lvtkViewsQt-8.2\
-lvtkzlib-8.2\
}

#uncomment later
#win32 {
#INCLUDEPATH += $$PWD/VTK8.2/Release/include/vtk-8.2
#DEPENDPATH += $$PWD/VTK8.2/Release/include/vtk-8.2
#CONFIG(release, debug|release):
#{
##INCLUDEPATH += $$quote("D:/VTK8.2/Release/include/vtk-8.2")
##QMAKE_LIBDIR += "D:/VTK8.2/Release/lib"
#QMAKE_LIBDIR += $$PWD/VTK8.2/Release/lib
#LIBS += -lvtkChartsCore-8.2\
#-lvtkCommonColor-8.2\
#-lvtkCommonComputationalGeometry-8.2\
#-lvtkCommonCore-8.2\
#-lvtkCommonDataModel-8.2\
#-lvtkCommonExecutionModel-8.2\
#-lvtkCommonMath-8.2\
#-lvtkCommonMisc-8.2\
#-lvtkCommonSystem-8.2\
#-lvtkCommonTransforms-8.2\
#-lvtkDICOMParser-8.2\
#-lvtkDomainsChemistry-8.2\
#-lvtkDomainsChemistryOpenGL2-8.2\
#-lvtkdoubleconversion-8.2\
#-lvtkexodusII-8.2\
#-lvtkexpat-8.2\
#-lvtkFiltersAMR-8.2\
#-lvtkFiltersCore-8.2\
#-lvtkFiltersExtraction-8.2\
#-lvtkFiltersFlowPaths-8.2\
#-lvtkFiltersGeneral-8.2\
#-lvtkFiltersGeneric-8.2\
#-lvtkFiltersGeometry-8.2\
#-lvtkFiltersHybrid-8.2\
#-lvtkFiltersHyperTree-8.2\
#-lvtkFiltersImaging-8.2\
#-lvtkFiltersModeling-8.2\
#-lvtkFiltersParallel-8.2\
#-lvtkFiltersParallelImaging-8.2\
#-lvtkFiltersPoints-8.2\
#-lvtkFiltersProgrammable-8.2\
#-lvtkFiltersSelection-8.2\
#-lvtkFiltersSMP-8.2\
#-lvtkFiltersSources-8.2\
#-lvtkFiltersStatistics-8.2\
#-lvtkFiltersTexture-8.2\
#-lvtkFiltersTopology-8.2\
#-lvtkFiltersVerdict-8.2\
#-lvtkfreetype-8.2\
#-lvtkGeovisCore-8.2\
#-lvtkgl2ps-8.2\
#-lvtkglew-8.2\
#-lvtkGUISupportQt-8.2\
#-lvtkGUISupportQtOpenGL-8.2\
#-lvtkGUISupportQtSQL-8.2\
#-lvtkhdf5-8.2\
#-lvtkhdf5_hl-8.2\
#-lvtkImagingColor-8.2\
#-lvtkImagingCore-8.2\
#-lvtkImagingFourier-8.2\
#-lvtkImagingGeneral-8.2\
#-lvtkImagingHybrid-8.2\
#-lvtkImagingMath-8.2\
#-lvtkImagingMorphological-8.2\
#-lvtkImagingSources-8.2\
#-lvtkImagingStatistics-8.2\
#-lvtkImagingStencil-8.2\
#-lvtkInfovisCore-8.2\
#-lvtkInfovisLayout-8.2\
#-lvtkInteractionImage-8.2\
#-lvtkInteractionStyle-8.2\
#-lvtkInteractionWidgets-8.2\
#-lvtkIOAMR-8.2\
#-lvtkIOAsynchronous-8.2\
#-lvtkIOCityGML-8.2\
#-lvtkIOCore-8.2\
#-lvtkIOEnSight-8.2\
#-lvtkIOExodus-8.2\
#-lvtkIOExport-8.2\
#-lvtkIOExportOpenGL2-8.2\
#-lvtkIOExportPDF-8.2\
#-lvtkIOGeometry-8.2\
#-lvtkIOImage-8.2\
#-lvtkIOImport-8.2\
#-lvtkIOInfovis-8.2\
#-lvtkIOLegacy-8.2\
#-lvtkIOLSDyna-8.2\
#-lvtkIOMINC-8.2\
#-lvtkIOMovie-8.2\
#-lvtkIONetCDF-8.2\
#-lvtkIOParallel-8.2\
#-lvtkIOParallelXML-8.2\
#-lvtkIOPLY-8.2\
#-lvtkIOSegY-8.2\
#-lvtkIOSQL-8.2\
#-lvtkIOTecplotTable-8.2\
#-lvtkIOVeraOut-8.2\
#-lvtkIOVideo-8.2\
#-lvtkIOXML-8.2\
#-lvtkIOXMLParser-8.2\
#-lvtkjpeg-8.2\
#-lvtkjsoncpp-8.2\
#-lvtklibharu-8.2\
#-lvtklibxml2-8.2\
#-lvtklz4-8.2\
#-lvtklzma-8.2\
#-lvtkmetaio-8.2\
#-lvtkNetCDF-8.2\
#-lvtkogg-8.2\
#-lvtkParallelCore-8.2\
#-lvtkpng-8.2\
#-lvtkproj-8.2\
#-lvtkpugixml-8.2\
#-lvtkRenderingAnnotation-8.2\
#-lvtkRenderingContext2D-8.2\
#-lvtkRenderingContextOpenGL2-8.2\
#-lvtkRenderingCore-8.2\
#-lvtkRenderingFreeType-8.2\
#-lvtkRenderingGL2PSOpenGL2-8.2\
#-lvtkRenderingImage-8.2\
#-lvtkRenderingLabel-8.2\
#-lvtkRenderingLOD-8.2\
#-lvtkRenderingOpenGL2-8.2\
#-lvtkRenderingParallel-8.2\
#-lvtkRenderingQt-8.2\
#-lvtkRenderingVolume-8.2\
#-lvtkRenderingVolumeOpenGL2-8.2\
#-lvtksqlite-8.2\
#-lvtksys-8.2\
#-lvtktheora-8.2\
#-lvtktiff-8.2\
#-lvtkverdict-8.2\
#-lvtkViewsContext2D-8.2\
#-lvtkViewsCore-8.2\
#-lvtkViewsInfovis-8.2\
#-lvtkViewsQt-8.2\
#-lvtkzlib-8.2\
#}
#}
#unix {
#}

#commented
win32 {
INCLUDEPATH += $$PWD/../../lib/ITK/include/ITK-5.2
DEPENDPATH += $$PWD/../../lib/ITK/include/ITK-5.2
CONFIG(release, debug|release):
{
#INCLUDEPATH += $$quote("E:/ITK/include/ITK-5.2")
#DEPENDPATH += 'E:/ITK/include'
#QMAKE_LIBDIR += "E:/ITK/lib/"
QMAKE_LIBDIR += $$PWD/../../lib/ITK/lib
##itk
LIBS += -lITKWatersheds-5.2\
-lITKVtkGlue-5.2\
-lITKVTK-5.2\
-lITKVNLInstantiation-5.2\
-litkvnl-5.2\
-litkvnl_algo-5.2\
-lITKVideoIO-5.2\
-lITKVideoCore-5.2\
-litkvcl-5.2\
-litkv3p_netlib-5.2\
-lITKTransformFactory-5.2\
-lITKTransform-5.2\
-litktiff-5.2\
-litktestlib-5.2\
-lITKTestKernel-5.2\
-litksys-5.2\
-lITKStatistics-5.2\
-lITKSpatialObjects-5.2\
-lITKSmoothing-5.2\
-lITKRegistrationMethodsv4-5.2\
-lITKRegionGrowing-5.2\
-lITKQuadEdgeMeshFiltering-5.2\
-lITKQuadEdgeMesh-5.2\
-lITKPolynomials-5.2\
-litkpng-5.2\
-lITKPDEDeformableRegistration-5.2\
-lITKPath-5.2\
-lITKOptimizersv4-5.2\
-lITKOptimizers-5.2\
-litkopenjpeg-5.2\
-lITKNrrdIO-5.2\
-lITKniftiio-5.2\
-litkNetlibSlatec-5.2\
-litkminc2-5.2\
-lITKMetaIO-5.2\
-lITKMesh-5.2\
-lITKMathematicalMorphology-5.2\
-lITKMarkovRandomFieldsClassifiers-5.2\
-litklbfgs-5.2\
-lITKLabelMap-5.2\
-lITKKLMRegionGrowing-5.2\
-litkjpeg-5.2\
-lITKIOXML-5.2\
-lITKIOVTK-5.2\
-lITKIOTransformMatlab-5.2\
-lITKIOTransformInsightLegacy-5.2\
-lITKIOTransformHDF5-5.2\
-lITKIOTransformBase-5.2\
-lITKIOTIFF-5.2\
-lITKIOStimulate-5.2\
-lITKIOSpatialObjects-5.2\
-lITKIOSiemens-5.2\
-lITKIOPNG-5.2\
-lITKIONRRD-5.2\
-lITKIONIFTI-5.2\
-lITKIOMRC-5.2\
-lITKIOMINC-5.2\
-lITKIOMeta-5.2\
-lITKIOMeshVTK-5.2\
-lITKIOMeshOFF-5.2\
-lITKIOMeshOBJ-5.2\
-lITKIOMeshGifti-5.2\
-lITKIOMeshFreeSurfer-5.2\
-lITKIOMeshBYU-5.2\
-lITKIOMeshBase-5.2\
-lITKIOLSM-5.2\
-lITKIOJPEG2000-5.2\
-lITKIOJPEG-5.2\
-lITKIOIPL-5.2\
-lITKIOImageBase-5.2\
-lITKIOHDF5-5.2\
-lITKIOGIPL-5.2\
-lITKIOGE-5.2\
-lITKIOGDCM-5.2\
-lITKIOCSV-5.2\
-lITKIOBruker-5.2\
-lITKIOBMP-5.2\
-lITKIOBioRad-5.2\
-lITKImageIntensity-5.2\
-lITKImageFeature-5.2\
-litkhdf5-static-5.2_D\
-litkhdf5-static-5.2\
-litkhdf5-shared-5.2\
-litkhdf5_cpp-static-5.2_D\
-litkhdf5_cpp-static-5.2\
-litkhdf5_cpp-shared-5.2\
-lITKgiftiio-5.2\
-litkgdcmsocketxx-5.2\
-litkgdcmopenjp2-5.2\
-litkgdcmMSFF-5.2\
-litkgdcmMEXD-5.2\
-litkgdcmjpeg16-5.2\
-litkgdcmjpeg12-5.2\
-litkgdcmjpeg8-5.2\
-litkgdcmIOD-5.2\
-litkgdcmDSED-5.2\
-litkgdcmDICT-5.2\
-litkgdcmCommon-5.2\
-litkgdcmcharls-5.2\
-lITKFFT-5.2\
-lITKFastMarching-5.2\
-lITKEXPAT-5.2\
-litkdouble-conversion-5.2\
-lITKDiffusionTensorImage-5.2\
-lITKDICOMParser-5.2\
-lITKDenoising-5.2\
-lITKDeformableMesh-5.2\
-lITKConvolution-5.2\
-lITKCommon-5.2\
-lITKColormap-5.2\
-lITKBiasCorrection-5.2\
-lPsapi\
-lITKznz-5.2\
-litkzlib-5.2\

LIBS += -ladvapi32
}
}
unix{
}


#win32 {
##INCLUDEPATH += $$quote("D:/Libraries/ITK-5.2/Release/include/ITK-5.2")
##QMAKE_LIBDIR += "D:/Libraries/ITK-5.2/Release/lib"
#INCLUDEPATH += $$PWD/../../lib/ITK-5.2/Release/include/ITK-5.2
#DEPENDPATH += $$PWD/../../lib/ITK-5.2/Release/include/ITK-5.2
#QMAKE_LIBDIR += $$PWD/../../lib/ITK-5.2/Release/lib
#CONFIG(release, debug|release):
#{
###itk
#LIBS += -lITKWatersheds-5.2\
#-lITKVtkGlue-5.2\
#-lITKVTK-5.2\
#-lITKVNLInstantiation-5.2\
#-litkvnl-5.2\
#-litkvnl_algo-5.2\
#-lITKVideoIO-5.2\
#-lITKVideoCore-5.2\
#-litkvcl-5.2\
#-litkv3p_netlib-5.2\
#-lITKTransformFactory-5.2\
#-lITKTransform-5.2\
#-litktiff-5.2\
#-litktestlib-5.2\
#-lITKTestKernel-5.2\
#-litksys-5.2\
#-lITKStatistics-5.2\
#-lITKSpatialObjects-5.2\
#-lITKSmoothing-5.2\
#-lITKRegistrationMethodsv4-5.2\
#-lITKRegionGrowing-5.2\
#-lITKQuadEdgeMeshFiltering-5.2\
#-lITKQuadEdgeMesh-5.2\
#-lITKPolynomials-5.2\
#-litkpng-5.2\
#-lITKPDEDeformableRegistration-5.2\
#-lITKPath-5.2\
#-lITKOptimizersv4-5.2\
#-lITKOptimizers-5.2\
#-litkopenjpeg-5.2\
#-lITKNrrdIO-5.2\
#-lITKniftiio-5.2\
#-litkNetlibSlatec-5.2\
#-litkminc2-5.2\
#-lITKMetaIO-5.2\
#-lITKMesh-5.2\
#-lITKMathematicalMorphology-5.2\
#-lITKMarkovRandomFieldsClassifiers-5.2\
#-litklbfgs-5.2\
#-lITKLabelMap-5.2\
#-lITKKLMRegionGrowing-5.2\
#-litkjpeg-5.2\
#-lITKIOXML-5.2\
#-lITKIOVTK-5.2\
#-lITKIOTransformMatlab-5.2\
#-lITKIOTransformInsightLegacy-5.2\
#-lITKIOTransformHDF5-5.2\
#-lITKIOTransformBase-5.2\
#-lITKIOTIFF-5.2\
#-lITKIOStimulate-5.2\
#-lITKIOSpatialObjects-5.2\
#-lITKIOSiemens-5.2\
#-lITKIOPNG-5.2\
#-lITKIONRRD-5.2\
#-lITKIONIFTI-5.2\
#-lITKIOMRC-5.2\
#-lITKIOMINC-5.2\
#-lITKIOMeta-5.2\
#-lITKIOMeshVTK-5.2\
#-lITKIOMeshOFF-5.2\
#-lITKIOMeshOBJ-5.2\
#-lITKIOMeshGifti-5.2\
#-lITKIOMeshFreeSurfer-5.2\
#-lITKIOMeshBYU-5.2\
#-lITKIOMeshBase-5.2\
#-lITKIOLSM-5.2\
#-lITKIOJPEG2000-5.2\
#-lITKIOJPEG-5.2\
#-lITKIOIPL-5.2\
#-lITKIOImageBase-5.2\
#-lITKIOHDF5-5.2\
#-lITKIOGIPL-5.2\
#-lITKIOGE-5.2\
#-lITKIOGDCM-5.2\
#-lITKIOCSV-5.2\
#-lITKIOBruker-5.2\
#-lITKIOBMP-5.2\
#-lITKIOBioRad-5.2\
#-lITKImageIntensity-5.2\
#-lITKImageFeature-5.2\
###-litkhdf5-static-5.2_D\ #comm
##-litkhdf5-static-5.2\
##-litkhdf5-static-5.2\
##-litkhdf5-shared-5.2\
##-litkhdf5_cpp-static-5.2\
###-litkhdf5_cpp-static-5.2_D\ #comm
##-litkhdf5_cpp-static-5.2\
##-litkhdf5_cpp-shared-5.2\
#-lITKgiftiio-5.2\
#-litkgdcmsocketxx-5.2\
#-litkgdcmopenjp2-5.2\
#-litkgdcmMSFF-5.2\
#-litkgdcmMEXD-5.2\
#-litkgdcmjpeg16-5.2\
#-litkgdcmjpeg12-5.2\
#-litkgdcmjpeg8-5.2\
#-litkgdcmIOD-5.2\
#-litkgdcmDSED-5.2\
#-litkgdcmDICT-5.2\
#-litkgdcmCommon-5.2\
#-litkgdcmcharls-5.2\
#-lITKFFT-5.2\
#-lITKFastMarching-5.2\
#-lITKEXPAT-5.2\
#-litkdouble-conversion-5.2\
#-lITKDiffusionTensorImage-5.2\
#-lITKDICOMParser-5.2\
#-lITKDenoising-5.2\
#-lITKDeformableMesh-5.2\
#-lITKConvolution-5.2\
#-lITKCommon-5.2\
#-lITKColormap-5.2\
#-lITKBiasCorrection-5.2\
#-lPsapi\
#-lITKznz-5.2\
#-litkzlib-5.2\

#LIBS += -ladvapi32
#}
#}
#unix{
#}


#win32 {
#INCLUDEPATH += $$PWD/../../lib/ITK-5.2/Debug/include/ITK-5.2
#DEPENDPATH += $$PWD/../../lib/ITK-5.2/Debug/include/ITK-5.2
#QMAKE_LIBDIR += $$PWD/../../lib/ITK-5.2/Debug/lib
#CONFIG(debug, debug|release):
#{
###itk
#LIBS += -lITKWatersheds-5.2\
#-lITKVtkGlue-5.2\
#-lITKVTK-5.2\
#-lITKVNLInstantiation-5.2\
#-litkvnl-5.2\
#-litkvnl_algo-5.2\
#-lITKVideoIO-5.2\
#-lITKVideoCore-5.2\
#-litkvcl-5.2\
#-litkv3p_netlib-5.2\
#-lITKTransformFactory-5.2\
#-lITKTransform-5.2\
#-litktiff-5.2\
#-litktestlib-5.2\
#-lITKTestKernel-5.2\
#-litksys-5.2\
#-lITKStatistics-5.2\
#-lITKSpatialObjects-5.2\
#-lITKSmoothing-5.2\
#-lITKRegistrationMethodsv4-5.2\
#-lITKRegionGrowing-5.2\
#-lITKQuadEdgeMeshFiltering-5.2\
#-lITKQuadEdgeMesh-5.2\
#-lITKPolynomials-5.2\
#-litkpng-5.2\
#-lITKPDEDeformableRegistration-5.2\
#-lITKPath-5.2\
#-lITKOptimizersv4-5.2\
#-lITKOptimizers-5.2\
#-litkopenjpeg-5.2\
#-lITKNrrdIO-5.2\
#-lITKniftiio-5.2\
#-litkNetlibSlatec-5.2\
#-litkminc2-5.2\
#-lITKMetaIO-5.2\
#-lITKMesh-5.2\
#-lITKMathematicalMorphology-5.2\
#-lITKMarkovRandomFieldsClassifiers-5.2\
#-litklbfgs-5.2\
#-lITKLabelMap-5.2\
#-lITKKLMRegionGrowing-5.2\
#-litkjpeg-5.2\
#-lITKIOXML-5.2\
#-lITKIOVTK-5.2\
#-lITKIOTransformMatlab-5.2\
#-lITKIOTransformInsightLegacy-5.2\
#-lITKIOTransformHDF5-5.2\
#-lITKIOTransformBase-5.2\
#-lITKIOTIFF-5.2\
#-lITKIOStimulate-5.2\
#-lITKIOSpatialObjects-5.2\
#-lITKIOSiemens-5.2\
#-lITKIOPNG-5.2\
#-lITKIONRRD-5.2\
#-lITKIONIFTI-5.2\
#-lITKIOMRC-5.2\
#-lITKIOMINC-5.2\
#-lITKIOMeta-5.2\
#-lITKIOMeshVTK-5.2\
#-lITKIOMeshOFF-5.2\
#-lITKIOMeshOBJ-5.2\
#-lITKIOMeshGifti-5.2\
#-lITKIOMeshFreeSurfer-5.2\
#-lITKIOMeshBYU-5.2\
#-lITKIOMeshBase-5.2\
#-lITKIOLSM-5.2\
#-lITKIOJPEG2000-5.2\
#-lITKIOJPEG-5.2\
#-lITKIOIPL-5.2\
#-lITKIOImageBase-5.2\
#-lITKIOHDF5-5.2\
#-lITKIOGIPL-5.2\
#-lITKIOGE-5.2\
#-lITKIOGDCM-5.2\
#-lITKIOCSV-5.2\
#-lITKIOBruker-5.2\
#-lITKIOBMP-5.2\
#-lITKIOBioRad-5.2\
#-lITKImageIntensity-5.2\
#-lITKImageFeature-5.2\
##-litkhdf5-static-5.2_D\  #all hdf5.. commented
##-litkhdf5-static-5.2\
##-litkhdf5-shared-5.2\
##-litkhdf5_cpp-static-5.2_D\
##-litkhdf5_cpp-static-5.2\
##-litkhdf5_cpp-shared-5.2\
#-lITKgiftiio-5.2\
#-litkgdcmsocketxx-5.2\
#-litkgdcmopenjp2-5.2\
#-litkgdcmMSFF-5.2\
#-litkgdcmMEXD-5.2\
#-litkgdcmjpeg16-5.2\
#-litkgdcmjpeg12-5.2\
#-litkgdcmjpeg8-5.2\
#-litkgdcmIOD-5.2\
#-litkgdcmDSED-5.2\
#-litkgdcmDICT-5.2\
#-litkgdcmCommon-5.2\
#-litkgdcmcharls-5.2\
#-lITKFFT-5.2\
#-lITKFastMarching-5.2\
#-lITKEXPAT-5.2\
#-litkdouble-conversion-5.2\
#-lITKDiffusionTensorImage-5.2\
#-lITKDICOMParser-5.2\
#-lITKDenoising-5.2\
#-lITKDeformableMesh-5.2\
#-lITKConvolution-5.2\
#-lITKCommon-5.2\
#-lITKColormap-5.2\
#-lITKBiasCorrection-5.2\
#-lPsapi\
#-lITKznz-5.2\
#-litkzlib-5.2\

#LIBS += -ladvapi32
#}
#}
#unix{
#}

#for generating log details #added by parvathy
INCLUDEPATH += $$PWD/AppCommon/spdlog

INCLUDEPATH += $$PWD/../../lib/eigen-3.4.0

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

#RESOURCES += \
 RESOURCES +=   $$PWD/../res/CommonRsc.qrc

DISTFILES += \
    icons/Battery-75.png \
    icons/C-DAC 1.png \
    icons/Footer.png \
    icons/HTIC.png
