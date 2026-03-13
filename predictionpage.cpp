#include "predictionpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QDateTime>
#include <QRandomGenerator>
#include <QtMath>

PredictionPage::PredictionPage(QWidget *parent) : QWidget(parent)
{
    initUI();
}

void PredictionPage::initUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 15, 25, 15);
    mainLayout->setSpacing(15);

    // 头部
    QHBoxLayout *header = new QHBoxLayout();
    QLabel *title = new QLabel(QString::fromUtf8("瓦斯浓度预测"));
    title->setObjectName("PageHeader");
    title->setStyleSheet("color: #2c3e50; font-size: 18px; font-weight: bold;");
    header->addWidget(title);
    header->addStretch();
    mainLayout->addLayout(header);

    // 参数栏
    QFrame *paramFrame = new QFrame();
    paramFrame->setObjectName("Card");
    QHBoxLayout *pLayout = new QHBoxLayout(paramFrame);
    pLayout->setContentsMargins(20, 18, 20, 18);
    pLayout->setSpacing(10);

    // ===== 工作面 =====
    QLabel *labWorkface = new QLabel(QString::fromUtf8("综采面:"));
    labWorkface->setStyleSheet("color: #ffffff; font-size: 14px;");
    pLayout->addWidget(labWorkface);

    m_comboWorkface = new QComboBox();
    QStringList workfaceItems;
    workfaceItems << QString::fromUtf8("4301")
                  << QString::fromUtf8("4209")
                  << QString::fromUtf8("4211")
                  << QString::fromUtf8("4214");
    m_comboWorkface->addItems(workfaceItems);
    m_comboWorkface->setMinimumWidth(140);
    pLayout->addWidget(m_comboWorkface);

    // ===== 监测点 =====
    QLabel *labLoc = new QLabel(QString::fromUtf8("监测点:"));
    labLoc->setStyleSheet("color: #ffffff; font-size: 14px;");
    pLayout->addWidget(labLoc);

    m_comboLoc = new QComboBox();
    QStringList locItems;
    locItems << QString::fromUtf8("上隅角")
             << QString::fromUtf8("工作面")
             << QString::fromUtf8("中部")
             << QString::fromUtf8("回风巷道")
             << QString::fromUtf8("进风巷道");
    m_comboLoc->addItems(locItems);
    m_comboLoc->setMinimumWidth(110);
    pLayout->addWidget(m_comboLoc);

    // ===== 预测时长 =====
    QLabel *labPeriod = new QLabel(QString::fromUtf8("预测时长:"));
    labPeriod->setStyleSheet("color: #ffffff; font-size: 14px;");
    pLayout->addWidget(labPeriod);

    m_comboPeriod = new QComboBox();
    QStringList periodItems;
    periodItems << QString::fromUtf8("未来1小时")
                << QString::fromUtf8("未来3小时")
                << QString::fromUtf8("未来6小时")
                << QString::fromUtf8("未来12小时")
                << QString::fromUtf8("未来18小时");
    m_comboPeriod->addItems(periodItems);
    m_comboPeriod->setCurrentIndex(2); // 设"未来6小时"为默认
    m_comboPeriod->setMinimumWidth(130);
    pLayout->addWidget(m_comboPeriod);

    // ===== 预测模型 =====
    QLabel *labModel = new QLabel(QString::fromUtf8("预测模型:"));
    labModel->setStyleSheet("color: #ffffff; font-size: 14px;");
    pLayout->addWidget(labModel);

    m_comboModel = new QComboBox();
    QStringList modelItems;
    modelItems << QString::fromUtf8("时序预测模型")
               << QString::fromUtf8("时空预测模型");
    m_comboModel->addItems(modelItems);
    m_comboModel->setMinimumWidth(150);
    pLayout->addWidget(m_comboModel);

    // ===== 开始预测按钮 =====
    QPushButton *btnPredict = new QPushButton(QString::fromUtf8("开始预测"));
    btnPredict->setObjectName("primaryBtn");
    btnPredict->setMinimumWidth(130);
    connect(btnPredict, &QPushButton::clicked, this, &PredictionPage::runPrediction);
    pLayout->addWidget(btnPredict);

    pLayout->addStretch();
    mainLayout->addWidget(paramFrame);

    // 中部部分: 预测结果图表
    QHBoxLayout *middle = new QHBoxLayout();
    middle->setSpacing(15);

    QFrame *chartFrame = new QFrame();
    chartFrame->setObjectName("Card");
    QVBoxLayout *cLayout = new QVBoxLayout(chartFrame);

    QLabel *cTitle = new QLabel(QString::fromUtf8("  预测结果"));
    cTitle->setObjectName("sectionTitle");
    cLayout->addWidget(cTitle);

    m_predictChart = new LineChartWidget();
    initPredictChart(); // 初始化调用
    cLayout->addWidget(m_predictChart);

    middle->addWidget(chartFrame, 5);
    mainLayout->addLayout(middle);

    // 底部: 概览表格
    QFrame *bottomFrame = new QFrame();
    bottomFrame->setObjectName("Card");
    bottomFrame->setMinimumHeight(320);

    QVBoxLayout *bLayout = new QVBoxLayout(bottomFrame);

    QLabel *bTitle = new QLabel(QString::fromUtf8("  各监测点预测概览"));
    bTitle->setObjectName("sectionTitle");
    bLayout->addWidget(bTitle);

    m_predTable = new QTableWidget();
    m_predTable->setMinimumHeight(240);
    m_predTable->setColumnCount(8);

    QStringList predHeaders;
    predHeaders << QString::fromUtf8("综采面")
                << QString::fromUtf8("监测点")
                << QString::fromUtf8("当前浓度(%)")
                << QString::fromUtf8("1h预测值(%)")
                << QString::fromUtf8("3h预测值(%)")
                << QString::fromUtf8("趋势")
                << QString::fromUtf8("最高预测(%)")
                << QString::fromUtf8("风险等级");

    m_predTable->setHorizontalHeaderLabels(predHeaders);
    m_predTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_predTable->verticalHeader()->setVisible(false);
    m_predTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_predTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QStringList tableData;
    // 4301数据
    tableData << "4301" << QString::fromUtf8("上隅角") << "0.42" << "0.48" << "0.55" << QString::fromUtf8("上升") << "0.62" << QString::fromUtf8("低风险");
    tableData << "4301" << QString::fromUtf8("中部") << "0.35" << "0.33" << "0.30" << QString::fromUtf8("下降") << "0.38" << QString::fromUtf8("低风险");
    tableData << "4301" << QString::fromUtf8("工作面") << "0.68" << "0.72" << "0.78" << QString::fromUtf8("上升") << "0.85" << QString::fromUtf8("中风险");
    tableData << "4301" << QString::fromUtf8("回风巷道") << "0.25" << "0.28" << "0.32" << QString::fromUtf8("缓升") << "0.35" << QString::fromUtf8("低风险");
    tableData << "4301" << QString::fromUtf8("进风巷道") << "0.18" << "0.16" << "0.15" << QString::fromUtf8("下降") << "0.20" << QString::fromUtf8("低风险");

    // 4209数据
    tableData << "4209" << QString::fromUtf8("上隅角") << "0.85" << "0.92" << "1.05" << QString::fromUtf8("上升") << "1.10" << QString::fromUtf8("高风险");
    tableData << "4209" << QString::fromUtf8("工作面") << "0.76" << "0.78" << "0.82" << QString::fromUtf8("缓升") << "0.88" << QString::fromUtf8("中风险");
    tableData << "4209" << QString::fromUtf8("回风巷道") << "0.45" << "0.42" << "0.38" << QString::fromUtf8("下降") << "0.48" << QString::fromUtf8("低风险");
    tableData << "4209" << QString::fromUtf8("进风巷道") << "0.22" << "0.20" << "0.18" << QString::fromUtf8("下降") << "0.25" << QString::fromUtf8("低风险");

    // 4211数据
    tableData << "4211" << QString::fromUtf8("上隅角") << "0.55" << "0.65" << "0.75" << QString::fromUtf8("上升") << "0.80" << QString::fromUtf8("中风险");
    tableData << "4211" << QString::fromUtf8("工作面") << "0.50" << "0.52" << "0.55" << QString::fromUtf8("缓升") << "0.60" << QString::fromUtf8("低风险");
    tableData << "4211" << QString::fromUtf8("回风巷道") << "0.32" << "0.30" << "0.28" << QString::fromUtf8("下降") << "0.35" << QString::fromUtf8("低风险");
    tableData << "4211" << QString::fromUtf8("中部") << "0.48" << "0.45" << "0.40" << QString::fromUtf8("下降") << "0.50" << QString::fromUtf8("低风险");

    int rowCount = tableData.size() / 8;
    m_predTable->setRowCount(rowCount);

    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < 8; j++) {
            QString text = tableData[i * 8 + j];
            QTableWidgetItem *item = new QTableWidgetItem(text);
            item->setTextAlignment(Qt::AlignCenter);

            if (j == 5) {
                item->setForeground(text.contains(QString::fromUtf8("上"))
                                    ? QColor("#ffab00") : QColor("#00e676"));
            }

            if (j == 7) {
                if (text.contains(QString::fromUtf8("中")))
                    item->setForeground(QColor("#ffab00"));
                else if (text.contains(QString::fromUtf8("高")))
                    item->setForeground(QColor("#ff1744"));
                else
                    item->setForeground(QColor("#00e676"));
            }

            m_predTable->setItem(i, j, item);
        }
        m_predTable->setRowHeight(i, 42);
    }

    bLayout->addWidget(m_predTable, 1);
    mainLayout->addWidget(bottomFrame);
}

void PredictionPage::initPredictChart()
{
    // 获取用户选择的预测时长
    int predHours = 6; // 默认6小时
    QString periodStr = m_comboPeriod->currentText();
    if (periodStr.contains("1小时")) predHours = 1;
    else if (periodStr.contains("3小时")) predHours = 3;
    else if (periodStr.contains("6小时")) predHours = 6;
    else if (periodStr.contains("12小时")) predHours = 12;
    else if (periodStr.contains("18小时")) predHours = 18;

    // 设定历史时长为预测时长的 3倍
    int histHours = predHours * 3;

    QDateTime now = QDateTime::currentDateTime();
    QRandomGenerator *rng = QRandomGenerator::global();

    // 构建X轴标签和时间序列
    QStringList labels;
    int totalPoints = histHours + predHours + 1;
    int currentIndex = histHours; // 当前时间所在的数组下标

    for (int i = -histHours; i <= predHours; i++) {
        QDateTime t = now.addSecs(i * 3600);
        // 若跨度过大，带上日期
        if (histHours + predHours > 24) {
            labels << t.toString("MM-dd HH:mm");
        } else {
            labels << t.toString("HH:mm");
        }
    }

    // 初始化为 -1e18，表示此处数据不绘制，断开处理
    QVector<double> histValues(totalPoints, -1e18);
    QVector<double> predValues(totalPoints, -1e18);

    // 【修改点1】：历史数据仅绘制到 currentIndex - 1 (也就是当前时间的前一小时)
    double baseVal = 0.4;
    for (int i = 0; i < currentIndex; i++) {
        double val = baseVal + 0.15 * qSin(i / (double)histHours * 3.14) + rng->bounded(0.08) - 0.04;
        if(val < 0.05) val = 0.05;
        histValues[i] = val;
    }

    // 【修改点2】：预测数据从 currentIndex 开始。这样预测的第一个点刚好对应“当前时间”，从而保证时间写在预测曲线开头，且历史曲线和预测曲线物理断开不连线。
    double pv = histValues[currentIndex - 1]; // 承接趋势
    for (int i = currentIndex; i < totalPoints; i++) {
        pv += rng->bounded(0.1) - 0.04;
        if(pv < 0.05) pv = 0.05;
        predValues[i] = pv;
    }

    QVector<LineDataSet> ds;

    LineDataSet d1;
    d1.name = QString::fromUtf8("历史数据");
    d1.values = histValues;
    d1.color = QColor("#00e5ff");
    ds.append(d1);

    LineDataSet d2;
    d2.name = QString::fromUtf8("预测数据");
    d2.values = predValues;
    d2.color = QColor("#ff9100");
    ds.append(d2);

    m_predictChart->setData(labels, ds);
}

void PredictionPage::runPrediction()
{
    initPredictChart();
}
