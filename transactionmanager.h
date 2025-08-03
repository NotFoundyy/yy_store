#ifndef TRANSACTIONMANAGER_H
#define TRANSACTIONMANAGER_H

#include <QObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QDate>

struct Transaction {
    int trans_id;
    int item_id;
    QString trans_type;  // "领用" 或 "补充"
    int quantity;
    QString operator_name;
    QString trans_date;
    QString pickup_time;  // 领取时间
    QString notes;
    QString item_name;  // 关联查询用
    QString area;       // 关联查询用
};

class TransactionManager : public QObject
{
    Q_OBJECT

public:
    explicit TransactionManager(QObject *parent = nullptr);

    // 交易记录管理
    bool addTransaction(const Transaction &trans);
    bool updateTransaction(const Transaction &trans);
    bool deleteTransaction(int trans_id);
    Transaction getTransaction(int trans_id);
    QList<Transaction> getAllTransactions();
    QList<Transaction> getTransactionsByItem(int item_id);
    QList<Transaction> getTransactionsByTeam(const QString &team);
    QList<Transaction> getTransactionsByDateRange(const QString &start_date, const QString &end_date);

    // 出入库操作
    bool issueItem(int item_id, int quantity, const QString &operator_name, const QString &notes = "");
    bool replenishItem(int item_id, int quantity, const QString &operator_name, const QString &notes = "");

    // 统计查询
    int getTotalTransactions();
    QMap<QString, int> getTransactionsByType();
    QMap<QString, int> getTransactionsByTeam();
    QMap<QString, int> getTransactionsByMonth(const QString &year);

private:
    Transaction transactionFromQuery(const QSqlQuery &query);
    bool updateItemStock(int item_id, int quantity, const QString &operation);
};

#endif // TRANSACTIONMANAGER_H 