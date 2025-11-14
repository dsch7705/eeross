#include "LoginView.h"
#include "ui_LoginView.h"

#include "../../Application.h"

LoginView::LoginView(QWidget* parent) : QWidget(parent), ui(new Ui::LoginView)
{
  ui->setupUi(this);

  connect(ui->loginButton, &QPushButton::pressed, this, &LoginView::onLoginButtonPressed);
}

void LoginView::onLoginButtonPressed()
{
  Application::instance()->showLoginDialog(false);
}

void LoginView::onLoginStatusChanged(int status)
{
  switch (status) {
    case Application::LoggedOut:
    default:
      ui->label->setText("Not logged in!");
      break;
    case Application::NoConnection:
      ui->label->setText("Could not reach eero servers!");
      break;
  }
}