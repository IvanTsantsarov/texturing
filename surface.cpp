#include "surface.h"

#define SURFACE_CHECK_COORDS(__x__, __y__ ) (static_cast<quint32>(__x__) < static_cast<quint32>(mResX) && static_cast<quint32>(__y__) < static_cast<quint32>(mResY) )
#define SURFACE_FIX_X(__x__) (__x__ < 0 ? 0 : (__x__ >= static_cast<int>(mResX) ? mResX_1 : __x__))
#define SURFACE_CHECK_Y(__y__) (static_cast<quint32>(__y__) < mResY)


Surface::Surface(quint32 resx, quint32 resy, Pixel clearColor ) :
    mResX(resx), mResY(resy), mResX_1(resx-1), mResY_1(resy-1), mSize(resx * resy)
{
    mBuffer = new quint32[mSize];
    mMaxLineLen = 2 * ( resx + resy );
    mBufferLine = new quint32[mMaxLineLen];
    mContourLeft = new qint32[resx];
    mContourRight = new qint32[resy];
    fill(clearColor);
}

Surface::~Surface()
{
    delete [] mBuffer;
    delete [] mBufferLine;
    delete [] mContourLeft;
    delete [] mContourRight;
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
/// \brief Surface::plotLineH
/// \param x0
/// \param y0
/// \param x1
/// \param y1
/// \param dst
/// \return
///
int Surface::plotLineH(int x0, int y0, int x1, int y1, quint32 *dst)
{
    if( x0 > x1 ) {
        int swap;
        swap = x0; x0 = x1; x1 = swap;
        swap = y0; y0 = y1; y1 = swap;
    }

    int dx = x1 - x0;
    int dy = y1 - y0;
    int y = y0;
    int dir = dy > 0 ? 1 : -1;
    dy *= dir;
    int dy2 = 2*dy;
    int p = dy2 - dx;
    int addp = p - dx;

    for( int x = x0; x <= x1; x++ ) {
        // Clipping
        if( SURFACE_CHECK_COORDS(x, y) ) {
            *dst++ = x;
            *dst++ = y;
        }

        if( p >= 0) {
            y += dir;
            p += addp;
        }else {
            p += dy2;
        }
    }

    return dx;
}

int Surface::plotLineV(int x0, int y0, int x1, int y1, quint32 *dst)
{
    if( y0 > y1 ) {
        int swap;
        swap = x0; x0 = x1; x1 = swap;
        swap = y0; y0 = y1; y1 = swap;
    }

    int dx = x1 - x0;
    int dy = y1 - y0;
    int x = x0;
    int dir = dx > 0 ? 1 : -1;
    dx *= dir;
    int dx2 = 2*dx;
    int p = dx2 - dy;
    int addp = p - dy;

    for( int y = y0; y <= y1; y++ ) {
        // Clipping
        if( SURFACE_CHECK_COORDS(x, y) ) {
            *dst++ = x;
            *dst++ = y;
        }

        if( p >= 0) {
            x += dir;
            p += addp;
        }else {
            p += dx2;
        }
    }

    return dy;
}


int Surface::plotLine(int x0, int y0, int x1, int y1, quint32 *dst)
{
    int dx = x1 - x0;
    int dy = y1 - y0;

    int pdx = dx > 0 ? dx : -dx;
    int pdy = dy > 0 ? dy : -dy;

    return pdx > pdy ? plotLineH( x0, y0, x1, y1, dst) : plotLineV( x0, y0, x1, y1, dst);
}

void Surface::drawLine(int x0, int y0, int x1, int y1, Pixel p)
{
    int len = plotLine(x0, y0, x1, y1, mBufferLine );
    quint32* ptr = mBufferLine;

    for( int i = 0; i < len; i ++) {
        quint32 x = * ptr ++;
        quint32 y = * ptr ++;
        setPixelFast(x, y, (quint32) p);
    }
}
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
/// \brief Surface::Raster polygon
/// \param x0
/// \param y0
/// \param x1
/// \param y1
/// \param dst
/// \return
///
#define SURFACE_STORE_MINMAXY(__y__) if( __y__ < miny) miny = __y__; else if ( __y__ > maxy) maxy = __y__;

void Surface::plotContourH(int x0, int y0, int x1, int y1, qint32 *dst, int &miny, int &maxy )
{
    if( x0 > x1 ) {
        int swap;
        swap = x0; x0 = x1; x1 = swap;
        swap = y0; y0 = y1; y1 = swap;
    }

    int dx = x1 - x0;
    int dy = y1 - y0;
    int y = y0;
    int dir = dy > 0 ? 1 : -1;
    dy *= dir;
    int dy2 = 2*dy;
    int p = dy2 - dx;
    int addp = p - dx;

    // Clipping
    if( SURFACE_CHECK_COORDS(x0, y0) ) {
        dst[y0] = x0;
        SURFACE_STORE_MINMAXY(y);
    }

    for( int x = x0; x <= x1; x++ ) {
        if( p >= 0) {
            y += dir;
            p += addp;
            // Clipping
            if( SURFACE_CHECK_COORDS(x, y) ) {
                dst[y] = x;
                SURFACE_STORE_MINMAXY(y);
            }

        }else {
            p += dy2;
        }
    }
}

void Surface::plotContourV(int x0, int y0, int x1, int y1, qint32 *dst, int& miny, int& maxy)
{
    if( y0 > y1 ) {
        int swap;
        swap = x0; x0 = x1; x1 = swap;
        swap = y0; y0 = y1; y1 = swap;
    }

    int dx = x1 - x0;
    int dy = y1 - y0;
    int x = x0;
    int dir = dx > 0 ? 1 : -1;
    dx *= dir;
    int dx2 = 2*dx;
    int p = dx2 - dy;
    int addp = p - dy;

    for( int y = y0; y <= y1; y++ ) {

        // Clipping
        if( SURFACE_CHECK_COORDS(x, y) ) {
            dst[y] = x;
            SURFACE_STORE_MINMAXY(y);
        }

        if( p >= 0) {
            x += dir;
            p += addp;
        }else {
            p += dx2;
        }
    }
}

void Surface::plotContour(int x0, int y0, int x1, int y1, qint32 *dst, int &miny, int &maxy)
{
    int dx = x1 - x0;
    int dy = y1 - y0;

    int pdx = dx > 0 ? dx : -dx;
    int pdy = dy > 0 ? dy : -dy;

    pdx > pdy ? plotContourH( x0, y0, x1, y1, dst, miny, maxy) : plotContourV( x0, y0, x1, y1, dst, miny, maxy );
}

Surface::Polygon Surface::rasterPolygon(int x0, int y0, int x1, int y1, int x2, int y2)
{
    // Check all coordinates of the polygon
    if( !SURFACE_CHECK_COORDS(x0, y0) && !SURFACE_CHECK_COORDS(x1, y1) && !SURFACE_CHECK_COORDS(x2, y2)) {
        return Surface::Polygon();
    }

    int rx[3] = { x0, x1, x2 };
    int ry[3] = { y0, y1, y2 };

    int minyL, minyR, maxyL, maxyR;
    minyR = minyL = mResX;
    maxyR = maxyL = 0;

    // clear buffers
    for( qint32 y = 0; y < mResY; y ++) {
        mContourLeft[y] = 0;
        mContourRight[y] = mResY_1;
    }

    // sort by Y
    bool isSwap;
    do {
        isSwap = false;
        for( int i = 0; i < 2; i ++) {
            if( ry[i+1] < ry[i] ) {
                int swap;
                swap = ry[i]; ry[i] = ry[i+1]; ry[i+1] = swap;
                swap = rx[i]; rx[i] = rx[i+1]; rx[i+1] = swap;
                isSwap = true;
            }
        }
    }while(isSwap);

    Polygon p;

     if( ry[0] == ry[1] ) {

        ///
        /// 0--?--1 (who's left?)
        ///  \   /
        ///   \ /
        ///    2

        bool isLeft0 = rx[0] < rx[1];
        if( isLeft0 ) {
            plotContour(rx[0], ry[0], rx[2], ry[2], mContourLeft, minyL, maxyL );
            plotContour(rx[1], ry[1], rx[2], ry[2], mContourRight, minyR, maxyR );
        }else {
            plotContour(rx[0], ry[0], rx[2], ry[2], mContourRight, minyR, maxyR );
            plotContour(rx[1], ry[1], rx[2], ry[2], mContourLeft, minyL, maxyL );
        }
    }else
    if( ry[1] == ry[2] ) {

        ///   0
        ///   /\
        ///  /  \
        /// /    \
        /// 1--?--2 (who's left?)

        bool isLeft1 = rx[1] < rx[2];
        if( isLeft1 ) {
            plotContour(rx[0], ry[0], rx[1], ry[1], mContourLeft, minyL, maxyL );
            plotContour(rx[0], ry[0], rx[2], ry[2], mContourRight, minyR, maxyR );
        }else {
            plotContour(rx[0], ry[0], rx[1], ry[1], mContourRight, minyR, maxyR );
            plotContour(rx[0], ry[0], rx[2], ry[2], mContourLeft, minyL, maxyL );
        }
    }else {
        ///     0
        ///    /|
        ///   / |
        ///  /  |
        /// 1-?-| (where is 1?)
        ///  \  |
        ///   \ |
        ///    2

        int x = rx[2] + (ry[1]- ry[2]) * (rx[0] - rx[2]) / (ry[0] - ry[2]);
        bool isLeft1 = rx[1] < x;
        if( isLeft1 ) {
            plotContour(rx[0], ry[0], rx[1], ry[1], mContourLeft, minyL, maxyL );
            plotContour(rx[1], ry[1], rx[2], ry[2], mContourLeft, minyL, maxyL );
            plotContour(rx[0], ry[0], rx[2], ry[2], mContourRight, minyR, maxyR );
        }else {
            plotContour(rx[0], ry[0], rx[1], ry[1], mContourRight, minyR, maxyR );
            plotContour(rx[1], ry[1], rx[2], ry[2], mContourRight, minyR, maxyR );
            plotContour(rx[0], ry[0], rx[2], ry[2], mContourLeft, minyL, maxyL );
        }
    }

    if( minyL < 0) minyL = minyR;
    else
    if( minyR < -1) minyR = minyL;

    if( maxyL >= mResX ) maxyL = maxyR;
    else
    if( maxyR >= mResX) maxyR = maxyL;

    qint32 miny = minyL < minyR ? minyL: minyR;
    qint32 maxy = maxyL > maxyR ? maxyL : maxyR;

    // trim buffers
    for( qint32 y = miny; y <= maxy; y ++) {
        if( mContourLeft[y] < 0 )
            mContourLeft[y] = 0;

        if( mContourRight[y] < 0 ) {
            mContourRight[y] = mContourLeft[y];
        }else
        if( mContourRight[y] >= mResX ){
            mContourRight[y] = mResX_1;
        }
    }

    p.ystart = miny;
    p.yend = maxy;
    p.leftContour = mContourLeft;
    p.rightContour = mContourRight;

    return p;
}
