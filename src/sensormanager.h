#pragma once

#include <QTimer>
#include <QQueue>
#include <QDateTime>
#include <QObject>
#include <QAccelerometer>
#include <QGyroscope>
#include <QAmbientLightSensor>
#include <QProximitySensor>

class SensorModel;

struct SensorFrame
{
    qint64 timestamp;

    double ax;
    double ay;
    double az;

    double gx;
    double gy;
    double gz;

    int light;

    bool proximity;
};

class SensorManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool running READ running NOTIFY runningChanged)

    Q_PROPERTY(double accelX READ accelX NOTIFY accelerometerChanged)
    Q_PROPERTY(double accelY READ accelY NOTIFY accelerometerChanged)
    Q_PROPERTY(double accelZ READ accelZ NOTIFY accelerometerChanged)

    Q_PROPERTY(double gyroX READ gyroX NOTIFY gyroscopeChanged)
    Q_PROPERTY(double gyroY READ gyroY NOTIFY gyroscopeChanged)
    Q_PROPERTY(double gyroZ READ gyroZ NOTIFY gyroscopeChanged)

    Q_PROPERTY(QString light READ light NOTIFY lightChanged)

    Q_PROPERTY(bool proximity READ proximity NOTIFY proximityChanged)

    Q_PROPERTY(QString features READ features NOTIFY featuresChanged)

    Q_PROPERTY(float threatScore READ threatScore NOTIFY threatScoreChanged)

    Q_PROPERTY(bool alarmActive READ alarmActive NOTIFY alarmActiveChanged)

    Q_PROPERTY(double threshold READ threshold WRITE setThreshold NOTIFY thresholdChanged)

    Q_PROPERTY(int sensitivity READ sensitivity WRITE setSensitivity NOTIFY sensitivityChanged)

public:
    explicit SensorManager(QObject *parent = nullptr);
    ~SensorManager();

    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void dismissAlarm();

    bool alarmActive() const { return m_alarmActive; }

    double threshold() const { return m_threshold; }
    void setThreshold(double value);

    int sensitivity() const { return m_sensitivity; }
    void setSensitivity(int value);

    bool running() const;

    double accelX() const { return m_ax; }
    double accelY() const { return m_ay; }
    double accelZ() const { return m_az; }

    double gyroX() const { return m_gx; }
    double gyroY() const { return m_gy; }
    double gyroZ() const { return m_gz; }

    QString light() const { 
        switch (m_light) {
            
        case 1:
            return "Dark";
        case 2:
            return "Twilight";
        case 3:
            return "Light";
        case 4:
            return "Bright";
        case 5:
            return "Sunny";
        default:
            return "Unknown";
        }
    }

    bool proximity() const { return m_proximity; }

    QString features() const;

    float threatScore() const;

signals:
    void runningChanged();
    void accelerometerChanged();
    void gyroscopeChanged();
    void lightChanged();
    void proximityChanged();
    void featuresChanged();
    void threatScoreChanged();

    void alarmActiveChanged();
    void thresholdChanged();
    void sensitivityChanged();

    void theftDetected();

private:
    QAccelerometer m_accelerometer;
    QGyroscope m_gyroscope;
    QAmbientLightSensor m_lightSensor;
    QProximitySensor m_proximitySensor;
    QString m_features;
    SensorModel *m_model = nullptr;

    bool m_running = false;

    double m_ax = 0;
    double m_ay = 0;
    double m_az = 0;

    double m_gx = 0;
    double m_gy = 0;
    double m_gz = 0;

    int m_light = 0;

    bool m_proximity = false;

    QTimer m_historyTimer;
    QQueue<SensorFrame> m_history;

    float m_threatScore = 0.0f;

    int m_requiredConsecutive = 10;

    double m_threshold = 0.85;
    int m_sensitivity = 0;
    int m_consecutiveAboveThreshold = 0;
    bool m_alarmActive = false;
};