#include "surface.h"

Surface::Surface(quint32 resX, quint32 resY, Pixel clearColor ) :
    mResX(resX), mResY(resY), mSize(resX * resY)
{
    mBuffer = new quint32[mSize];
    mMaxLineLen = 2 * ( resX + resY );
    mBufferLine = new quint32[mMaxLineLen];
    mContourLeft = new quint32[resY];
    mContourRight = new quint32[resY];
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
        *dst++ = x;
        *dst++ = y;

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
        *dst++ = x;
        *dst++ = y;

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

void Surface::drawLine(int x0, int y0, int x1, int y1, Pixel col, bool isAntialiazed )
{
    int len = plotLine(x0, y0, x1, y1, mBufferLine );
    quint32* ptr = mBufferLine;

    quint32 xprev = 0, yprev = 0;

    auto aa = [&](quint32 x, quint32 y) {
        if( x > mResX || y > mResY )
            return;
        if( x == xprev || y == yprev )
            return;

        Pixel oldCol = getPixel(x, y);
        Pixel newCol = col.average(getPixel(x, y));
        setPixel( x, y, newCol );
    };

    for( int i = 0; i < len; i ++) {
        quint32 x = * ptr ++;
        quint32 y = * ptr ++;
        setPixel(x, y, (quint32) col);

        if( !isAntialiazed )
            continue;

        aa(x-1, y-1);
        aa(x-1, y);
        aa(x, y+1);
        aa(x+1, y+1);
        aa(x+1, y);
        aa(x+1, y-1);
    }
}

void Surface::plotCircleElement(int xc, int yc, int x, int y, Pixel col)
{
    setPixelFast(x+xc,y+yc, col);
    setPixelFast(x+xc,-y+yc, col);
    setPixelFast(-x+xc,-y+yc, col);
    setPixelFast(-x+xc,y+yc, col);
    setPixelFast(y+xc,x+yc, col);
    setPixelFast(y+xc,-x+yc, col);
    setPixelFast(-y+xc,-x+yc, col);
    setPixelFast(-y+xc,x+yc, col);
}

void Surface::drawCirle(int xc, int yc, int radius, Pixel p)
{
    int x = 0, y = radius, d = 3 - (2*radius);
    plotCircleElement( xc, yc, x, y, p );

    while( x <= y)
    {
        if( d <= 0 )
        {
            d = d + (4*x) + 6;
        }
        else
        {
            d = d + (4*x) - (4*y) + 10;
            y = y - 1;
        }
        x ++;
        plotCircleElement( xc, yc, x, y, p);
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

void Surface::plotContourH(int x0, int y0, int x1, int y1, quint32 *dst )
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

    dst[y0] = x0;

    for( int x = x0; x <= x1; x++ ) {
        if( p >= 0) {
            y += dir;
            p += addp;
            dst[y] = x;
        }else {
            p += dy2;
        }
    }
}

void Surface::plotContourV(int x0, int y0, int x1, int y1, quint32 *dst )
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
        dst[y] = x;
        if( p >= 0) {
            x += dir;
            p += addp;
        }else {
            p += dx2;
        }
    }
}


void Surface::plotContour(int x0, int y0, int x1, int y1, quint32 *dst)
{
    int dx = x1 - x0;
    int dy = y1 - y0;

    int pdx = dx > 0 ? dx : -dx;
    int pdy = dy > 0 ? dy : -dy;

    pdx > pdy ? plotContourH( x0, y0, x1, y1, dst) : plotContourV( x0, y0, x1, y1, dst);
}

Surface::Polygon Surface::rasterPolygon(int x0, int y0, int x1, int y1, int x2, int y2)
{
    int rx[3] = { x0, x1, x2 };
    int ry[3] = { y0, y1, y2 };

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
        plotContour(rx[0], ry[0], rx[2], ry[2], isLeft0 ? mContourLeft : mContourRight );
        plotContour(rx[1], ry[1], rx[2], ry[2], isLeft0 ? mContourRight : mContourLeft );
    }else
    if( ry[1] == ry[2] ) {

        ///   0
        ///   /\
        ///  /  \
        /// /    \
        /// 1--?--2 (who's left?)

        bool isLeft1 = rx[1] < rx[2];
        plotContour(rx[0], ry[0], rx[1], ry[1], isLeft1 ? mContourLeft : mContourRight );
        plotContour(rx[0], ry[0], rx[2], ry[2], isLeft1 ? mContourRight : mContourLeft );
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
        plotContour(rx[0], ry[0], rx[1], ry[1], isLeft1 ? mContourLeft : mContourRight );
        plotContour(rx[1], ry[1], rx[2], ry[2], isLeft1 ? mContourLeft : mContourRight );
        plotContour(rx[0], ry[0], rx[2], ry[2], isLeft1 ? mContourRight : mContourLeft );
    }

    p.ystart = ry[0];
    p.yend = ry[2];
    p.leftContour = mContourLeft;
    p.rightContour = mContourRight;

    return p;
}
