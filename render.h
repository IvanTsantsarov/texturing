#ifndef RENDER_H
#define RENDER_H

#include "surface.h"
#include "mesh.h"

class QImage;


class Render : public Surface
{
private:
    bool mIsPaused = true;
    bool mIsCheckZ = false;
    bool mIsBackfaceCull = false;
    bool mIsVisuals = true;

    Surface::Pixel mClearColor;

    Mesh::RenderMode mRenderMode = Mesh::RenderMode::Vertices;
    Mesh* mMesh = NULL;
    QImage* mBufferImage = NULL;
    float* mBufferZ = NULL;

    QMatrix4x4 mMvpMat, mModelMat, mModelViewMat, mMvpMatInv, mViewMat, mProjMat;
    QVector3D mEye;

    float mAngleX = 0.0, mStepX = 0.0;
    float mAngleY = 0.0, mStepY = 0.0;
    float mAngleZ = 0.0, mStepZ = 0.0;
    QMatrix4x4 mUserRot;
    int mCounter = 0;

    static float rnd(float minv = 0.0f, float maxv = 1.0f);

    void deleteMesh();

public:
    Render(quint32 resx, quint32 resy, Pixel clearColor = Pixel(0, 0, 0, 255) );
    ~Render();
    inline void clear() {
        fill(mClearColor);

        // clear Z buffer
        float* end = mBufferZ + pixelsCount();
        float* ptr = mBufferZ;
        while( ptr < end )
            *ptr++ = -1e10;
    }

    bool paused(){ return mIsPaused; }
    void setPaused(bool is){ mIsPaused = is; }
    void togglePaused(){ mIsPaused = !mIsPaused; }
    void setRenderMode(Mesh::RenderMode mode) { mRenderMode = mode; }
    void reset();
    void rotate(QPoint mouseStart, QPoint mouseEnd);
    void rotateClear();
    void zoom(float val);

    void meshCube();
    void meshSphere();
    void meshToroid();

    inline
    bool checkZ(int x, int y, float z) {
        if( !mIsCheckZ ) { return true; }
        int pos = y * resX() + x;
        if( mBufferZ[pos] < z) {
            mBufferZ[pos] = z;
            return true;
        }
        return false;
    }

    QImage* update();

    void enableCheckZ(bool is){ mIsCheckZ = is; }
    inline bool isCheckZ(){ return mIsCheckZ; }

    void enableBackfaceCull(bool is){ mIsBackfaceCull = is; }
    inline bool isBackfaceCull(){ return mIsBackfaceCull; }

    void enableVisuals(bool is) { mIsVisuals = is; }

    void line3d( const QVector3D& p1, const QVector3D& p2,  Pixel col = Pixel(255, 255, 255, 255) );
};





#endif // RENDER_H
