#pragma once

#include "Service.h"

class LoginService : public Service, public Singleton<LoginService> {
  Q_OBJECT

 public:
  LoginService(QObject* parent = nullptr) : Service(parent) {}

  void setLogin(const QString& login);

 signals:
  void loginChanged(const QString& userToken);

 private:
  void sendRequest_impl() override;
  bool processReply_impl() override;

  QString m_login;
};