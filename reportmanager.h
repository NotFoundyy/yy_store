#ifndef REPORTMANAGER_H
#define REPORTMANAGER_H

#include <QObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QDate>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QStandardPaths>
#include <QDir>

class ReportManager : public QObject
{
    Q_OBJECT

public:
    explicit ReportManager(QObject *parent = nullptr);

    // 报表生成
    QString generateMonthlyConsumptionReport(const QString &year, const QString &month);
    QString generateTeamConsumptionReport(const QString &start_date, const QString &end_date);
    QString generateLowStockReport();
    QString generateTransactionReport(const QString &start_date, const QString &end_date);

    // 数据导出
    bool exportToCSV(const QString &data, const QString &filename);
    bool exportItemsToCSV();
    bool exportTransactionsToCSV(const QString &start_date, const QString &end_date);

    // 统计查询
    QMap<QString, int> getMonthlyConsumption(const QString &year, const QString &month);
    QMap<QString, int> getTeamConsumption(const QString &start_date, const QString &end_date);
    QMap<QString, double> getAverageConsumption(const QString &year);

private:
    QString formatReportHeader(const QString &title);
    QString formatReportFooter();
    QString formatTableRow(const QStringList &columns);
};

#endif // REPORTMANAGER_H 