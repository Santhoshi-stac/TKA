#ifndef COMPUTEHUVALUE_H
#define COMPUTEHUVALUE_H

#include <QObject>
#include <vtkDICOMImageReader.h>
#include <QDebug>
#include <qdir.h>

#include "itkImageIOBase.h"
#include "itkImageIOFactory.h"
#include "itkGDCMImageIO.h"

#include <vtkMarchingCubes.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <QString>
#include <vtkSmartPointer.h>
#include <vtkImageData.h>
#include <vector>

class ComputeHUValue : public QObject
{
    Q_OBJECT
public:
    explicit ComputeHUValue(QObject *parent = nullptr);

    bool loadDicomSeries(const QString& qstrDcmPath);
    void computeHUValues();
    void renderBoneSurface(double lowerBound, double upperBound);
    void checkHUValuePresence(double targetValue);
    double setHUValueFromTags();

signals:
    void signalHUValueFromTags(int contourNo, double contourVal);

public slots:

private:
    QString m_dicomDirPath;
    QString m_dicomFilePath;
    vtkSmartPointer<vtkImageData> m_imageData;
    double m_rescaleSlope;
    double m_rescaleIntercept;

    bool readDicomTags();
    int m_dims[3];
    std::vector<double> m_HUValues3D;
    double m_iContourValue;
    int m_iContourNo;

};

#endif // COMPUTEHUVALUE_H
