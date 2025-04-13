#include <QtMath>
#include "mesh.h"


Mesh *Mesh::genCube()
{
    float s = 0.5f;
    float va[] = {
        -s, s, s,
        s, s, s,
        s, s,-s,
        -s, s,-s,

        -s,-s, s,
        s,-s, s,
        s,-s,-s,
        -s,-s,-s
    };



    quint32 ia[] = {
        0, 1, 2, 0, 2, 3, // top
        4, 7, 6, 4, 6, 5, // bottom
        5, 1, 0, 5, 0, 4, // front
        6, 7, 3, 6, 3, 2, // back
        7, 4, 0, 7, 0, 3, // left
        6, 2, 1, 6, 1, 5 // right
    };

    float ta[] = {
        0, 0,  1, 0,  1, 1,   0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,   0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,   0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,   0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,   0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,   0, 0,  1, 1,  0, 1
    };

    return new Mesh( va, sizeof(va) / sizeof(float), ia, sizeof(ia) / sizeof(quint32), ta );
    // mMesh = new Mesh( va, 9, ia, 3, ta ); // test only one triangle
    // mMesh = new Mesh( va, 18, ia, 6, ta ); // test two triangles
}

Mesh *Mesh::genSphere()
{
    float radius = 0.5f;
    float resolution = 20;
    float angleStep = qDegreesToRadians( 360.0f / resolution);
    float normRad = 1.0f / qDegreesToRadians(360.0f);

    std::vector<float> vertices;
    std::vector<quint32> indices;
    std::vector<float> texc;

    auto getIndex = [resolution](int h, int v) {
        return h + v * resolution;
    };

    for( int iv = 0; iv < resolution; iv ++ ) {
        float angleBeta = iv * angleStep;
        float z = radius * cos( angleBeta );
        float radiusH = radius * sin( angleBeta );
        for( int ih = 0; ih < resolution; ih ++ ) {
            float angleAlpha = ih * angleStep;
            float x = radiusH * sin( angleAlpha );
            float y = radiusH * cos( angleAlpha );
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            if( iv > 0 && ih > 0 ) {
                indices.push_back(getIndex(ih-1, iv-1));
                texc.push_back((angleAlpha-angleStep) * normRad);
                texc.push_back((angleBeta-angleStep) * normRad);

                indices.push_back(getIndex(ih-1, iv));
                texc.push_back((angleAlpha-angleStep) * normRad);
                texc.push_back((angleBeta) * normRad);

                indices.push_back(getIndex(ih, iv));
                texc.push_back((angleAlpha) * normRad);
                texc.push_back((angleBeta) * normRad);


                indices.push_back(getIndex(ih-1, iv-1));
                texc.push_back((angleAlpha-angleStep) * normRad);
                texc.push_back((angleBeta-angleStep) * normRad);

                indices.push_back(getIndex(ih, iv));
                texc.push_back((angleAlpha) * normRad);
                texc.push_back((angleBeta) * normRad);

                indices.push_back(getIndex(ih, iv-1));
                texc.push_back((angleAlpha) * normRad);
                texc.push_back((angleBeta-angleStep) * normRad);
            }
        }
    }

    return new Mesh( vertices.data(), vertices.size(), indices.data(), indices.size(), texc.data() );

}


Mesh *Mesh::genToroid()
{
    float radius = 0.5f;
    float radiusIn = 0.2f;

    float resolution = 20;
    float angleStep = qDegreesToRadians( 360.0f / resolution);
    float normRad = 1.0f / qDegreesToRadians(360.0f);

    std::vector<float> vertices;
    std::vector<quint32> indices;
    std::vector<float> texc;

    auto getIndex = [resolution](int h, int v) {
        return h + v * resolution;
    };

    for( int iv = 0; iv < resolution; iv ++ ) {
        float angleAlpha = iv * angleStep;
        QMatrix4x4 rotMat;
        rotMat.setToIdentity();
        rotMat.rotate(qRadiansToDegrees(angleAlpha), QVector3D(0.0, 1.0, 0.0));

        for( int ih = 0; ih < resolution; ih ++ ) {
            float angleBeta = ih * angleStep;

            float cx = radius + radiusIn * sin( angleBeta );
            float cy = radiusIn * cos( angleBeta );
            float cz = 0;
            QVector3D v( cx, cy, cz);
            QVector3D vr = rotMat.map(v);

            vertices.push_back(vr.x());
            vertices.push_back(vr.y());
            vertices.push_back(vr.z());

            if( iv > 0 && ih > 0 ) {
                indices.push_back(getIndex(ih-1, iv-1));
                texc.push_back((angleAlpha-angleStep) * normRad);
                texc.push_back((angleBeta-angleStep) * normRad);

                indices.push_back(getIndex(ih-1, iv));
                texc.push_back((angleAlpha-angleStep) * normRad);
                texc.push_back((angleBeta) * normRad);

                indices.push_back(getIndex(ih, iv));
                texc.push_back((angleAlpha) * normRad);
                texc.push_back((angleBeta) * normRad);


                indices.push_back(getIndex(ih-1, iv-1));
                texc.push_back((angleAlpha-angleStep) * normRad);
                texc.push_back((angleBeta-angleStep) * normRad);

                indices.push_back(getIndex(ih, iv));
                texc.push_back((angleAlpha) * normRad);
                texc.push_back((angleBeta) * normRad);

                indices.push_back(getIndex(ih, iv-1));
                texc.push_back((angleAlpha) * normRad);
                texc.push_back((angleBeta-angleStep) * normRad);
            }
        }
    }

    return new Mesh( vertices.data(), vertices.size(), indices.data(), indices.size(), texc.data() );
}

