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

    Surface::Pixel mClearColor;

    Mesh::RenderMode mRenderMode = Mesh::RenderMode::Vertices;
    Mesh* mMesh = NULL;
    QImage* mBufferImage = NULL;
    float* mBufferZ = NULL;

    float mAngleX = 0.0, mStepX = 0.0;
    float mAngleY = 0.0, mStepY = 0.0;
    float mAngleZ = 0.0, mStepZ = 0.0;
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
};





#endif // RENDER_H
