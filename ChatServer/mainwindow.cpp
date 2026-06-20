#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "databasemanager.h"
#include "protocol.h"
#include <QTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("ChatServer");

    DatabaseManager::instance().init();

    server = new QTcpServer(this);

    if (!server->listen(QHostAddress::Any, 12345)) {
        log("Помилка запуску сервера: " + server->errorString());
        return;
    }

    log("Сервер запущено на порту 12345");
    connect(server, &QTcpServer::newConnection, this, &MainWindow::onNewConnection);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onNewConnection()
{
    QTcpSocket *client = server->nextPendingConnection();
    clients.append(client);

    connect(client, &QTcpSocket::readyRead, this, &MainWindow::onMessageReceived);
    connect(client, &QTcpSocket::disconnected, this, &MainWindow::onClientDisconnected);

    log(QString("Новий клієнт підключився: %1").arg(client->peerAddress().toString()));
}

void MainWindow::onClientDisconnected()
{
    QTcpSocket *client = qobject_cast<QTcpSocket*>(sender());
    if (!client) return;

    QString name = clientNames.value(client, "невідомий");
    log(QString("Клієнт відключився: %1").arg(name));

    clients.removeAll(client);
    clientNames.remove(client);

    broadcastAll(Protocol::system(name + " покинув(-ла) чат"));
    broadcastUserList();
    client->deleteLater();
}

void MainWindow::onMessageReceived()
{
    QTcpSocket *client = qobject_cast<QTcpSocket*>(sender());
    if (!client) return;

    while (client->canReadLine()) {
        QByteArray data = client->readLine();
        QJsonObject json = Protocol::parse(data);
        if (json.isEmpty()) continue;

        QString type = json["type"].toString();

        if (type == "login") {
            QString username = json["username"].toString();
            QString password = json["password"].toString();

            if (username.isEmpty()) {
                client->write(Protocol::authFail("Порожній нікнейм"));
                continue;
            }
            if (clientNames.values().contains(username)) {
                client->write(Protocol::authFail("Користувач вже онлайн"));
                continue;
            }
            if (!DatabaseManager::instance().userExists(username)) {
                DatabaseManager::instance().registerUser(username, password);
                log(QString("%1 зареєстрований").arg(username));
            } else {
                if (!DatabaseManager::instance().authUser(username, password)) {
                    client->write(Protocol::authFail("Невірний пароль"));
                    continue;
                }
            }

            clientNames[client] = username;
            client->write(Protocol::authOk(username));
            log(QString("%1 підключився").arg(username));

            QList<Message> history = DatabaseManager::instance().getHistory(10);
            for (const Message &m : history)
                client->write(Protocol::message(m.sender, m.text, m.timestamp));

            broadcastAll(Protocol::system(username + " приєднався(-лася) до чату"));
            broadcastUserList();
            continue;
        }

        if (type == "message") {
            QString sender = clientNames.value(client);
            QString text = json["text"].toString();
            QString time = QTime::currentTime().toString("hh:mm");

            DatabaseManager::instance().saveMessage(sender, "", text);
            log(QString("%1: %2").arg(sender).arg(text));
            broadcastAll(Protocol::message(sender, text, time));
            continue;
        }

        if (type == "pm") {
            QString sender = clientNames.value(client);
            QString receiver = json["receiver"].toString();
            QString text = json["text"].toString();

            DatabaseManager::instance().saveMessage(sender, receiver, text);

            for (auto it = clientNames.begin(); it != clientNames.end(); ++it) {
                if (it.value() == receiver) {
                    it.key()->write(Protocol::pm(sender, receiver, text));
                    break;
                }
            }
            client->write(Protocol::pm(sender, receiver, text));
            continue;
        }

    }
}

void MainWindow::broadcastAll(const QByteArray &data)
{
    for (QTcpSocket *client : clients)
        client->write(data);
}

void MainWindow::broadcastUserList()
{
    QStringList names = clientNames.values();
    QByteArray data = Protocol::users(names);
    for (QTcpSocket *client : clients)
        client->write(data);
}

void MainWindow::log(const QString &text)
{
    ui->logList->addItem(text);
    ui->logList->scrollToBottom();
}
