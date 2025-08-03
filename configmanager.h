#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QSettings>

class ConfigManager : public QObject
{
    Q_OBJECT

public:
    explicit ConfigManager(QObject *parent = nullptr);

    // 配置管理
    bool setConfig(const QString &key, const QString &value);
    QString getConfig(const QString &key, const QString &default_value = "");
    bool deleteConfig(const QString &key);
    QMap<QString, QString> getAllConfigs();

    // 系统设置
    bool backupDatabase(const QString &backup_path);
    bool restoreDatabase(const QString &backup_path);
    bool exportDatabase(const QString &export_path);
    bool importDatabase(const QString &import_path);

    // 默认配置
    void setDefaultConfigs();
    QString getSystemName();
    QString getSystemVersion();
    int getDefaultAlertThreshold();
    int getBackupInterval();

private:
    QSettings *settings;
};

#endif // CONFIGMANAGER_H 