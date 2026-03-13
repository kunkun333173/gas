#include "devicepage.h"
#include "customwidgets.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QProgressBar>
#include <QDialog>
#include <QFormLayout>
#include <QDateTime>
#include <QGridLayout>
#include <QFrame>


DevicePage::DevicePage(QWidget *parent) : QWidget(parent)
{
    initUI();
}

void DevicePage::initUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 15, 25, 15);
    mainLayout->setSpacing(15);

    // 头部
    QHBoxLayout *header = new QHBoxLayout();
    QLabel *title = new QLabel(QString::fromUtf8("设备管理"));
    title->setObjectName("PageHeader");
    title->setStyleSheet("color: #2c3e50; font-size: 18px; font-weight: bold;");
    header->addWidget(title);
    header->addStretch();

    QPushButton *btnAdd = new QPushButton(QString::fromUtf8("添加设备"));
    btnAdd->setObjectName("primaryBtn");
    connect(btnAdd, &QPushButton::clicked, this, &DevicePage::addDeviceDialog);
    header->addWidget(btnAdd);
    mainLayout->addLayout(header);

    // ★★★ 统计卡片 ★★★
    QHBoxLayout *statsLayout = new QHBoxLayout();
    statsLayout->setSpacing(15);

    QWidget *cardTotal = createCard(QString::fromUtf8("设备总数"), "8",
                                    QString::fromUtf8("台"), "normal");
    m_labelTotal = cardTotal->findChild<QLabel *>("valueLabel");

    QWidget *cardOnline = createCard(QString::fromUtf8("在线设备"), "6",
                                     QString::fromUtf8("台"), "green");
    m_labelOnline = cardOnline->findChild<QLabel *>("valueLabel");

    QWidget *cardOffline = createCard(QString::fromUtf8("离线设备"), "1",
                                      QString::fromUtf8("台"), "yellow");
    m_labelOffline = cardOffline->findChild<QLabel *>("valueLabel");

    QWidget *cardFault = createCard(QString::fromUtf8("故障设备"), "1",
                                    QString::fromUtf8("台"), "red");
    m_labelFault = cardFault->findChild<QLabel *>("valueLabel");

    cardTotal->setFixedHeight(240);
    cardOnline->setFixedHeight(240);
    cardOffline->setFixedHeight(240);
    cardFault->setFixedHeight(240);

    statsLayout->addWidget(cardTotal);
    statsLayout->addWidget(cardOnline);
    statsLayout->addWidget(cardOffline);
    statsLayout->addWidget(cardFault);
    mainLayout->addLayout(statsLayout);

    // ★★★ 搜索栏 — 使用成员变量 ★★★
    QFrame *searchFrame = new QFrame();
    searchFrame->setObjectName("Card");
    QHBoxLayout *sLayout = new QHBoxLayout(searchFrame);

    m_searchInput = new QLineEdit();
    m_searchInput->setPlaceholderText(QString::fromUtf8("搜索设备名称/编号..."));
    m_searchInput->setMinimumWidth(300);
    sLayout->addWidget(m_searchInput);

    QLabel *statusLabel = new QLabel(QString::fromUtf8("状态:"));
    statusLabel->setStyleSheet("color: white; font-size: 13px;");
    sLayout->addWidget(statusLabel);

    m_comboStatus = new QComboBox();
    QStringList statusItems;
    statusItems << QString::fromUtf8("全部") << QString::fromUtf8("在线")
                << QString::fromUtf8("离线") << QString::fromUtf8("故障");
    m_comboStatus->addItems(statusItems);
    sLayout->addWidget(m_comboStatus);

    QLabel *typeLabel = new QLabel(QString::fromUtf8("类型:"));
    typeLabel->setStyleSheet("color: white; font-size: 13px;");
    sLayout->addWidget(typeLabel);

    m_comboType = new QComboBox();
    QStringList typeItems;
    typeItems << QString::fromUtf8("全部") << QString::fromUtf8("瓦斯传感器")
              << QString::fromUtf8("温度传感器") << QString::fromUtf8("风速传感器")
              << QString::fromUtf8("湿度传感器") << QString::fromUtf8("氧气传感器")
              << QString::fromUtf8("一氧化碳传感器");
    m_comboType->addItems(typeItems);
    sLayout->addWidget(m_comboType);
    sLayout->addStretch();
    mainLayout->addWidget(searchFrame);

    // ★★★ 连接搜索筛选信号 ★★★
    connect(m_searchInput, &QLineEdit::textChanged,
            this, &DevicePage::filterTable);
    connect(m_comboStatus, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DevicePage::filterTable);
    connect(m_comboType, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DevicePage::filterTable);

    // 设备表格
    QFrame *tableFrame = new QFrame();
    tableFrame->setObjectName("Card");
    QVBoxLayout *tLayout = new QVBoxLayout(tableFrame);

    m_deviceTable = new QTableWidget();
    m_deviceTable->setColumnCount(8);
    QStringList devHeaders;
    devHeaders << QString::fromUtf8("设备编号") << QString::fromUtf8("设备名称")
               << QString::fromUtf8("设备类型") << QString::fromUtf8("安装位置")
               << QString::fromUtf8("状态") << QString::fromUtf8("最近读数")
               << QString::fromUtf8("最后通信")
               << QString::fromUtf8("操作");
    m_deviceTable->setHorizontalHeaderLabels(devHeaders);
    m_deviceTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_deviceTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_deviceTable->verticalHeader()->setVisible(false);
    fillDeviceTable();
    tLayout->addWidget(m_deviceTable);
    mainLayout->addWidget(tableFrame);
}

// ★★★ 抽取：创建操作按钮组 ★★★
QWidget* DevicePage::createOperationWidget()
{
    QWidget *opWidget = new QWidget();
    QHBoxLayout *opLayout = new QHBoxLayout(opWidget);
    opLayout->setContentsMargins(5, 2, 5, 2);
    opLayout->setSpacing(5);

    QPushButton *btnDetail = new QPushButton(QString::fromUtf8("详情"));
    btnDetail->setObjectName("primaryBtn");
    btnDetail->setFixedSize(50, 26);
    btnDetail->setStyleSheet("font-size: 11px; padding: 2px;");
    opLayout->addWidget(btnDetail);

    QPushButton *btnEdit = new QPushButton(QString::fromUtf8("编辑"));
    btnEdit->setObjectName("successBtn");
    btnEdit->setFixedSize(50, 26);
    btnEdit->setStyleSheet("font-size: 11px; padding: 2px;");
    opLayout->addWidget(btnEdit);

    QPushButton *btnDel = new QPushButton(QString::fromUtf8("删除"));
    btnDel->setObjectName("dangerBtn");
    btnDel->setFixedSize(50, 26);
    btnDel->setStyleSheet("font-size: 11px; padding: 2px;");
    opLayout->addWidget(btnDel);

    // ★ 详情按钮 — 点击后查找行号并显示详情
    connect(btnDetail, &QPushButton::clicked, this, [this, opWidget]() {
        for (int r = 0; r < m_deviceTable->rowCount(); r++) {
            if (m_deviceTable->cellWidget(r, 7) == opWidget) {
                showDeviceDetail(r);
                break;
            }
        }
    });

    // ★ 删除按钮
    connect(btnDel, &QPushButton::clicked, this, [this, opWidget]() {
        for (int r = 0; r < m_deviceTable->rowCount(); r++) {
            if (m_deviceTable->cellWidget(r, 7) == opWidget) {
                m_deviceTable->removeRow(r);
                updateStats();
                break;
            }
        }
    });

    return opWidget;
}

void DevicePage::fillDeviceTable()
{
    QStringList ids, names, types, locations, statuses, readings, comms;

    ids      << "GS-001" << "GS-002" << "GS-003" << "TS-001" << "WS-001" << "GS-004"
             << "GS-005" << "HS-001" << "GS-006" << "GS-007" << "GS-008" << "TS-002"
             << "WS-002" << "HS-002" << "GS-009" << "GS-010" << "TS-003" << "WS-003"
             << "HS-003" << "GS-011" << "GS-012" << "GS-013" << "HS-004";
    names    << "1号瓦斯传感器" << "2号瓦斯传感器" << "3号瓦斯传感器" << "1号温度传感器"
             << "1号风速传感器" << "4号瓦斯传感器" << "5号瓦斯传感器" << "1号湿度传感器"
             << "6号瓦斯传感器" << "7号瓦斯传感器" << "8号瓦斯传感器" << "2号温度传感器"
             << "2号风速传感器" << "2号湿度传感器" << "9号瓦斯传感器" << "10号瓦斯传感器"
             << "3号温度传感器" << "3号风速传感器" << "3号湿度传感器" << "11号瓦斯传感器"
             << "12号瓦斯传感器" << "13号瓦斯传感器" << "4号湿度传感器";
    types    << "瓦斯传感器" << "瓦斯传感器" << "瓦斯传感器" << "温度传感器"
             << "风速传感器" << "瓦斯传感器" << "瓦斯传感器" << "湿度传感器"
             << "瓦斯传感器" << "瓦斯传感器" << "瓦斯传感器" << "温度传感器"
             << "风速传感器" << "湿度传感器" << "瓦斯传感器" << "瓦斯传感器"
             << "温度传感器" << "风速传感器" << "湿度传感器" << "瓦斯传感器"
             << "瓦斯传感器" << "瓦斯传感器" << "湿度传感器";
    locations<< "4301-上隅角" << "4301-工作面" << "4301-中部" << "4301-工作面"
             << "4301-回风巷道" << "4301-回风巷道" << "4301-进风巷道" << "4301-巷道"
             << "4214-上隅角" << "4214-工作面" << "4214-中部" << "4214-工作面"
             << "4214-回风巷道" << "4214-回风巷道" << "4214-进风巷道" << "4214-巷道"
             << "4301-上隅角" << "4301-工作面" << "4301-中部" << "4301-工作面"
             << "4301-回风巷道" << "4301-回风巷道" << "4301-进风巷道" << "4301-巷道";
    statuses << "在线" << "在线" << "在线" << "在线" << "在线" << "离线" << "在线" << "故障"
             << "在线" << "在线" << "在线" << "离线" << "在线" << "故障" << "在线" << "在线"
             << "离线" << "在线" << "离线" << "在线" << "在线" << "离线" << "故障";
    readings << "0.42%" << "0.35%" << "0.58%" << "25.3℃" << "2.4m/s" << "--" << "0.18%" << "ERR"
             << "0.45%" << "0.55%" << "0.63%" << "27.1℃" << "3.0m/s" << "--" << "0.38%" << "0.35%"
             << "0.51%" << "0.72%" << "--" << "23.2℃" << "0.55%" << "--" << "0.34%" << "ERR";
    comms    << "2026-01-15 14:30" << "2026-01-15 14:30" << "2026-01-15 14:30" << "2026-01-15 14:30"
             << "2026-01-15 14:30" << "2026-01-15 10:15" << "2026-01-15 14:30" << "2026-01-15 08:20"
             << "2026-01-16 10:30" << "2026-01-16 12:30" << "2026-01-16 11:30" << "2026-01-16 13:30"
             << "2026-01-16 15:30" << "2026-01-16 09:00" << "2026-01-16 12:00" << "2026-01-16 14:00"
             << "2026-01-16 11:20" << "2026-01-16 16:30" << "2026-01-16 10:30" << "2026-01-16 12:15"
             << "2026-01-16 14:45" << "2026-01-16 16:50" << "2026-01-16 17:00";

    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    int count = ids.size();
    m_deviceTable->setRowCount(count);

    for (int i = 0; i < count; i++) {
        QString commTime = comms[i];
        if (statuses[i] == QString::fromUtf8("在线")) {
            commTime = currentTime;
        }

        QStringList texts;
        texts << ids[i] << names[i] << types[i] << locations[i]
              << statuses[i] << readings[i] << commTime;

        for (int col = 0; col < texts.size(); col++) {
            QTableWidgetItem *item = new QTableWidgetItem(texts[col]);
            item->setTextAlignment(Qt::AlignCenter);
            if (col == 4) {
                if (statuses[i] == QString::fromUtf8("在线"))
                    item->setForeground(QColor("#00e676"));
                else if (statuses[i] == QString::fromUtf8("离线"))
                    item->setForeground(QColor("#ffab00"));
                else
                    item->setForeground(QColor("#ff1744"));
            }
            m_deviceTable->setItem(i, col, item);
        }

        // ★ 使用统一方法创建操作按钮
        QWidget *opWidget = createOperationWidget();
        m_deviceTable->setCellWidget(i, 7, opWidget);
        m_deviceTable->setRowHeight(i, 48);
    }

    updateStats();
}


// ★★★ 设备详情对话框 ★★★
void DevicePage::showDeviceDetail(int row)
{
    // 从表格中读取该行数据
    QString devId       = m_deviceTable->item(row, 0) ? m_deviceTable->item(row, 0)->text() : "";
    QString devName     = m_deviceTable->item(row, 1) ? m_deviceTable->item(row, 1)->text() : "";
    QString devType     = m_deviceTable->item(row, 2) ? m_deviceTable->item(row, 2)->text() : "";
    QString devLocation = m_deviceTable->item(row, 3) ? m_deviceTable->item(row, 3)->text() : "";
    QString devStatus   = m_deviceTable->item(row, 4) ? m_deviceTable->item(row, 4)->text() : "";
    QString devReading  = m_deviceTable->item(row, 5) ? m_deviceTable->item(row, 5)->text() : "";
    QString devComm     = m_deviceTable->item(row, 6) ? m_deviceTable->item(row, 6)->text() : "";

    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle(QString::fromUtf8("设备详情 - ") + devName);
    dialog->setFixedSize(560, 520);
    dialog->setStyleSheet(
        "QDialog { background-color: #111640; border: 1px solid #1a2456; }"
        "QLabel  { color: #cfd8dc; font-size: 13px; }"
    );

    QVBoxLayout *mainLayout = new QVBoxLayout(dialog);
    mainLayout->setContentsMargins(30, 25, 30, 25);
    mainLayout->setSpacing(18);

    // ---------- 标题行 ----------
    QHBoxLayout *titleLayout = new QHBoxLayout();
    QLabel *titleLabel = new QLabel(devName);
    titleLabel->setStyleSheet("color: #00e5ff; font-size: 20px; font-weight: bold;");
    titleLayout->addWidget(titleLabel);
    titleLayout->addStretch();

    // 状态标签
    QLabel *statusBadge = new QLabel(devStatus);
    QString badgeColor;
    if (devStatus == QString::fromUtf8("在线"))
        badgeColor = "#00e676";
    else if (devStatus == QString::fromUtf8("离线"))
        badgeColor = "#ffab00";
    else
        badgeColor = "#ff1744";
    statusBadge->setStyleSheet(QString(
        "background-color: %1; color: white; font-size: 13px; font-weight: bold;"
        "padding: 4px 16px; border-radius: 10px;"
    ).arg(badgeColor));
    statusBadge->setAlignment(Qt::AlignCenter);
    titleLayout->addWidget(statusBadge);

    mainLayout->addLayout(titleLayout);

    // ---------- 分割线 ----------
    QFrame *line1 = new QFrame();
    line1->setFrameShape(QFrame::HLine);
    line1->setStyleSheet("background-color: #1a2456;");
    line1->setFixedHeight(1);
    mainLayout->addWidget(line1);

    // ---------- 基本信息区域 ----------
    QLabel *sectionBasic = new QLabel(QString::fromUtf8("基本信息"));
    sectionBasic->setStyleSheet("color: #00e5ff; font-size: 15px; font-weight: bold;");
    mainLayout->addWidget(sectionBasic);

    QGridLayout *basicGrid = new QGridLayout();
    basicGrid->setHorizontalSpacing(30);
    basicGrid->setVerticalSpacing(10);

    auto addInfoRow = [&](int gridRow, const QString &label, const QString &value) {
        QLabel *lbl = new QLabel(label);
        lbl->setStyleSheet("color: #78909c; font-size: 13px;");
        QLabel *val = new QLabel(value);
        val->setStyleSheet("color: white; font-size: 13px; font-weight: bold;");
        basicGrid->addWidget(lbl, gridRow, 0);
        basicGrid->addWidget(val, gridRow, 1);
    };

    addInfoRow(0, QString::fromUtf8("设备编号:"), devId);
    addInfoRow(1, QString::fromUtf8("设备名称:"), devName);
    addInfoRow(2, QString::fromUtf8("设备类型:"), devType);
    addInfoRow(3, QString::fromUtf8("安装位置:"), devLocation);

    mainLayout->addLayout(basicGrid);

    // ---------- 分割线 ----------
    QFrame *line2 = new QFrame();
    line2->setFrameShape(QFrame::HLine);
    line2->setStyleSheet("background-color: #1a2456;");
    line2->setFixedHeight(1);
    mainLayout->addWidget(line2);

    // ---------- 运行信息区域 ----------
    QLabel *sectionRun = new QLabel(QString::fromUtf8("运行信息"));
    sectionRun->setStyleSheet("color: #00e5ff; font-size: 15px; font-weight: bold;");
    mainLayout->addWidget(sectionRun);

    QGridLayout *runGrid = new QGridLayout();
    runGrid->setHorizontalSpacing(30);
    runGrid->setVerticalSpacing(10);

    auto addRunRow = [&](int gridRow, const QString &label, const QString &value,
                         const QString &color = "white") {
        QLabel *lbl = new QLabel(label);
        lbl->setStyleSheet("color: #78909c; font-size: 13px;");
        QLabel *val = new QLabel(value);
        val->setStyleSheet(QString("color: %1; font-size: 14px; font-weight: bold;").arg(color));
        runGrid->addWidget(lbl, gridRow, 0);
        runGrid->addWidget(val, gridRow, 1);
    };

    // 读数颜色逻辑
    QString readingColor = "white";
    if (devReading == "ERR" || devReading == "--")
        readingColor = "#ff1744";
    else if (devReading.contains("%")) {
        // 瓦斯浓度超过0.5%显示黄色，超过0.8%显示红色
        QString numStr = devReading;
        numStr.remove('%');
        double val = numStr.toDouble();
        if (val >= 0.8)       readingColor = "#ff1744";
        else if (val >= 0.5)  readingColor = "#ffab00";
        else                  readingColor = "#00e676";
    } else {
        readingColor = "#00e676";
    }

    addRunRow(0, QString::fromUtf8("当前状态:"),     devStatus,   badgeColor);
    addRunRow(1, QString::fromUtf8("最新读数:"),     devReading,  readingColor);
    addRunRow(2, QString::fromUtf8("最后通信时间:"), devComm,     "white");

    // 额外模拟信息
    QString runDays = QString::number(30 + (row * 7) % 300) + QString::fromUtf8(" 天");
    addRunRow(3, QString::fromUtf8("累计运行:"), runDays, "#64ffda");

    // 根据类型给量程
    QString range;
    if (devType.contains(QString::fromUtf8("瓦斯")))
        range = "0 ~ 4.00%";
    else if (devType.contains(QString::fromUtf8("温度")))
        range = "0 ~ 50.0℃";
    else if (devType.contains(QString::fromUtf8("风速")))
        range = "0 ~ 15.0 m/s";
    else if (devType.contains(QString::fromUtf8("湿度")))
        range = "0 ~ 100% RH";
    else if (devType.contains(QString::fromUtf8("氧气")))
        range = "0 ~ 25.0%";
    else if (devType.contains(QString::fromUtf8("一氧化碳")))
        range = "0 ~ 1000 ppm";
    else
        range = "--";
    addRunRow(4, QString::fromUtf8("量程范围:"), range, "#b0bec5");

    mainLayout->addLayout(runGrid);

    mainLayout->addStretch();

    // ---------- 底部按钮 ----------
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    QPushButton *btnClose = new QPushButton(QString::fromUtf8("关闭"));
    btnClose->setObjectName("primaryBtn");
    btnClose->setFixedSize(100, 36);
    connect(btnClose, &QPushButton::clicked, dialog, &QDialog::close);
    btnLayout->addWidget(btnClose);
    mainLayout->addLayout(btnLayout);

    dialog->exec();
    dialog->deleteLater();
}


//
void DevicePage::filterTable()
{
    QString keyword      = m_searchInput->text().trimmed();
    QString filterStatus = m_comboStatus->currentText();   // "全部" / "在线" / "离线" / "故障"
    QString filterType   = m_comboType->currentText();     // "全部" / "瓦斯传感器" / ...

    for (int row = 0; row < m_deviceTable->rowCount(); row++) {
        bool visible = true;

        // ---- 关键字匹配（设备编号 col0 或设备名称 col1） ----
        if (!keyword.isEmpty()) {
            QString devId   = m_deviceTable->item(row, 0) ? m_deviceTable->item(row, 0)->text() : "";
            QString devName = m_deviceTable->item(row, 1) ? m_deviceTable->item(row, 1)->text() : "";
            if (!devId.contains(keyword, Qt::CaseInsensitive) &&
                !devName.contains(keyword, Qt::CaseInsensitive)) {
                visible = false;
            }
        }

        // ---- 状态筛选 ----
        if (visible && filterStatus != QString::fromUtf8("全部")) {
            QString rowStatus = m_deviceTable->item(row, 4) ? m_deviceTable->item(row, 4)->text() : "";
            if (rowStatus != filterStatus) {
                visible = false;
            }
        }

        // ---- 类型筛选 ----
        if (visible && filterType != QString::fromUtf8("全部")) {
            QString rowType = m_deviceTable->item(row, 2) ? m_deviceTable->item(row, 2)->text() : "";
            if (rowType != filterType) {
                visible = false;
            }
        }

        m_deviceTable->setRowHidden(row, !visible);
    }
}


void DevicePage::addDeviceDialog()
{
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle(QString::fromUtf8("添加设备"));
    dialog->setFixedSize(450, 380);
    dialog->setStyleSheet(
        "QDialog { background-color: #111640; border: 1px solid #1a2456; }"
        "QLabel { color: white; font-size: 14px; }"
    );

    QVBoxLayout *layout = new QVBoxLayout(dialog);
    layout->setSpacing(15);
    layout->setContentsMargins(25, 25, 25, 25);

    QLabel *title = new QLabel(QString::fromUtf8("添加新设备"));
    title->setStyleSheet("color: #00e5ff; font-size: 18px; font-weight: bold;");
    layout->addWidget(title);

    QFormLayout *form = new QFormLayout();
    form->setSpacing(12);

    QLineEdit *editId = new QLineEdit();
    editId->setPlaceholderText(QString::fromUtf8("输入设备编号"));
    form->addRow(QString::fromUtf8("设备编号:"), editId);

    QLineEdit *editName = new QLineEdit();
    editName->setPlaceholderText(QString::fromUtf8("输入设备名称"));
    form->addRow(QString::fromUtf8("设备名称:"), editName);

    QComboBox *combo = new QComboBox();
    QStringList typeItems;
    typeItems << QString::fromUtf8("瓦斯传感器") << QString::fromUtf8("温度传感器")
              << QString::fromUtf8("风速传感器") << QString::fromUtf8("湿度传感器")
              << QString::fromUtf8("氧气传感器") << QString::fromUtf8("一氧化碳传感器");
    combo->addItems(typeItems);
    form->addRow(QString::fromUtf8("设备类型:"), combo);

    QLineEdit *editLoc = new QLineEdit();
    editLoc->setPlaceholderText(QString::fromUtf8("输入安装位置"));
    form->addRow(QString::fromUtf8("安装位置:"), editLoc);

    layout->addLayout(form);
    layout->addStretch();

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    QPushButton *btnCancel = new QPushButton(QString::fromUtf8("取消"));
    btnCancel->setObjectName("dangerBtn");
    connect(btnCancel, &QPushButton::clicked, dialog, &QDialog::reject);
    btnLayout->addWidget(btnCancel);

    QPushButton *btnConfirm = new QPushButton(QString::fromUtf8("确认添加"));
    btnConfirm->setObjectName("primaryBtn");
    connect(btnConfirm, &QPushButton::clicked, dialog, &QDialog::accept);
    btnLayout->addWidget(btnConfirm);

    layout->addLayout(btnLayout);

    if (dialog->exec() == QDialog::Accepted) {
        QString id   = editId->text().trimmed();
        QString name = editName->text().trimmed();
        QString type = combo->currentText();
        QString loc  = editLoc->text().trimmed();

        if (!id.isEmpty() && !name.isEmpty() && !loc.isEmpty()) {
            addDeviceToTable(id, name, type, loc);
        }
    }

    dialog->deleteLater();
}


void DevicePage::addDeviceToTable(const QString &id, const QString &name,
                                   const QString &type, const QString &location)
{
    int row = m_deviceTable->rowCount();
    m_deviceTable->insertRow(row);

    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    QStringList texts;
    texts << id << name << type << location
          << QString::fromUtf8("在线")
          << "--"
          << currentTime;

    for (int col = 0; col < texts.size(); col++) {
        QTableWidgetItem *item = new QTableWidgetItem(texts[col]);
        item->setTextAlignment(Qt::AlignCenter);
        if (col == 4) {
            item->setForeground(QColor("#00e676"));
        }
        m_deviceTable->setItem(row, col, item);
    }

    // ★ 使用统一方法创建操作按钮
    QWidget *opWidget = createOperationWidget();
    m_deviceTable->setCellWidget(row, 7, opWidget);
    m_deviceTable->setRowHeight(row, 48);
    m_deviceTable->scrollToBottom();

    updateStats();

    // ★ 添加后重新应用筛选（防止新设备不符合当前筛选条件却显示出来）
    filterTable();
}


void DevicePage::updateStats()
{
    int total   = m_deviceTable->rowCount();
    int online  = 0;
    int offline = 0;
    int fault   = 0;

    for (int i = 0; i < total; i++) {
        QTableWidgetItem *statusItem = m_deviceTable->item(i, 4);
        if (!statusItem) continue;

        QString status = statusItem->text();
        if (status == QString::fromUtf8("在线"))
            online++;
        else if (status == QString::fromUtf8("离线"))
            offline++;
        else if (status == QString::fromUtf8("故障"))
            fault++;
    }

    if (m_labelTotal)   m_labelTotal->setText(QString::number(total));
    if (m_labelOnline)  m_labelOnline->setText(QString::number(online));
    if (m_labelOffline) m_labelOffline->setText(QString::number(offline));
    if (m_labelFault)   m_labelFault->setText(QString::number(fault));
}
