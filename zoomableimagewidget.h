#ifndef ZOOMABLEIMAGEWIDGET_H
#define ZOOMABLEIMAGEWIDGET_H

#include <QWidget>
#include <QPixmap>
#include <QPointF>

class ZoomableImageWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ZoomableImageWidget(const QString &imagePath, QWidget *parent = nullptr);

    void resetView();  // 重置缩放和位置

protected:
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    QPixmap m_pixmap;        // 原始图片
    double  m_scale;         // 当前缩放比例
    double  m_minScale;      // 最小缩放（适应窗口）
    double  m_maxScale;      // 最大缩放
    QPointF m_offset;        // 平移偏移量
    QPointF m_lastMousePos;  // 上次鼠标位置
    bool    m_dragging;      // 是否在拖拽

    void fitToWindow();      // 计算适应窗口的缩放
};

#endif // ZOOMABLEIMAGEWIDGET_H
