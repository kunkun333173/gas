#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QVector>

// ============== 导航栏组件 ==============
class NavigationBar : public QWidget
{
    Q_OBJECT
public:
    explicit NavigationBar(QWidget *parent = nullptr);

signals:
    void pageChanged(int index);

private:
    void onNavClicked(int index);
    QVector<QPushButton*> m_buttons;
    int m_currentIndex;
};

// ============== 主窗口 ==============
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onPageChanged(int index);

private:
    void initUI();
    void applyStyleSheet();

    NavigationBar *m_navBar;
    QStackedWidget *m_stack;
    QLabel *m_breadcrumb;
    QStringList m_breadcrumbs;
};

#endif
