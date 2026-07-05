#include "LoginDialog.h"
#include "ui_LoginDialog.h"

#include "Application.h"

#include "api/eero/LoginService.h"
#include "api/eero/LoginVerifyService.h"
#include "api/eero/PushDeviceService.h"

#include <QIntValidator>
#include <QTimer>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>

LoginDialog::LoginDialog(QWidget* parent) : QDialog(parent), ui(new Ui::LoginDialog)
{
  ui->setupUi(this);
  ui->errorLabel->setVisible(false);

  showVerifyUI(false);

  QIntValidator* intValidator = new QIntValidator(this);
  ui->passcodeLineEdit->setValidator(intValidator);

  connect(ui->sendCodeButton, &QPushButton::pressed, this, &LoginDialog::sendVerificationCode);
  connect(ui->verifyCodeButton, &QPushButton::pressed, this, &LoginDialog::verifyCode);

  connect(ui->userLineEdit, &QLineEdit::textChanged, this, &LoginDialog::onUserLineEditChanged);
  connect(ui->passcodeLineEdit, &QLineEdit::textChanged, this, &LoginDialog::onPasscodeLineEditChanged);

  connect(LoginService::instance(), &LoginService::processingDone, this, &LoginDialog::showVerifyUI);
  connect(LoginVerifyService::instance(), &LoginVerifyService::processingDone, this, &LoginDialog::onVerifyDone);
}

void LoginDialog::sendVerificationCode()
{
  LoginService* service = LoginService::instance();
  service->setLogin(ui->userLineEdit->text());
  service->sendRequest();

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
  LoginVerifyService* service = LoginVerifyService::instance();
  service->setPasscode(ui->passcodeLineEdit->text());
  service->sendRequest();

  ui->verifyCodeButton->setEnabled(false);
  ui->passcodeLineEdit->setEnabled(false);
}

void LoginDialog::onVerifyDone(bool status)
{
  if (status) {
    hide();
    PushDeviceService::instance()->sendRequest();
    emit loginSuccess();
  }
  else {
    ui->errorLabel->setVisible(true);
    ui->verifyCodeButton->setEnabled(true);
    ui->passcodeLineEdit->setEnabled(true);
  }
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

void LoginDialog::showVerifyUI(bool status)
{
  ui->verifyCodeButton->setVisible(status);
  ui->passcodeLineEdit->setVisible(status);
  ui->separator->setVisible(status);
}