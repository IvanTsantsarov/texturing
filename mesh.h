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

    typedef enum RenderMode_enum {
        Dots = 0,
        Wired = 1,
        Flat = 2,
        Smooth = 3,
        Textured = 4,
        TexturedSmooth = 5
    } RenderMode;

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
    void render(Surface* s, QMatrix4x4 t, const QMatrix4x4& model, const QMatrix4x4& unproj,
                const QVector3D& view, RenderMode mode = Flat );
};

#endif // MESH_H
