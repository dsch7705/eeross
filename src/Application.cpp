#include "Application.h"

#include "api/AccountService.h"

#include "ui/LoginDialog.h"
#include "ui/MainWindow.h"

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

  QSettings settings;
  QString uuid = settings.value("eero/uuid").toString();
  if (uuid.isEmpty()) {
    uuid = QUuid::createUuid().toString();
    uuid.replace(QRegularExpression("[{}]"), "");
    uuid = uuid.toUpper();
    settings.setValue("eero/uuid", uuid);
  }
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

  AccountService::instance()->sendRequest();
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