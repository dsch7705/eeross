#pragma once

#include "Service.h"

class NetworkService : public Service, public Singleton<NetworkService> {
  Q_OBJECT

 public:
  explicit NetworkService(QObject* parent = nullptr);

 private:
  void sendRequest_impl() override;
  bool processReply_impl() override;
};