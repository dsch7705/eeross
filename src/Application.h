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
  inline static const QString service_string = "eero-client";

  Application(int argc, char** argv);

  MainWindow* showMainWindow(bool minimized);
  MainWindow* mainWindow() const { return m_mainWindow; }

  LoginDialog* showLoginDialog(bool minimized);
  LoginDialog* loginDialog() const { return m_loginDialog; }

  enum LoginStatus {
    LoggedIn,
    LoggedOut,
    NoConnection,
  };
  LoginStatus loginStatus() const { return m_loginStatus; }

  QSharedPointer<QNetworkAccessManager> networkManager() const;

  const QString& uuid() const { return m_uuid; }
  const QString& userToken() const { return m_userToken; }

 signals:
  void loginDialogReady();

  void loginStatusChanged(LoginStatus status);

 public slots:
  void updateLoginStatus(LoginStatus status);

 private:
  MainWindow* m_mainWindow = nullptr;
  LoginDialog* m_loginDialog = nullptr;

  QSharedPointer<QNetworkAccessManager> m_networkManager;

  LoginStatus m_loginStatus = LoggedOut;

  QString m_uuid;
  QString m_userToken;
};