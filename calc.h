#ifndef CALC_H
#define CALC_H

#include <QVector3D>

class Calc
{
public:

    Calc();

    static float rnd(float minv, float maxv){
        return minv + (maxv - minv) * static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    }

    static float triangleArea(const QVector3D& a, const QVector3D& b, const QVector3D& c) {
        QVector3D v = QVector3D::crossProduct(b - a, c - a);
        return v.length() * 0.5f;
    }
};

#endif // CALC_H
