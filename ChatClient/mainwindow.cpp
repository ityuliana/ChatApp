#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "protocol.h"
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMessageBox>
#include <QLabel>
#include <QTimer>

MainWindow::MainWindow(const QString &username, const QString &password, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow),
    nickname(username), m_password(password)
{
    ui->setupUi(this);
    setWindowTitle("ChatClient — " + nickname);

    network = new NetworkManager(this);

    connect(network, &NetworkManager::connected, this, &MainWindow::onConnected);
    connect(network, &NetworkManager::disconnected, this, &MainWindow::onDisconnected);
    connect(network, &NetworkManager::errorOccurred,  this, [this](const QString &err) {appendMessage("❌ Помилка: " + err); });
    connect(network, &NetworkManager::dataReceived, this, &MainWindow::onDataReceived);
    connect(ui->btnSend, &QPushButton::clicked, this, &MainWindow::onSendMessage);
    connect(ui->messageEdit, &QLineEdit::returnPressed, this, &MainWindow::onSendMessage);
    connect(ui->btnSearch, &QPushButton::clicked, this, &MainWindow::onSearch);
    connect(ui->searchEdit, &QLineEdit::returnPressed, this, &MainWindow::onSearch);
    connect(ui->btnExport, &QPushButton::clicked, this, &MainWindow::onExport);

    network->connectToServer("10.13.178.127", 12345);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onConnected()
{
    network->sendData(Protocol::login(nickname, m_password));
}

void MainWindow::onDisconnected()
{
    appendMessage("❌ Відключено від сервера");
}

void MainWindow::onDataReceived(const QByteArray &data)
{
    QJsonObject json = Protocol::parse(data);
    if (!json.isEmpty())
        processJson(json);
}

void MainWindow::processJson(const QJsonObject &json)
{
    QString type = json["type"].toString();

    if (type == "auth_ok") {
        QString name = json["username"].toString();

        QLabel *welcome = new QLabel("👋 Ласкаво просимо, " + name + "!", this);
        welcome->setStyleSheet(
            "background-color: #43a047;"
            "color: white;"
            "font-size: 14px;"
            "font-weight: bold;"
            "padding: 10px;"
            "border-radius: 8px;"
            );
        welcome->setAlignment(Qt::AlignCenter);
        welcome->resize(400, 50);
        int x = (this->width() - welcome->width()) / 2;
        int y = (this->height() - welcome->height()) / 2;
        welcome->move(x, y);
        welcome->raise();
        welcome->show();
        QTimer::singleShot(3000, welcome, &QLabel::deleteLater);

        appendMessage("✅ Підключено як " + name);
        return;
    }

    if (type == "auth_fail") {
        QMessageBox::warning(this, "Помилка входу", json["reason"].toString());
        network->disconnect();
        close();
        return;
    }

    if (type == "message") {
        QString sender = json["sender"].toString();
        QString text = json["text"].toString();
        QString time = json["time"].toString();
        appendMessage(QString("[%1] %2: %3").arg(time).arg(sender).arg(text));
        return;
    }

    if (type == "pm") {
        QString sender = json["sender"].toString();
        QString receiver = json["receiver"].toString();
        QString text = json["text"].toString();
        QString time = json["time"].toString();
        if (sender == nickname)
            appendMessage(QString("[%1] [PM до %2]: %3").arg(time).arg(receiver).arg(text));
        else
            appendMessage(QString("[%1] [PM від %2]: %3").arg(time).arg(sender).arg(text));
        return;
    }

    if (type == "users") {
        ui->userList->clear();
        QJsonArray list = json["list"].toArray();
        for (const auto &user : list)
            ui->userList->addItem("🟢 " + user.toString());
        return;
    }

    if (type == "system") {
        appendMessage("ℹ️ " + json["text"].toString());
        return;
    }
}

void MainWindow::onSendMessage()
{
    QString text = ui->messageEdit->text().trimmed();
    if (text.isEmpty()) return;

    if (text.startsWith("/pm ")) {
        QStringList parts = text.mid(4).split(" ");
        QString receiver = parts.first();
        QString pmText = parts.mid(1).join(" ");
        network->sendData(Protocol::pm(nickname, receiver, pmText));

    } else {
        network->sendData(Protocol::message(nickname, text, ""));
    }

    ui->messageEdit->clear();
}

void MainWindow::appendMessage(const QString &message)
{
    ui->chatList->addItem(message);
    ui->chatList->scrollToBottom();
}

void MainWindow::onSearch()
{
    QString query = ui->searchEdit->text().trimmed().toLower();
    if (query.isEmpty()) return;

    for (int i = 0; i < ui->chatList->count(); i++) {
        if (ui->chatList->item(i)->text().toLower().contains(query)) {
            ui->chatList->setCurrentRow(i);
            ui->chatList->scrollToItem(ui->chatList->item(i));
            break;
        }
    }
}

void MainWindow::onExport()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Експорт історії", "", "Text files (*.txt)");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (int i = 0; i < ui->chatList->count(); i++)
            out << ui->chatList->item(i)->text() << "\n";
    }
    appendMessage("✅ Експорт збережено: " + fileName);
}
