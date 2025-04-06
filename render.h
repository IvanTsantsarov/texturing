#ifndef RENDER_H
#define RENDER_H

#include "surface.h"
#include "mesh.h"

class QImage;


class Render : public Surface
{
private:
    Surface::Pixel mClearColor;

    Mesh::RenderMode mRenderMode = Mesh::RenderMode::Vertices;
    Mesh* mMesh = NULL;
    QImage* mBufferImage = NULL;

    float mAngleX = 0.0, mStepX = 0.0;
    float mAngleY = 0.0, mStepY = 0.0;
    float mAngleZ = 0.0, mStepZ = 0.0;
    int mCounter = 0;

    bool mIsPaused = false;

    static float rnd(float minv = 0.0f, float maxv = 1.0f);

public:
    Render(quint32 resx, quint32 resy, Pixel clearColor = Pixel(0, 0, 0, 255) );
    ~Render();
    inline void clear() { fill(mClearColor); }

    bool paused(){ return mIsPaused; }
    void setPaused(bool is){ mIsPaused = is; }
    void togglePaused(){ mIsPaused = !mIsPaused; }
    void setRenderMode(Mesh::RenderMode mode) { mRenderMode = mode; }

    QImage* update();
};





#endif // RENDER_H
