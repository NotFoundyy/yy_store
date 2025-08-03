#include "reportmanager.h"

ReportManager::ReportManager(QObject *parent) : QObject(parent)
{
}

QString ReportManager::generateMonthlyConsumptionReport(const QString &year, const QString &month)
{
    QString report = formatReportHeader(QString("月度物资消耗报表 - %1年%2月").arg(year, month));
    
    QMap<QString, int> consumption = getMonthlyConsumption(year, month);
    
    report += formatTableRow({"物资名称", "作业区", "消耗数量", "单位"});
    report += "----------------------------------------\n";
    
    int totalConsumption = 0;
    for (auto it = consumption.begin(); it != consumption.end(); ++it) {
        QStringList parts = it.key().split("|");
        if (parts.size() >= 4) {
            report += formatTableRow({parts[0], parts[1], QString::number(it.value()), parts[2]});
            totalConsumption += it.value();
        }
    }
    
    report += "----------------------------------------\n";
    report += formatTableRow({"总计", "", QString::number(totalConsumption), ""});
    report += formatReportFooter();
    
    return report;
}

QString ReportManager::generateTeamConsumptionReport(const QString &start_date, const QString &end_date)
{
    QString report = formatReportHeader(QString("班组领用汇总报表 - %1 至 %2").arg(start_date, end_date));
    
    QMap<QString, int> teamConsumption = getTeamConsumption(start_date, end_date);
    
    report += formatTableRow({"班组", "领用次数", "领用数量"});
    report += "----------------------------------------\n";
    
    int totalTransactions = 0;
    int totalQuantity = 0;
    for (auto it = teamConsumption.begin(); it != teamConsumption.end(); ++it) {
        QStringList parts = it.key().split("|");
        if (parts.size() >= 2) {
            report += formatTableRow({parts[0], parts[1], QString::number(it.value())});
            totalTransactions += parts[1].toInt();
            totalQuantity += it.value();
        }
    }
    
    report += "----------------------------------------\n";
    report += formatTableRow({"总计", QString::number(totalTransactions), QString::number(totalQuantity)});
    report += formatReportFooter();
    
    return report;
}

QString ReportManager::generateLowStockReport()
{
    QString report = formatReportHeader("库存预警报表");
    
    QSqlQuery query("SELECT item_name, area, current_stock, alert_threshold, unit FROM items WHERE current_stock <= alert_threshold ORDER BY current_stock ASC");
    
    report += formatTableRow({"物资名称", "作业区", "当前库存", "预警阈值", "单位"});
    report += "----------------------------------------\n";
    
    int lowStockCount = 0;
    while (query.next()) {
        report += formatTableRow({
            query.value("item_name").toString(),
            query.value("area").toString(),
            query.value("current_stock").toString(),
            query.value("alert_threshold").toString(),
            query.value("unit").toString()
        });
        lowStockCount++;
    }
    
    report += "----------------------------------------\n";
    report += formatTableRow({"预警物资总数", QString::number(lowStockCount), "", "", ""});
    report += formatReportFooter();
    
    return report;
}

QString ReportManager::generateTransactionReport(const QString &start_date, const QString &end_date)
{
    QString report = formatReportHeader(QString("物资流水报表 - %1 至 %2").arg(start_date, end_date));
    
    QSqlQuery query;
    query.prepare("SELECT t.*, i.item_name, i.area FROM transactions t "
                  "LEFT JOIN items i ON t.item_id = i.item_id "
                  "WHERE t.trans_date BETWEEN ? AND ? ORDER BY t.trans_date DESC, t.trans_id DESC");
    query.addBindValue(start_date);
    query.addBindValue(end_date);
    
    report += formatTableRow({"日期", "操作类型", "物资名称", "作业区", "数量", "操作班组", "备注"});
    report += "----------------------------------------\n";
    
    int totalRecords = 0;
    while (query.next()) {
        report += formatTableRow({
            query.value("trans_date").toString(),
            query.value("trans_type").toString(),
            query.value("item_name").toString(),
            query.value("area").toString(),
            query.value("quantity").toString(),
            query.value("operator").toString(),
            query.value("notes").toString()
        });
        totalRecords++;
    }
    
    report += "----------------------------------------\n";
    report += formatTableRow({"总记录数", QString::number(totalRecords), "", "", "", "", ""});
    report += formatReportFooter();
    
    return report;
}

bool ReportManager::exportToCSV(const QString &data, const QString &filename)
{
    // 创建download目录
    QString currentDir = QDir::currentPath();
    QString downloadDir = currentDir + "/download";
    QDir dir;
    
    if (!dir.exists(downloadDir)) {
        if (!dir.mkpath(downloadDir)) {
            QMessageBox::critical(nullptr, "错误", "无法创建download目录");
            return false;
        }
    }
    
    QString filePath = downloadDir + "/" + filename;
    
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(nullptr, "错误", "无法创建文件: " + file.errorString());
        return false;
    }
    
    // 写入UTF-8 BOM
    QByteArray bom;
    bom.append(0xEF);
    bom.append(0xBB);
    bom.append(0xBF);
    file.write(bom);
    
    // 写入数据
    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << data;
    file.close();
    
    QMessageBox::information(nullptr, "成功", "文件已导出到: " + filePath);
    return true;
}

bool ReportManager::exportItemsToCSV()
{
    QSqlQuery query("SELECT area, box_num, item_name, unit, initial_qty, initial_date, current_stock, alert_threshold FROM items ORDER BY area, item_name");
    
    QString csvData = "作业区,箱号,物品名称,单位,初始数量,初始日期,当前库存,预警阈值\n";
    
    while (query.next()) {
        csvData += QString("%1,%2,%3,%4,%5,%6,%7,%8\n")
                   .arg(query.value(0).toString())
                   .arg(query.value(1).toString())
                   .arg(query.value(2).toString())
                   .arg(query.value(3).toString())
                   .arg(query.value(4).toString())
                   .arg(query.value(5).toString())
                   .arg(query.value(6).toString())
                   .arg(query.value(7).toString());
    }
    
    return exportToCSV(csvData, "物资清单.xls");
}

bool ReportManager::exportTransactionsToCSV(const QString &start_date, const QString &end_date)
{
    QSqlQuery query;
    query.prepare("SELECT t.trans_date, t.trans_type, i.item_name, i.area, t.quantity, t.operator, t.notes "
                  "FROM transactions t LEFT JOIN items i ON t.item_id = i.item_id "
                  "WHERE t.trans_date BETWEEN ? AND ? ORDER BY t.trans_date DESC");
    query.addBindValue(start_date);
    query.addBindValue(end_date);
    
    QString csvData = "日期,操作类型,物资名称,作业区,数量,操作班组,备注\n";
    
    while (query.next()) {
        csvData += QString("%1,%2,%3,%4,%5,%6,%7\n")
                   .arg(query.value(0).toString())
                   .arg(query.value(1).toString())
                   .arg(query.value(2).toString())
                   .arg(query.value(3).toString())
                   .arg(query.value(4).toString())
                   .arg(query.value(5).toString())
                   .arg(query.value(6).toString());
    }
    
    return exportToCSV(csvData, QString("交易记录_%1_%2.xls").arg(start_date, end_date));
}

QMap<QString, int> ReportManager::getMonthlyConsumption(const QString &year, const QString &month)
{
    QMap<QString, int> consumption;
    QSqlQuery query;
    query.prepare("SELECT i.item_name, i.area, i.unit, SUM(t.quantity) as total_qty "
                  "FROM transactions t LEFT JOIN items i ON t.item_id = i.item_id "
                  "WHERE t.trans_type='领用' AND strftime('%Y', t.trans_date)=? AND strftime('%m', t.trans_date)=? "
                  "GROUP BY i.item_id ORDER BY total_qty DESC");
    query.addBindValue(year);
    query.addBindValue(month);
    
    while (query.next()) {
        QString key = query.value("item_name").toString() + "|" + 
                     query.value("area").toString() + "|" + 
                     query.value("unit").toString();
        consumption[key] = query.value("total_qty").toInt();
    }
    
    return consumption;
}

QMap<QString, int> ReportManager::getTeamConsumption(const QString &start_date, const QString &end_date)
{
    QMap<QString, int> teamConsumption;
    QSqlQuery query;
    query.prepare("SELECT t.operator, COUNT(*) as trans_count, SUM(t.quantity) as total_qty "
                  "FROM transactions t WHERE t.trans_type='领用' AND t.trans_date BETWEEN ? AND ? "
                  "GROUP BY t.operator ORDER BY total_qty DESC");
    query.addBindValue(start_date);
    query.addBindValue(end_date);
    
    while (query.next()) {
        QString key = query.value("operator").toString() + "|" + 
                     query.value("trans_count").toString();
        teamConsumption[key] = query.value("total_qty").toInt();
    }
    
    return teamConsumption;
}

QMap<QString, double> ReportManager::getAverageConsumption(const QString &year)
{
    QMap<QString, double> averageConsumption;
    QSqlQuery query;
    query.prepare("SELECT i.item_name, AVG(t.quantity) as avg_qty "
                  "FROM transactions t LEFT JOIN items i ON t.item_id = i.item_id "
                  "WHERE t.trans_type='领用' AND strftime('%Y', t.trans_date)=? "
                  "GROUP BY i.item_id ORDER BY avg_qty DESC");
    query.addBindValue(year);
    
    while (query.next()) {
        averageConsumption[query.value("item_name").toString()] = query.value("avg_qty").toDouble();
    }
    
    return averageConsumption;
}

QString ReportManager::formatReportHeader(const QString &title)
{
    QString header = "========================================\n";
    header += QString("           %1\n").arg(title);
    header += "========================================\n";
    header += QString("生成时间: %1\n").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    header += "========================================\n\n";
    return header;
}

QString ReportManager::formatReportFooter()
{
    QString footer = "\n========================================\n";
    footer += "报表生成完成\n";
    footer += "========================================\n";
    return footer;
}

QString ReportManager::formatTableRow(const QStringList &columns)
{
    QString row;
    for (const QString &col : columns) {
        row += QString("%1\t").arg(col);
    }
    row += "\n";
    return row;
} 