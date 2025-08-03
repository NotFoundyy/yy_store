#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QDir>
#include <QStandardPaths>

class Database : public QObject
{
    Q_OBJECT

public:
    explicit Database(QObject *parent = nullptr);
    ~Database();

    bool initializeDatabase();
    bool createTables();
    bool insertInitialData();
    QSqlDatabase getDatabase() const { return db; }

private:
    QSqlDatabase db;
    bool createItemsTable();
    bool createTransactionsTable();
    bool createTeamsTable();
    bool createConfigTable();
    bool insertDefaultTeams();
    bool insertDefaultConfig();
};

#endif // DATABASE_H 