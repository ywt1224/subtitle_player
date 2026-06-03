#include "displaywind.h"
#include <QPainter>
#include <QPaintEvent>

DisplayWind::DisplayWind(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_NativeWindow);
    setAttribute(Qt::WA_PaintOnScreen, false);
    setAttribute(Qt::WA_StyledBackground, true);
    setMinimumSize(400, 240);
    setStyleSheet(QStringLiteral("background-color: #0f0f0f;"));
}

void DisplayWind::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);

    // 填充背景
    painter.fillRect(rect(), QColor(0x0f, 0x0f, 0x0f));

    // 绘制虚线边框
    painter.setPen(QPen(QColor(0x33, 0x33, 0x33), 1, Qt::DashLine));
    painter.drawRect(rect().adjusted(0, 0, -1, -1));

    // 绘制提示文字（始终在中心）
    painter.setPen(QColor(0x66, 0x66, 0x66));
    QFont font = painter.font();
    font.setPointSize(14);
    painter.setFont(font);
    painter.drawText(rect(), Qt::AlignCenter, QStringLiteral("DisplayWind\n视频渲染区域"));
}

void DisplayWind::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    update();  // 强制重绘，确保文字始终显示
}