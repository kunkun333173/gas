#ifndef OVERVIEWPAGE_H
#define OVERVIEWPAGE_H

#include <QWidget>
#include <QLabel>
#include <QTimer>
#include <QMessageBox> // 新增：引入消息框
#include "customwidgets.h"

class OverviewPage : public QWidget
{
    Q_OBJECT
public:
    explicit OverviewPage(QWidget *parent = nullptr);

private slots:
    void updateData();

private:
    void initUI();
    void initTrendData();

    QLabel *m_timeLabel;
    GaugeWidget *m_gauge1, *m_gauge2, *m_gauge3, *m_gauge4;
    LineChartWidget *m_trendChart;
    QTimer *m_timer;

    // 新增：弹窗防抖标志位，防止定时器一直触发导致弹窗卡死
    bool m_isAlerting;
};

#endif
