#include "mainwindow.h"
#include "logindialog.h"
#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    LoginDialog login;
    if (login.exec() != QDialog::Accepted)
        return 0;

    QString username = login.username();
    QString password = login.password();

    if (username.isEmpty())
        return 0;

    MainWindow w(username, password);
    w.show();

    return a.exec();
}
