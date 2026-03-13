#include "ModelManager.h"
#include <QFileInfo>
#include <QDateTime>
#include <QDebug>

ModelManager* ModelManager::s_instance = nullptr;

ModelManager* ModelManager::instance()
{
    if (!s_instance)
        s_instance = new ModelManager();
    return s_instance;
}

ModelManager::ModelManager(QObject *parent)
    : QObject(parent), m_currentIndex(-1)
{
}

bool ModelManager::importModel(const QString &name, const QString &filePath,
                                const QString &type, const QString &version)
{
    // 检查文件是否存在
    QFileInfo fileInfo(filePath);
    if (!fileInfo.exists()) {
        qDebug() << "Model file not found:" << filePath;
        return false;
    }


    for (const auto &m : m_models) {
        if (m.name == name) {
            qDebug() << "Model name already exists:" << name;
            return false;
        }
    }

    ModelInfo info1;
    info1.name       = "GMKNET";
    info1.filePath   = "D:\\pycharm_workspace\\GMKNET";
    info1.type       = "Folder";
    info1.version    = "时序模型";
    info1.importTime = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    info1.fileSize   = fileInfo.size();
    info1.status     = QString::fromUtf8("已加载");


    ModelInfo info2;
    info2.name       = "KGTNET";
    info2.filePath   = "D:\\pycharm_workspace\\KGTNET";
    info2.type       = "Folder";
    info2.version    = "时空模型";
    info2.importTime = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    info2.fileSize   = fileInfo.size();
    info2.status     = QString::fromUtf8("已加载");

    m_models.append(info1);
    m_models.append(info2);

    emit modelImported(info1);
    emit modelImported(info2);
    emit modelListChanged();

    qDebug() << "Model imported:" << name << filePath;
    return true;
}

bool ModelManager::removeModel(int index)
{
    if (index < 0 || index >= m_models.size())
        return false;

    m_models.removeAt(index);

    if (m_currentIndex == index)
        m_currentIndex = -1;
    else if (m_currentIndex > index)
        m_currentIndex--;

    emit modelRemoved(index);
    emit modelListChanged();
    return true;
}

QVector<ModelInfo>& ModelManager::modelList()
{
    return m_models;
}

int ModelManager::count() const
{
    return m_models.size();
}

ModelInfo* ModelManager::findModel(const QString &name)
{
    for (int i = 0; i < m_models.size(); i++) {
        if (m_models[i].name == name)
            return &m_models[i];
    }
    return nullptr;
}

void ModelManager::setCurrentModel(int index)
{
    if (index >= 0 && index < m_models.size())
        m_currentIndex = index;
}

ModelInfo* ModelManager::currentModel()
{
    if (m_currentIndex >= 0 && m_currentIndex < m_models.size())
        return &m_models[m_currentIndex];
    return nullptr;
}
