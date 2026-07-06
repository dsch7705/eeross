#pragma once

#include "Service.h"

class LoginVerifyService : public Service, public Singleton<LoginVerifyService> {
  Q_OBJECT

 public:
  LoginVerifyService(QObject* parent = nullptr) : Service(parent) {}

  void setPasscode(const QString& passcode);

 private:
  void sendRequest_impl() override;
  bool processReply_impl() override;

  QString m_passcode;
};