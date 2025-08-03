#include "teammanager.h"

TeamManager::TeamManager(QObject *parent) : QObject(parent)
{
}

bool TeamManager::addTeam(const QString &team_name)
{
    if (team_name.trimmed().isEmpty()) {
        QMessageBox::warning(nullptr, "警告", "班组名称不能为空");
        return false;
    }

    if (teamExists(team_name)) {
        QMessageBox::warning(nullptr, "警告", "班组名称已存在");
        return false;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO teams (team_name) VALUES (?)");
    query.addBindValue(team_name.trimmed());

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "添加班组失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool TeamManager::updateTeam(int team_id, const QString &team_name)
{
    if (team_name.trimmed().isEmpty()) {
        QMessageBox::warning(nullptr, "警告", "班组名称不能为空");
        return false;
    }

    // 检查新名称是否与其他班组冲突
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM teams WHERE team_name=? AND team_id!=?");
    checkQuery.addBindValue(team_name.trimmed());
    checkQuery.addBindValue(team_id);
    
    if (checkQuery.exec() && checkQuery.next() && checkQuery.value(0).toInt() > 0) {
        QMessageBox::warning(nullptr, "警告", "班组名称已存在");
        return false;
    }

    QSqlQuery query;
    query.prepare("UPDATE teams SET team_name=? WHERE team_id=?");
    query.addBindValue(team_name.trimmed());
    query.addBindValue(team_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "更新班组失败: " + query.lastError().text());
        return false;
    }
    return true;
}

bool TeamManager::deleteTeam(int team_id)
{
    // 检查是否有交易记录使用该班组
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT COUNT(*) FROM transactions WHERE operator IN (SELECT team_name FROM teams WHERE team_id=?)");
    checkQuery.addBindValue(team_id);
    
    if (checkQuery.exec() && checkQuery.next() && checkQuery.value(0).toInt() > 0) {
        QMessageBox::warning(nullptr, "警告", "该班组有交易记录，无法删除");
        return false;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM teams WHERE team_id=?");
    query.addBindValue(team_id);

    if (!query.exec()) {
        QMessageBox::critical(nullptr, "错误", "删除班组失败: " + query.lastError().text());
        return false;
    }
    return true;
}

Team TeamManager::getTeam(int team_id)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM teams WHERE team_id=?");
    query.addBindValue(team_id);

    if (query.exec() && query.next()) {
        return teamFromQuery(query);
    }
    return Team{};
}

QList<Team> TeamManager::getAllTeams()
{
    QList<Team> teams;
    QSqlQuery query("SELECT * FROM teams ORDER BY team_id ASC");

    while (query.next()) {
        teams.append(teamFromQuery(query));
    }
    return teams;
}

QStringList TeamManager::getTeamNames()
{
    QStringList teamNames;
    QSqlQuery query("SELECT team_name FROM teams ORDER BY team_name");

    while (query.next()) {
        teamNames.append(query.value(0).toString());
    }
    return teamNames;
}

int TeamManager::getTotalTeams()
{
    QSqlQuery query("SELECT COUNT(*) FROM teams");
    if (query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

bool TeamManager::teamExists(const QString &team_name)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM teams WHERE team_name=?");
    query.addBindValue(team_name.trimmed());
    
    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

Team TeamManager::teamFromQuery(const QSqlQuery &query)
{
    Team team;
    team.team_id = query.value("team_id").toInt();
    team.team_name = query.value("team_name").toString();
    return team;
} 