#include "mainwindow.h"
#include "overviewpage.h"
#include "datadisplaypage.h"
#include "devicepage.h"
#include "predictionpage.h"
#include "warningpage.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QScrollArea>
#include <QLineEdit>
#include <QStyle>

// ==================== 全局样式 ====================
static const char* GLOBAL_STYLE = R"(
* { font-family: "Microsoft YaHei", "SimHei", sans-serif; }
QMainWindow { background-color: #0a0e27; }

#NavBar { background-color: #0d1137; border-right: 1px solid #1a2456; }
#NavTitle { color: #00e5ff; font-size: 16px; font-weight: bold; padding: 20px 10px; }
#NavSubTitle { color: #5a6a9a; font-size: 10px; padding: 0 10px 15px 10px; }

QPushButton#navBtn {
    background-color: transparent; color: #8892b0; border: none;
    border-radius: 8px; text-align: left; padding: 14px 18px;
    font-size: 14px; margin: 2px 8px;
}
QPushButton#navBtn:hover { background-color: #151b4a; color: #ccd6f6; }
QPushButton#navBtn[active="true"] {
    background-color: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1a237e,stop:1 #0d47a1);
    color: #00e5ff; border-left: 3px solid #00e5ff; font-weight: bold;
}

#ContentArea { background-color: #0a0e27; }

#PageHeader { color: #e0e6ff; font-size: 22px; font-weight: bold; padding: 10px 0; }

#Card {
    background-color: #111640; border: 1px solid #1a2456;
    border-radius: 12px; padding: 20px;
}
#Card:hover { border: 1px solid #253380; }
#CardTitle { color: #8892b0; font-size: 12px; }
#CardValue { color: #e0e6ff; font-size: 28px; font-weight: bold; }
#CardValueGreen { color: #00e676; font-size: 28px; font-weight: bold; }
#CardValueYellow { color: #ffab00; font-size: 28px; font-weight: bold; }
#CardValueRed { color: #ff1744; font-size: 28px; font-weight: bold; }
#CardUnit { color: #5a6a9a; font-size: 12px; }

QTableWidget {
    background-color: #111640; border: 1px solid #1a2456; border-radius: 8px;
    gridline-color: #1a2456; color: #ccd6f6; font-size: 13px;
    selection-background-color: #1a237e;
}
QTableWidget::item { padding: 8px; border-bottom: 1px solid #1a2456; }
QTableWidget::item:selected { background-color: #1a237e; }
QHeaderView::section {
    background-color: #0d1137; color: #00e5ff; font-weight: bold;
    padding: 10px 8px; border: none; border-bottom: 2px solid #1a2456;
    border-right: 1px solid #1a2456; font-size: 13px;
}
QTableWidget QTableCornerButton::section { background-color: #0d1137; border: none; }

QPushButton#primaryBtn {
    background-color: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1a237e,stop:1 #0d47a1);
    color: #fff; border: none; border-radius: 6px; padding: 10px 24px;
    font-size: 13px; font-weight: bold;
}
QPushButton#primaryBtn:hover {
    background-color: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #283593,stop:1 #1565c0);
}
QPushButton#successBtn {
    background-color: #00695c; color: #fff; border: none;
    border-radius: 6px; padding: 8px 18px; font-size: 12px;
}
QPushButton#successBtn:hover { background-color: #00897b; }
QPushButton#dangerBtn {
    background-color: #b71c1c; color: #fff; border: none;
    border-radius: 6px; padding: 8px 18px; font-size: 12px;
}
QPushButton#dangerBtn:hover { background-color: #c62828; }
QPushButton#warningBtn {
    background-color: #e65100; color: #fff; border: none;
    border-radius: 6px; padding: 8px 18px; font-size: 12px;
}
QPushButton#warningBtn:hover { background-color: #ef6c00; }

QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox {
    background-color: #111640; border: 1px solid #1a2456; border-radius: 6px;
    padding: 8px 12px; color: #ccd6f6; font-size: 13px;
}
QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus {
    border: 1px solid #00e5ff;
}
QComboBox::drop-down { border: none; width: 30px; }
QComboBox::down-arrow {
    image: none; border-left: 5px solid transparent;
    border-right: 5px solid transparent; border-top: 6px solid #5a6a9a;
    margin-right: 10px;
}
QComboBox QAbstractItemView {
    background-color: #111640; border: 1px solid #1a2456;
    color: #ccd6f6; selection-background-color: #1a237e;
}

QScrollBar:vertical {
    background-color: #0a0e27; width: 8px; border-radius: 4px;
}
QScrollBar::handle:vertical {
    background-color: #1a2456; border-radius: 4px; min-height: 30px;
}
QScrollBar::handle:vertical:hover { background-color: #253380; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QScrollBar:horizontal {
    background-color: #0a0e27; height: 8px; border-radius: 4px;
}
QScrollBar::handle:horizontal {
    background-color: #1a2456; border-radius: 4px; min-width: 30px;
}

QTabWidget::pane {
    background-color: #111640; border: 1px solid #1a2456;
    border-radius: 8px; top: -1px;
}
QTabBar::tab {
    background-color: #0d1137; color: #5a6a9a; padding: 10px 24px;
    border: 1px solid #1a2456; border-bottom: none;
    border-top-left-radius: 8px; border-top-right-radius: 8px;
    margin-right: 2px; font-size: 13px;
}
QTabBar::tab:selected { background-color: #111640; color: #00e5ff; font-weight: bold; }
QTabBar::tab:hover { color: #ccd6f6; }

QProgressBar {
    background-color: #0d1137; border: none; border-radius: 6px;
    height: 12px; text-align: center; color: transparent;
}
QProgressBar::chunk {
    border-radius: 6px;
    background-color: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #00e5ff,stop:1 #2979ff);
}

QGroupBox {
    color: #00e5ff; border: 1px solid #1a2456; border-radius: 8px;
    margin-top: 12px; padding-top: 20px; font-size: 14px; font-weight: bold;
}
QGroupBox::title {
    subcontrol-origin: margin; subcontrol-position: top left; padding: 4px 12px;
}

QLabel#sectionTitle { color: #00e5ff; font-size: 16px; font-weight: bold; padding: 5px 0; }
QLabel#normalLabel { color: #8892b0; font-size: 13px; }
QLabel#valueLabel { color: #ccd6f6; font-size: 14px; font-weight: bold; }
)";


// ==================== NavigationBar ====================
NavigationBar::NavigationBar(QWidget *parent)
    : QWidget(parent), m_currentIndex(0)
{
    setObjectName("NavBar");
    setFixedWidth(220);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Logo
    QFrame *logoFrame = new QFrame();
    QVBoxLayout *logoLayout = new QVBoxLayout(logoFrame);
    logoLayout->setContentsMargins(15, 20, 15, 5);

    QLabel *logoTitle = new QLabel(QString::fromUtf8("瓦斯浓度预测预警"));
    logoTitle->setObjectName("NavTitle");
    logoTitle->setAlignment(Qt::AlignCenter);
    logoLayout->addWidget(logoTitle);

    QLabel *subTitle = new QLabel("Gas Monitoring System");
    subTitle->setObjectName("NavSubTitle");
    subTitle->setAlignment(Qt::AlignCenter);
    logoLayout->addWidget(subTitle);
    layout->addWidget(logoFrame);

    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background-color: #1a2456; max-height: 1px; margin: 5px 15px;");
    layout->addWidget(line);
    layout->addSpacing(10);

    // ---- 导航按钮 ----
    QStringList navTexts;
    navTexts << QString::fromUtf8("总体态势")
             << QString::fromUtf8("数据展示")
             << QString::fromUtf8("设备管理")
             << QString::fromUtf8("浓度预测")
             << QString::fromUtf8("浓度预警");

    for (int i = 0; i < navTexts.size(); i++) {
        QPushButton *btn = new QPushButton(navTexts[i]);
        btn->setObjectName("navBtn");
        btn->setCursor(Qt::PointingHandCursor);
        btn->setProperty("active", i == 0);
        int idx = i;
        connect(btn, &QPushButton::clicked, [this, idx]() {
            onNavClicked(idx);
        });
        layout->addWidget(btn);
        m_buttons.append(btn);
    }

    layout->addStretch();

    // 底部用户信息
    QFrame *bottomFrame = new QFrame();
    QVBoxLayout *bLayout = new QVBoxLayout(bottomFrame);
    bLayout->setContentsMargins(15, 10, 15, 20);

    QFrame *line2 = new QFrame();
    line2->setFrameShape(QFrame::HLine);
    line2->setStyleSheet("background-color: #1a2456; max-height: 1px;");
    bLayout->addWidget(line2);
    bLayout->addSpacing(10);

    QHBoxLayout *userRow = new QHBoxLayout();
    QLabel *avatar = new QLabel(QString::fromUtf8("👤"));
    avatar->setStyleSheet("font-size: 24px;");
    userRow->addWidget(avatar);

    QVBoxLayout *userInfo = new QVBoxLayout();
    QLabel *userName = new QLabel(QString::fromUtf8("admin"));
    userName->setStyleSheet("color: #ccd6f6; font-size: 13px; font-weight: bold;");
    userInfo->addWidget(userName);
    QLabel *userRole = new QLabel(QString::fromUtf8("系统管理员"));
    userRole->setStyleSheet("color: #5a6a9a; font-size: 11px;");
    userInfo->addWidget(userRole);
    userRow->addLayout(userInfo);
    userRow->addStretch();
    bLayout->addLayout(userRow);

    QLabel *version = new QLabel("v2.1.0");
    version->setStyleSheet("color: #2a3570; font-size: 10px;");
    version->setAlignment(Qt::AlignCenter);
    bLayout->addWidget(version);
    layout->addWidget(bottomFrame);
}

void NavigationBar::onNavClicked(int index)
{
    m_currentIndex = index;
    for (int i = 0; i < m_buttons.size(); i++) {
        m_buttons[i]->setProperty("active", i == index);
        m_buttons[i]->style()->unpolish(m_buttons[i]);
        m_buttons[i]->style()->polish(m_buttons[i]);
    }
    emit pageChanged(index);
}


// ==================== MainWindow ====================
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle(QString::fromUtf8("瓦斯浓度预测预警系统"));
    setMinimumSize(1400, 850);
    applyStyleSheet();
    initUI();
}

void MainWindow::applyStyleSheet()
{
    setStyleSheet(GLOBAL_STYLE);
}

void MainWindow::initUI()
{
    QWidget *central = new QWidget();
    setCentralWidget(central);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 导航栏
    m_navBar = new NavigationBar();
    mainLayout->addWidget(m_navBar);

    // 内容区
    QWidget *contentArea = new QWidget();
    contentArea->setObjectName("ContentArea");
    QVBoxLayout *contentLayout = new QVBoxLayout(contentArea);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);

    // 顶部工具栏
    QFrame *topbar = new QFrame();
    topbar->setFixedHeight(50);
    topbar->setStyleSheet("background-color: #0d1137; border-bottom: 1px solid #1a2456;");
    QHBoxLayout *tbLayout = new QHBoxLayout(topbar);
    tbLayout->setContentsMargins(20, 0, 20, 0);

    m_breadcrumb = new QLabel(QString::fromUtf8("首页 > 总体态势"));
    m_breadcrumb->setStyleSheet("color: #5a6a9a; font-size: 13px;");
    tbLayout->addWidget(m_breadcrumb);
    tbLayout->addStretch();

    QLineEdit *search = new QLineEdit();
    search->setPlaceholderText(QString::fromUtf8("搜索..."));
    search->setFixedWidth(200);
    search->setStyleSheet(
        "QLineEdit { background-color: #111640; border: 1px solid #1a2456; "
        "border-radius: 15px; padding: 5px 15px; color: #8892b0; font-size: 12px; }");
    tbLayout->addWidget(search);

    QPushButton *btnNotify = new QPushButton(QString::fromUtf8("🔔 3"));
    btnNotify->setStyleSheet(
        "QPushButton { background-color: #1a237e; color: #ffab00; border: none; "
        "border-radius: 12px; padding: 5px 12px; font-size: 12px; font-weight: bold; }");
    tbLayout->addWidget(btnNotify);
    contentLayout->addWidget(topbar);

    // 堆叠页面
    m_stack = new QStackedWidget();

    // 逐个创建页面并包裹在QScrollArea中
    QWidget *page0 = new OverviewPage();
    QWidget *page1 = new DataDisplayPage();
    QWidget *page2 = new DevicePage();
    QWidget *page3 = new PredictionPage();
    QWidget *page4 = new WarningPage();

    QWidget *pageArray[5] = {page0, page1, page2, page3, page4};
    for (int i = 0; i < 5; i++) {
        QScrollArea *scroll = new QScrollArea();
        scroll->setWidget(pageArray[i]);
        scroll->setWidgetResizable(true);
        scroll->setStyleSheet("QScrollArea { border: none; background-color: #0a0e27; }");
        m_stack->addWidget(scroll);
    }

    contentLayout->addWidget(m_stack);
    mainLayout->addWidget(contentArea);

    // ★★★ 关键修复: 使用 << 运算符代替花括号初始化 ★★★
    m_breadcrumbs.clear();
    m_breadcrumbs << QString::fromUtf8("首页 > 总体态势")
                  << QString::fromUtf8("首页 > 数据展示")
                  << QString::fromUtf8("首页 > 设备管理")
                  << QString::fromUtf8("首页 > 瓦斯浓度预测")
                  << QString::fromUtf8("首页 > 瓦斯浓度预警");

    connect(m_navBar, &NavigationBar::pageChanged, this, &MainWindow::onPageChanged);
}

void MainWindow::onPageChanged(int index)
{
    m_stack->setCurrentIndex(index);
    if (index >= 0 && index < m_breadcrumbs.size())
        m_breadcrumb->setText(m_breadcrumbs[index]);
}
