#include "warningpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QDialog>
#include <QFormLayout>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QGroupBox>
#include <QTextEdit>
#include <QDateTime>
#include <QMessageBox>

WarningPage::WarningPage(QWidget *parent) : QWidget(parent)
{
    // 初始化默认预警阈值
    m_thresholds[0] = 0.5;
    m_thresholds[1] = 0.8;
    m_thresholds[2] = 1.0;
    m_thresholds[3] = 1.5;

    // 初始化高级条件默认值
    m_delaySeconds = 5;         // 默认持续 5 秒才报警（防误报）
    m_mutationThreshold = 0.2;  // 默认 1 分钟突增 0.2% 报警

    initUI();
}



void WarningPage::initUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 15, 25, 15);
    mainLayout->setSpacing(15);

    // ========== 头部 ==========
    QHBoxLayout *header = new QHBoxLayout();
    QLabel *title = new QLabel(QString::fromUtf8(" 瓦斯浓度预警"));
    title->setObjectName("PageHeader");
    title->setStyleSheet("color: #2c3e50; font-size: 18px; font-weight: bold;");
    header->addWidget(title);
    header->addStretch();

    QPushButton *btnSettings = new QPushButton(QString::fromUtf8("预警设置"));
    btnSettings->setObjectName("primaryBtn");
    connect(btnSettings, &QPushButton::clicked, this, &WarningPage::openSettings);
    header->addWidget(btnSettings);

    QPushButton *btnClear = new QPushButton(QString::fromUtf8("清除已处理"));
    btnClear->setObjectName("warningBtn");
    header->addWidget(btnClear);
    mainLayout->addLayout(header);

    // ========== 统计卡片 ==========
    QHBoxLayout *stats = new QHBoxLayout();
    stats->setSpacing(15);

    QWidget *cardTodayWarn = createCard(QString::fromUtf8("今日预警"), "3", QString::fromUtf8("次"), "yellow");
    QWidget *cardTodayAlarm = createCard(QString::fromUtf8("今日报警"), "0", QString::fromUtf8("次"), "red");
    QWidget *cardWeekWarn = createCard(QString::fromUtf8("本周预警"), "12", QString::fromUtf8("次"), "yellow");
    QWidget *cardMonthWarn = createCard(QString::fromUtf8("本月预警"), "45", QString::fromUtf8("次"), "normal");
    QWidget *cardHandled = createCard(QString::fromUtf8("已处理"), "42", QString::fromUtf8("次"), "green");
    QWidget *cardPending = createCard(QString::fromUtf8("待处理"), "3", QString::fromUtf8("次"), "red");

    cardTodayWarn->setFixedHeight(240);
    cardTodayAlarm->setFixedHeight(240);
    cardWeekWarn->setFixedHeight(240);
    cardMonthWarn->setFixedHeight(240);
    cardHandled->setFixedHeight(240);
    cardPending->setFixedHeight(240);

    stats->addWidget(cardTodayWarn);
    stats->addWidget(cardTodayAlarm);
    stats->addWidget(cardWeekWarn);
    stats->addWidget(cardMonthWarn);
    stats->addWidget(cardHandled);
    stats->addWidget(cardPending);

    mainLayout->addLayout(stats);

    // ========== 预警阈值条 ==========
    QFrame *threshFrame = new QFrame();
    threshFrame->setObjectName("Card");
    QHBoxLayout *thLayout = new QHBoxLayout(threshFrame);

    QLabel *thTitle = new QLabel(QString::fromUtf8("  当前预警阈值:"));
    thTitle->setObjectName("sectionTitle");
    thLayout->addWidget(thTitle);

    QStringList thNames, thColors;
    thNames  << QString::fromUtf8("四级预警(蓝色)") << QString::fromUtf8("三级预警(黄色)")
             << QString::fromUtf8("二级报警(橙色)") << QString::fromUtf8("一级报警(红色)");
    thColors << "#2979ff" << "#ffab00" << "#ff6d00" << "#ff1744";

    for (int i = 0; i < 4; i++) {
        thLayout->addWidget(new StatusDot(QColor(thColors[i]), 14));
        m_thresholdLabels[i] = new QLabel(QString("%1: ≥ %2%").arg(thNames[i]).arg(m_thresholds[i], 0, 'f', 1));
        m_thresholdLabels[i]->setStyleSheet(
            QString("color: %1; font-size: 13px; font-weight: bold; margin-right: 20px;")
            .arg(thColors[i]));
        thLayout->addWidget(m_thresholdLabels[i]);
    }
    thLayout->addStretch();
    mainLayout->addWidget(threshFrame);

    // ========== 标签页 ==========
    QTabWidget *tabWidget = new QTabWidget();

    // ---- Tab1: 实时预警 ----
    QWidget *realtimeTab = new QWidget();
    QVBoxLayout *rtLayout = new QVBoxLayout(realtimeTab);
    m_warningTable = new QTableWidget();
    m_warningTable->setColumnCount(8);
    QStringList warnHeaders;
    warnHeaders << QString::fromUtf8("预警ID") << QString::fromUtf8("时间")
                << QString::fromUtf8("监测点") << QString::fromUtf8("瓦斯浓度(%)")
                << QString::fromUtf8("预警级别") << QString::fromUtf8("持续时间")
                << QString::fromUtf8("状态") << QString::fromUtf8("操作");
    m_warningTable->setHorizontalHeaderLabels(warnHeaders);
    m_warningTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_warningTable->verticalHeader()->setVisible(false);
    fillWarningTable();
    rtLayout->addWidget(m_warningTable);
    tabWidget->addTab(realtimeTab, QString::fromUtf8("实时预警"));

    // ---- Tab2: 历史记录 ----
        QWidget *historyTab = new QWidget();
        QVBoxLayout *htLayout = new QVBoxLayout(historyTab);

        QHBoxLayout *filterRow = new QHBoxLayout();
        QLabel *labelDateRange = new QLabel(QString::fromUtf8("日期范围:"));
        labelDateRange->setStyleSheet("color: white; font-size: 13px;");
        filterRow->addWidget(labelDateRange);

        QLineEdit *dateFrom = new QLineEdit("2026-01-01");
        dateFrom->setFixedWidth(120);
        filterRow->addWidget(dateFrom);

        QLabel *labelTo = new QLabel(QString::fromUtf8("至"));
        labelTo->setStyleSheet("color: white; font-size: 13px;");
        filterRow->addWidget(labelTo);

        QLineEdit *dateTo = new QLineEdit("2026-01-15");
        dateTo->setFixedWidth(120);
        filterRow->addWidget(dateTo);

        QLabel *labelLevel = new QLabel(QString::fromUtf8("级别:"));
        labelLevel->setStyleSheet("color: white; font-size: 13px;");
        filterRow->addWidget(labelLevel);

        QComboBox *comboLevel = new QComboBox();
        QStringList levelItems;
        levelItems << QString::fromUtf8("全部") << QString::fromUtf8("四级预警")
                   << QString::fromUtf8("三级预警") << QString::fromUtf8("二级报警")
                   << QString::fromUtf8("一级报警");
        comboLevel->addItems(levelItems);
        filterRow->addWidget(comboLevel);

        QPushButton *btnSearch = new QPushButton(QString::fromUtf8("查询"));
        btnSearch->setObjectName("primaryBtn");
        filterRow->addWidget(btnSearch);

        filterRow->addStretch();
        htLayout->addLayout(filterRow);

        QTableWidget *historyTable = new QTableWidget();
        historyTable->setColumnCount(7);
        QStringList histHeaders;
        histHeaders << QString::fromUtf8("预警ID") << QString::fromUtf8("时间")
                    << QString::fromUtf8("监测点") << QString::fromUtf8("最高浓度(%)")
                    << QString::fromUtf8("预警级别") << QString::fromUtf8("持续时间")
                    << QString::fromUtf8("处理结果");
        historyTable->setHorizontalHeaderLabels(histHeaders);
        historyTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        historyTable->verticalHeader()->setVisible(false);
        fillHistoryTable(historyTable);
        htLayout->addWidget(historyTable);

        tabWidget->addTab(historyTab, QString::fromUtf8("历史记录"));

    // ---- Tab3: 预警统计 ----
    QWidget *statsTab = new QWidget();
    QVBoxLayout *stLayout = new QVBoxLayout(statsTab);
    stLayout->setContentsMargins(0, 0, 0, 0);
    stLayout->setSpacing(15);
    QHBoxLayout *chartRow = new QHBoxLayout();
    chartRow->setSpacing(15);

    QFrame *barFrame = new QFrame(); barFrame->setObjectName("Card");
    QVBoxLayout *barLayout = new QVBoxLayout(barFrame);
    barLayout->setContentsMargins(18, 16, 18, 16);
    QLabel *barTitle = new QLabel(QString::fromUtf8("各监测点预警统计"));
    barTitle->setObjectName("sectionTitle");
    barLayout->addWidget(barTitle, 0, Qt::AlignLeft | Qt::AlignTop);
    BarChartWidget *barChart = new BarChartWidget();
    barChart->setMinimumHeight(340);
    QVector<BarDataItem> barData;
    barData << BarDataItem{QString::fromUtf8("4301-上隅角"), 15, QColor("#00e5ff")}
            << BarDataItem{QString::fromUtf8("4301-工作面"), 8, QColor("#7c4dff")}
            << BarDataItem{QString::fromUtf8("4301-中部"), 22, QColor("#ffab00")}
            << BarDataItem{QString::fromUtf8("4301-回风"), 5, QColor("#00e676")}
            << BarDataItem{QString::fromUtf8("4301-进风"), 3, QColor("#2979ff")};
    barChart->setData(barData);
    barLayout->addWidget(barChart, 1);
    chartRow->addWidget(barFrame, 1);

    QFrame *lineFrame = new QFrame(); lineFrame->setObjectName("Card");
    QVBoxLayout *lineLayout = new QVBoxLayout(lineFrame);
    lineLayout->setContentsMargins(18, 16, 18, 16);
    QLabel *lineTitle = new QLabel(QString::fromUtf8("月度预警趋势"));
    lineTitle->setObjectName("sectionTitle");
    lineLayout->addWidget(lineTitle, 0, Qt::AlignLeft | Qt::AlignTop);
    LineChartWidget *lineChart = new LineChartWidget();
    lineChart->setMinimumHeight(340);
    QStringList months; for (int i = 1; i <= 12; i++) months << QString::fromUtf8("%1月").arg(i);
    QVector<double> monthVals; monthVals << 12 << 15 << 8 << 22 << 18 << 25 << 20 << 16 << 30 << 28 << 14 << 10;
    QVector<LineDataSet> lds; lds.append(LineDataSet{QString::fromUtf8("预警次数"), monthVals, QColor("#ffab00")});
    lineChart->setData(months, lds);
    lineLayout->addWidget(lineChart, 1);
    chartRow->addWidget(lineFrame, 1);

    stLayout->addLayout(chartRow, 1);
    tabWidget->addTab(statsTab, QString::fromUtf8("预警统计"));

    mainLayout->addWidget(tabWidget);
}
void WarningPage::fillWarningTable()
{
    QStringList warnData;
    warnData << "W-2026-0115-001" << "2026-01-15 14:25:30" << QString::fromUtf8("4301-中部") << "0.85"
             << QString::fromUtf8(" 三级预警") << QString::fromUtf8("5分钟") << QString::fromUtf8("待处理");
    warnData << "W-2026-0115-002" << "2026-01-15 13:10:15" << QString::fromUtf8("4301-上隅角") << "0.52"
             << QString::fromUtf8(" 四级预警") << QString::fromUtf8("12分钟") << QString::fromUtf8("待处理");
    warnData << "W-2026-0115-003" << "2026-01-15 10:45:00" << QString::fromUtf8("4301-中部") << "0.91"
             << QString::fromUtf8(" 三级预警") << QString::fromUtf8("28分钟") << QString::fromUtf8("待处理");

    int rowCount = 3;
    m_warningTable->setRowCount(rowCount);
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < 7; j++) {
            QString text = warnData[i * 7 + j];
            QTableWidgetItem *item = new QTableWidgetItem(text);
            item->setTextAlignment(Qt::AlignCenter);
            if (j == 4) {
                if (text.contains(QString::fromUtf8("二级"))) item->setForeground(QColor("#ffab00"));
                else item->setForeground(QColor("#2979ff"));
            }
            if (j == 6) {
                item->setForeground(text == QString::fromUtf8("待处理") ? QColor("#ff1744") : QColor("#00e676"));
            }
            m_warningTable->setItem(i, j, item);
        }

        QWidget *op = new QWidget();
        QHBoxLayout *opL = new QHBoxLayout(op);
        opL->setContentsMargins(5, 2, 5, 2);

        QPushButton *btnHandle = new QPushButton(QString::fromUtf8("处理"));
        btnHandle->setObjectName("warningBtn");
        btnHandle->setFixedSize(55, 28);
        btnHandle->setStyleSheet("font-size: 11px; padding: 2px;");

        // 绑定点击事件：打开工单
        connect(btnHandle, &QPushButton::clicked, this, &WarningPage::handleWarningClicked);

        opL->addWidget(btnHandle);

        QPushButton *btnDetail = new QPushButton(QString::fromUtf8("详情"));
        btnDetail->setObjectName("primaryBtn");
        btnDetail->setFixedSize(55, 28);
        btnDetail->setStyleSheet("font-size: 11px; padding: 2px;");
        opL->addWidget(btnDetail);

        m_warningTable->setCellWidget(i, 7, op);
        m_warningTable->setRowHeight(i, 48);
    }
}

void WarningPage::fillHistoryTable(QTableWidget *table)
{
    QStringList histData;
    histData << "W-2026-0114-005" << "2026-01-14 16:30:00" << QString::fromUtf8("工作面") << "0.62"
             << QString::fromUtf8(" 四级预警") << QString::fromUtf8("8分钟") << QString::fromUtf8(" 自动恢复");
    histData << "W-2026-0114-004" << "2026-01-14 14:15:30" << QString::fromUtf8("中部") << "0.88"
             << QString::fromUtf8(" 三级预警") << QString::fromUtf8("15分钟") << QString::fromUtf8(" 人工确认");
    histData << "W-2026-0113-003" << "2026-01-13 22:40:00" << QString::fromUtf8("上隅角") << "1.05"
             << QString::fromUtf8(" 二级报警") << QString::fromUtf8("32分钟") << QString::fromUtf8(" 紧急处理");
    histData << "W-2026-0113-002" << "2026-01-13 18:20:00" << QString::fromUtf8("回风巷道") << "0.55"
             << QString::fromUtf8(" 四级预警") << QString::fromUtf8("6分钟") << QString::fromUtf8(" 自动恢复");

    int rowCount = 4;
    table->setRowCount(rowCount);
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < 7; j++) {
            QString text = histData[i * 7 + j];
            QTableWidgetItem *item = new QTableWidgetItem(text);
            item->setTextAlignment(Qt::AlignCenter);
            if (j == 4) {
                if (text.contains(QString::fromUtf8("二级"))) item->setForeground(QColor("#ff1744"));
                else if (text.contains(QString::fromUtf8("三级"))) item->setForeground(QColor("#ffab00"));
                else item->setForeground(QColor("#2979ff"));
            }
            if (j == 6) item->setForeground(QColor("#00e676"));
            table->setItem(i, j, item);
        }
        table->setRowHeight(i, 42);
    }
}

// 槽函数：定位点击的是哪一行表格
void WarningPage::handleWarningClicked()
{
    QPushButton *clickedBtn = qobject_cast<QPushButton*>(sender());
    if (!clickedBtn) return;

    int targetRow = -1;
    for (int i = 0; i < m_warningTable->rowCount(); ++i) {
        QWidget *w = m_warningTable->cellWidget(i, 7);
        if (w && w->isAncestorOf(clickedBtn)) {
            targetRow = i;
            break;
        }
    }

    if (targetRow >= 0) {
        openHandleDialog(targetRow);
    }
}

// 新增功能：应急处理工单弹窗
void WarningPage::openHandleDialog(int row)
{
    QString warnID = m_warningTable->item(row, 0)->text();
    QString location = m_warningTable->item(row, 2)->text();
    QString level = m_warningTable->item(row, 4)->text();

    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle(QString::fromUtf8("预警处置工单"));
    dialog->setFixedSize(450, 400);
    dialog->setStyleSheet("QDialog { background-color: #111640; border: 1px solid #1a2456; } "
                          "QLabel { color: white; font-size: 13px; }");

    QVBoxLayout *layout = new QVBoxLayout(dialog);
    layout->setSpacing(15);
    layout->setContentsMargins(25, 25, 25, 25);

    QLabel *title = new QLabel(QString::fromUtf8("应急处置 - %1").arg(warnID));
    title->setStyleSheet("color: #00e5ff; font-size: 16px; font-weight: bold;");
    layout->addWidget(title);

    QFormLayout *form = new QFormLayout();
    form->addRow(QString::fromUtf8("报警位置:"), new QLabel(location));
    form->addRow(QString::fromUtf8("报警级别:"), new QLabel(level));

    QComboBox *comboAction = new QComboBox();
    QStringList actions;
    actions << QString::fromUtf8("派人现场巡查确认")
            << QString::fromUtf8("加大局部通风机风量")
            << QString::fromUtf8("切断工作面电源并撤人")
            << QString::fromUtf8("传感器标校/误报解除");
    comboAction->addItems(actions);
    form->addRow(QString::fromUtf8("采取措施:"), comboAction);

    QTextEdit *textNote = new QTextEdit();
    textNote->setPlaceholderText(QString::fromUtf8("请输入处理备注或现场反馈情况..."));
    textNote->setFixedHeight(80);
    form->addRow(QString::fromUtf8("处置备注:"), textNote);

    layout->addLayout(form);
    layout->addStretch();

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    QPushButton *btnC = new QPushButton(QString::fromUtf8("取消"));
    btnC->setObjectName("dangerBtn");
    connect(btnC, &QPushButton::clicked, dialog, &QDialog::reject);
    btnRow->addWidget(btnC);

    QPushButton *btnS = new QPushButton(QString::fromUtf8("提交处理"));
    btnS->setObjectName("primaryBtn");
    connect(btnS, &QPushButton::clicked, dialog, &QDialog::accept);
    btnRow->addWidget(btnS);
    layout->addLayout(btnRow);

    // 提交处理后的联动逻辑
    if (dialog->exec() == QDialog::Accepted) {
        // 1. 修改状态为绿色的“已处理”
        QTableWidgetItem *statusItem = m_warningTable->item(row, 6);
        statusItem->setText(QString::fromUtf8("已处理"));
        statusItem->setForeground(QColor("#00e676"));

        // 2. 将原先红色的“处理”按钮置灰
        QWidget *w = m_warningTable->cellWidget(row, 7);
        if (w) {
            QList<QPushButton*> btns = w->findChildren<QPushButton*>();
            if (!btns.isEmpty()) {
                btns[0]->setEnabled(false);
                btns[0]->setText(QString::fromUtf8("完成"));
                btns[0]->setStyleSheet("background-color: #3a4a6b; color: #888; font-size: 11px; padding: 2px; border: none;");
            }
        }

        QMessageBox::information(this, QString::fromUtf8("提示"), QString::fromUtf8("处置工单已提交并记录归档。"));
    }

    dialog->deleteLater();
}

void WarningPage::openSettings()
{
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle(QString::fromUtf8("预警设置"));
    dialog->setFixedSize(520, 580);
    dialog->setStyleSheet("QDialog { background-color: #111640; border: 1px solid #1a2456; }");

    QVBoxLayout *layout = new QVBoxLayout(dialog);
    layout->setSpacing(15);
    layout->setContentsMargins(25, 25, 25, 25);

    QLabel *title = new QLabel(QString::fromUtf8("预警阈值设置"));
    title->setStyleSheet("color: #00e5ff; font-size: 18px; font-weight: bold;");
    layout->addWidget(title);

    // 1. 基础预警组
    QGroupBox *baseGroup = new QGroupBox(QString::fromUtf8("基础超限阈值"));
    baseGroup->setStyleSheet("QGroupBox { color: #00e5ff; font-weight: bold; border: 1px solid #2a3a6a; margin-top: 1ex;} QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px;}");
    QFormLayout *form = new QFormLayout(baseGroup);
    form->setSpacing(15);

    QStringList spinLabels;
    spinLabels << QString::fromUtf8("四级预警(蓝):") << QString::fromUtf8("三级预警(黄):")
               << QString::fromUtf8("二级报警(橙):") << QString::fromUtf8("一级报警(红):");
    QDoubleSpinBox *spins[4];
    for (int i = 0; i < 4; i++) {
        QLabel *label = new QLabel(spinLabels[i]);
        label->setStyleSheet("color: white; font-size: 13px;");
        spins[i] = new QDoubleSpinBox();
        spins[i]->setRange(0, 5);
        spins[i]->setSingleStep(0.1);
        spins[i]->setValue(m_thresholds[i]);
        spins[i]->setSuffix(" %");
        form->addRow(label, spins[i]);
    }
    layout->addWidget(baseGroup);

//    // 2. 高级预警组 (防误报与突变)
//    QGroupBox *advGroup = new QGroupBox(QString::fromUtf8("高级条件 (防误报)"));
//    advGroup->setStyleSheet("QGroupBox { color: #00e5ff; font-weight: bold; border: 1px solid #2a3a6a; margin-top: 1ex;} QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px;}");
//    QFormLayout *advForm = new QFormLayout(advGroup);

//    QLabel *lblDelay = new QLabel(QString::fromUtf8("持续超限确认时间:"));
//    lblDelay->setStyleSheet("color: white; font-size: 13px;");
//    QSpinBox *spinDelay = new QSpinBox();
//    spinDelay->setRange(0, 60);
//    spinDelay->setValue(m_delaySeconds);
//    spinDelay->setSuffix(QString::fromUtf8(" 秒"));
//    spinDelay->setToolTip(QString::fromUtf8("超过阈值并持续该时间后才触发报警，防止传感器短暂波动误报"));
//    advForm->addRow(lblDelay, spinDelay);

//    QLabel *lblMutation = new QLabel(QString::fromUtf8("突变报警阈值(斜率):"));
//    lblMutation->setStyleSheet("color: white; font-size: 13px;");
//    QDoubleSpinBox *spinMutation = new QDoubleSpinBox();
//    spinMutation->setRange(0.1, 2.0);
//    spinMutation->setSingleStep(0.1);
//    spinMutation->setValue(m_mutationThreshold);
//    spinMutation->setSuffix(" %/min");
//    spinMutation->setToolTip(QString::fromUtf8("当浓度在1分钟内急剧上升超过此数值时，即使未达绝对阈值也触发预警"));
//    advForm->addRow(lblMutation, spinMutation);

//    layout->addWidget(advGroup);

    // 3. 通知方式组
    QGroupBox *notifyGroup = new QGroupBox(QString::fromUtf8("通知方式"));
    notifyGroup->setStyleSheet("QGroupBox { color: #00e5ff; font-weight: bold; border: 1px solid #2a3a6a; margin-top: 1ex;} QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 3px;}");
    QHBoxLayout *nLayout = new QHBoxLayout(notifyGroup);
    QStringList cbTexts;
    cbTexts << QString::fromUtf8("系统弹窗") << QString::fromUtf8("声音报警") << QString::fromUtf8("短信") << QString::fromUtf8("电话");
    QList<bool> cbDefaults;
    cbDefaults << true << true << false << false;
    for (int i = 0; i < cbTexts.size(); i++) {
        QCheckBox *cb = new QCheckBox(cbTexts[i]);
        cb->setChecked(cbDefaults[i]);
        cb->setStyleSheet("color: #ccd6f6; font-size: 13px;");
        nLayout->addWidget(cb);
    }
    layout->addWidget(notifyGroup);
    layout->addStretch();

    // 按钮行
    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    QPushButton *btnC = new QPushButton(QString::fromUtf8("取消"));
    btnC->setObjectName("dangerBtn");
    connect(btnC, &QPushButton::clicked, dialog, &QDialog::reject);
    btnRow->addWidget(btnC);

    QPushButton *btnS = new QPushButton(QString::fromUtf8("保存设置"));
    btnS->setObjectName("primaryBtn");
    connect(btnS, &QPushButton::clicked, dialog, &QDialog::accept);
    btnRow->addWidget(btnS);
    layout->addLayout(btnRow);

    // 保存设置并更新 UI
    if (dialog->exec() == QDialog::Accepted) {
        QStringList thNames;
        thNames << QString::fromUtf8("四级预警(蓝色)") << QString::fromUtf8("三级预警(黄色)")
                << QString::fromUtf8("二级报警(橙色)") << QString::fromUtf8("一级报警(红色)");

        for (int i = 0; i < 4; ++i) {
            m_thresholds[i] = spins[i]->value();
            m_thresholdLabels[i]->setText(QString("%1: ≥ %2%").arg(thNames[i]).arg(m_thresholds[i], 0, 'f', 1));
        }

//        m_delaySeconds = spinDelay->value();
//        m_mutationThreshold = spinMutation->value();
    }

    dialog->deleteLater();
}
