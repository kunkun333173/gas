#include "logindialog.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QFrame>
#include <QMessageBox>
#include <QPixmap>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent),
      m_editUser(nullptr),
      m_editPassword(nullptr),
      m_checkRemember(nullptr),
      m_staticUser("admin"),
      m_staticPassword("123456")
{
    initUI();
}

void LoginDialog::initUI()
{
    setWindowTitle(QString::fromUtf8("系统登录"));
    setFixedSize(1120, 600);   // 适当放大窗口
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // ================= 左侧区域 =================
    QFrame *leftPanel = new QFrame();
    leftPanel->setFixedWidth(380);
    leftPanel->setStyleSheet("background-color: #2b2b2b;");

    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(20, 25, 20, 25);
    leftLayout->setSpacing(18);

    QLabel *imgLabel = new QLabel();
    imgLabel->setFixedSize(260, 150);
    imgLabel->setAlignment(Qt::AlignCenter);

    // 替换成你自己的图片路径
    QPixmap pix("D:/2.闲杂/基于多尺度的多因素瓦斯浓度预测研究/系统图片/xitong.png");
    if (!pix.isNull()) {
        imgLabel->setPixmap(pix.scaled(imgLabel->size(),
                                       Qt::KeepAspectRatioByExpanding,
                                       Qt::SmoothTransformation));
    } else {
        imgLabel->setStyleSheet("background-color: #3a3a3a; border: 1px solid #555;");
        imgLabel->setText(QString::fromUtf8("系统图片"));
        imgLabel->setStyleSheet("color: white; background-color: #3a3a3a; border: 1px solid #555;");
    }

    QLabel *systemTitle = new QLabel(QString::fromUtf8("瓦斯浓度预测预警系统"));
    systemTitle->setWordWrap(true);
    systemTitle->setAlignment(Qt::AlignCenter);
    systemTitle->setStyleSheet("color: white; font-size: 18px;");

    leftLayout->addStretch();
    leftLayout->addWidget(imgLabel, 0, Qt::AlignHCenter);
    leftLayout->addWidget(systemTitle, 0, Qt::AlignHCenter);
    leftLayout->addStretch();

    // ================= 右侧区域 =================
    QFrame *rightPanel = new QFrame();
    rightPanel->setStyleSheet("background-color: #f5f5f5;");

    QVBoxLayout *rightOuterLayout = new QVBoxLayout(rightPanel);
    rightOuterLayout->setContentsMargins(40, 30, 40, 30);

    QLabel *welcomeLabel = new QLabel(QString::fromUtf8("欢迎登录"));
    welcomeLabel->setAlignment(Qt::AlignCenter);
    welcomeLabel->setStyleSheet("color: #333333; font-size: 28px; font-weight: bold;");

    QFrame *loginBox = new QFrame();
    loginBox->setFixedSize(360, 250);
    loginBox->setStyleSheet(
        "QFrame {"
        "   background-color: white;"
        "   border-radius: 8px;"
        "   border: 1px solid #e6e6e6;"
        "}"
    );

    QVBoxLayout *boxLayout = new QVBoxLayout(loginBox);
    boxLayout->setContentsMargins(32, 28, 32, 28);
    boxLayout->setSpacing(16);

    // 账号行
    QHBoxLayout *userLayout = new QHBoxLayout();
    QLabel *userLabel = new QLabel(QString::fromUtf8("* 账号"));
    userLabel->setFixedWidth(58);
    userLabel->setAlignment(Qt::AlignVCenter | Qt::AlignRight);
    userLabel->setStyleSheet(
        "QLabel {"
        "   color: #666666;"
        "   font-size: 14px;"
        "   background: transparent;"
        "   border: none;"
        "}"
    );
    m_editUser = new QLineEdit();
    m_editUser->setPlaceholderText(QString::fromUtf8("请输入账号"));
    m_editUser->setFixedHeight(34);
    m_editUser->setStyleSheet(
        "QLineEdit {"
        "   border: 1px solid #dcdcdc;"
        "   border-radius: 3px;"
        "   padding: 0 10px;"
        "   font-size: 13px;"
        "   background-color: white;"
        "}"
        "QLineEdit:focus {"
        "   border: 1px solid #409eff;"
        "}"
    );
    userLayout->addWidget(userLabel);
    userLayout->addWidget(m_editUser);

    // 密码行
    QHBoxLayout *pwdLayout = new QHBoxLayout();
    QLabel *pwdLabel = new QLabel(QString::fromUtf8("* 密码"));
    pwdLabel->setFixedWidth(58);
    pwdLabel->setAlignment(Qt::AlignVCenter | Qt::AlignRight);
    pwdLabel->setStyleSheet(
        "QLabel {"
        "   color: #666666;"
        "   font-size: 14px;"
        "   background: transparent;"
        "   border: none;"
        "}"
    );
    m_editPassword = new QLineEdit();
    m_editPassword->setPlaceholderText(QString::fromUtf8("请输入密码"));
    m_editPassword->setEchoMode(QLineEdit::Password);
    m_editPassword->setFixedHeight(34);
    m_editPassword->setStyleSheet(
        "QLineEdit {"
        "   border: 1px solid #dcdcdc;"
        "   border-radius: 3px;"
        "   padding: 0 10px;"
        "   font-size: 13px;"
        "   background-color: white;"
        "}"
        "QLineEdit:focus {"
        "   border: 1px solid #409eff;"
        "}"
    );
    pwdLayout->addWidget(pwdLabel);
    pwdLayout->addWidget(m_editPassword);

    // 登录按钮
    QPushButton *btnLogin = new QPushButton(QString::fromUtf8("登 录"));
    btnLogin->setFixedHeight(38);
    btnLogin->setStyleSheet(
        "QPushButton {"
        "   background-color: #1677ff;"
        "   color: white;"
        "   border: none;"
        "   border-radius: 4px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   background-color: #4096ff;"
        "}"
    );
    connect(btnLogin, &QPushButton::clicked, this, &LoginDialog::handleLogin);

    // 底部选项
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    m_checkRemember = new QCheckBox(QString::fromUtf8("记住我"));
    m_checkRemember->setStyleSheet("color: #999999; font-size: 12px;");
    QPushButton *btnRegister = new QPushButton(QString::fromUtf8("立即注册"));
    btnRegister->setFlat(true);
    btnRegister->setCursor(Qt::PointingHandCursor);
    btnRegister->setStyleSheet(
        "QPushButton { color: #409eff; border: none; background: transparent; font-size: 12px; }"
        "QPushButton:hover { color: #1677ff; text-decoration: underline; }"
    );
    connect(btnRegister, &QPushButton::clicked, this, &LoginDialog::handleRegister);

    bottomLayout->addWidget(m_checkRemember);
    bottomLayout->addSpacing(10);
    bottomLayout->addWidget(btnRegister);
    bottomLayout->addStretch();

    boxLayout->addLayout(userLayout);
    boxLayout->addLayout(pwdLayout);
    boxLayout->addSpacing(4);
    boxLayout->addWidget(btnLogin);
    boxLayout->addLayout(bottomLayout);

    rightOuterLayout->addStretch();
    rightOuterLayout->addWidget(welcomeLabel, 0, Qt::AlignHCenter);
    rightOuterLayout->addSpacing(12);
    rightOuterLayout->addWidget(loginBox, 0, Qt::AlignHCenter);
    rightOuterLayout->addStretch();

    mainLayout->addWidget(leftPanel);
    mainLayout->addWidget(rightPanel, 1);

    connect(m_editPassword, &QLineEdit::returnPressed, this, &LoginDialog::handleLogin);
}

void LoginDialog::handleLogin()
{
    QString user = m_editUser->text().trimmed();
    QString password = m_editPassword->text();

    if (user.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"),
                             QString::fromUtf8("请输入账号和密码。"));
        return;
    }
    // 后续改为数据库验证
    if (user == m_staticUser && password == m_staticPassword) {
        accept();
    } else {
        QMessageBox::critical(this, QString::fromUtf8("登录失败"),
                              QString::fromUtf8("账号或密码错误。"));
    }
}

void LoginDialog::handleRegister()
{
    QMessageBox::information(this, QString::fromUtf8("注册"),
                             QString::fromUtf8("注册。"));
}
