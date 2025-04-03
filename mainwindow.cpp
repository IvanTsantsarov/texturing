#include <QPaintEvent>
#include <QPainter>
#include <QImage>
#include <QTimer>

#include "render.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

#define RES_X 2048
#define RES_Y 2048

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    mRender = new Render(RES_X, RES_Y);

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
    delete mRender;
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *)
{

    QPainter p;
    p.begin(this);

    QImage* renderImage = mRender->update();
    p.drawImage(rect(), *renderImage);
    p.end();

}

void MainWindow::keyPressEvent(QKeyEvent *event)
{

    switch(event->key()){
    case Qt::Key_Space:
        mRender->togglePaused();
        break;
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    mIsExit = true;
}

