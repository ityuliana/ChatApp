#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QJsonObject>
#include <QJsonArray>
#include "networkmanager.h"

class QListWidgetItem;
namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QString &username, const QString &password, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onConnected();
    void onDisconnected();
    void onDataReceived(const QByteArray &data);
    void onSendMessage();
    void onSearch();
    void onExport();

private:
    void appendMessage(const QString &message);
    void processJson(const QJsonObject &json);

    Ui::MainWindow *ui;
    NetworkManager *network;
    QString nickname;
    QString m_password;
};

#endif // MAINWINDOW_H
