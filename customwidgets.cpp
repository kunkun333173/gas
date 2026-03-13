#include "customwidgets.h"
#include <QPainterPath>
#include <cmath>

// ==================== GaugeWidget ====================
GaugeWidget::GaugeWidget(const QString &title, const QString &unit,
                         double minVal, double maxVal,
                         double warnVal, double dangerVal,
                         QWidget *parent)
    : QWidget(parent), m_title(title), m_unit(unit),
      m_minVal(minVal), m_maxVal(maxVal),
      m_warnVal(warnVal), m_dangerVal(dangerVal), m_value(0)
{
    setMinimumSize(180, 200);
    m_anim = new QPropertyAnimation(this, "value", this);
    m_anim->setDuration(800);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
}

double GaugeWidget::getValue() const { return m_value; }

void GaugeWidget::setValue(double v) {
    m_value = v;
    update();
}

void GaugeWidget::setAnimatedValue(double v) {
    m_anim->stop();
    m_anim->setStartValue(m_value);
    m_anim->setEndValue(v);
    m_anim->start();
}

void GaugeWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int w = width(), h = height();
    int side = qMin(w, h - 30);
    double radius = side / 2.0 - 15;
    double cx = w / 2.0, cy = h / 2.0 - 5;

    // 背景弧
    QPen bgPen(QColor("#1a2456"), 10, Qt::SolidLine, Qt::RoundCap);
    painter.setPen(bgPen);
    QRectF arcRect(cx - radius, cy - radius, radius * 2, radius * 2);
    painter.drawArc(arcRect, 225 * 16, -270 * 16);

    // 值弧
    double range = m_maxVal - m_minVal;
    if (range <= 0) range = 1;
    double ratio = qBound(0.0, (m_value - m_minVal) / range, 1.0);
    double spanAngle = -270.0 * ratio;

    QColor arcColor;
    if (m_value >= m_dangerVal)
        arcColor = QColor("#ff1744");
    else if (m_value >= m_warnVal)
        arcColor = QColor("#ffab00");
    else
        arcColor = QColor("#00e5ff");

    QPen valPen(arcColor, 10, Qt::SolidLine, Qt::RoundCap);
    painter.setPen(valPen);
    painter.drawArc(arcRect, 225 * 16, (int)(spanAngle * 16));

    // 发光效果
    QColor glowColor = arcColor;
    glowColor.setAlpha(40);
    QPen glowPen(glowColor, 16, Qt::SolidLine, Qt::RoundCap);
    painter.setPen(glowPen);
    painter.drawArc(arcRect, 225 * 16, (int)(spanAngle * 16));

    // 中心数值
    painter.setPen(arcColor);
    QFont valFont("Microsoft YaHei", (int)(radius / 2.5), QFont::Bold);
    painter.setFont(valFont);
    QRectF valRect(cx - radius, cy - radius / 2, radius * 2, radius);
    painter.drawText(valRect, Qt::AlignCenter, QString::number(m_value, 'f', 2));

    // 单位
    QFont unitFont("Microsoft YaHei", 9);
    painter.setFont(unitFont);
    painter.setPen(QColor("#5a6a9a"));
    QRectF unitRect(cx - radius, cy + 5, radius * 2, radius / 2);
    painter.drawText(unitRect, Qt::AlignCenter, m_unit);

    // 标题
    QFont titleFont("Microsoft YaHei", 10);
    painter.setFont(titleFont);
    painter.setPen(QColor("#8892b0"));
    painter.drawText(QRectF(0, h - 25, w, 25), Qt::AlignCenter, m_title);
}


// ==================== StatusDot ====================
StatusDot::StatusDot(const QColor &color, int size, QWidget *parent)
    : QWidget(parent), m_color(color)
{
    setFixedSize(size, size);
}

void StatusDot::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    QColor glow = m_color;
    glow.setAlpha(60);
    painter.setBrush(glow);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(0, 0, width(), height());

    painter.setBrush(m_color);
    int m = 2;
    painter.drawEllipse(m, m, width() - 2 * m, height() - 2 * m);
}


// ==================== LineChartWidget ====================
LineChartWidget::LineChartWidget(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(250);
}

void LineChartWidget::setData(const QStringList &labels, const QVector<LineDataSet> &datasets)
{
    m_labels = labels;
    m_datasets = datasets;
    update();
}

void LineChartWidget::paintEvent(QPaintEvent *)
{
    if (m_datasets.isEmpty()) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int w = width(), h = height();
    int ml = 55, mr = 20, mt = 30, mb = 45;
    int cw = w - ml - mr, ch = h - mt - mb;

    // 计算数据范围
    double minV = 1e18, maxV = -1e18;
    for (auto &ds : m_datasets) {
        for (double v : ds.values) {
            if (v < -1e15) continue; // skip NaN marker
            minV = qMin(minV, v);
            maxV = qMax(maxV, v);
        }
    }
    minV *= 0.9; maxV *= 1.1;
    if (maxV <= minV) maxV = minV + 1;

    // 网格线
    painter.setPen(QPen(QColor("#1a2456"), 1));
    QFont smallFont("Microsoft YaHei", 8);
    painter.setFont(smallFont);
    for (int i = 0; i < 5; i++) {
        double y = mt + i * ch / 4.0;
        painter.setPen(QPen(QColor("#1a2456"), 1));
        painter.drawLine(ml, (int)y, w - mr, (int)y);
        double v = maxV - i * (maxV - minV) / 4.0;
        painter.setPen(QColor("#5a6a9a"));
        painter.drawText(QRectF(0, y - 10, ml - 5, 20),
                         Qt::AlignRight | Qt::AlignVCenter,
                         QString::number(v, 'f', 2));
    }

    // X轴标签
    int n = m_labels.size();
    painter.setPen(QColor("#5a6a9a"));
    int step = qMax(1, n / 8);
    for (int i = 0; i < n; i += step) {
        double x = ml + (double)i * cw / qMax(n - 1, 1);
        painter.drawText(QRectF(x - 25, h - mb + 8, 50, 20),
                         Qt::AlignCenter, m_labels[i]);
    }

    // 绘制数据线
    for (auto &ds : m_datasets) {
        QColor c = ds.color;
        QPainterPath path;
        QVector<QPointF> points;
        bool started = false;

        for (int i = 0; i < ds.values.size(); i++) {
            double v = ds.values[i];
            if (v < -1e15) continue; // skip invalid
            double x = ml + (double)i * cw / qMax(ds.values.size() - 1, 1);
            double y = mt + (maxV - v) / (maxV - minV) * ch;
            QPointF pt(x, y);
            points.append(pt);
            if (!started) { path.moveTo(pt); started = true; }
            else path.lineTo(pt);
        }

        // 线条
        painter.setPen(QPen(c, 2));
        painter.setBrush(Qt::NoBrush);
        painter.drawPath(path);

        // 填充
        if (points.size() >= 2) {
            QPainterPath fillPath(path);
            fillPath.lineTo(points.last().x(), mt + ch);
            fillPath.lineTo(points.first().x(), mt + ch);
            fillPath.closeSubpath();
            QColor fc = c; fc.setAlpha(30);
            painter.fillPath(fillPath, fc);
        }

        // 数据点
        painter.setBrush(c);
        painter.setPen(QPen(c, 1));
        for (auto &p : points)
            painter.drawEllipse(p, 3, 3);
    }

    // 图例
    double lx = ml + 10, ly = mt + 5;
    for (auto &ds : m_datasets) {
        painter.setBrush(ds.color);
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(QRectF(lx, ly, 12, 12), 2, 2);
        painter.setPen(QColor("#8892b0"));
        QFont lgFont("Microsoft YaHei", 9);
        painter.setFont(lgFont);
        painter.drawText(QRectF(lx + 16, ly - 1, 100, 16),
                         Qt::AlignLeft | Qt::AlignVCenter, ds.name);
        lx += ds.name.length() * 14 + 40;
    }
}


// ==================== BarChartWidget ====================
BarChartWidget::BarChartWidget(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(200);
}

void BarChartWidget::setData(const QVector<BarDataItem> &data)
{
    m_data = data;
    update();
}

void BarChartWidget::paintEvent(QPaintEvent *)
{
    if (m_data.isEmpty()) return;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int w = width(), h = height();
    int margin = 50;
    int chartW = w - 2 * margin;
    int chartH = h - 2 * margin;
    int count = m_data.size();

    double maxVal = 0;
    for (auto &d : m_data) maxVal = qMax(maxVal, d.value);
    maxVal *= 1.2;
    if (maxVal <= 0) maxVal = 1;

    double barW = (double)chartW / (count * 2);

    for (int i = 0; i < count; i++) {
        double barH = (m_data[i].value / maxVal) * chartH;
        double x = margin + i * ((double)chartW / count) + barW / 2;
        double y = h - margin - barH;

        QLinearGradient grad(x, y, x, h - margin);
        QColor c = m_data[i].color;
        grad.setColorAt(0, c);
        QColor c2 = c; c2.setAlpha(100);
        grad.setColorAt(1, c2);
        painter.setBrush(grad);
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(QRectF(x, y, barW, barH), 4, 4);

        // 标签
        QFont f("Microsoft YaHei", 8);
        painter.setFont(f);
        painter.setPen(QColor("#5a6a9a"));
        painter.drawText(QRectF(x - 10, h - margin + 5, barW + 20, 20),
                         Qt::AlignCenter, m_data[i].label);

        // 值
        painter.setPen(QColor("#ccd6f6"));
        painter.drawText(QRectF(x - 10, y - 20, barW + 20, 20),
                         Qt::AlignCenter, QString::number(m_data[i].value, 'f', 1));
    }
}


// ==================== 辅助函数 ====================
//QFrame* createCard(const QString &title, const QString &value,
//                   const QString &unit, const QString &colorType)
//{
//    QFrame *card = new QFrame();
//    card->setObjectName("Card");
//    QVBoxLayout *lay = new QVBoxLayout(card);
//    lay->setSpacing(8);

//    QLabel *lblTitle = new QLabel(title);
//    lblTitle->setObjectName("CardTitle");
//    lay->addWidget(lblTitle);

//    // 在 createCard 函数中，找到显示数值的 QLabel，加一行：
//    QLabel *valueLabel = new QLabel(value);
//    valueLabel->setObjectName("valueLabel");  // ★ 添加这一行

//    QLabel *lblValue = new QLabel(value);
//    if (colorType == "green")       lblValue->setObjectName("CardValueGreen");
//    else if (colorType == "yellow") lblValue->setObjectName("CardValueYellow");
//    else if (colorType == "red")    lblValue->setObjectName("CardValueRed");
//    else                            lblValue->setObjectName("CardValue");
//    lay->addWidget(lblValue);

//    if (!unit.isEmpty()) {
//        QLabel *lblUnit = new QLabel(unit);
//        lblUnit->setObjectName("CardUnit");
//        lay->addWidget(lblUnit);
//    }
//    lay->addStretch();
//    return card;
//}

QFrame* createCard(const QString &title, const QString &value,
                   const QString &unit, const QString &colorType)
{
    QFrame *card = new QFrame();
    card->setObjectName("Card");
    QVBoxLayout *lay = new QVBoxLayout(card);
    lay->setSpacing(8);

    QLabel *lblTitle = new QLabel(title);
    lblTitle->setObjectName("CardTitle");
    lay->addWidget(lblTitle);

    QLabel *lblValue = new QLabel(value);
    // ★ 统一用 "valueLabel" 作为 objectName
    lblValue->setObjectName("valueLabel");
    // ★ 用 setProperty 标记颜色类型，用样式表实现颜色
    if (colorType == "green")
        lblValue->setStyleSheet("color: #00e676; font-size: 28px; font-weight: bold;");
    else if (colorType == "yellow")
        lblValue->setStyleSheet("color: #ffab00; font-size: 28px; font-weight: bold;");
    else if (colorType == "red")
        lblValue->setStyleSheet("color: #ff1744; font-size: 28px; font-weight: bold;");
    else
        lblValue->setStyleSheet("color: #00e5ff; font-size: 28px; font-weight: bold;");
    lay->addWidget(lblValue);

    if (!unit.isEmpty()) {
        QLabel *lblUnit = new QLabel(unit);
        lblUnit->setObjectName("CardUnit");
        lay->addWidget(lblUnit);
    }
    lay->addStretch();
    return card;
}

QFrame* createSeparator()
{
    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background-color: #1a2456; max-height: 1px;");
    return line;
}
