#ifndef TEAMMANAGER_H
#define TEAMMANAGER_H

#include <QObject>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>

struct Team {
    int team_id;
    QString team_name;
};

class TeamManager : public QObject
{
    Q_OBJECT

public:
    explicit TeamManager(QObject *parent = nullptr);

    // 班组管理
    bool addTeam(const QString &team_name);
    bool updateTeam(int team_id, const QString &team_name);
    bool deleteTeam(int team_id);
    Team getTeam(int team_id);
    QList<Team> getAllTeams();
    QStringList getTeamNames();

    // 统计查询
    int getTotalTeams();
    bool teamExists(const QString &team_name);

private:
    Team teamFromQuery(const QSqlQuery &query);
};

#endif // TEAMMANAGER_H 