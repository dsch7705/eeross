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

 signals:
  void loginValid();
  void loginInvalid();
  void loginNoConnection();
  void loginNone();

 public slots:
  void loginCheck();

 private:
  MainWindow* m_mainWindow = nullptr;
  LoginDialog* m_loginDialog = nullptr;

  QSharedPointer<QNetworkAccessManager> m_networkManager;
};