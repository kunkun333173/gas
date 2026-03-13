#ifndef PREDICTIONPAGE_H
#define PREDICTIONPAGE_H

#include <QWidget>
#include <QTableWidget>
#include <QComboBox>
#include "customwidgets.h" // 假设你的LineChartWidget在这个头文件里

class PredictionPage : public QWidget
{
    Q_OBJECT
public:
    explicit PredictionPage(QWidget *parent = nullptr);

private slots:
    void runPrediction();

private:
    void initUI();
    void initPredictChart();

    LineChartWidget *m_predictChart;
    QTableWidget *m_predTable;

    // 将下拉选项框提取为成员变量，以便读取参数
    QComboBox *m_comboWorkface;
    QComboBox *m_comboLoc;
    QComboBox *m_comboPeriod;
    QComboBox *m_comboModel;
};

#endif // PREDICTIONPAGE_H
