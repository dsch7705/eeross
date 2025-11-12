#include "Application.h"
#include "api/eero/AccountRequest.h"

#include "ui/LoginDialog.h"
#include "ui/MainWindow.h"
#include "ui/model/AccountModel.h"

#include <QSettings>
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

  loginCheck();
  AccountModel::instance()->updateModel("Dylan", "", "");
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
    m_loginDialog->raise();
    m_loginDialog->activateWindow();
  }
  else {
    m_loginDialog = new LoginDialog(m_mainWindow);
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

void Application::loginCheck()
{
  QSettings settings;
  QByteArray userToken = settings.value("eero/userToken", "").toByteArray();
  if (userToken.isEmpty()) {
    emit loginNone();
    return;
  }

  Eero::AccountRequest req;
  QNetworkReply* reply = m_networkManager->get(req);

  connect(reply, &QNetworkReply::finished, [reply, this]() {
    if (reply->error() == QNetworkReply::NoError) {
      emit loginValid();
    }
    else if (reply->error() == QNetworkReply::AuthenticationRequiredError) {
      emit loginInvalid();
    }
    else {
      emit loginNoConnection();
    }

    reply->deleteLater();
  });
}