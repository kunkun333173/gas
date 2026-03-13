#ifndef GASMONITORINGSYSTEM_H
#define GASMONITORINGSYSTEM_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class GasMonitoringSystem; }
QT_END_NAMESPACE

class GasMonitoringSystem : public QMainWindow
{
    Q_OBJECT

public:
    GasMonitoringSystem(QWidget *parent = nullptr);
    ~GasMonitoringSystem();

private:
    Ui::GasMonitoringSystem *ui;
};
#endif // GASMONITORINGSYSTEM_H
