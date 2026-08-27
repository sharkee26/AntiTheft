#ifndef SENSORMODEL_H
#define SENSORMODEL_H

#include <QMutex>
#include <QVector>

#include "tfmodel.h"

class SensorModel : public TFModel
{
public:
    SensorModel();

    bool initModel(const QString &modelFile,
                   const QString &labelsFile,
                   bool useGpu,
                   int numThreads) override;

    float predict(const QVector<float> &features);

private:
    QMutex m_mutex;

    bool loadModel(const QString &modelFile,
                   bool useGpu);
};

#endif