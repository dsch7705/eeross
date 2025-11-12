#pragma once

#include <QApplication>
#include <QSharedPointer>

class QNetworkAccessManager;

class MainWindow;
class LoginDialog;

class Application : public QApplication {
  Q_OBJECT

 public:
  static Application* instance();

  Application(int argc, char** argv);

  MainWindow* showMainWindow(bool minimized);
  LoginDialog* showLoginDialog(bool minimized);

  QSharedPointer<QNetworkAccessManager> networkManager() const;

  bool loggedIn() const { return m_loggedIn; }
  QByteArray userToken() const { return m_userToken; }

 private:
  MainWindow* m_mainWindow = nullptr;
  LoginDialog* m_loginDialog = nullptr;

  QSharedPointer<QNetworkAccessManager> m_networkManager;

  bool m_loggedIn = false;
  // eero API user token
  QByteArray m_userToken;
};