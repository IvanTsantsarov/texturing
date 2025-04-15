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

    rotateClear();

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
    rotateClear();
}

void Render::rotate(QPoint mouseStart, QPoint mouseEnd)
{

    QVector3D delta = QVector3D(mouseEnd - mouseStart);
    QVector3D axis = QVector3D(-delta.y(), delta.x(), 0.0f).normalized();
    axis = mModelMat.map(axis);
    float angle = delta.length() * 0.01;
    mUserRot.rotate(angle, axis);
//    mEye = mUserRot.map(mEye);

/*
    QVector3D delta = QVector3D(mouseEnd - mouseStart);
    QVector3D eye;
    QVector3D center(mouseEnd.x(), mouseEnd.y(), 0.0f);
    QVector3D up(0.0f, 1.0f, 0.0);
    mUserRot.lookAt(eye, center, up);
*/
}

void Render::rotateClear()
{
    mUserRot.setToIdentity();
    mEye = QVector3D(0, 0, -3);
}

void Render::zoom(float val)
{
    mEye.setZ( mEye.z() + val );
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

    QVector3D vx(1.0, 0.0, 0.0);
    QVector3D vy(1.0, 1.0, 0.0);
    QVector3D vz(0.0, 0.0, 1.0);

    mModelMat.setToIdentity();
    // mModelMat.translate( 0, 0, 1);
    mModelMat.rotate(mAngleX, vx);
    mModelMat.rotate(mAngleY, vy);
    mModelMat.rotate(mAngleZ, vz);
    mModelMat *= mUserRot;

    QRect imageRect(0, 0, resX(), resY() );

    QMatrix4x4 mViewMat;
    QVector3D target(0, 0, 0);

    QVector3D up(0, 1, 0);

    mViewMat.lookAt( mEye, target, up );

    mProjMat.setToIdentity();
    mProjMat.viewport(imageRect);
    mProjMat.perspective(45, static_cast<float>(imageRect.width())/static_cast<float>(imageRect.height()), 0.1, 100);

    mModelViewMat = mViewMat * mModelMat;
    mMvpMat = mProjMat * mModelViewMat;
    mMvpMatInv = mMvpMat.inverted();

    mMesh->render(this, mMvpMat, mModelViewMat, mMvpMatInv, target - mEye, mRenderMode);

    if( mIsVisuals ) {
        line3d( QVector3D(), QVector3D(1.0f, 0.0f, 0.0f), Pixel(255, 0, 0));
        line3d( QVector3D(), QVector3D(0.0f, 1.0f, 0.0f), Pixel(0, 255, 0));
        line3d( QVector3D(), QVector3D(0.0f, 0.0f, 1.0f), Pixel(0, 0, 255));
    }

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

void Render::line3d(const QVector3D& p1, const QVector3D& p2, Pixel col)
{
    QVector3D proj1 = mMvpMat.map(p1);
    QVector3D proj2 = mMvpMat.map(p2);
    Surface::drawLine(proj1.x(), proj1.y(), proj2.x(), proj2.y(), col, true);
}


