#include "mesh.h"
#include "render.h"
#include "calc.h"

#define ANGLE_CHANGE_TICK 100

void Render::deleteMesh()
{
    if( mMesh ){
        delete mMesh;
        mMesh = NULL;
    }
}

Render::Render(quint32 resx, quint32 resy, Pixel clearColor ) :
    Surface( resx, resy, clearColor), mClearColor(clearColor)
{

    mCounter = ANGLE_CHANGE_TICK;

    mBufferImage = new QImage ((uchar*)buffer(), resx, resy, QImage::Format_RGBA8888 );

    mBufferZ = new float[pixelsCount()];

    mMesh = Mesh::genCube();
}

Render::~Render()
{
    deleteMesh();
    delete mBufferImage;
    delete [] mBufferZ;
}

void Render::reset()
{
    mAngleX = mAngleY = mAngleZ = 0.0f;
}

void Render::meshCube()
{
    deleteMesh();
    mMesh = Mesh::genCube();
}

void Render::meshSphere()
{
    deleteMesh();
    mMesh = Mesh::genSphere();
}

void Render::meshToroid()
{
    deleteMesh();
    mMesh = Mesh::genToroid();
}

QImage* Render::update()
{
    clear();

    QMatrix4x4 model;

    QVector3D vx(1.0, 0.0, 0.0);
    QVector3D vy(1.0, 1.0, 0.0);
    QVector3D vz(0.0, 0.0, 1.0);

    model.setToIdentity();
    // model.translate( 0, 0, 1);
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

    QMatrix4x4 mview = view * model;
    QMatrix4x4 mvp = proj * mview;
    QMatrix4x4 mvp_inv = mvp.inverted();

    mMesh->render(this, mvp, mview, mvp_inv, target-pos, mRenderMode);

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


