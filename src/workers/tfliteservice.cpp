// SPDX-FileCopyrightText: 2024 Open Mobile Platform LLC <community@omp.ru>
// SPDX-License-Identifier: BSD-3-Clause

#include "tfliteservice.h"
#include "src/tfmodel.h"

TFLiteService::TFLiteService(QObject *parent)
    : QObject(parent), m_initialized(false), m_busy(false), m_model(nullptr)
{
    connect(this, &TFLiteService::loadModel, this, &TFLiteService::handleLoadModel);
}

TFLiteService::~TFLiteService()
{
    destroyModel();
}

bool TFLiteService::initialized() const
{
    return m_initialized;
}

bool TFLiteService::busy() const
{
    return m_busy;
}

void TFLiteService::handleLoadModel(TFModel *model, const QString &modelFile,
                                    const QString &labelsFile, bool useGpu, int numThreads)
{
    if (initialized())
        destroyModel();

    m_model = model;
    if (m_model) {
        setBusy(true);
        m_initialized = m_model->initModel(modelFile, labelsFile, useGpu, numThreads);
        setBusy(false);
        emit initializedChanged(m_initialized);
    }
}

void TFLiteService::setBusy(bool busy)
{
    if (m_busy == busy)
        return;

    m_busy = busy;
    emit busyChanged(busy);
}

void TFLiteService::destroyModel()
{
    if (m_model) {
        delete m_model;
        m_model = nullptr;
    }
    m_initialized = false;
    emit initializedChanged(m_initialized);
}
