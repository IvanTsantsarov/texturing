#include "mesh.h"
#include "render.h"
#include "calc.h"

#define ANGLE_CHANGE_TICK 100

Render::Render(quint32 resx, quint32 resy, Pixel clearColor ) :
    Surface( resx, resy, clearColor), mClearColor(clearColor)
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
        0, 0,  1, 0,  1, 1,
        0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,
        0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,
        0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,
        0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,
        0, 0,  1, 1,  0, 1,
        0, 0,  1, 0,  1, 1,
        0, 0,  1, 1,  0, 1
    };

    mMesh = new Mesh( va, sizeof(va) / sizeof(float), ia, sizeof(ia) / sizeof(quint32), ta );
    //mMesh = new Mesh( va, 9, ia, 3, ta ); // test only one triangle
    // mMesh = new Mesh( va, 18, ia, 6, ta ); // test two triangles

    mCounter = ANGLE_CHANGE_TICK;

    mBufferImage = new QImage ((uchar*)buffer(), resx, resy, QImage::Format_RGBA8888 );
}

Render::~Render()
{
    delete mMesh;
    delete mBufferImage;
}

QImage* Render::update()
{
    clear();

    QMatrix4x4 model;

    QVector3D vx(1.0, 0.0, 0.0);
    QVector3D vy(1.0, 1.0, 0.0);
    QVector3D vz(0.0, 0.0, 1.0);

    model.setToIdentity();
    //model.translate( 2, 0);
    model.rotate(mAngleX, vx);
    model.rotate(mAngleY, vy);
    model.rotate(mAngleZ, vz);

    QRect imageRect(0, 0, resX(), resY() );

    QMatrix4x4 view;
    QVector3D target(0, 0, 5);
    QVector3D pos(0, 0, 0);
    QVector3D up(0, 1, 0);

    view.lookAt( target, pos, up );

    QMatrix4x4 proj;
    proj.setToIdentity();
    proj.viewport(imageRect);
    proj.perspective(45, static_cast<float>(imageRect.width())/static_cast<float>(imageRect.height()), 0.1, 100);

    QMatrix4x4 pview = proj * view;
    QMatrix4x4 t = pview * model;
    QMatrix4x4 tinv = pview.inverted();

    mMesh->render(this, t, model, tinv, target-pos, mRenderMode);

    void* dst = mBufferImage->bits();
    void* src = buffer();
    memcpy(dst, src, bytesCount());

    if( !mIsPaused ) {
        mAngleX += mStepX;
        mAngleY += mStepY;
        mAngleZ += mStepZ;

        mCounter ++;
        if( mCounter > ANGLE_CHANGE_TICK ) {
            mStepX = Calc::rnd(0.1, 1.0);
            mStepY = Calc::rnd(0.1, 1.0);
            mStepZ =  Calc::rnd(0.1, 1.0);
            mCounter = 0;
        }
    }

    return mBufferImage;
}


