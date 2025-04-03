#ifndef CALC_H
#define CALC_H

#include <QVector3D>

class Calc
{
public:

    Calc();

    inline static float normalize( float val, float vmin, float vmax )  {
        return (val - vmin) / (vmax - vmin);
    }

    inline static float clamp(float v, float minv, float maxv) {
        if( v < minv ){
            v =  minv;
        }
        else
        if( v > maxv ) {
            v = maxv;
        }
        return v;
    }

    inline static float clamp01(float v) {
        return Calc::clamp(v, 0.0f, 1.0f );
    }

    inline float triangleAreaBy2( const QVector3D& v1, const QVector3D& v2, const QVector3D& v3) {
        float area2 = (v2.y() - v3.y()) * (v1.x() - v3.x()) + (v1.y() - v3.y()) * (v3.x() - v2.x());
        return area2;
    }


    static float rnd(float minv, float maxv){
        return minv + (maxv - minv) * static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    }

    static float triangleArea(const QVector3D& a, const QVector3D& b, const QVector3D& c) {
        QVector3D v = QVector3D::crossProduct(b - a, c - a);
        return v.length() * 0.5f;
    }
};

#endif // CALC_H
