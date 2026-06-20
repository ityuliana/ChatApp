#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QString>
#include <QStringList>

class Protocol
{
public:
    static QByteArray message(const QString &sender, const QString &text, const QString &time);
    static QByteArray pm(const QString &sender, const QString &receiver, const QString &text);
    static QByteArray users(const QStringList &list);
    static QByteArray system(const QString &text);
    static QByteArray authOk(const QString &username);
    static QByteArray authFail(const QString &reason);
    static QByteArray login(const QString &username, const QString &password);

    static QJsonObject parse(const QByteArray &data);
};

#endif // PROTOCOL_H
