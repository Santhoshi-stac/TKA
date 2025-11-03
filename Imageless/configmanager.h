#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QSettings>
#include <QString>
#include <QDir>
#include <QDebug>

class ConfigManager {
public:
    static ConfigManager& instance() {
        static ConfigManager instance;
        return instance;
    }

    QString getCameraIP() const { return settings.value("Camera/IP", "Defualt").toString(); }
    QString getCameraPort() const { return settings.value("Camera/Port", "Defualt").toString(); }


    QString getFemurMarkerName() const { return settings.value("Marker/FemurMarkerName", "Default").toString(); }
    QString getTibiaMarkerName() const { return settings.value("Marker/TibiaMarkerName", "Default").toString(); }

    QString getProbeMarkerName() const { return settings.value("Probe/ProbeName", "Default").toString(); }

    //GetCameraData
    QString getCameraDataURL() const {
        return QString("http://%1:%2/GetCameraData")
                .arg(getCameraIP())
                .arg(getCameraPort());
    }

    //FemurSpaceData
    QString getFemurReferenceSpaceURL() const {
        return QString("http://%1:%2/ReferenceSpace?data={%22ReferenceMarker%22:%22%3%22}")
                .arg(getCameraIP())
                .arg(getCameraPort())
                .arg(getFemurMarkerName());
    }

    //TibiaSpaceData
    QString getTibiaReferenceSpaceURL() const {
        return QString("http://%1:%2/ReferenceSpace?data={%22ReferenceMarker%22:%22%3%22}")
                .arg(getCameraIP())
                .arg(getCameraPort())
                .arg(getTibiaMarkerName());
    }

    //HipCenterData
    QString getHipCenterURL() const {
        return QString("http://%1:%2/HipCenter?data={%22ReferenceMarker%22:%22%3%22,%22Method%22:%22AOS%22,%22StartDelay%22:%220%22,%22MaxPoints%22:%224000%22}")
                // return QString("http://%1:%2/HipCenter?data={%22ReferenceMarker%22:%22%3%22,%22StartDelay%22:%220%22,%22MaxPoints%22:%224000%22}")
                .arg(getCameraIP())         // Inserts Camera IP
                .arg(getCameraPort())       // Inserts Camera Port
                .arg(getFemurMarkerName()); // Inserts Femur Marker Name
    }

    //StaticData
    QString getCollectStaticDataURL() const {
        return QString("http://%1:%2/CollectStaticData?data={%22ToolMarker%22:%22%3%22,%22ReferenceMarker%22:%22%4%22,%22MaximumPoint%22:%222000%22,%22StartDelay%22:%220%22}")
                .arg(getCameraIP())
                .arg(getCameraPort())
                .arg(getFemurMarkerName())
                .arg(getTibiaMarkerName());
    }

    //CollectedCountData
    QString getCollectedPointCountURL() const {
        return QString("http://%1:%2/GetCollectedPointCount")
                .arg(getCameraIP())
                .arg(getCameraPort());
    }

    QString getFemurCheckpointURL() const {
        return QString("http://%1:%2/CheckPoint?data={%22ToolMarker%22:%22%3%22,%22ReferenceMarker%22:%22%4%22,%22Type%22:%221%22,%22StartDelay%22:%220%22,%22Fiducialless%22:true}")
                .arg(getCameraIP())
                .arg(getCameraPort())
                .arg(getProbeMarkerName())
                .arg(getFemurMarkerName());
    }

    QString getTibiaCheckpointURL() const {
        return QString("http://%1:%2/CheckPoint?data={%22ToolMarker%22:%22%3%22,%22ReferenceMarker%22:%22%4%22,%22Type%22:%222%22,%22StartDelay%22:%220%22,%22Fiducialless%22:true}")
                .arg(getCameraIP())
                .arg(getCameraPort())
                .arg(getProbeMarkerName())
                .arg(getTibiaMarkerName());
    }

    // File Paths
    QString getFemurLandmarksPath() const {return settings.value( "Paths/FemurLandmarks", "").toString(); }
    QString getTibiaLandmarksPath() const { return  settings.value("Paths/TibiaLandmarks", "").toString(); }
    // QString getFemurCheckpointLandmarksPath() const { return settings.value("Paths/FemurCheckpointLandmarks", "").toString(); }
    // QString getTibiaCheckpointLandmarksPath() const { return settings.value("Paths/TibiaCheckpointLandmarks", "").toString(); }
    QString getFemurGeneratedSTLPath() const { return settings.value("Paths/FemurGeneratedSTL", "").toString(); }
    QString getTibiaGeneratedSTLPath() const { return settings.value("Paths/TibiaGeneratedSTL", "").toString(); }
    QString getNeedleSTLPath() const { return settings.value("Paths/NeedleSTL", "").toString(); }
    QString getFemurSTLExecutablePath() const {  return settings.value("Paths/FemurSTLExecutable", "").toString(); }
    QString getTibiaSTLExecutablePath() const {  return settings.value("Paths/TibiaSTLExecutable", "").toString(); }
    QString getFemurSTLOutputDir() const {  return settings.value("Paths/FemurSTLOutputDir", "").toString(); }
    QString getTibiaSTLOutputDir() const { return settings.value("Paths/TibiaSTLOutputDir", "").toString(); }
    QString getFemurDummySTLPath() const {  return settings.value("Paths/FemurDummySTL", "").toString(); }
    QString getTibiaDummySTLPath() const { return  settings.value("Paths/TibiaDummySTL", "").toString(); }


    void reloadSettings() {
        settings.sync();  // Ensure settings are saved before reloading
        settings.~QSettings();  // Explicitly destroy the old instance
        //new (&settings) QSettings("C:/Users/athiy/OneDrive/Desktop/config.ini", QSettings::IniFormat);
        new (&settings) QSettings(QDir::currentPath() + "/Paths/config.ini", QSettings::IniFormat);
    }

private:
    QSettings settings;
    //ConfigManager() : settings("C:/Users/athiy/OneDrive/Desktop/config.ini", QSettings::IniFormat) {}
    ConfigManager() : settings(QDir::currentPath() + "/Paths/config.ini", QSettings::IniFormat) {}
    ~ConfigManager() {}
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;
};

#endif // CONFIGMANAGER_H
