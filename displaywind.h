#ifndef DISPLAYWIND_H
#define DISPLAYWIND_H

#include <QWidget>

class DisplayWind : public QWidget
{
    Q_OBJECT
public:
    explicit DisplayWind(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;  // ← 新增
};

#endif // DISPLAYWIND_H