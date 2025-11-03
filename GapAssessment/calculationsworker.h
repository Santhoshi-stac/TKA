#ifndef CALCULATIONSWORKER_H
#define CALCULATIONSWORKER_H

#include <QObject>
#include <qthread.h>
#include <qdebug.h>
#include <spdlog.h>

#include <GapAssessment/calculations.h>


class CalculationsWorker : public QObject
{
    Q_OBJECT
public:
    explicit CalculationsWorker(QObject *parent = nullptr);
    ~CalculationsWorker();

    Calculations *m_objCalculations;

signals:

public slots:
    void slotStartWorker();

private:
    QThread workerThread;
};

#endif // CALCULATIONSWORKER_H
