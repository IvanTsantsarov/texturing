#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class Render;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QImage;
class Render;

class MainWindow : public QMainWindow
{
    Q_OBJECT

    bool mIsExit = false;
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void updateClock();
    bool isExit(){ return mIsExit; }

private:
    void paintEvent(QPaintEvent*);
    void keyPressEvent(QKeyEvent *event);
    void closeEvent(QCloseEvent *event);

    Render* mRender = NULL;

private:
    Ui::MainWindow *ui;

private slots:
    // void updateClock();
};
#endif // MAINWINDOW_H
