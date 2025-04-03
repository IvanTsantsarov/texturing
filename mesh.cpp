#include "mesh.h"
#include "surface.h"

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
    mT.resize(indicesCount * 2);

    int indexIndices = 0;
    int tcIndices = 0;
    for( int fi = 0; fi < facesCount; fi ++) {
        Face f;
        QPointF tc;

        f.a = indices[indexIndices];
        tc.setX( texCoords[tcIndices++] );
        tc.setY( texCoords[tcIndices++] );
        mT[indexIndices ++] = tc;

        f.b = indices[indexIndices];
        tc.setX( texCoords[tcIndices++] );
        tc.setY( texCoords[tcIndices++] );
        mT[indexIndices ++] = tc;

        f.c = indices[indexIndices];
        tc.setX( texCoords[tcIndices++] );
        tc.setY( texCoords[tcIndices++] );
        mT[indexIndices ++] = tc;

        mF[fi] = f;
    }
}

void Mesh::render(Surface* s, QMatrix4x4 t, const QMatrix4x4& model, const QMatrix4x4& unproj, const QVector3D& view, RenderMode mode )
{
    // Transform vertices
    for( uint vi = 0; vi < mV.size(); vi ++) {
        Vertex& v = mVt[vi];
        v.s = t.map( mV[vi] );
        v.m = model.map( mV[vi] );
        v.z_rec = 1.0f / v.m.z();
    }

    for( uint fi = 0; fi < mF.size(); fi ++) {
        Face & f = mF[fi];

        // Back face culling
        if( QVector3D::dotProduct( QVector3D::crossProduct(mVt[f.b].s - mVt[f.a].s, mVt[f.c].s - mVt[f.a].s), view ) < 0.0 ) {
            continue;
        }

        // Update lambda divisor for per pixel calculations
        f.updateLambdaDiv( mVt[f.a].s, mVt[f.b].s, mVt[f.c].s );

        QVector3D normal = QVector3D::crossProduct(mVt[f.b].m - mVt[f.a].m, mVt[f.c].m - mVt[f.a].m);
        float cosAlpha = QVector3D::dotProduct( normal.normalized(), QVector3D(0, 0, 1) );

        QPointF p1 = mVt[f.a].s.toPointF();
        QPointF p2 = mVt[f.b].s.toPointF();
        QPointF p3 = mVt[f.c].s.toPointF();

        QPointF t1 = mT[f.a];
        QPointF t2 = mT[f.b];
        QPointF t3 = mT[f.c];

        Surface::Polygon poly;
        if( mode > RenderMode::Wired ) {
            poly = s->rasterPolygon(p1.x(), p1.y(), p2.x(), p2.y(), p3.x(), p3.y() );
        }

        switch( mode ) {
            case RenderMode::Dots:
                break;

            case RenderMode::Wired:
            {
                Surface::Pixel p(255, 255, 255);
                s->drawLine(p1.x(), p1.y(), p2.x(), p2.y(), p);
                s->drawLine(p2.x(), p2.y(), p3.x(), p3.y(), p);
                s->drawLine(p3.x(), p3.y(), p1.x(), p1.y(), p);
                break;
            }
            case RenderMode::Flat:
            case RenderMode::Smooth:
            case RenderMode::Textured:
            // case RenderMode::TexturedSmooth:

                // if polygon is out of the screen
                if( !poly.isValid() ) {
                    break;
                }

                for( quint32 y = poly.ystart; y < poly.yend; y ++) {
                    for( quint32 x = poly.leftContour[y]; x < poly.rightContour[y]; x ++) {

                        int r, g, b;

                        switch(mode) {
                            case RenderMode::Flat: r = g = b = 150 * cosAlpha; break;
                            case RenderMode::Smooth:
                            case RenderMode::Textured:
                            {
                                float l1_z, l2_z, l3_z;
                                float z = f.calcPerPixel(x, y, mVt[f.a], mVt[f.b], mVt[f.c], l1_z, l2_z, l3_z);
                                if( mode == RenderMode::Smooth ) {
                                    r = g = b = 150 * fabs(z);
                                }else {
                                    float tx = f.interpolate(mT[f.a].x(), mT[f.b].x(), mT[f.c].x(), l1_z, l2_z, l3_z, z);
                                    float ty = f.interpolate(mT[f.a].y(), mT[f.b].y(), mT[f.c].y(), l1_z, l2_z, l3_z, z);
                                    r = g = b = tx * ty; // TODO: show a texture here
                                }
                            }
                        }
                        s->setPixelFast(x, y, Surface::Pixel(r, g, b, 255));
                    }
                }
            break;
            default:
                printf("Render mode not available!\n");
                break;
        }
    }
}



