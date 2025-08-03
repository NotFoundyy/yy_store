#include "itemmanager.h"

ItemManager::ItemManager(QObject *parent) : QObject(parent)
{
}

bool ItemManager::addItem(const Item &item)
{
    QSqlQuery query;
    query.prepare("INSERT INTO items (area, box_num, item_name, unit, initial_qty, initial_date, current_stock, alert_threshold) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(item.area);
    query.addBindValue(item.box_num);
    query.addBindValue(item.item_name);
    query.addBindValue(item.unit);
    query.addBindValue(item.initial_qty);
    query.addBindValue(item.initial_date);
    query.addBindValue(item.current_stock);
    query.addBindValue(item.alert_threshold);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "添加物资失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool ItemManager::updateItem(const Item &item)
{
    QSqlQuery query;
    query.prepare("UPDATE items SET area=?, box_num=?, item_name=?, unit=?, initial_qty=?, "
                  "initial_date=?, current_stock=?, alert_threshold=? WHERE item_id=?");
    query.addBindValue(item.area);
    query.addBindValue(item.box_num);
    query.addBindValue(item.item_name);
    query.addBindValue(item.unit);
    query.addBindValue(item.initial_qty);
    query.addBindValue(item.initial_date);
    query.addBindValue(item.current_stock);
    query.addBindValue(item.alert_threshold);
    query.addBindValue(item.item_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "更新物资失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool ItemManager::deleteItem(int item_id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM items WHERE item_id=?");
    query.addBindValue(item_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "删除物资失败: " + query.lastError().text());
        return false;
    }
    return true;
}

Item ItemManager::getItem(int item_id)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM items WHERE item_id=?");
    query.addBindValue(item_id);

    if (query.exec() && query.next()) {
        return itemFromQuery(query);
    }
    return Item{};
}

QList<Item> ItemManager::getAllItems()
{
    QList<Item> items;
    QSqlQuery query("SELECT * FROM items ORDER BY item_id ASC");

    while (query.next()) {
        items.append(itemFromQuery(query));
    }
    return items;
}

QList<Item> ItemManager::searchItems(const QString &keyword)
{
    QList<Item> items;
    
    if (keyword.trimmed().isEmpty()) {
        // 如果关键词为空，返回所有物资
        return getAllItems();
    }
    
    QSqlQuery query;
    query.prepare("SELECT * FROM items WHERE "
                  "area LIKE ? OR "
                  "box_num LIKE ? OR "
                  "item_name LIKE ? OR "
                  "unit LIKE ? "
                  "ORDER BY area, item_name");
    
    QString pattern = "%" + keyword.trimmed() + "%";
    query.addBindValue(pattern);
    query.addBindValue(pattern);
    query.addBindValue(pattern);
    query.addBindValue(pattern);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "搜索错误", "搜索物资失败: " + query.lastError().text());
        qDebug() << "SQL错误:" << query.lastError().text();
        return items;
    }

    while (query.next()) {
        items.append(itemFromQuery(query));
    }
    
    qDebug() << "搜索关键词:" << keyword << "找到" << items.size() << "条记录";
    return items;
}

QList<Item> ItemManager::searchItemsByStock(int minStock, int maxStock)
{
    QList<Item> items;
    QSqlQuery query;
    
    if (maxStock == -1) {
        // 只搜索最小库存
        query.prepare("SELECT * FROM items WHERE current_stock >= ? ORDER BY current_stock DESC");
        query.addBindValue(minStock);
    } else {
        // 搜索库存范围
        query.prepare("SELECT * FROM items WHERE current_stock BETWEEN ? AND ? ORDER BY current_stock DESC");
        query.addBindValue(minStock);
        query.addBindValue(maxStock);
    }
    
    if (!query.exec()) {
        QMessageBox::critical(nullptr, "搜索错误", "按库存搜索失败: " + query.lastError().text());
        return items;
    }
    
    while (query.next()) {
        items.append(itemFromQuery(query));
    }
    
    return items;
}

QList<Item> ItemManager::searchItemsByArea(const QString &area)
{
    QList<Item> items;
    QSqlQuery query;
    query.prepare("SELECT * FROM items WHERE area = ? ORDER BY item_name");
    query.addBindValue(area);
    
    if (!query.exec()) {
        QMessageBox::critical(nullptr, "搜索错误", "按作业区搜索失败: " + query.lastError().text());
        return items;
    }
    
    while (query.next()) {
        items.append(itemFromQuery(query));
    }
    
    return items;
}

QList<Item> ItemManager::getLowStockItems()
{
    QList<Item> items;
    QSqlQuery query("SELECT * FROM items WHERE current_stock <= alert_threshold ORDER BY current_stock ASC");

    while (query.next()) {
        items.append(itemFromQuery(query));
    }
    return items;
}

bool ItemManager::updateStock(int item_id, int new_stock)
{
    QSqlQuery query;
    query.prepare("UPDATE items SET current_stock=? WHERE item_id=?");
    query.addBindValue(new_stock);
    query.addBindValue(item_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "更新库存失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool ItemManager::adjustStock(int item_id, int quantity, const QString &reason)
{
    QSqlQuery query;
    query.prepare("UPDATE items SET current_stock=current_stock+? WHERE item_id=?");
    query.addBindValue(quantity);
    query.addBindValue(item_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "调整库存失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool ItemManager::setAlertThreshold(int item_id, int threshold)
{
    QSqlQuery query;
    query.prepare("UPDATE items SET alert_threshold=? WHERE item_id=?");
    query.addBindValue(threshold);
    query.addBindValue(item_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "设置预警阈值失败: " + query.lastError().text());
        return false;
    }
    return true;
}

int ItemManager::getTotalItems()
{
    QSqlQuery query("SELECT COUNT(*) FROM items");
    if (query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

int ItemManager::getLowStockCount()
{
    QSqlQuery query("SELECT COUNT(*) FROM items WHERE current_stock <= alert_threshold");
    if (query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

QMap<QString, int> ItemManager::getStockByArea()
{
    QMap<QString, int> stockByArea;
    QSqlQuery query("SELECT area, SUM(current_stock) FROM items GROUP BY area");

    while (query.next()) {
        stockByArea[query.value(0).toString()] = query.value(1).toInt();
    }
    return stockByArea;
}

Item ItemManager::itemFromQuery(const QSqlQuery &query)
{
    Item item;
    item.item_id = query.value("item_id").toInt();
    item.area = query.value("area").toString();
    item.box_num = query.value("box_num").toString();
    item.item_name = query.value("item_name").toString();
    item.unit = query.value("unit").toString();
    item.initial_qty = query.value("initial_qty").toInt();
    item.initial_date = query.value("initial_date").toString();
    item.current_stock = query.value("current_stock").toInt();
    item.alert_threshold = query.value("alert_threshold").toInt();
    return item;
} 