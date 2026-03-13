#include "gasmonitoringsystem.h"
#include "ui_gasmonitoringsystem.h"

GasMonitoringSystem::GasMonitoringSystem(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::GasMonitoringSystem)
{
    ui->setupUi(this);
}

GasMonitoringSystem::~GasMonitoringSystem()
{
    delete ui;
}

