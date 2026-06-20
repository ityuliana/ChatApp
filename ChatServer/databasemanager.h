#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QString>
#include <QList>

struct Message {
    int id;
    QString sender;
    QString receiver;
    QString text;
    QString timestamp;
};

class DatabaseManager
{
public:
    static DatabaseManager& instance();

    bool init();
    bool saveMessage(const QString &sender, const QString &receiver, const QString &text);
    QList<Message> getHistory(int limit = 50);
    bool clearHistory();
    bool registerUser(const QString &username, const QString &password);
    bool authUser(const QString &username, const QString &password);
    bool userExists(const QString &username);

private:
    DatabaseManager() {}
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;
};

#endif // DATABASEMANAGER_H
