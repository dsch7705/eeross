#include "LoginView.h"
#include "ui_LoginView.h"

#include "../Application.h"

LoginView::LoginView(QWidget* parent) : QWidget(parent), ui(new Ui::LoginView)
{
  ui->setupUi(this);

  connect(ui->loginButton, &QPushButton::pressed, this, &LoginView::onLoginButtonPressed);
}

void LoginView::onLoginButtonPressed()
{
  Application::instance()->showLoginDialog(false);
}