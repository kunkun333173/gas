#include "ZoomableImageWidget.h"
#include <QPainter>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QtMath>

ZoomableImageWidget::ZoomableImageWidget(const QString &imagePath, QWidget *parent)
    : QWidget(parent)
    , m_scale(1.0)
    , m_minScale(0.1)
    , m_maxScale(10.0)
    , m_offset(0, 0)
    , m_dragging(false)
{
    m_pixmap = QPixmap(imagePath);
    setMinimumHeight(300);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMouseTracking(true);
    setCursor(Qt::OpenHandCursor);
    setFocusPolicy(Qt::StrongFocus);

    // 初始适应窗口
    fitToWindow();
}

/* ---------- 计算适应窗口的缩放 ---------- */
void ZoomableImageWidget::fitToWindow()
{
    if (m_pixmap.isNull() || width() == 0 || height() == 0) return;

    double sx = (double)width()  / m_pixmap.width();
    double sy = (double)height() / m_pixmap.height();
    m_scale = qMin(sx, sy);       // 保持宽高比适应窗口
    m_minScale = m_scale * 0.5;   // 允许缩小到适应尺寸的一半
    m_maxScale = m_scale * 20.0;  // 允许放大20倍

    // 居中显示
    m_offset.setX((width()  - m_pixmap.width()  * m_scale) / 2.0);
    m_offset.setY((height() - m_pixmap.height() * m_scale) / 2.0);
}

/* ---------- 重置视图 ---------- */
void ZoomableImageWidget::resetView()
{
    fitToWindow();
    update();
}

/* ---------- 绘制 ---------- */
void ZoomableImageWidget::paintEvent(QPaintEvent *)
{
    if (m_pixmap.isNull()) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    // 先平移再缩放
    painter.translate(m_offset);
    painter.scale(m_scale, m_scale);
    painter.drawPixmap(0, 0, m_pixmap);
}

/* ---------- 滚轮缩放（以鼠标位置为中心） ---------- */
void ZoomableImageWidget::wheelEvent(QWheelEvent *event)
{
    // 鼠标在widget中的位置
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    QPointF mousePos = event->position();
#else
    QPointF mousePos = event->posF();
#endif

    double oldScale = m_scale;

    // 计算新缩放
    double factor = 1.15;
    if (event->angleDelta().y() > 0) {
        m_scale *= factor;   // 放大
    } else {
        m_scale /= factor;   // 缩小
    }

    // 限制范围
    m_scale = qBound(m_minScale, m_scale, m_maxScale);

    // 以鼠标位置为中心缩放（关键公式）
    // 鼠标指向的图片坐标在缩放前后保持不变
    QPointF imgPos = (mousePos - m_offset) / oldScale;
    m_offset = mousePos - imgPos * m_scale;

    update();
    event->accept();
}

/* ---------- 鼠标按下 ---------- */
void ZoomableImageWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_lastMousePos = event->pos();
        setCursor(Qt::ClosedHandCursor);
    }
}

/* ---------- 鼠标移动（拖拽平移） ---------- */
void ZoomableImageWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging) {
        QPointF delta = event->pos() - m_lastMousePos;
        m_offset += delta;
        m_lastMousePos = event->pos();
        update();
    }
}

/* ---------- 鼠标释放 ---------- */
void ZoomableImageWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = false;
        setCursor(Qt::OpenHandCursor);
    }
}

/* ---------- 双击重置视图 ---------- */
void ZoomableImageWidget::mouseDoubleClickEvent(QMouseEvent *)
{
    resetView();
}

/* ---------- 窗口大小改变时重新适应 ---------- */
void ZoomableImageWidget::resizeEvent(QResizeEvent *)
{
    fitToWindow();
}
