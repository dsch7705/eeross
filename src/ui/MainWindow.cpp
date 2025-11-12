#include "MainWindow.h"
#include "view/AccountView.h"
#include "view/LoginView.h"

#include "../Application.h"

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

  connect(Application::instance(), &Application::loginValid, [&]() { this->m_centralWidget->setCurrentIndex(1); });

  connect(Application::instance(), &Application::loginInvalid, [&]() { this->m_centralWidget->setCurrentIndex(0); });

  connect(Application::instance(), &Application::loginNoConnection,
          [&]() { this->m_centralWidget->setCurrentIndex(0); });

  connect(Application::instance(), &Application::loginNone, [&]() { this->m_centralWidget->setCurrentIndex(0); });
}