#ifndef ITEMMANAGER_H
#define ITEMMANAGER_H

#include <QObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QDate>

struct Item {
    int item_id;
    QString area;
    QString box_num;
    QString item_name;
    QString unit;
    int initial_qty;
    QString initial_date;
    int current_stock;
    int alert_threshold;
};

class ItemManager : public QObject
{
    Q_OBJECT

public:
    explicit ItemManager(QObject *parent = nullptr);

    // 物资管理
    bool addItem(const Item &item);
    bool updateItem(const Item &item);
    bool deleteItem(int item_id);
    Item getItem(int item_id);
    QList<Item> getAllItems();
    QList<Item> searchItems(const QString &keyword);
    QList<Item> searchItemsByStock(int minStock, int maxStock = -1);
    QList<Item> searchItemsByArea(const QString &area);
    QList<Item> getLowStockItems();

    // 库存管理
    bool updateStock(int item_id, int new_stock);
    bool adjustStock(int item_id, int quantity, const QString &reason);
    bool setAlertThreshold(int item_id, int threshold);

    // 统计查询
    int getTotalItems();
    int getLowStockCount();
    QMap<QString, int> getStockByArea();

private:
    Item itemFromQuery(const QSqlQuery &query);
};

#endif // ITEMMANAGER_H 