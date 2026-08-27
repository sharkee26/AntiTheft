#include "sensormanager.h"
#include "featurebuilder.h"
#include "sensormodel.h"
#include "scaler.h"

#include <QStringList>
#include <QAccelerometerReading>
#include <QGyroscopeReading>
#include <QAmbientLightReading>

SensorManager::SensorManager(QObject *parent)
    : QObject(parent)
{
    setSensitivity(5); // средняя чувствительность по умолчанию

    connect(&m_accelerometer,
            &QAccelerometer::readingChanged,
            this,
            [this]()
            {
                auto r = m_accelerometer.reading();

                if (!r)
                    return;

                m_ax = r->x();
                m_ay = r->y();
                m_az = r->z();

                emit accelerometerChanged();
            });

    connect(&m_gyroscope,
            &QGyroscope::readingChanged,
            this,
            [this]()
            {
                auto r = m_gyroscope.reading();

                if (!r)
                    return;

                m_gx = r->x();
                m_gy = r->y();
                m_gz = r->z();

                emit gyroscopeChanged();
            });

    connect(&m_lightSensor,
            &QAmbientLightSensor::readingChanged,
            this,
            [this]()
            {
                auto r = m_lightSensor.reading();

                if (!r)
                    return;

                switch (r->lightLevel())
                {
                case QAmbientLightReading::Dark:
                    m_light = 1;
                    break;

                case QAmbientLightReading::Twilight:
                    m_light = 2;
                    break;

                case QAmbientLightReading::Light:
                    m_light = 3;
                    break;

                case QAmbientLightReading::Bright:
                    m_light = 4;
                    break;

                case QAmbientLightReading::Sunny:
                    m_light = 5;
                    break;

                default:
                    m_light = 0;
                }

                emit lightChanged();
            });

    connect(&m_proximitySensor,
            &QProximitySensor::readingChanged,
            this,
            [this]()
            {
                auto reading = m_proximitySensor.reading();

                if (!reading)
                    return;

                m_proximity = reading->close();

                emit proximityChanged();
            });

    m_historyTimer.setInterval(100);

    connect(&m_historyTimer,
            &QTimer::timeout,
            this,
            [this]()
            {
                SensorFrame frame;

                frame.timestamp = QDateTime::currentMSecsSinceEpoch();

                frame.ax = m_ax;
                frame.ay = m_ay;
                frame.az = m_az;

                frame.gx = m_gx;
                frame.gy = m_gy;
                frame.gz = m_gz;

                frame.light = m_light;
                frame.proximity = m_proximity;

                m_history.enqueue(frame);

                while (!m_history.isEmpty())
                {
                    if (frame.timestamp - m_history.head().timestamp <= 20000)
                        break;

                    m_history.dequeue();
                }

                QVector<SensorFrame> data = m_history.toVector();
                QVector<float> features = FeatureBuilder::build(data);

                if (features.size() != 16)
                {
                    m_features = "Feature error: size != 16";
                    emit featuresChanged();
                    return;
                }

                QVector<float> norm(16);

                for (int i = 0; i < 16; i++) {
                    norm[i] = (features[i] - SCALER_MEAN[i]) / SCALER_SCALE[i];
                }

                float score = m_model->predict(norm);
                m_threatScore = score;
                emit threatScoreChanged();

                if (score >= m_threshold)
                {
                    m_consecutiveAboveThreshold++;
                }
                else
                {
                    m_consecutiveAboveThreshold = 0;
                }

                if (!m_alarmActive &&
                    m_consecutiveAboveThreshold >= m_requiredConsecutive)
                {
                    m_alarmActive = true;
                    emit alarmActiveChanged();
                    emit theftDetected();
                }

                m_features =
                  QString("Mean AX: %1  ").arg(features[0])
                + QString("Mean AY: %1  ").arg(features[1])
                + QString("Mean AZ: %1\n").arg(features[2])

                + QString("Mean GX: %1  ").arg(features[3])
                + QString("Mean GY: %1  ").arg(features[4])
                + QString("Mean GZ: %1\n").arg(features[5])

                + QString("Std AX: %1  ").arg(features[6])
                + QString("Std AY: %1  ").arg(features[7])
                + QString("Std AZ: %1\n").arg(features[8])

                + QString("Std GX: %1  ").arg(features[9])
                + QString("Std GY: %1  ").arg(features[10])
                + QString("Std GZ: %1\n").arg(features[11])

                + QString("Light Mean: %1\n").arg(features[12])
                + QString("Light Delta: %1\n").arg(features[13])
                + QString("Proximity Ratio: %1\n").arg(features[14])
                + QString("Motion Energy: %1\n").arg(features[15]);

                emit featuresChanged();
            });

            m_model = new SensorModel();

            m_model -> initModel(
                "/usr/share/ru.auroraos.AntiTheft/models/antitheft_model.tflite",
                "",
                false,
                2
            );
}

void SensorManager::start()
{
    if (m_running)
        return;

    m_accelerometer.start();
    m_gyroscope.start();
    m_lightSensor.start();
    m_proximitySensor.start();

    m_history.clear();
    m_historyTimer.start();

    m_running = true;
    m_consecutiveAboveThreshold = 0;
    m_alarmActive = false;

    emit runningChanged();
    emit alarmActiveChanged();
}

void SensorManager::stop()
{
    if (!m_running)
        return;

    m_accelerometer.stop();
    m_gyroscope.stop();
    m_lightSensor.stop();
    m_proximitySensor.stop();

    m_historyTimer.stop();
    m_history.clear();

    m_features.clear();

    m_threatScore = 0.0f;

    m_ax = 0;
    m_ay = 0;
    m_az = 0;

    m_gx = 0;
    m_gy = 0;
    m_gz = 0;

    m_light = 0;

    m_proximity = false;

    m_running = false;

    m_consecutiveAboveThreshold = 0;
    m_alarmActive = false;

    emit accelerometerChanged();
    emit gyroscopeChanged();
    emit lightChanged();
    emit runningChanged();
    emit proximityChanged();
    emit featuresChanged();
    emit threatScoreChanged();
    emit alarmActiveChanged();
}

bool SensorManager::running() const
{
    return m_running;
}

QString SensorManager::features() const
{
    return m_features;
}

float SensorManager::threatScore() const
{
    return m_threatScore;
}

void SensorManager::dismissAlarm()
{
    if (!m_alarmActive)
        return;

    m_alarmActive = false;
    m_consecutiveAboveThreshold = 0;

    emit alarmActiveChanged();
}

void SensorManager::setThreshold(double value)
{
    if (qFuzzyCompare(m_threshold, value))
        return;

    m_threshold = value;
    emit thresholdChanged();
}

void SensorManager::setSensitivity(int value)
{
    value = qBound(1, value, 10);

    if (m_sensitivity == value)
        return;

    m_sensitivity = value;

    const double t = (m_sensitivity - 1) / 9.0;

    m_threshold = 0.95 + t * (0.60 - 0.95);
    m_requiredConsecutive = qRound(15 + t * (4.0 - 15.0));

    emit sensitivityChanged();
    emit thresholdChanged();
}

SensorManager::~SensorManager()
{
    delete m_model;
}