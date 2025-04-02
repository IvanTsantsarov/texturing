#include <QPaintEvent>
#include <QPainter>
#include <QImage>
#include <QTimer>

#include "mainwindow.h"
#include "surface.h"
#include "ui_mainwindow.h"

#define RES_X 512
#define RES_Y 512

#define ANGLE_CHANGE_TICK 100

#include "mesh.h"

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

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
    // mMesh = new Mesh( va, 9, ia, 3, ta ); // test only one triangle
    // mMesh = new Mesh( va, 18, ia, 6, ta ); // test only one triangle
    mSurface = new Surface(RES_X, RES_Y);

    mCounter = ANGLE_CHANGE_TICK;

    mBufferImage = new QImage ((uchar*)mSurface->buffer(), mSurface->resX(), mSurface->resY(), QImage::Format_RGBA8888 );

    //QTimer *timer = new QTimer(this);
    //connect(timer, &QTimer::timeout, this, &MainWindow::updateClock);
    //timer->start(10);
}

void MainWindow::updateClock()
{
    update();
}


MainWindow::~MainWindow()
{
    delete mSurface;
    delete mMesh;
    delete ui;
}

float MainWindow::rnd(float minv, float maxv)
{
    return minv + (maxv - minv) * static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

void MainWindow::paintEvent(QPaintEvent *)
{
    mSurface->fill(0x000000FF);

    QMatrix4x4 model;

    QVector3D vx(1.0, 0.0, 0.0);
    QVector3D vy(1.0, 1.0, 0.0);
    QVector3D vz(0.0, 0.0, 1.0);

    model.setToIdentity();
    model.rotate(mAngleX, vx);
    model.rotate(mAngleY, vy);
    model.rotate(mAngleZ, vz);

    QRect imageRect(0, 0, RES_X, RES_Y);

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

    QPainter p;
    p.begin(this);
    mMesh->render(mSurface, t, model, tinv, target-pos);
    void* dst = mBufferImage->bits();
    void* src = mSurface->buffer();
    memcpy(dst, src, mSurface->bytesCount());
    p.drawImage(rect(), *mBufferImage);
    p.end();

    if( !mIsPaused ) {
        mAngleX += mStepX;
        mAngleY += mStepY;
        mAngleZ += mStepZ;

        mCounter ++;
        if( mCounter > ANGLE_CHANGE_TICK ) {
            mStepX = MainWindow::rnd(0.1, 1.0);
            mStepY = MainWindow::rnd(0.1, 1.0);
            mStepZ =  MainWindow::rnd(0.1, 1.0);
            mCounter = 0;
        }
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{

    switch(event->key()){
    case Qt::Key_Space:
        mIsPaused = !mIsPaused;
        break;
    }
}

