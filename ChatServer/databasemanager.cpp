#include "databasemanager.h"

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager inst;
    return inst;
}

bool DatabaseManager::init()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("chat.db");

    if (!db.open()) {
        qDebug() << "Помилка БД:" << db.lastError().text();
        return false;
    }

    QSqlQuery query;
    query.exec(
        "CREATE TABLE IF NOT EXISTS users ("
        "id       INTEGER PRIMARY KEY AUTOINCREMENT,"
        "username TEXT UNIQUE NOT NULL,"
        "password TEXT NOT NULL"
        ")"
        );
    query.exec(
        "CREATE TABLE IF NOT EXISTS messages ("
        "id        INTEGER PRIMARY KEY AUTOINCREMENT,"
        "sender    TEXT NOT NULL,"
        "receiver  TEXT DEFAULT '',"
        "text      TEXT NOT NULL,"
        "timestamp TEXT DEFAULT (datetime('now', 'localtime'))"
        ")");

    qDebug() << "База даних чату ініціалізована";
    return true;
}

bool DatabaseManager::saveMessage(const QString &sender, const QString &receiver, const QString &text)
{
    QSqlQuery query;
    query.prepare("INSERT INTO messages (sender, receiver, text) VALUES (?, ?, ?)");
    query.addBindValue(sender);
    query.addBindValue(receiver);
    query.addBindValue(text);

    if (!query.exec()) {
        qDebug() << "saveMessage error:" << query.lastError().text();
        return false;
    }
    return true;
}

QList<Message> DatabaseManager::getHistory(int limit)
{
    QList<Message> messages;
    QSqlQuery query;
    query.prepare("SELECT * FROM messages WHERE receiver = '' ORDER BY id DESC LIMIT ?");
    query.addBindValue(limit);
    query.exec();

    while (query.next()) {
        Message m;
        m.id = query.value("id").toInt();
        m.sender = query.value("sender").toString();
        m.receiver = query.value("receiver").toString();
        m.text = query.value("text").toString();
        m.timestamp = query.value("timestamp").toString();
        messages.prepend(m);
    }
    return messages;
}

bool DatabaseManager::clearHistory()
{
    QSqlQuery query;
    return query.exec("DELETE FROM messages");
}

bool DatabaseManager::registerUser(const QString &username, const QString &password)
{
    QSqlQuery query;
    query.prepare("INSERT OR IGNORE INTO users (username, password) VALUES (?, ?)");
    query.addBindValue(username);
    query.addBindValue(password);
    return query.exec();
}

bool DatabaseManager::authUser(const QString &username, const QString &password)
{
    QSqlQuery query;
    query.prepare("SELECT id FROM users WHERE username = ? AND password = ?");
    query.addBindValue(username);
    query.addBindValue(password);
    query.exec();
    return query.next();
}

bool DatabaseManager::userExists(const QString &username)
{
    QSqlQuery query;
    query.prepare("SELECT id FROM users WHERE username = ?");
    query.addBindValue(username);
    query.exec();
    return query.next();
}
