// SPDX-FileCopyrightText: 2024 Open Mobile Platform LLC <community@omp.ru>
// SPDX-License-Identifier: BSD-3-Clause

#ifndef TFLITESERVICE_H
#define TFLITESERVICE_H

#include <QObject>

class TFModel;

class TFLiteService : public QObject
{
    Q_OBJECT
public:
    explicit TFLiteService(QObject *parent = nullptr);
    ~TFLiteService();

    bool initialized() const;
    bool busy() const;
    template <typename T>
    T *getModel()
    {
        return dynamic_cast<T *>(m_model);
    }

signals:
    void loadModel(TFModel *model, const QString &modelFile, const QString &labelsFile,
                   bool useGpu, int numThreads);
    void initializedChanged(bool initialized);
    void busyChanged(bool busy);

protected slots:
    void handleLoadModel(TFModel *model, const QString &modelFile, const QString &labelsFile,
                         bool useGpu, int numThreads);

protected:
    bool m_initialized;
    bool m_busy;

    void setBusy(bool busy);
    void destroyModel();

private:
    TFModel *m_model;
};

#endif // TFLITESERVICE_H
