#include "protocol.h"
#include <QTime>

static QByteArray toJson(const QJsonObject &obj)
{
    return QJsonDocument(obj).toJson(QJsonDocument::Compact) + "\n";
}

QByteArray Protocol::message(const QString &sender, const QString &text, const QString &time)
{
    QJsonObject obj;
    obj["type"] = "message";
    obj["sender"] = sender;
    obj["text"] = text;
    obj["time"] = time.isEmpty() ? QTime::currentTime().toString("hh:mm") : time;
    return toJson(obj);
}

QByteArray Protocol::pm(const QString &sender, const QString &receiver, const QString &text)
{
    QJsonObject obj;
    obj["type"] = "pm";
    obj["sender"] = sender;
    obj["receiver"] = receiver;
    obj["text"] = text;
    obj["time"] = QTime::currentTime().toString("hh:mm");
    return toJson(obj);
}

QByteArray Protocol::users(const QStringList &list)
{
    QJsonObject obj;
    obj["type"] = "users";
    obj["list"] = QJsonArray::fromStringList(list);
    return toJson(obj);
}

QByteArray Protocol::system(const QString &text)
{
    QJsonObject obj;
    obj["type"] = "system";
    obj["text"] = text;
    return toJson(obj);
}

QByteArray Protocol::authOk(const QString &username)
{
    QJsonObject obj;
    obj["type"]     = "auth_ok";
    obj["username"] = username;
    return toJson(obj);
}

QByteArray Protocol::authFail(const QString &reason)
{
    QJsonObject obj;
    obj["type"] = "auth_fail";
    obj["reason"] = reason;
    return toJson(obj);
}

QByteArray Protocol::login(const QString &username, const QString &password)
{
    QJsonObject obj;
    obj["type"] = "login";
    obj["username"] = username;
    obj["password"] = password;
    return toJson(obj);
}

QJsonObject Protocol::parse(const QByteArray &data)
{
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject())
        return QJsonObject();
    return doc.object();
}
