#include "sensormodel.h"

#include <QDebug>
#include <QMutexLocker>

#include <thread>

#include "tensorflow/lite/delegates/gpu/delegate.h"

SensorModel::SensorModel()
{
}

bool SensorModel::initModel(const QString &modelFile,
                            const QString &labelsFile,
                            bool useGpu,
                            int numThreads)
{
    Q_UNUSED(labelsFile)

    if (!loadModel(modelFile, useGpu))
        return false;

    const auto processorCount = std::thread::hardware_concurrency();

    if (numThreads > -2 &&
        processorCount != 0 &&
        numThreads <= processorCount)
    {
        m_interpreter->SetNumThreads(numThreads);
    }

    return true;
}

bool SensorModel::loadModel(const QString &modelFile,
                            bool useGpu)
{
    QMutexLocker locker(&m_mutex);

    qDebug() << "Loading model:" << modelFile;

    m_model = tflite::FlatBufferModel::BuildFromFile(
                modelFile.toStdString().c_str());

    if (!m_model)
    {
        qDebug() << "Cannot load model.";
        return false;
    }

    tflite::InterpreterBuilder builder(*m_model, m_resolver);

    if (useGpu)
    {
        TfLiteGpuDelegateOptionsV2 options =
                TfLiteGpuDelegateOptionsV2Default();

        auto *delegate =
                TfLiteGpuDelegateV2Create(&options);

        builder.AddDelegate(delegate);
    }

    if (builder(&m_interpreter) != kTfLiteOk)
    {
        qDebug() << "Interpreter error";
        return false;
    }

    if (m_interpreter->AllocateTensors() != kTfLiteOk)
    {
        qDebug() << "AllocateTensors error";
        return false;
    }

    qDebug() << "TensorFlow model loaded.";

    return true;
}

float SensorModel::predict(const QVector<float> &features)
{
    QMutexLocker locker(&m_mutex);

    if (!m_interpreter)
    {
        qDebug() << "Interpreter not initialized";
        return 0.0f;
    }

    int input = m_interpreter->inputs()[0];

    float *inputTensor =
            m_interpreter->typed_tensor<float>(input);

    if (!inputTensor)
    {
        qDebug() << "Input tensor is null";
        return 0.0f;
    }

    for (int i = 0; i < features.size(); ++i)
        inputTensor[i] = features[i];

    if (m_interpreter->Invoke() != kTfLiteOk)
    {
        qDebug() << "Invoke failed";
        return 0.0f;
    }

    int output = m_interpreter->outputs()[0];

    float *outputTensor =
            m_interpreter->typed_tensor<float>(output);

    return outputTensor[0];
}