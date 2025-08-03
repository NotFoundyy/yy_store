#include "transactionmanager.h"
#include <QDateTime>

TransactionManager::TransactionManager(QObject *parent) : QObject(parent)
{
}

bool TransactionManager::addTransaction(const Transaction &trans)
{
    QSqlQuery query;
    query.prepare("INSERT INTO transactions (item_id, trans_type, quantity, operator, trans_date, pickup_time, notes) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(trans.item_id);
    query.addBindValue(trans.trans_type);
    query.addBindValue(trans.quantity);
    query.addBindValue(trans.operator_name);
    query.addBindValue(trans.trans_date);
    query.addBindValue(trans.pickup_time);
    query.addBindValue(trans.notes);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "添加交易记录失败: " + query.lastError().text());
        return false;
    }

    // 更新库存
    int stock_change = (trans.trans_type == "领用") ? -trans.quantity : trans.quantity;
    return updateItemStock(trans.item_id, stock_change, trans.trans_type);
}

bool TransactionManager::updateTransaction(const Transaction &trans)
{
    QSqlQuery query;
    query.prepare("UPDATE transactions SET item_id=?, trans_type=?, quantity=?, operator=?, trans_date=?, pickup_time=?, notes=? "
                  "WHERE trans_id=?");
    query.addBindValue(trans.item_id);
    query.addBindValue(trans.trans_type);
    query.addBindValue(trans.quantity);
    query.addBindValue(trans.operator_name);
    query.addBindValue(trans.trans_date);
    query.addBindValue(trans.pickup_time);
    query.addBindValue(trans.notes);
    query.addBindValue(trans.trans_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "更新交易记录失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool TransactionManager::deleteTransaction(int trans_id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM transactions WHERE trans_id=?");
    query.addBindValue(trans_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "删除交易记录失败: " + query.lastError().text());
        return false;
    }
    return true;
}

Transaction TransactionManager::getTransaction(int trans_id)
{
    QSqlQuery query;
    query.prepare("SELECT t.*, i.item_name, i.area FROM transactions t "
                  "LEFT JOIN items i ON t.item_id = i.item_id WHERE t.trans_id=?");
    query.addBindValue(trans_id);

    if (query.exec() && query.next()) {
        return transactionFromQuery(query);
    }
    return Transaction{};
}

QList<Transaction> TransactionManager::getAllTransactions()
{
    QList<Transaction> transactions;
    QSqlQuery query("SELECT t.*, i.item_name, i.area FROM transactions t "
                    "LEFT JOIN items i ON t.item_id = i.item_id ORDER BY t.trans_id ASC");

    while (query.next()) {
        transactions.append(transactionFromQuery(query));
    }
    return transactions;
}

QList<Transaction> TransactionManager::getTransactionsByItem(int item_id)
{
    QList<Transaction> transactions;
    QSqlQuery query;
    query.prepare("SELECT t.*, i.item_name, i.area FROM transactions t "
                  "LEFT JOIN items i ON t.item_id = i.item_id WHERE t.item_id=? ORDER BY t.trans_date DESC");
    query.addBindValue(item_id);

    while (query.next()) {
        transactions.append(transactionFromQuery(query));
    }
    return transactions;
}

QList<Transaction> TransactionManager::getTransactionsByTeam(const QString &team)
{
    QList<Transaction> transactions;
    QSqlQuery query;
    query.prepare("SELECT t.*, i.item_name, i.area FROM transactions t "
                  "LEFT JOIN items i ON t.item_id = i.item_id WHERE t.operator=? ORDER BY t.trans_date DESC");
    query.addBindValue(team);

    while (query.next()) {
        transactions.append(transactionFromQuery(query));
    }
    return transactions;
}

QList<Transaction> TransactionManager::getTransactionsByDateRange(const QString &start_date, const QString &end_date)
{
    QList<Transaction> transactions;
    QSqlQuery query;
    query.prepare("SELECT t.*, i.item_name, i.area FROM transactions t "
                  "LEFT JOIN items i ON t.item_id = i.item_id WHERE t.trans_date BETWEEN ? AND ? ORDER BY t.trans_date DESC");
    query.addBindValue(start_date);
    query.addBindValue(end_date);

    while (query.next()) {
        transactions.append(transactionFromQuery(query));
    }
    return transactions;
}

bool TransactionManager::issueItem(int item_id, int quantity, const QString &operator_name, const QString &notes)
{
    // 检查库存是否足够
    QSqlQuery query;
    query.prepare("SELECT current_stock FROM items WHERE item_id=?");
    query.addBindValue(item_id);
    
    if (!query.exec() || !query.next()) {
        QMessageBox::critical(nullptr, "错误", "查询库存失败");
        return false;
    }
    
    int current_stock = query.value(0).toInt();
    if (current_stock < quantity) {
        QMessageBox::warning(nullptr, "警告", "库存不足，当前库存: " + QString::number(current_stock));
        return false;
    }

    Transaction trans;
    trans.item_id = item_id;
    trans.trans_type = "领用";
    trans.quantity = quantity;
    trans.operator_name = operator_name;
    trans.trans_date = QDate::currentDate().toString("yyyy-MM-dd");
    trans.pickup_time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    trans.notes = notes;

    return addTransaction(trans);
}

bool TransactionManager::replenishItem(int item_id, int quantity, const QString &operator_name, const QString &notes)
{
    Transaction trans;
    trans.item_id = item_id;
    trans.trans_type = "补充";
    trans.quantity = quantity;
    trans.operator_name = operator_name;
    trans.trans_date = QDate::currentDate().toString("yyyy-MM-dd");
    trans.notes = notes;

    return addTransaction(trans);
}

int TransactionManager::getTotalTransactions()
{
    QSqlQuery query("SELECT COUNT(*) FROM transactions");
    if (query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

QMap<QString, int> TransactionManager::getTransactionsByType()
{
    QMap<QString, int> result;
    QSqlQuery query("SELECT trans_type, COUNT(*) FROM transactions GROUP BY trans_type");

    while (query.next()) {
        result[query.value(0).toString()] = query.value(1).toInt();
    }
    return result;
}

QMap<QString, int> TransactionManager::getTransactionsByTeam()
{
    QMap<QString, int> result;
    QSqlQuery query("SELECT operator, COUNT(*) FROM transactions GROUP BY operator");

    while (query.next()) {
        result[query.value(0).toString()] = query.value(1).toInt();
    }
    return result;
}

QMap<QString, int> TransactionManager::getTransactionsByMonth(const QString &year)
{
    QMap<QString, int> result;
    QSqlQuery query;
    query.prepare("SELECT strftime('%m', trans_date) as month, COUNT(*) FROM transactions "
                  "WHERE strftime('%Y', trans_date) = ? GROUP BY month ORDER BY month");
    query.addBindValue(year);

    while (query.next()) {
        result[query.value(0).toString()] = query.value(1).toInt();
    }
    return result;
}

Transaction TransactionManager::transactionFromQuery(const QSqlQuery &query)
{
    Transaction trans;
    trans.trans_id = query.value("trans_id").toInt();
    trans.item_id = query.value("item_id").toInt();
    trans.trans_type = query.value("trans_type").toString();
    trans.quantity = query.value("quantity").toInt();
    trans.operator_name = query.value("operator").toString();
    trans.trans_date = query.value("trans_date").toString();
    trans.pickup_time = query.value("pickup_time").toString();
    trans.notes = query.value("notes").toString();
    trans.item_name = query.value("item_name").toString();
    trans.area = query.value("area").toString();
    return trans;
}

bool TransactionManager::updateItemStock(int item_id, int quantity, const QString &operation)
{
    QSqlQuery query;
    query.prepare("UPDATE items SET current_stock=current_stock+? WHERE item_id=?");
    query.addBindValue(quantity);
    query.addBindValue(item_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "更新库存失败: " + query.lastError().text());
        return false;
    }
    return true;
} 