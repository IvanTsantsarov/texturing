#include "mainwindow.h"

#include <QApplication>
#include <QThread>
#include <QElapsedTimer>

#define TIMER_INTERVAL 1000

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    QElapsedTimer timer;
    int framesCount = 0;
    w.show();
    // return a.exec();

    timer.start();
    while(!a.closingDown() && !w.isExit())
    {
        a.processEvents();
        w.updateRender();
#ifdef QT_DEBUG
        QThread::msleep(10);
#endif
        int interval = timer.elapsed();
        framesCount ++;
        if (interval >= TIMER_INTERVAL ) {
            w.setFPS(QString("%1").arg(framesCount));
            framesCount = 9;
            timer.restart();
        }
    }
}
