#ifndef DEVICEPAGE_H
#define DEVICEPAGE_H

#include <QWidget>
#include <QTableWidget>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>

class DevicePage : public QWidget
{
    Q_OBJECT
public:
    explicit DevicePage(QWidget *parent = nullptr);

private:
    void initUI();
    void fillDeviceTable();
    void addDeviceDialog();
    void addDeviceToTable(const QString &id, const QString &name,
                          const QString &type, const QString &location);
    void updateStats();

    //
    void showDeviceDetail(int row);          // 显示设备详情
    void filterTable();                       // 搜索筛选
    QWidget* createOperationWidget();         // 创建操作按钮组

    QTableWidget *m_deviceTable;

    // 统计标签
    QLabel *m_labelTotal;
    QLabel *m_labelOnline;
    QLabel *m_labelOffline;
    QLabel *m_labelFault;

    // ★ 新增：搜索筛选控件（提升为成员变量）
    QLineEdit *m_searchInput;
    QComboBox *m_comboStatus;
    QComboBox *m_comboType;
};

#endif // DEVICEPAGE_H
