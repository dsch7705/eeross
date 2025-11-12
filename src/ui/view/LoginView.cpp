#include "LoginView.h"
#include "ui_LoginView.h"

#include "../../Application.h"

LoginView::LoginView(QWidget* parent) : QWidget(parent), ui(new Ui::LoginView)
{
  ui->setupUi(this);

  connect(ui->loginButton, &QPushButton::pressed, this, &LoginView::onLoginButtonPressed);

  connect(Application::instance(), &Application::loginInvalid, [this]() {
    ui->label->setText("Invalid login! Please login again.");
    ui->loginButton->setVisible(true);
  });

  connect(Application::instance(), &Application::loginNoConnection, [this]() {
    ui->label->setText("Could not connect to eero servers.");
    ui->loginButton->setVisible(false);
  });

  connect(Application::instance(), &Application::loginNone, [this]() {
    ui->label->setText("Not logged in!");
    ui->loginButton->setVisible(true);
  });

  connect(Application::instance(), &Application::loginValid, [this]() {
    ui->label->setText("Login OK!");
    ui->loginButton->setVisible(false);
  });
}

void LoginView::onLoginButtonPressed()
{
  Application::instance()->showLoginDialog(false);
}