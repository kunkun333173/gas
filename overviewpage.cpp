#include "overviewpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QDateTime>
#include <QtMath>
#include <QRandomGenerator>

#include "ZoomableImageWidget.h"
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QSvgRenderer>
#include <QGraphicsSvgItem>
#include <QLabel>
#include <QPushButton>
#include <QFile>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>

OverviewPage::OverviewPage(QWidget *parent) : QWidget(parent)
{
    m_isAlerting = false; // 新增：初始化弹窗标志位

    initUI();
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &OverviewPage::updateData);
    m_timer->start(2000);
    updateData();
}

void OverviewPage::initUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 15, 25, 15);
    mainLayout->setSpacing(15);

    // ========== 头部 ==========
    QHBoxLayout *header = new QHBoxLayout();
    QLabel *title = new QLabel(QString::fromUtf8("总体态势"));
    title->setObjectName("PageHeader");
    title->setStyleSheet("color: #2c3e50; font-size: 18px; font-weight: bold;");
    header->addWidget(title);
    header->addStretch();
    m_timeLabel = new QLabel();
    m_timeLabel->setStyleSheet("color: #5a6a9a; font-size: 14px;");
    header->addWidget(m_timeLabel);
    mainLayout->addLayout(header);

    // ========== 统计卡片 ==========
    QHBoxLayout *cards = new QHBoxLayout();
    cards->setSpacing(15);
    // 注意：假设 createCard 在你的父类或其他地方有实现，此处保持你的原代码不变
    cards->addWidget(createCard(QString::fromUtf8("监测点总数"), "24",
                                QString::fromUtf8("个"), "normal"));
    cards->addWidget(createCard(QString::fromUtf8("在线设备"), "15",
                                QString::fromUtf8("台"), "green"));
    cards->addWidget(createCard(QString::fromUtf8("预警次数(今日)"), "3",
                                QString::fromUtf8("次"), "yellow"));
    cards->addWidget(createCard(QString::fromUtf8("平均浓度"), "0.32",
                                "%", "green"));
    cards->addWidget(createCard(QString::fromUtf8("报警次数(今日)"), "0",
                                QString::fromUtf8("次"), "red"));
    mainLayout->addLayout(cards);

    // ========== 左-中-右 布局 ==========
    QHBoxLayout *contentLayout = new QHBoxLayout();
    contentLayout->setSpacing(15);

    // ---------- 左侧：两个仪表盘上下排列 ----------
    QFrame *leftFrame = new QFrame();
    leftFrame->setObjectName("Card");
    QVBoxLayout *leftLayout = new QVBoxLayout(leftFrame);
    leftLayout->setContentsMargins(18, 16, 18, 16);
    leftLayout->setSpacing(20);

    QLabel *leftTitle = new QLabel(QString::fromUtf8("核心监测点实时浓度"));
    leftTitle->setObjectName("sectionTitle");
    leftLayout->addWidget(leftTitle, 0, Qt::AlignLeft | Qt::AlignTop);

    m_gauge1 = new GaugeWidget(QString::fromUtf8("4301-上隅角"), "%", 0, 1.5, 0.8, 1.0);
    m_gauge1->setMinimumHeight(230);
    leftLayout->addWidget(m_gauge1, 0, Qt::AlignHCenter);

    m_gauge2 = new GaugeWidget(QString::fromUtf8("4301-工作面"), "%", 0, 1.5, 0.8, 1.0);
    m_gauge2->setMinimumHeight(230);
    leftLayout->addWidget(m_gauge2, 0, Qt::AlignHCenter);

    leftLayout->addStretch();
    contentLayout->addWidget(leftFrame, 2);

    // ---------- 中间：矿区平面图 ----------
    QFrame *mapFrame = new QFrame();
    mapFrame->setObjectName("Card");
    QVBoxLayout *mLayout = new QVBoxLayout(mapFrame);

    QHBoxLayout *mapHeader = new QHBoxLayout();
    QLabel *mTitle = new QLabel(QString::fromUtf8("  全景视图"));
    mTitle->setObjectName("sectionTitle");
    mapHeader->addWidget(mTitle);
    mapHeader->addStretch();
    mLayout->addLayout(mapHeader);

    // 保留你的 ZoomableImageWidget
    ZoomableImageWidget *mapWidget = new ZoomableImageWidget(
        "D:/2.闲杂/基于多尺度的多因素瓦斯浓度预测研究/系统图片/KUANGQU1.png"
    );
    mLayout->addWidget(mapWidget);

    contentLayout->addWidget(mapFrame, 5);

    // ---------- 右侧：两个仪表盘上下排列 ----------
    QFrame *rightFrame = new QFrame();
    rightFrame->setObjectName("Card");
    QVBoxLayout *rightLayout = new QVBoxLayout(rightFrame);
    rightLayout->setContentsMargins(18, 16, 18, 16);
    rightLayout->setSpacing(20);

    QLabel *rightTitle = new QLabel(QString::fromUtf8("核心监测点实时浓度"));
    rightTitle->setObjectName("sectionTitle");
    rightLayout->addWidget(rightTitle, 0, Qt::AlignLeft | Qt::AlignTop);

    m_gauge3 = new GaugeWidget(QString::fromUtf8("4301-中部"), "%", 0, 1.5, 0.8, 1.0);
    m_gauge3->setMinimumHeight(230);
    rightLayout->addWidget(m_gauge3, 0, Qt::AlignHCenter);

    m_gauge4 = new GaugeWidget(QString::fromUtf8("4301-回风巷道"), "%", 0, 1.5, 0.8, 1.0);
    m_gauge4->setMinimumHeight(230);
    rightLayout->addWidget(m_gauge4, 0, Qt::AlignHCenter);

    rightLayout->addStretch();
    contentLayout->addWidget(rightFrame, 2);

    // 将左中右布局添加到主布局，stretch=1 占满剩余空间
    mainLayout->addLayout(contentLayout, 1);
}

void OverviewPage::initTrendData()
{
    QStringList hours;
    QVector<double> v1, v2;
    QRandomGenerator *rng = QRandomGenerator::global();

    for (int i = 0; i < 24; i++) {
        hours << QString("%1:00").arg(i);
        v1.append(0.3 + 0.2 * qSin(i / 3.0) + rng->bounded(0.1) - 0.05);
        v2.append(0.25 + 0.15 * qSin(i / 4.0 + 1) + rng->bounded(0.1) - 0.05);
    }

    QVector<LineDataSet> ds;
    LineDataSet ds1;
    ds1.name = QString::fromUtf8("4301-上隅角");
    ds1.values = v1;
    ds1.color = QColor("#00e5ff");
    ds.append(ds1);

    LineDataSet ds2;
    ds2.name = QString::fromUtf8("4301-工作面");
    ds2.values = v2;
    ds2.color = QColor("#7c4dff");
    ds.append(ds2);

    if (m_trendChart) {
        m_trendChart->setData(hours, ds);
    }
}

void OverviewPage::updateData()
{
    m_timeLabel->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    QRandomGenerator *rng = QRandomGenerator::global();

    // 1. 生成数据并记录到变量中
    double val1 = 0.3 + rng->bounded(0.4);
    double val2 = 0.2 + rng->bounded(0.3);
    double val3 = 0.4 + rng->bounded(0.5); // 这里有几率超过 0.8
    double val4 = 0.1 + rng->bounded(0.3);

    // 2. 更新仪表盘
    m_gauge1->setAnimatedValue(val1);
    m_gauge2->setAnimatedValue(val2);
    m_gauge3->setAnimatedValue(val3);
    m_gauge4->setAnimatedValue(val4);

    // 3. 新增：弹窗预警逻辑
    double threshold = 0.80; // 修改报警阈值
    QStringList alertMessages;

    if (val1 >= threshold) alertMessages << QString::fromUtf8("4301-上隅角: %1%").arg(val1, 0, 'f', 2);
    if (val2 >= threshold) alertMessages << QString::fromUtf8("4301-工作面: %1%").arg(val2, 0, 'f', 2);
    if (val3 >= threshold) alertMessages << QString::fromUtf8("4301-中部: %1%").arg(val3, 0, 'f', 2);
    if (val4 >= threshold) alertMessages << QString::fromUtf8("4301-回风巷道: %1%").arg(val4, 0, 'f', 2);

    // 4. 如果有超标且当前没有弹窗
    if (!alertMessages.isEmpty() && !m_isAlerting) {
        m_isAlerting = true; // 上锁，防止重复弹窗

        QString warningText = QString::fromUtf8("检测到以下监测点瓦斯浓度超限！请及时处理!\n\n") + alertMessages.join("\n");
        QMessageBox::warning(this, QString::fromUtf8("浓度超限预警"), warningText);

        m_isAlerting = false; // 用户点击确认关闭后解锁
    }
}
