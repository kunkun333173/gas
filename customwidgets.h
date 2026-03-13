#ifndef CUSTOMWIDGETS_H
#define CUSTOMWIDGETS_H

#include <QWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QTimer>
#include <QVector>
#include <QString>
#include <QColor>
#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>

// ============== 圆形仪表盘 ==============
class GaugeWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double value READ getValue WRITE setValue)

public:
    explicit GaugeWidget(const QString &title = "",
                         const QString &unit = "%",
                         double minVal = 0, double maxVal = 100,
                         double warnVal = 60, double dangerVal = 80,
                         QWidget *parent = nullptr);

    double getValue() const;
    void setValue(double v);
    void setAnimatedValue(double v);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_title;
    QString m_unit;
    double m_minVal, m_maxVal, m_warnVal, m_dangerVal;
    double m_value;
    QPropertyAnimation *m_anim;
};


// ============== 状态指示灯 ==============
class StatusDot : public QWidget
{
    Q_OBJECT
public:
    explicit StatusDot(const QColor &color = QColor("#00e676"),
                       int size = 12, QWidget *parent = nullptr);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    QColor m_color;
};


// ============== 折线图数据结构 ==============
struct LineDataSet {
    QString name;
    QVector<double> values;
    QColor color;
};

// ============== 折线图组件 ==============
class LineChartWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LineChartWidget(QWidget *parent = nullptr);
    void setData(const QStringList &labels, const QVector<LineDataSet> &datasets);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QStringList m_labels;
    QVector<LineDataSet> m_datasets;
};


// ============== 柱状图数据结构 ==============
struct BarDataItem {
    QString label;
    double value;
    QColor color;
};

// ============== 柱状图组件 ==============
class BarChartWidget : public QWidget
{
    Q_OBJECT
public:
    explicit BarChartWidget(QWidget *parent = nullptr);
    void setData(const QVector<BarDataItem> &data);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<BarDataItem> m_data;
};


// ============== 辅助函数 ==============
QFrame* createCard(const QString &title, const QString &value,
                   const QString &unit = "", const QString &colorType = "normal");
QFrame* createSeparator();

#endif // CUSTOMWIDGETS_H
