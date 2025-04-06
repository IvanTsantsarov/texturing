#ifndef RENDERWIDGET_H
#define RENDERWIDGET_H

#include <QWidget>


class Render;

class RenderWidget : public QWidget
{
    Q_OBJECT

private:
    Render* mRender = NULL;
public:
    explicit RenderWidget(QWidget *parent = nullptr);
    void setRender(Render* r);
private:

    void paintEvent(QPaintEvent*);
signals:
};

#endif // RENDERWIDGET_H
