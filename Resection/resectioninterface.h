#ifndef RESECTIONINTERFACE_H
#define RESECTIONINTERFACE_H

#include <QObject>
#include <QWidget>
#include <QFile>
#include <QDir>
#include "resectionvisualization.h"
#include "resectionui.h"

class ResectionInterface : public QWidget
{
    Q_OBJECT
public:
    explicit ResectionInterface(QWidget *parent = nullptr);

    ResectionUI* m_objRes;
    ResectionVisualization* m_objResProcess;
	
	void initializeResection();

signals:
    void checkpointVerificationRequested(int bonetype);

public slots:
	void resetUI();
    void logResectionValues();
    void ResectionValues();


};

#endif // RESECTIONINTERFACE_H
