#pragma once

#include "Service.h"

class PushDeviceService : public Service, public Singleton<PushDeviceService> {
  Q_OBJECT

 public:
  PushDeviceService(QObject* parent = nullptr) : Service(parent) {}

 private:
  void sendRequest_impl() override;
  bool processReply_impl() override;
};