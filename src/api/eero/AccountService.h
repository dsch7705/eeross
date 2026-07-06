#pragma once

#include "Service.h"

class AccountService : public Service, public Singleton<AccountService> {
  Q_OBJECT

 public:
  AccountService(QObject* parent = nullptr) : Service(parent) {}

 private:
  void sendRequest_impl() override;
  bool processReply_impl() override;

  // The VerifyRequest returns the same JSON as the AccountRequest; let it use this implementation
  friend class LoginVerifyService;
};