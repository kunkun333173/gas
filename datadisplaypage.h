#ifndef DATADISPLAYPAGE_H
#define DATADISPLAYPAGE_H

#include <QWidget>
#include <QComboBox>
#include <QTableWidget>
#include <QDateTimeEdit>
#include <QLabel>
#include "customwidgets.h" // 假设你的图表控件头文件是这个

class DataDisplayPage : public QWidget
{
    Q_OBJECT

public:
    explicit DataDisplayPage(QWidget *parent = nullptr);

private slots:
    void refreshData();
    void exportToCSV(); // 新增：导出到CSV的槽函数

private:
    void initUI();
    void fillTable();

    QComboBox *m_comboFace;
    QComboBox *m_comboPoint;
    QComboBox *m_comboDtype;

    QDateTimeEdit *m_startTimeEdit;
    QDateTimeEdit *m_endTimeEdit;

    QTableWidget *m_table;
    LineChartWidget *m_chart;
    QLabel *m_chartTitle; // 新增：用于动态更新图表标题
};



#endif
