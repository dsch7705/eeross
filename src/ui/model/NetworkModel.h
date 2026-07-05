#pragma once

#include "Model.h"
#include "Singleton.h"

class NetworkModel;

template <>
struct ModelData<NetworkModel> {
  QString current_network;
};

class NetworkModel : public Model<NetworkModel>, public Singleton<NetworkModel> {
 public:
  explicit NetworkModel(QObject* parent = nullptr) : Model<NetworkModel>(parent) {}
};