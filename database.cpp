#include "database.h"
#include <QDebug>
#include <QCoreApplication>
#include <QFile>

Database::Database(QObject *parent) : QObject(parent)
{
}

Database::~Database()
{
    if (db.isOpen()) {
        db.close();
    }
}

bool Database::initializeDatabase()
{
    // 使用项目目录下的数据库文件
    QString dbPath = QCoreApplication::applicationDirPath() + "/store.db";
    
    // 如果应用程序目录下没有数据库文件，则使用当前工作目录
    if (!QFile::exists(dbPath)) {
        dbPath = QDir::currentPath() + "/store.db";
    }
    
    qDebug() << "数据库路径:" << dbPath;
    
    // 创建数据库连接
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);
    
    if (!db.open()) {
        QMessageBox::critical(nullptr, "错误", "无法打开数据库: " + db.lastError().text());
        return false;
    }

    // 创建表
    if (!createTables()) {
        return false;
    }

    // 插入初始数据
    if (!insertInitialData()) {
        return false;
    }

    return true;
}

bool Database::createTables()
{
    return createItemsTable() && 
           createTransactionsTable() && 
           createTeamsTable() && 
           createConfigTable();
}

bool Database::createItemsTable()
{
    QSqlQuery query;
    QString sql = "CREATE TABLE IF NOT EXISTS items ("
                  "item_id INTEGER PRIMARY KEY AUTOINCREMENT,"
                  "area TEXT NOT NULL,"
                  "box_num TEXT NOT NULL,"
                  "item_name TEXT NOT NULL,"
                  "unit TEXT,"
                  "initial_qty INTEGER,"
                  "initial_date TEXT,"
                  "current_stock INTEGER,"
                  "alert_threshold INTEGER"
                  ")";
    
    if (!query.exec(sql)) {
        QMessageBox::critical(nullptr, "错误", "创建物资表失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool Database::createTransactionsTable()
{
    QSqlQuery query;
    QString sql = "CREATE TABLE IF NOT EXISTS transactions ("
                  "trans_id INTEGER PRIMARY KEY AUTOINCREMENT,"
                  "item_id INTEGER NOT NULL,"
                  "trans_type TEXT NOT NULL,"
                  "quantity INTEGER NOT NULL,"
                  "operator TEXT NOT NULL,"
                  "trans_date TEXT NOT NULL,"
                  "pickup_time TEXT,"
                  "notes TEXT,"
                  "FOREIGN KEY (item_id) REFERENCES items(item_id)"
                  ")";
    
    if (!query.exec(sql)) {
        QMessageBox::critical(nullptr, "错误", "创建交易表失败: " + query.lastError().text());
        return false;
    }
    
    // 检查是否需要添加pickup_time列（兼容旧版本）
    QSqlQuery checkQuery;
    if (!checkQuery.exec("PRAGMA table_info(transactions)")) {
        return false;
    }
    
    bool hasPickupTime = false;
    while (checkQuery.next()) {
        if (checkQuery.value(1).toString() == "pickup_time") {
            hasPickupTime = true;
            break;
        }
    }
    
    if (!hasPickupTime) {
        QSqlQuery alterQuery;
        if (!alterQuery.exec("ALTER TABLE transactions ADD COLUMN pickup_time TEXT")) {
            qDebug() << "添加pickup_time列失败:" << alterQuery.lastError().text();
        }
    }
    
    return true;
}

bool Database::createTeamsTable()
{
    QSqlQuery query;
    QString sql = "CREATE TABLE IF NOT EXISTS teams ("
                  "team_id INTEGER PRIMARY KEY AUTOINCREMENT,"
                  "team_name TEXT NOT NULL UNIQUE"
                  ")";
    
    if (!query.exec(sql)) {
        QMessageBox::critical(nullptr, "错误", "创建班组表失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool Database::createConfigTable()
{
    QSqlQuery query;
    QString sql = "CREATE TABLE IF NOT EXISTS config ("
                  "key TEXT PRIMARY KEY,"
                  "value TEXT"
                  ")";
    
    if (!query.exec(sql)) {
        QMessageBox::critical(nullptr, "错误", "创建配置表失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool Database::insertInitialData()
{
    return insertDefaultTeams() && insertDefaultConfig();
}

bool Database::insertDefaultTeams()
{
    QSqlQuery query;
    
    // 检查是否已有数据
    query.exec("SELECT COUNT(*) FROM teams");
    query.next();
    if (query.value(0).toInt() > 0) {
        return true; // 已有数据，跳过
    }

    QStringList teams = {"生产一班", "生产二班", "生产三班", "维修班", "质检班"};
    
    for (const QString &team : teams) {
        query.prepare("INSERT INTO teams (team_name) VALUES (?)");
        query.addBindValue(team);
        if (!query.exec()) {
            QMessageBox::warning(nullptr, "警告", "插入班组数据失败: " + query.lastError().text());
        }
    }
    
    return true;
}

bool Database::insertDefaultConfig()
{
    QSqlQuery query;
    
    // 检查是否已有数据
    query.exec("SELECT COUNT(*) FROM config");
    query.next();
    if (query.value(0).toInt() > 0) {
        return true; // 已有数据，跳过
    }

    QMap<QString, QString> configs;
    configs["system_name"] = "物资管理系统";
    configs["version"] = "1.0.0";
    configs["default_alert_threshold"] = "10";
    configs["backup_interval"] = "7"; // 天
    
    for (auto it = configs.begin(); it != configs.end(); ++it) {
        query.prepare("INSERT INTO config (key, value) VALUES (?, ?)");
        query.addBindValue(it.key());
        query.addBindValue(it.value());
        if (!query.exec()) {
            QMessageBox::warning(nullptr, "警告", "插入配置数据失败: " + query.lastError().text());
        }
    }
    
    return true;
} 