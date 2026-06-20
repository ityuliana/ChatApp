#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QTcpSocket>
#include <QList>
#include <QMap>

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onNewConnection();
    void onClientDisconnected();
    void onMessageReceived();

private:
    void broadcastAll(const QByteArray &data);
    void broadcastUserList();
    void log(const QString &text);

    Ui::MainWindow *ui;
    QTcpServer *server;
    QList<QTcpSocket*> clients;
    QMap<QTcpSocket*, QString> clientNames;
};

#endif // MAINWINDOW_H
