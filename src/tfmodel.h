// SPDX-FileCopyrightText: 2024 Open Mobile Platform LLC <community@omp.ru>
// SPDX-License-Identifier: BSD-3-Clause

#ifndef TFMODEL_H
#define TFMODEL_H

#include <QString>
#include "tensorflow/lite/model.h"
#include "tensorflow/lite/interpreter.h"
#include "tensorflow/lite/kernels/register.h"

class TFModel
{
public:
    virtual ~TFModel(){};
    virtual bool initModel(const QString &modelFile, const QString &labelsFile, bool useGpu, int numThreads) = 0;

protected:
    std::unique_ptr<tflite::FlatBufferModel> m_model;
    tflite::ops::builtin::BuiltinOpResolver m_resolver;
    std::unique_ptr<tflite::Interpreter> m_interpreter;
};

#endif // TFMODEL_H
