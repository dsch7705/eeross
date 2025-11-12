#include "LoginDialog.h"
#include "ui_LoginDialog.h"

#include "../Application.h"
#include "../api/eero/AccountRequest.h"

#include <QIntValidator>
#include <QTimer>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>

LoginDialog::LoginDialog(QWidget* parent) : QDialog(parent), ui(new Ui::LoginDialog)
{
  ui->setupUi(this);

  ui->passcodeLineEdit->setVisible(false);
  ui->verifyCodeButton->setVisible(false);
  ui->separator->setVisible(false);

  QIntValidator* intValidator = new QIntValidator(this);
  ui->passcodeLineEdit->setValidator(intValidator);

  connect(ui->sendCodeButton, &QPushButton::pressed, this, &LoginDialog::sendVerificationCode);
  connect(ui->verifyCodeButton, &QPushButton::pressed, this, &LoginDialog::verifyCode);

  connect(ui->userLineEdit, &QLineEdit::textChanged, this, &LoginDialog::onUserLineEditChanged);
  connect(ui->passcodeLineEdit, &QLineEdit::textChanged, this, &LoginDialog::onPasscodeLineEditChanged);
}

void LoginDialog::sendVerificationCode()
{
  // TODO: api request
  ui->passcodeLineEdit->setVisible(true);
  ui->verifyCodeButton->setVisible(true);
  ui->separator->setVisible(true);

  ui->sendCodeButton->setText("Resend code");
  ui->sendCodeButton->setEnabled(false);
  ui->userLineEdit->setEnabled(false);

  QTimer::singleShot(15000, [this]() {
    this->ui->sendCodeButton->setEnabled(true);
    this->ui->userLineEdit->setEnabled(true);
  });
}

void LoginDialog::verifyCode()
{
  auto networkManager = Application::instance()->networkManager();
  Eero::AccountRequest req;

  QNetworkReply* reply = networkManager->get(req);
  connect(reply, &QNetworkReply::finished, [reply]() {
    if (reply->error() == QNetworkReply::NoError) {
      QByteArray response = reply->readAll();
      qDebug() << response;
    }
    else {
      qDebug() << reply->errorString();
    }
    reply->deleteLater();
  });
}

void LoginDialog::onUserLineEditChanged()
{
  if (ui->userLineEdit->text().isEmpty()) {
    ui->sendCodeButton->setEnabled(false);
  }
  else {
    ui->sendCodeButton->setEnabled(true);
  }
}

void LoginDialog::onPasscodeLineEditChanged()
{
  if (ui->passcodeLineEdit->text().size() != ui->passcodeLineEdit->maxLength()) {
    ui->verifyCodeButton->setEnabled(false);
  }
  else {
    ui->verifyCodeButton->setEnabled(true);
  }
}