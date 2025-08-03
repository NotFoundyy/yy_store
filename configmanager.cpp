#include "configmanager.h"
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QDateTime>

ConfigManager::ConfigManager(QObject *parent) : QObject(parent)
{
    settings = new QSettings("StoreSystem", "StoreManager", this);
}

bool ConfigManager::setConfig(const QString &key, const QString &value)
{
    QSqlQuery query;
    query.prepare("INSERT OR REPLACE INTO config (key, value) VALUES (?, ?)");
    query.addBindValue(key);
    query.addBindValue(value);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "设置配置失败: " + query.lastError().text());
        return false;
    }
    return true;
}

QString ConfigManager::getConfig(const QString &key, const QString &default_value)
{
    QSqlQuery query;
    query.prepare("SELECT value FROM config WHERE key=?");
    query.addBindValue(key);

    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }
    return default_value;
}

bool ConfigManager::deleteConfig(const QString &key)
{
    QSqlQuery query;
    query.prepare("DELETE FROM config WHERE key=?");
    query.addBindValue(key);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "删除配置失败: " + query.lastError().text());
        return false;
    }
    return true;
}

QMap<QString, QString> ConfigManager::getAllConfigs()
{
    QMap<QString, QString> configs;
    QSqlQuery query("SELECT key, value FROM config ORDER BY key");

    while (query.next()) {
        configs[query.value("key").toString()] = query.value("value").toString();
    }
    return configs;
}

bool ConfigManager::backupDatabase(const QString &backup_path)
{
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString dbPath = dataPath + "/store.db";
    
    if (!QFile::exists(dbPath)) {
        QMessageBox::warning(nullptr, "警告", "数据库文件不存在");
        return false;
    }

    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    QString backupFile = backup_path + "/store_backup_" + timestamp + ".db";
    
    if (QFile::copy(dbPath, backupFile)) {
        QMessageBox::information(nullptr, "成功", "数据库备份成功: " + backupFile);
        return true;
    } else {
        QMessageBox::critical(nullptr, "错误", "数据库备份失败");
        return false;
    }
}

bool ConfigManager::restoreDatabase(const QString &backup_path)
{
    if (!QFile::exists(backup_path)) {
        QMessageBox::warning(nullptr, "警告", "备份文件不存在");
        return false;
    }

    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString dbPath = dataPath + "/store.db";
    
    // 先备份当前数据库
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    QString currentBackup = dataPath + "/store_current_" + timestamp + ".db";
    
    if (QFile::exists(dbPath)) {
        QFile::copy(dbPath, currentBackup);
    }

    // 恢复数据库
    if (QFile::remove(dbPath) && QFile::copy(backup_path, dbPath)) {
        QMessageBox::information(nullptr, "成功", "数据库恢复成功");
        return true;
    } else {
        QMessageBox::critical(nullptr, "错误", "数据库恢复失败");
        return false;
    }
}

bool ConfigManager::exportDatabase(const QString &export_path)
{
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString dbPath = dataPath + "/store.db";
    
    if (!QFile::exists(dbPath)) {
        QMessageBox::warning(nullptr, "警告", "数据库文件不存在");
        return false;
    }

    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    QString exportFile = export_path + "/store_export_" + timestamp + ".db";
    
    if (QFile::copy(dbPath, exportFile)) {
        QMessageBox::information(nullptr, "成功", "数据库导出成功: " + exportFile);
        return true;
    } else {
        QMessageBox::critical(nullptr, "错误", "数据库导出失败");
        return false;
    }
}

bool ConfigManager::importDatabase(const QString &import_path)
{
    if (!QFile::exists(import_path)) {
        QMessageBox::warning(nullptr, "警告", "导入文件不存在");
        return false;
    }

    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString dbPath = dataPath + "/store.db";
    
    // 先备份当前数据库
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    QString currentBackup = dataPath + "/store_before_import_" + timestamp + ".db";
    
    if (QFile::exists(dbPath)) {
        QFile::copy(dbPath, currentBackup);
    }

    // 导入数据库
    if (QFile::remove(dbPath) && QFile::copy(import_path, dbPath)) {
        QMessageBox::information(nullptr, "成功", "数据库导入成功");
        return true;
    } else {
        QMessageBox::critical(nullptr, "错误", "数据库导入失败");
        return false;
    }
}

void ConfigManager::setDefaultConfigs()
{
    QMap<QString, QString> defaultConfigs;
    defaultConfigs["system_name"] = "物资管理系统";
    defaultConfigs["version"] = "1.0.0";
    defaultConfigs["default_alert_threshold"] = "10";
    defaultConfigs["backup_interval"] = "7";
    defaultConfigs["auto_backup"] = "true";
    defaultConfigs["max_backup_files"] = "10";
    
    for (auto it = defaultConfigs.begin(); it != defaultConfigs.end(); ++it) {
        if (getConfig(it.key()).isEmpty()) {
            setConfig(it.key(), it.value());
        }
    }
}

QString ConfigManager::getSystemName()
{
    return getConfig("system_name", "物资管理系统");
}

QString ConfigManager::getSystemVersion()
{
    return getConfig("version", "1.0.0");
}

int ConfigManager::getDefaultAlertThreshold()
{
    return getConfig("default_alert_threshold", "10").toInt();
}

int ConfigManager::getBackupInterval()
{
    return getConfig("backup_interval", "7").toInt();
} 