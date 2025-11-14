#include "MainWindow.h"
#include "view/AccountView.h"
#include "view/LoginView.h"

#include "../Application.h"
#include "LoginDialog.h"

#include <QStackedWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
  resize(800, 600);
  setWindowTitle("eero Client");

  m_centralWidget = new QStackedWidget(this);

  LoginView* loginView = new LoginView;
  AccountView* accountView = new AccountView;
  m_centralWidget->addWidget(loginView);
  m_centralWidget->addWidget(accountView);

  setCentralWidget(m_centralWidget);

  connect(Application::instance(), &Application::loginDialogReady, this, &MainWindow::onLoginDialogReady);

  connect(Application::instance(), &Application::loginStatusChanged, this, &MainWindow::onLoginStatusChanged);
}

void MainWindow::onLoginDialogReady()
{
  connect(Application::instance()->loginDialog(), &LoginDialog::loginSuccess,
          [this]() { this->m_centralWidget->setCurrentIndex(1); });
}

void MainWindow::onLoginStatusChanged(int status)
{
  switch (status) {
    case Application::LoggedIn:
      m_centralWidget->setCurrentIndex(1);
      break;
    case Application::LoggedOut:
    default:
      m_centralWidget->setCurrentIndex(0);
      break;
  }
}