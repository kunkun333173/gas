#include "datadisplaypage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QSplitter>
#include <QPushButton>
#include <QDateTime>
#include <QRandomGenerator>
#include <QtMath>
#include <QFile>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>

DataDisplayPage::DataDisplayPage(QWidget *parent) : QWidget(parent)
{
    initUI();
}

void DataDisplayPage::initUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 15, 25, 15);
    mainLayout->setSpacing(15);

    // 头部
    QHBoxLayout *header = new QHBoxLayout();
    QLabel *title = new QLabel(QString::fromUtf8("数据展示"));
    title->setObjectName("PageHeader");
    title->setStyleSheet("color: #2c3e50; font-size: 18px; font-weight: bold;");
    header->addWidget(title);
    header->addStretch();
    mainLayout->addLayout(header);

    // 筛选栏
    QFrame *filterFrame = new QFrame();
    filterFrame->setObjectName("Card");
    QHBoxLayout *fLayout = new QHBoxLayout(filterFrame);
    fLayout->setSpacing(12);

    // 1. 工作面选择
    QLabel *faceLabel = new QLabel(QString::fromUtf8("综采面:"));
    faceLabel->setStyleSheet("color: white; font-size: 13px;");
    fLayout->addWidget(faceLabel);
    m_comboFace = new QComboBox();
    QStringList faceItems;
    faceItems << QString::fromUtf8("4301")
              << QString::fromUtf8("4209")
              << QString::fromUtf8("4211")
              << QString::fromUtf8("4214");
    m_comboFace->addItems(faceItems);
    m_comboFace->setMinimumWidth(90);
    fLayout->addWidget(m_comboFace);

    fLayout->addSpacing(8);

    // 2. 监测点选择
    QLabel *pointLabel = new QLabel(QString::fromUtf8("监测点:"));
    pointLabel->setStyleSheet("color: white; font-size: 13px;");
    fLayout->addWidget(pointLabel);
    m_comboPoint = new QComboBox();
    QStringList pointItems;
    pointItems << QString::fromUtf8("上隅角")
               << QString::fromUtf8("中部")
               << QString::fromUtf8("工作面")
               << QString::fromUtf8("回风巷道")
               << QString::fromUtf8("进风巷道");
    m_comboPoint->addItems(pointItems);
    m_comboPoint->setMinimumWidth(100);
    fLayout->addWidget(m_comboPoint);

    fLayout->addSpacing(8);

    // 3. 数据类型选择
    QLabel *dtypeLabel = new QLabel(QString::fromUtf8("数据类型:"));
    dtypeLabel->setStyleSheet("color: white; font-size: 13px;");
    fLayout->addWidget(dtypeLabel);
    m_comboDtype = new QComboBox();
    QStringList dtypeItems;
    dtypeItems << QString::fromUtf8("瓦斯浓度")
               << QString::fromUtf8("温度")
               << QString::fromUtf8("湿度")
               << QString::fromUtf8("风速");
    m_comboDtype->addItems(dtypeItems);
    m_comboDtype->setMinimumWidth(100);
    fLayout->addWidget(m_comboDtype);

    fLayout->addSpacing(8);

    // 4. 自定义时间范围
    QLabel *timeLabel = new QLabel(QString::fromUtf8("采集时间:"));
    timeLabel->setStyleSheet("color: white; font-size: 13px;");
    fLayout->addWidget(timeLabel);

    // 开始时间 (默认往前推7天)
    m_startTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime().addDays(-7));
    m_startTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    m_startTimeEdit->setCalendarPopup(true);
    m_startTimeEdit->setMinimumWidth(130);
    fLayout->addWidget(m_startTimeEdit);

    QLabel *toLabel = new QLabel(QString::fromUtf8("至"));
    toLabel->setStyleSheet("color: white; font-size: 13px;");
    fLayout->addWidget(toLabel);

    // 结束时间 (默认当前时间)
    m_endTimeEdit = new QDateTimeEdit(QDateTime::currentDateTime());
    m_endTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    m_endTimeEdit->setCalendarPopup(true);
    m_endTimeEdit->setMinimumWidth(130);
    fLayout->addWidget(m_endTimeEdit);

    fLayout->addSpacing(8);

    // 5. 查询按钮
    QPushButton *btnQuery = new QPushButton(QString::fromUtf8("查询"));
    btnQuery->setObjectName("primaryBtn");
    connect(btnQuery, &QPushButton::clicked, this, &DataDisplayPage::refreshData);
    fLayout->addWidget(btnQuery);

    // 6. 导出按钮
    QPushButton *btnExport = new QPushButton(QString::fromUtf8("导出"));
    btnExport->setObjectName("successBtn");
    connect(btnExport, &QPushButton::clicked, this, &DataDisplayPage::exportToCSV); // 连接导出功能
    fLayout->addWidget(btnExport);

    // 剩余空间放最后
    fLayout->addStretch();

    mainLayout->addWidget(filterFrame);

    // 图表 + 表格分栏
    QSplitter *splitter = new QSplitter(Qt::Vertical);

    // 图表区域
    QFrame *chartFrame = new QFrame();
    chartFrame->setObjectName("Card");
    QVBoxLayout *cLayout = new QVBoxLayout(chartFrame);

    // 初始化标题指针 (动态更新综采面和监测点)
    m_chartTitle = new QLabel(QString::fromUtf8("  数据趋势图"));
    m_chartTitle->setObjectName("sectionTitle");
    cLayout->addWidget(m_chartTitle);

    m_chart = new LineChartWidget();
    cLayout->addWidget(m_chart);
    splitter->addWidget(chartFrame);

    // 表格区域
    QFrame *tableFrame = new QFrame();
    tableFrame->setObjectName("Card");
    QVBoxLayout *tLayout = new QVBoxLayout(tableFrame);

    QHBoxLayout *tHeader = new QHBoxLayout();
    QLabel *tTitle = new QLabel(QString::fromUtf8("  详细数据"));
    tTitle->setObjectName("sectionTitle");
    tHeader->addWidget(tTitle);
    tHeader->addStretch();

    tLayout->addLayout(tHeader);

    m_table = new QTableWidget();
    m_table->setColumnCount(7);
    QStringList tableHeaders;

    // 保持时间在最后一列
    tableHeaders << QString::fromUtf8("序号")
                 << QString::fromUtf8("监测点")
                 << QString::fromUtf8("瓦斯浓度(%)")
                 << QString::fromUtf8("温度(℃)")
                 << QString::fromUtf8("湿度(%)")
                 << QString::fromUtf8("瓦斯浓度状态")
                 << QString::fromUtf8("时间");

    m_table->setHorizontalHeaderLabels(tableHeaders);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->verticalHeader()->setVisible(false);
    tLayout->addWidget(m_table);

    splitter->addWidget(tableFrame);
    splitter->setSizes(QList<int>() << 300 << 400);
    mainLayout->addWidget(splitter);

    // 初始化触发一次刷新
    refreshData();
}

void DataDisplayPage::fillTable()
{
    QString face = m_comboFace->currentText();
    QString point = m_comboPoint->currentText();
    QDateTime startDt = m_startTimeEdit->dateTime();
    QDateTime endDt = m_endTimeEdit->dateTime();

    if (startDt > endDt) {
        startDt = endDt.addDays(-1);
    }

    QRandomGenerator *rng = QRandomGenerator::global();
    int rows = 30;
    m_table->setRowCount(rows);

    qint64 totalSecs = startDt.secsTo(endDt);
    if (totalSecs <= 0) totalSecs = 3600;
    qint64 step = totalSecs / rows;
    if (step == 0) step = 1;

    for (int i = 0; i < rows; i++) {
        QDateTime t = endDt.addSecs(-i * step);

        // 【优化】：利用概率分布减少预警，使数据更贴近真实工况
        double gasRand = rng->generateDouble(); // 生成 0.0 到 1.0 的随机数
        double gas;
        if (gasRand < 0.90) {
            // 90%概率：正常范围 (0.2% ~ 0.65%)
            gas = 0.2 + rng->bounded(0.45) + rng->generateDouble() * 0.05;
        } else if (gasRand < 0.98) {
            // 8%概率：预警范围 (0.81% ~ 0.95%)
            gas = 0.81 + rng->bounded(0.14) + rng->generateDouble() * 0.01;
        } else {
            // 2%概率：报警范围 (> 1.0%)
            gas = 1.02 + rng->bounded(0.2) + rng->generateDouble() * 0.05;
        }

        // 温度湿度控制在相对平稳的合理范围内
        double temp = 21.0 + rng->bounded(4.0) + rng->generateDouble(); // 21 ~ 26 ℃
        double hum = 55.0 + rng->bounded(15.0) + rng->generateDouble(); // 55 ~ 71 %

        QString status;
        QColor statusColor;
        if (gas > 1.0) {
            status = QString::fromUtf8("报警");
            statusColor = QColor("#ff1744");
        } else if (gas > 0.8) {
            status = QString::fromUtf8("预警");
            statusColor = QColor("#ffab00");
        } else {
            status = QString::fromUtf8("正常");
            statusColor = QColor("#00e676");
        }

        QStringList rowData;
        QString currentLocation = QString("%1-%2").arg(face).arg(point);

        rowData << QString::number(i + 1)
                << currentLocation
                << QString::number(gas, 'f', 3)
                << QString::number(temp, 'f', 1)
                << QString::number(hum, 'f', 1)
                << status
                << t.toString("yyyy-MM-dd HH:mm:ss");

        for (int col = 0; col < rowData.size(); col++) {
            QTableWidgetItem *item = new QTableWidgetItem(rowData[col]);
            item->setTextAlignment(Qt::AlignCenter);

            if (col == 5) item->setForeground(statusColor);
            if (col == 2) {
                if (gas > 1.0)      item->setForeground(QColor("#ff1744"));
                else if (gas > 0.8) item->setForeground(QColor("#ffab00"));
                else                item->setForeground(QColor("#00e676"));
            }
            m_table->setItem(i, col, item);
        }
    }
}

void DataDisplayPage::refreshData()
{
    fillTable();

    QString face = m_comboFace->currentText();
    QString point = m_comboPoint->currentText();
    QString dtype = m_comboDtype->currentText();
    QDateTime startDt = m_startTimeEdit->dateTime();
    QDateTime endDt = m_endTimeEdit->dateTime();

    if (startDt > endDt) {
        startDt = endDt.addDays(-1);
        m_startTimeEdit->setDateTime(startDt);
    }

    // 【优化】：动态更新图表标题，把容易截断的超长信息放在标题里
    m_chartTitle->setText(QString::fromUtf8("  数据趋势图 (%1 %2)").arg(face).arg(point));

    QStringList xLabels;
    QVector<double> vals;
    QRandomGenerator *rng = QRandomGenerator::global();

    int pointsCount = 24;
    qint64 totalSecs = startDt.secsTo(endDt);
    if (totalSecs <= 0) totalSecs = 3600;
    qint64 step = totalSecs / pointsCount;
    if (step == 0) step = 1;

    for (int i = 0; i <= pointsCount; i++) {
        QDateTime currentPt = startDt.addSecs(step * i);

        if (totalSecs > 86400 * 3) {
            xLabels << currentPt.toString("MM-dd");
        } else if (totalSecs > 86400) {
            xLabels << currentPt.toString("MM-dd HH:mm");
        } else {
            xLabels << currentPt.toString("HH:mm");
        }

        double val = 0.0;
        if (dtype == QString::fromUtf8("瓦斯浓度")) {
            val = 0.3 + 0.2 * qSin(i / 3.0) + rng->bounded(0.15);
        } else if (dtype == QString::fromUtf8("温度")) {
            val = 22.0 + 2.0 * qSin(i / 4.0) + rng->bounded(2.0);
        } else if (dtype == QString::fromUtf8("湿度")) {
            val = 60.0 + 10.0 * qCos(i / 5.0) + rng->bounded(5.0);
        } else if (dtype == QString::fromUtf8("风速")) {
            val = 2.0 + 0.5 * qSin(i / 2.0) + rng->bounded(0.4);
        }
        vals.append(val);
    }

    QVector<LineDataSet> ds;
    LineDataSet d1;
    // 【优化】：图例只放简短的数据类型名字(如"瓦斯浓度")，避免在小色块旁边被截断
    d1.name = dtype;
    d1.values = vals;

    if (dtype == QString::fromUtf8("瓦斯浓度")) d1.color = QColor("#00e5ff");
    else if (dtype == QString::fromUtf8("温度")) d1.color = QColor("#ff5252");
    else if (dtype == QString::fromUtf8("湿度")) d1.color = QColor("#69f0ae");
    else d1.color = QColor("#b2fab4");

    ds.append(d1);
    m_chart->setData(xLabels, ds);
}

// 导出到CSV功能实现
void DataDisplayPage::exportToCSV()
{
    // 获取用户想要保存的文件路径
    QString defaultFileName = QString::fromUtf8("数据导出_%1.csv").arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss"));
    QString fileName = QFileDialog::getSaveFileName(this, QString::fromUtf8("导出CSV"), defaultFileName, QString::fromUtf8("CSV 文件 (*.csv)"));

    if (fileName.isEmpty()) {
        return; // 用户点击了取消
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("无法保存文件，可能文件正被占用！"));
        return;
    }

    // 写入 UTF-8 BOM，防止 Windows 系统下 Excel 打开中文乱码
    file.write("\xEF\xBB\xBF");

    QTextStream out(&file);

    // 写入表头
    int colCount = m_table->columnCount();
    QStringList headers;
    for (int i = 0; i < colCount; i++) {
        headers << m_table->horizontalHeaderItem(i)->text();
    }
    out << headers.join(",") << "\n";

    // 写入表格数据
    int rowCount = m_table->rowCount();
    for (int r = 0; r < rowCount; r++) {
        QStringList rowData;
        for (int c = 0; c < colCount; c++) {
            QTableWidgetItem *item = m_table->item(r, c);
            if (item) {
                QString text = item->text();
                // 如果内容中包含逗号，需用双引号包裹，以防破坏 CSV 结构
                if (text.contains(",")) {
                    text = "\"" + text + "\"";
                }
                rowData << text;
            } else {
                rowData << "";
            }
        }
        out << rowData.join(",") << "\n";
    }

    file.close();
    QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("数据成功导出！"));
}
