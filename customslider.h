#ifndef CUSTOMSLIDER_H
#define CUSTOMSLIDER_H

#define MAX_SLIDER_VALUE 65536

#include <QSlider>
#include <QMouseEvent>

/**
 * @brief The CustomSlider class
 * 主要是为了解决 QSlider 不能直接跳转到指定位置的问题
 * 满足直接 seek 的需求
 */
class CustomSlider : public QSlider
{
    Q_OBJECT

public:
    CustomSlider(QWidget *parent);
    ~CustomSlider();
protected:
    void mousePressEvent(QMouseEvent *ev);//重写QSlider的mousePressEvent事件
    void mouseReleaseEvent(QMouseEvent *ev);
    void mouseMoveEvent(QMouseEvent *ev);
signals:
    void SigCustomSliderValueChanged(int value);//自定义的鼠标单击信号，这个信号只用来响应用户的操作
};

#endif // CUSTOMSLIDER_H
