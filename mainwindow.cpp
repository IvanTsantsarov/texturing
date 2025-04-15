#include <QPaintEvent>
#include <QPainter>
#include <QImage>
#include <QTimer>

#include "render.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

#define RES_X 512
#define RES_Y 512

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    mRender = new Render(RES_X, RES_Y);
    ui->renderWidget->setRender(mRender);

    ui->renderWidget->setMinimumSize(RES_X, RES_Y);
    ui->renderWidget->setMaximumSize(RES_X, RES_Y);

    ui->radioMeshCube->setChecked(true);
    ui->radioFlat->setChecked(true);
    ui->checkBackfaceCull->setChecked(true);
    ui->checkVisuals->setChecked(true);
    ui->checkPause->setChecked(true);

    //QTimer *timer = new QTimer(this);
    //connect(timer, &QTimer::timeout, this, &MainWindow::updateClock);
    //timer->start(10);
}

void MainWindow::updateRender()
{
    ui->renderWidget->update();
}

void MainWindow::setFPS(QString fps)
{
    ui->labelFPS->setText(fps);
}


MainWindow::~MainWindow()
{
    delete mRender;
    delete ui;
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{

    switch(event->key()){
    case Qt::Key_Space:
        mRender->togglePaused();
        break;
    }
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if( Qt::LeftButton == event->button() ) {
        mMouseStart = event->pos();
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if( Qt::LeftButton == event->button() ) {
        // mRender->rotateClear();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if( !event->isBeginEvent() && !event->isEndEvent() ) {
        mMouseEnd = event->pos();
        mRender->rotate(mMouseStart, mMouseEnd);
    }
}

void MainWindow::wheelEvent(QWheelEvent *event)
{
    mRender->zoom(event->angleDelta().y() * 0.005f );
}

void MainWindow::closeEvent(QCloseEvent *)
{
    mIsExit = true;
}


void MainWindow::on_radioVertices_toggled(bool checked)
{
    if( checked ) {
        mRender->setRenderMode(Mesh::RenderMode::Vertices);
    }
}


void MainWindow::on_radioWired_toggled(bool checked)
{
    if( checked ) {
        mRender->setRenderMode(Mesh::RenderMode::Wired);
    }
}


void MainWindow::on_radioFlat_toggled(bool checked)
{
    if( checked ) {
        mRender->setRenderMode(Mesh::RenderMode::Flat);
    }
}


void MainWindow::on_radioSmooth_toggled(bool checked)
{
    if( checked ) {
        mRender->setRenderMode(Mesh::RenderMode::Smooth);
    }
}

void MainWindow::on_radioTextured_toggled(bool checked)
{
    if( checked ) {
        mRender->setRenderMode(Mesh::RenderMode::Textured);
    }

}


void MainWindow::on_radioTexSmooth_toggled(bool checked)
{
    if( checked ) {
        mRender->setRenderMode(Mesh::RenderMode::TexturedSmooth);
    }
}




void MainWindow::on_radioMeshCube_toggled(bool checked)
{
    if( checked) mRender->meshCube();
}


void MainWindow::on_radioMeshSphere_toggled(bool checked)
{
    if( checked) mRender->meshSphere();
}


void MainWindow::on_radioMeshToroid_toggled(bool checked)
{
    if( checked) mRender->meshToroid();
}


void MainWindow::on_checkZ_toggled(bool checked)
{
    mRender->enableCheckZ(checked);
}


void MainWindow::on_checkBackfaceCull_toggled(bool checked)
{
    mRender->enableBackfaceCull(checked);
}


void MainWindow::on_checkPause_toggled(bool checked)
{
    mRender->setPaused(checked);
}


void MainWindow::on_btnReset_clicked()
{
    mRender->reset();
}


void MainWindow::on_checkVisuals_toggled(bool checked)
{
    mRender->enableVisuals(checked);
}

