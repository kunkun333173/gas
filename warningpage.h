#ifndef WARNINGPAGE_H
#define WARNINGPAGE_H

#include <QWidget>
#include <QTableWidget>
#include <QLabel>
#include "customwidgets.h"

class WarningPage : public QWidget
{
    Q_OBJECT
public:
    explicit WarningPage(QWidget *parent = nullptr);

private slots:
    void openSettings();
    void handleWarningClicked(); // 新增：点击表格中“处理”按钮的槽函数

private:
    void initUI();
    void fillWarningTable();
    void fillHistoryTable(QTableWidget *table);

    // 呼出单条预警的处理工单弹窗
    void openHandleDialog(int row);


    QTableWidget *m_warningTable;

    // 基础阈值数据
    double m_thresholds[4];
    QLabel *m_thresholdLabels[4];

    // 新增：高级预警条件数据
    int m_delaySeconds;          // 持续超限确认时间(秒)
    double m_mutationThreshold;  // 突变报警阈值(%/min)
};

#endif // WARNINGPAGE_H
