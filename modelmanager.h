#ifndef MODELMANAGER_H
#define MODELMANAGER_H

#include <QObject>
#include <QVector>
#include <QMap>
#include "ModelInterface.h"

class ModelManager : public QObject
{
    Q_OBJECT
public:
    static ModelManager* instance();

    // 导入模型
    bool importModel(const QString &name, const QString &filePath,
                     const QString &type, const QString &version);

    // 删除模型
    bool removeModel(int index);

    // 获取模型列表
    QVector<ModelInfo>& modelList();

    // 获取模型数量
    int count() const;

    // 根据名称查找
    ModelInfo* findModel(const QString &name);

    // 设置当前使用的模型
    void setCurrentModel(int index);
    ModelInfo* currentModel();

signals:
    void modelImported(const ModelInfo &info);
    void modelRemoved(int index);
    void modelListChanged();

private:
    explicit ModelManager(QObject *parent = nullptr);
    static ModelManager *s_instance;

    QVector<ModelInfo> m_models;
    int m_currentIndex;
};

#endif // MODELMANAGER_H
