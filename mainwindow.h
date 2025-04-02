#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class Mesh;
class Surface;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QImage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QImage* mBufferImage = NULL;

    void updateClock();

private:
    Mesh* mMesh = NULL;
    Surface* mSurface = NULL;
    float mAngleX = 0.0, mStepX = 0.0;
    float mAngleY = 0.0, mStepY = 0.0;
    float mAngleZ = 0.0, mStepZ = 0.0;
    int mCounter = 0;


    static float rnd(float minv = 0.0f, float maxv = 1.0f);
    void paintEvent(QPaintEvent*);
    void keyPressEvent(QKeyEvent *event);

    bool mIsPaused = false;

private:
    Ui::MainWindow *ui;

private slots:
    // void updateClock();
};
#endif // MAINWINDOW_H
