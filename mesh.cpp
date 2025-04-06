#include "mesh.h"
#include "render.h"
#include "calc.h"

Mesh::Mesh(float *floats, quint32 floatsCount, quint32 *indices, quint32 indicesCount, float* texCoords)
{
    Q_ASSERT( (floatsCount % 3) == 0 );
    Q_ASSERT( (indicesCount % 3) == 0 );

    int vertCount = floatsCount / 3;
    mV.resize(vertCount);
    mVt.resize(vertCount);

    int indexFloat = 0;
    for( int i = 0; i < vertCount; i ++) {
        QVector3D v;
        v.setX( floats[indexFloat ++] );
        v.setY( floats[indexFloat ++] );
        v.setZ( floats[indexFloat ++] );
        mV[i] = v;
    }

    int facesCount = indicesCount / 3;
    mF.resize(facesCount);

    int indexIndices = 0;
    int tcIndices = 0;
    for( int fi = 0; fi < facesCount; fi ++) {
        Face f;

        f.a = indices[indexIndices ++];
        f.ta.setX( texCoords[tcIndices++] );
        f.ta.setY( texCoords[tcIndices++] );

        f.b = indices[indexIndices ++];
        f.tb.setX( texCoords[tcIndices++] );
        f.tb.setY( texCoords[tcIndices++] );

        f.c = indices[indexIndices ++];
        f.tc.setX( texCoords[tcIndices++] );
        f.tc.setY( texCoords[tcIndices++] );

        mF[fi] = f;
    }

    setTextureD("://res/texd1.png");
}

bool Mesh::setTextureD(const QString &path)
{
    mTexD = QImage(path);
    return mTexD.isNull();
}

void Mesh::render(Render* rs, QMatrix4x4 mvp, const QMatrix4x4& mview, const QMatrix4x4& mvp_inv,
                  const QVector3D& view, RenderMode mode )
{
    float minz = 10000.0f;
    float maxz = -10000.0f;

    // Transform vertices
    for( uint vi = 0; vi < mV.size(); vi ++) {
        Vertex& v = mVt[vi];
        v.s = mvp.map( mV[vi] );
        v.m = mview.map( mV[vi] );
        v.z_rec = 1.0f / v.m.z();

        if( v.m.z() < minz) {
            minz = v.m.z();
        }else
        if( v.m.z() > maxz) {
            maxz = v.m.z();
        }
    }


    for( uint fi = 0; fi < mF.size(); fi ++) {
        Face & f = mF[fi];

        // Back face culling
        if( rs->isBackfaceCull() ) {
            if( QVector3D::dotProduct( QVector3D::crossProduct(mVt[f.b].s - mVt[f.a].s, mVt[f.c].s - mVt[f.a].s), view ) < 0.0 )
                continue;
        }

        // Update lambda divisor for per pixel calculations
        f.updateLambdaDiv( mVt[f.a].s, mVt[f.b].s, mVt[f.c].s );

        QVector3D normal = QVector3D::crossProduct(mVt[f.b].m - mVt[f.a].m, mVt[f.c].m - mVt[f.a].m);
        float cosAlpha = QVector3D::dotProduct( normal.normalized(), QVector3D(0, 0, 1) );

        QPointF p1 = mVt[f.a].s.toPointF();
        QPointF p2 = mVt[f.b].s.toPointF();
        QPointF p3 = mVt[f.c].s.toPointF();

        QPointF t1 = f.ta;
        QPointF t2 = f.tb;
        QPointF t3 = f.tc;

        Surface::Polygon poly;
        if( mode > RenderMode::Wired ) {
            poly = rs->rasterPolygon(p1.x(), p1.y(), p2.x(), p2.y(), p3.x(), p3.y() );
        }

        switch( mode ) {
            case RenderMode::Vertices:
            {
                Surface::Pixel p(255, 255, 255);
                int radius = 3;
                rs->drawCirle(p1.x(), p1.y(), radius, p);
                rs->drawCirle(p2.x(), p2.y(), radius, p);
                rs->drawCirle(p3.x(), p3.y(), radius, p);
            }
            break;


            case RenderMode::Wired:
            {
                Surface::Pixel p(255, 255, 255);
                rs->drawLine(p1.x(), p1.y(), p2.x(), p2.y(), p);
                rs->drawLine(p2.x(), p2.y(), p3.x(), p3.y(), p);
                rs->drawLine(p3.x(), p3.y(), p1.x(), p1.y(), p);
                break;
            }
            case RenderMode::Flat:
            case RenderMode::Smooth:
            case RenderMode::Textured:
            case RenderMode::TexturedSmooth:

                // if polygon is out of the screen
                if( !poly.isValid() ) {
                    break;
                }

                for( quint32 y = poly.ystart; y < poly.yend; y ++) {
                    for( quint32 x = poly.leftContour[y]; x < poly.rightContour[y]; x ++) {

                        int r, g, b;

                        switch(mode) {
                            case RenderMode::Flat:
                                r = g = b = 150 * cosAlpha;
                                break;
                            case RenderMode::Smooth:
                            case RenderMode::Textured:
                            case RenderMode::TexturedSmooth:
                            {
                                float l1_z, l2_z, l3_z;
                                float z = f.calcPerPixel(x, y, mVt[f.a], mVt[f.b], mVt[f.c], l1_z, l2_z, l3_z);

                                // perform depth buffer check
                                if( !rs->checkZ(x, y, z)) {
                                    continue;
                                }

                                float shade = Calc::clamp( Calc::normalize(z, minz, maxz) );

                                if( mode == RenderMode::Smooth ) {
                                    r = g = b = shade * 200;
                                }else {
                                    float tx = f.interpolate(t1.x(), t2.x(), t3.x(), l1_z, l2_z, l3_z, z);
                                    float ty = f.interpolate(t1.y(), t2.y(), t3.y(), l1_z, l2_z, l3_z, z);
                                    tx *= mTexD.width();
                                    ty *= mTexD.height();
                                    tx = Calc::clamp( tx, 0, mTexD.width()-1);
                                    ty = Calc::clamp( ty, 0, mTexD.height()-1);
                                    QRgb rgb = mTexD.pixel(tx, ty);
                                    r = qRed(rgb);
                                    g = qGreen(rgb);
                                    b = qBlue(rgb);


                                    if( mode == RenderMode::TexturedSmooth) {
                                        r *= shade;
                                        g *= shade;
                                        b *= shade;
                                    }
                                }
                            }
                        }
                        rs->setPixelFast(x, y, Surface::Pixel(r, g, b, 255));
                    }
                }
            break;
            default:
                printf("Render mode not available!\n");
                break;
        }
    }
}

