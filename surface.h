#ifndef SURFACE_H
#define SURFACE_H

#include "qtypes.h"

class Surface
{
public:
    typedef struct Pixel_struct {
        quint8 mR, mG, mB, mA;
        inline Pixel_struct(quint8 r, quint8 g , quint8 b, quint8 a = 255) { mR = r, mG = g, mB = b, mA = a; }
        inline Pixel_struct(quint32 col){
            mR = (col & 0xFF000000) >> 24;
            mG = (col & 0x00FF0000) >> 16;
            mB = (col & 0x0000FF00) >> 8;
            mA = (col & 0x000000FF);
        }

        inline
        operator quint32(){
            return (quint32)mR | ((quint32)mG << 8) | ((quint32)mB << 16) | ((quint32)mA << 24);
        }

        inline
        const Pixel_struct average( const Pixel_struct& p ){
            return Pixel( ((quint32)mR + (quint32)p.mR) >> 1,
                            ((quint32)mG + (quint32)p.mG) >> 1,
                            ((quint32)mB + (quint32)p.mB) >> 1);
        }
    } Pixel;

private:
    quint32 mResX, mResY, mSize;

    quint32* mBuffer;

    quint32* mBufferLine;
    quint32 mMaxLineLen;
    int plotLineH(int x0, int y0, int x1, int y1, quint32* dst);
    int plotLineV(int x0, int y0, int x1, int y1, quint32* dst);
    int plotLine(int x0, int y0, int x1, int y1, quint32 *dst);

    quint32* mContourLeft;
    quint32* mContourRight;
    void plotContourH(int x0, int y0, int x1, int y1, quint32 *dst );
    void plotContourV(int x0, int y0, int x1, int y1, quint32 *dst );
    void plotContour(int x0, int y0, int x1, int y1, quint32 *dst );

    void plotCircleElement( int xc, int yc, int x, int y, Pixel col);
public:


    typedef struct Polygon_struct {
        quint32 ystart = 0, yend = 0;
        quint32 *leftContour = NULL, *rightContour = NULL;
        inline bool isValid(){ return leftContour != NULL; }
    }Polygon;



public:
    Surface(quint32 resX, quint32 resY, Pixel clearColor = Pixel(0, 0, 0, 255) );
    ~Surface();

    inline void fill(Pixel p) {
        quint32* end = mBuffer + mSize;
        quint32* ptr = mBuffer;
        quint32 col = (quint32)p;
        while( ptr < end ) *ptr++ = col;
    }

    inline void* buffer(){ return mBuffer; }
    inline int resX(){ return mResX; }
    inline int resY(){ return mResY; }
    inline int pixelsCount(){ return mSize; }
    inline int bytesCount(){ return mSize * sizeof(quint32); }

    inline void setPixel(int x, int y, quint32 pixel) {

        if(x < 0 || x >= (int)mResX) {
            return;
        }

        if(y < 0 || y >= (int)mResY) {
            return;
        };

        mBuffer[y * mResX + x] = pixel;
    }

    inline quint32* getPixelAddress(int x, int y) {
        return &mBuffer[y * mResX + x];
    }

    inline quint32 getPixel(int x, int y) {
        if(x < 0 || x >= (int)mResX) {
            return 0;
        }

        if(y < 0 || y >= (int)mResY) {
            return 0;
        };

        return mBuffer[y * mResX + x];
    }

    inline void setPixelFast(int x, int y, quint32 pixel) {
#ifdef QT_DEBUG
        // Q_ASSERT(x >= 0 && x <= (int)mResX);
        // Q_ASSERT(y >= 0 && y <= (int)mResY);

        if( (quint32)x > mResX || (quint32)y > mResY   ) return;
#else

#endif
        mBuffer[y * mResX + x] = pixel;
    }

    void drawLine(int x0, int y0, int x1, int y1, Pixel col = Pixel(255, 255, 255, 255) , bool isAntialiazed = false);
    void drawCirle(int x0, int y0, int radius, Pixel col = Pixel(0, 0, 0, 255));
    Polygon rasterPolygon( int x0, int y0, int x1, int y1, int x2, int x3 );

};

#endif // SURFACE_H
