#include "renderwidget.h"
#include "render.h"

RenderWidget::RenderWidget(QWidget *parent)
    : QWidget{parent}
{

}

void RenderWidget::setRender(Render *r)
{
    mRender = r;
}


void RenderWidget::paintEvent(QPaintEvent *)
{

    QPainter p;
    p.begin(this);

    QImage* renderImage = mRender->update();
    p.drawImage(rect(), *renderImage);
    p.end();

}
