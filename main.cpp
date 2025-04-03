#include "mainwindow.h"

#include <QApplication>
#include <QThread>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    // return a.exec();

    while(!a.closingDown() && !w.isExit())
    {
        a.processEvents();
        w.updateClock();
        QThread::msleep(10);
    }
}
