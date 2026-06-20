#include "logindialog.h"
#include "ui_logindialog.h"
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QMessageBox>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::LoginDialog)
{
    ui->setupUi(this);

    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(ui->welcomeLabel);
    ui->welcomeLabel->setGraphicsEffect(effect);
    QPropertyAnimation *anim = new QPropertyAnimation(effect, "opacity", this);
    anim->setDuration(1500);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::InOutQuad);
    anim->start(QAbstractAnimation::DeleteWhenStopped);

    setWindowTitle("Вхід до чату");
    ui->loginEdit->setPlaceholderText("Введіть нікнейм...");
    ui->passwordEdit->setPlaceholderText("Введіть пароль...");

    ui->buttonBox->disconnect();
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &LoginDialog::onAccepted);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

QString LoginDialog::username() const
{
    return ui->loginEdit->text().trimmed();
}

QString LoginDialog::password() const
{
    return ui->passwordEdit->text();
}

void LoginDialog::onAccepted()
{
    QString login = ui->loginEdit->text().trimmed();
    QString password = ui->passwordEdit->text();

    if (login.isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Логін не може бути порожнім!");
        return;
    }

    if (password.isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Пароль не може бути порожнім!");
        return;
    }

    if (password.length() < 6) {
        QMessageBox::warning(this, "Помилка", "Пароль повинен містити не менше 6 символів!");
        return;
    }

    accept();
}
