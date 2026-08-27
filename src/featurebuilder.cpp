#include "featurebuilder.h"
#include "sensormanager.h"

#include <QtMath>

namespace {
constexpr double GRAVITY = 9.81; // м/с^2
}

QVector<float> FeatureBuilder::build(const QVector<SensorFrame>& data)
{
    QVector<float> features;

    if (data.isEmpty())
        return features;

    const int n = data.size();

    double axMean = 0, ayMean = 0, azMean = 0;
    double gxMean = 0, gyMean = 0, gzMean = 0;

    double lightMean = 0;

    int proximityCount = 0;

    double lightMin = 1e9;
    double lightMax = -1e9;

    double motionEnergy = 0;

    // =========================
    // Средние значения
    // =========================

    for (const auto &f : data)
    {
        axMean += f.ax;
        ayMean += f.ay;
        azMean += f.az;

        gxMean += f.gx;
        gyMean += f.gy;
        gzMean += f.gz;

        lightMean += f.light;

        if (f.proximity)
            proximityCount++;

        lightMin = qMin(lightMin, double(f.light));
        lightMax = qMax(lightMax, double(f.light));

        // Убираем постоянный вклад гравитации (~9.81 м/с^2),
        // иначе это слагаемое всегда ~90-150 и не несёт информации.
        const double instMagSq = f.ax*f.ax + f.ay*f.ay + f.az*f.az;
        const double excess = instMagSq - (GRAVITY * GRAVITY);
        motionEnergy += excess > 0 ? excess : 0.0;
    }

    axMean /= n;
    ayMean /= n;
    azMean /= n;

    gxMean /= n;
    gyMean /= n;
    gzMean /= n;

    lightMean /= n;

    motionEnergy /= n;

    // =========================
    // Стандартное отклонение
    // =========================

    double axStd = 0;
    double ayStd = 0;
    double azStd = 0;

    double gxStd = 0;
    double gyStd = 0;
    double gzStd = 0;

    for (const auto &f : data)
    {
        axStd += qPow(f.ax - axMean, 2);
        ayStd += qPow(f.ay - ayMean, 2);
        azStd += qPow(f.az - azMean, 2);

        gxStd += qPow(f.gx - gxMean, 2);
        gyStd += qPow(f.gy - gyMean, 2);
        gzStd += qPow(f.gz - gzMean, 2);
    }

    axStd = qSqrt(axStd / n);
    ayStd = qSqrt(ayStd / n);
    azStd = qSqrt(azStd / n);

    gxStd = qSqrt(gxStd / n);
    gyStd = qSqrt(gyStd / n);
    gzStd = qSqrt(gzStd / n);

    // =========================
    // Формируем признаки
    // =========================

    features
            << float(axMean)
            << float(ayMean)
            << float(azMean)

            << float(gxMean)
            << float(gyMean)
            << float(gzMean)

            << float(axStd)
            << float(ayStd)
            << float(azStd)

            << float(gxStd)
            << float(gyStd)
            << float(gzStd)

            << float(lightMean)

            << float(lightMax - lightMin)

            << float(proximityCount) / float(n)

            << float(motionEnergy);

    return features;
}