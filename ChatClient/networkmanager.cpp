#include "networkmanager.h"

NetworkManager::NetworkManager(QObject *parent)
    : QObject(parent)
{
    thread = new QThread(this);
    socket = new QTcpSocket();
    socket->moveToThread(thread);

    connect(socket, &QTcpSocket::connected, this, &NetworkManager::onConnected, Qt::QueuedConnection);
    connect(socket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected, Qt::QueuedConnection);
    connect(socket, &QTcpSocket::readyRead, this, &NetworkManager::onReadyRead, Qt::QueuedConnection);
    connect(socket, &QTcpSocket::errorOccurred, this, &NetworkManager::onError, Qt::QueuedConnection);

    thread->start();
}

NetworkManager::~NetworkManager()
{
    thread->quit();
    thread->wait();
    delete socket;
}

void NetworkManager::connectToServer(const QString &host, quint16 port)
{
    QMetaObject::invokeMethod(socket, [this, host, port]() {
        socket->connectToHost(host, port);});
}

void NetworkManager::sendData(const QByteArray &data)
{
    qDebug() << "sendData:" << data;
    QMetaObject::invokeMethod(socket, [this, data]() {
        qDebug() << "writing to socket:" << data;
        socket->write(data);});
}

void NetworkManager::disconnect()
{
    QMetaObject::invokeMethod(socket, [this]() {
        socket->disconnectFromHost();});
}

void NetworkManager::onConnected()
{
    emit connected();
}

void NetworkManager::onDisconnected()
{
    emit disconnected();
}

void NetworkManager::onReadyRead()
{
    while (socket->canReadLine())
        emit dataReceived(socket->readLine());
}

void NetworkManager::onError()
{
    emit errorOccurred(socket->errorString());
}

