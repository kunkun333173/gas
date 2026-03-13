#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

class QLineEdit;
class QPushButton;
class QLabel;
class QCheckBox;

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);

private slots:
    void handleLogin();
    void handleRegister();

private:
    void initUI();

private:
    QLineEdit *m_editUser;
    QLineEdit *m_editPassword;
    QCheckBox *m_checkRemember;

    QString m_staticUser;
    QString m_staticPassword;
};

#endif // LOGINDIALOG_H
