#include "Application.h"
#include "Keychain.h"

#include "api/eero/AccountService.h"
#include "api/eero/LoginService.h"

#include "ui/LoginDialog.h"
#include "ui/MainWindow.h"

#include <qt6keychain/keychain.h>
#include <QRegularExpression>
#include <QSettings>
#include <QUuid>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

Application* Application::instance()
{
  return static_cast<Application*>(QApplication::instance());
}

Application::Application(int argc, char** argv) : QApplication(argc, argv)
{
  m_networkManager = QSharedPointer<QNetworkAccessManager>::create();

  // Generate and store a UUID if one does not already exist
  {
    auto kc_r = new Keychain;
    connect(kc_r, &Keychain::keyRestored, [this](auto key, auto value) { m_uuid = value; });

    connect(kc_r, &Keychain::error, [] {
      auto uuid = QUuid::createUuid().toString().replace(QRegularExpression("[{}]"), "").toUpper();

      auto kc_uuid_w = new Keychain;
      kc_uuid_w->writeKey("uuid", uuid);
    });
    kc_r->readKey("uuid");
  }

  // Restore userToken
  {
    auto kc = new Keychain;
    connect(kc, &Keychain::keyRestored, [this](auto key, auto value) {
      m_userToken = value;
      AccountService::instance()->sendRequest();
    });
    kc->readKey("userToken");
  }
  connect(LoginService::instance(), &LoginService::loginChanged, [this](auto token) {
    m_userToken = token;
    AccountService::instance()->sendRequest();
  });
}

MainWindow* Application::showMainWindow(bool minimized)
{
  if (m_mainWindow) {
    m_mainWindow->setWindowState(m_mainWindow->windowState() & ~Qt::WindowMinimized);
    m_mainWindow->raise();
    m_mainWindow->activateWindow();
  }
  else {
    m_mainWindow = new MainWindow;

    if (minimized) {
      m_mainWindow->showMinimized();
    }
    else {
      m_mainWindow->show();
    }
  }

  return m_mainWindow;
}

LoginDialog* Application::showLoginDialog(bool minimized)
{
  if (!m_mainWindow) {
    qCritical() << "Main window has not been created; call showMainWindow() first";
    return nullptr;
  }

  if (m_loginDialog) {
    m_loginDialog->setWindowState(m_mainWindow->windowState() & ~Qt::WindowMinimized);
    m_loginDialog->show();
  }
  else {
    m_loginDialog = new LoginDialog(m_mainWindow);
    emit loginDialogReady();
    if (minimized) {
      m_loginDialog->showMinimized();
    }
    else {
      m_loginDialog->show();
    }
  }

  return m_loginDialog;
}

QSharedPointer<QNetworkAccessManager> Application::networkManager() const
{
  return m_networkManager;
}

void Application::updateLoginStatus(LoginStatus status)
{
  if (m_loginStatus == status)
    return;

  m_loginStatus = status;
  emit loginStatusChanged(status);
}