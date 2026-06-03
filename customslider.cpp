#include "customslider.h"

CustomSlider::CustomSlider(QWidget *parent)
{
    this->setMaximum(MAX_SLIDER_VALUE);
}

CustomSlider::~CustomSlider()
{

}

/**
 * @brief CustomSlider::mousePressEvent
 *        响应鼠标按下的直接显示结果，
 *        然后发出播放条改变的信号，触发seek
 * @param ev
 */
void CustomSlider::mousePressEvent(QMouseEvent *ev)
{
    QSlider::mousePressEvent(ev);   // ① 先交给父类，保留 QSlider 原有的拖动逻辑

    double pos = ev->pos().x() / (double)width();   // ② 计算鼠标在控件宽度的百分比
    setValue(pos * (maximum() - minimum()) + minimum());  // ③ 映射到 value 范围

    emit SigCustomSliderValueChanged(this->value());  // ④ 发射自定义信号
}

/**
 * @brief CustomSlider::mouseMoveEvent
 *        鼠标拖动其实就是不断的获取 ev->pos()
 *        所以逻辑可以完全和上面一致
 * @param ev
 */
void CustomSlider::mouseMoveEvent(QMouseEvent *ev)
{
    QSlider::mouseMoveEvent(ev);   // 同样先交给父类

    double pos = ev->pos().x() / (double)width();
    setValue(pos * (maximum() - minimum()) + minimum());

    emit SigCustomSliderValueChanged(this->value());
}

/**
 * @brief CustomSlider::mouseReleaseEvent
 *        释放鼠标时触发，实际上就是直接调用父类的逻辑
 *        因为不需要额外处理
 * @param ev
 */
void CustomSlider::mouseReleaseEvent(QMouseEvent *ev)
{
    QSlider::mouseReleaseEvent(ev);
    // 注释掉了信号发射，意味着只在 press 和 move 时发射，release 时不额外发射
}

