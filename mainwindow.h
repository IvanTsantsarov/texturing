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

    void updateRender();
    void setFPS(QString fps);
    bool isExit(){ return mIsExit; }

private:

    void keyPressEvent(QKeyEvent *event);
    void closeEvent(QCloseEvent *event);

    Render* mRender = NULL;

private:
    Ui::MainWindow *ui;

private slots:
    // void updateClock();
    void on_radioVertices_toggled(bool checked);
    void on_radioWired_toggled(bool checked);
    void on_radioFlat_toggled(bool checked);
    void on_radioSmooth_toggled(bool checked);
    void on_radioTextured_toggled(bool checked);
    void on_radioTexSmooth_toggled(bool checked);
    void on_radioMeshCube_toggled(bool checked);
    void on_radioMeshSphere_toggled(bool checked);
    void on_radioMeshToroid_toggled(bool checked);
    void on_checkZ_toggled(bool checked);
    void on_checkBackfaceCull_toggled(bool checked);
    void on_checkPause_toggled(bool checked);
    void on_btnReset_clicked();
};
#endif // MAINWINDOW_H
