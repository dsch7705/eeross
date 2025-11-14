#include "LoginView.h"
#include "ui_LoginView.h"

#include "../../Application.h"
#include "../../api/AccountService.h"

LoginView::LoginView(QWidget* parent) : QWidget(parent), ui(new Ui::LoginView)
{
  ui->setupUi(this);

  connect(ui->loginButton, &QPushButton::pressed, this, &LoginView::onLoginButtonPressed);

  connect(AccountService::instance(), &AccountService::requestSent, this, &LoginView::onAccountServiceStarted);
  connect(AccountService::instance(), &AccountService::processingDone, this, &LoginView::onAccountServiceFinished);
}

void LoginView::onLoginButtonPressed()
{
  Application::instance()->showLoginDialog(false);
}

void LoginView::onAccountServiceStarted()
{
  ui->label->setText("Checking credentials...");
  ui->loginButton->setVisible(false);
}
void LoginView::onAccountServiceFinished()
{
  auto status = Application::instance()->loginStatus();
  switch (status) {
    case Application::LoggedIn:
      ui->label->setText("Logged in!");
      break;
    case Application::LoggedOut:
      ui->label->setText("Not logged in!");
      ui->loginButton->setVisible(true);
      break;
    case Application::NoConnection:
      ui->label->setText("Could not reach eero servers!");
      ui->loginButton->setVisible(true);
      break;
  }
}