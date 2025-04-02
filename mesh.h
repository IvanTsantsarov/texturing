#ifndef MESH_H
#define MESH_H

#include "qtypes.h"
#include <QMatrix4x4>
#include <QPainter>

#include <vector>
using namespace std;

class Surface;

class Mesh
{
public:

    typedef struct Face_struct {
        int a, b, c;
    } Face;

private:
    vector<quint32> mI;
    vector<QVector3D> mV, mVt, mVs;
    vector<QPointF> mT;
    vector<Face> mF;

public:

    Mesh( float *floats, quint32 floatsCount, quint32 *indices, quint32 indicesCount, float* texCoords );
    void render(Surface* s, QMatrix4x4 t , QMatrix4x4 model, QMatrix4x4 unproj, const QVector3D &view);
};

#endif // MESH_H
