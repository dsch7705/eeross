#pragma once

#include "Service.h"

enum class LoginStatus;
class LogoutService : public Service, public Singleton<LogoutService> {
  Q_OBJECT

 private:
  void sendRequest_impl() override;
  bool processReply_impl() override;
};