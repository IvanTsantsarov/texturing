#ifndef MESH_H
#define MESH_H

#include "qtypes.h"
#include <QMatrix4x4>
#include <QPainter>

#include <vector>
using namespace std;

class Render;

class Mesh
{
public:

    typedef enum RenderMode_enum {
        Vertices = 0,
        Wired = 1,
        Flat = 2,
        Smooth = 3,
        Textured = 4,
        TexturedSmooth = 5
    } RenderMode;

    typedef struct Vertex_struct {
        QVector3D m, s;
        float z_rec;
    } Vertex;

    typedef struct Face_struct {
        int a, b, c;
        QPointF ta, tb, tc;
        float lambda_div;
        float area;
        void updateLambdaDiv(const QVector3D& v1, const QVector3D& v2, const QVector3D& v3) {
            area = (v2.y() - v3.y()) * (v1.x()-v3.x()) + (v3.x() - v2.x())*(v1.y() - v3.y());
            if( area < 0.0 ) area = -area;
            lambda_div = 1.0f / area;
        }

        // Needed for per pixel approximation (next method).Gets screen coordinates of the pixel.
        // Returns Z of the screen pixel
        // and lambda parameters from barycentric coords
        inline
        float calcPerPixel( float xs, float ys,
                   const Vertex& v1, const Vertex& v2, const Vertex& v3,
                   float& l1_z, float& l2_z, float &l3_z ) {

            float x = (xs - v3.s.x());
            float y = (ys - v3.s.y());

            float area1 = (v2.s.y() - v3.s.y())*x + (v3.s.x() - v2.s.x())*y;
            if( area1 < 0.0 ) area1 = -area1;
            float l1 = area1 * lambda_div;

            float area2 = (v3.s.y() - v1.s.y())*x + (v1.s.x() - v3.s.x())*y;
            if( area2 < 0.0 ) area2 = -area2;
            float l2 = area2 * lambda_div;

            float l3 = 1 - l1 - l2;

            l1_z = l1 * v1.z_rec;
            l2_z = l2 * v2.z_rec;
            l3_z = l3 * v3.z_rec;
            return 1.0f / ( l1_z + l2_z + l3_z );
        }

        // Calculate interpalation of pixel parameter by vertex face values of this parameter
        // and Z value of the pixel. l2_z etc comes from calcPerPixel
        inline
        float interpolate( float p1, float p2, float p3, float l1_z, float l2_z, float l3_z, float z ) {
            return z * ( l1_z * p1 + l2_z * p2 + l3_z * p3 );
        }
    } Face;

    typedef struct V2I_struct {
        int x, y, z;
        V2I_struct(QVector3D& v) { x = v.x(); y = v.y(); z = v.z();  }
    }V3I;

private:
    vector<quint32> mI;
    vector<QVector3D> mV;
    vector<Vertex> mVt;
    vector<Face> mF;
    QImage mTexD;

public:

    Mesh( float *floats, quint32 floatsCount, quint32 *indices, quint32 indicesCount, float* texCoords );
    bool setTextureD(const QString& path);
    void render(Render* rs, QMatrix4x4 t, const QMatrix4x4& model, const QMatrix4x4& unproj,
                const QVector3D& view, RenderMode mode = Flat );

    static Mesh* genCube();
    static Mesh *genSphere();
    static Mesh *genToroid();
};

#endif // MESH_H
