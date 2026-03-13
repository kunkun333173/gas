#ifndef MODELINTERFACE_H
#define MODELINTERFACE_H

#include <QString>
#include <QStringList>
#include <QVector>
#include <QDateTime>
#include <QFileInfo>

// 模型信息结构
struct ModelInfo {
    QString name;           // 模型名称
    QString filePath;       // 模型文件路径
    QString type;           // 模型类型
    QString version;        // 版本号
    QString importTime;     // 导入时间
    QString status;         // 状态：已加载 / 未加载 / 加载失败
    qint64  fileSize;       // 文件大小(字节)
};

// 预测结果结构
struct PredictResult {
    QVector<double> values;     // 预测值序列
    QStringList     timeLabels; // 对应时间标签
    double confidence;          // 置信度 0~1
    QString modelName;          // 使用的模型名称
};

// 模型接口抽象类
class ModelInterface
{
public:
    virtual ~ModelInterface() {}

    // 加载模型文件
    virtual bool loadModel(const QString &filePath) = 0;

    // 执行预测
    virtual PredictResult predict(const QVector<double> &inputData,
                                  int predictSteps) = 0;

    // 获取模型信息
    virtual QString modelName() const = 0;
    virtual QString modelType() const = 0;
    virtual bool isLoaded() const = 0;
};

#endif // MODELINTERFACE_H
