#pragma once

#include <QVector>

struct SensorFrame;

class FeatureBuilder
{
public:
    static QVector<float> build(const QVector<SensorFrame>& data);
};