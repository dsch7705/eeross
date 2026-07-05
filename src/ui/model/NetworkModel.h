#pragma once

#include "Model.h"
#include "Singleton.h"

class NetworkModel;

template <>
struct ModelData<NetworkModel> {
  std::vector<std::pair<QString, QString>> name_endpoint_pairs;
};

class NetworkModel : public Model<NetworkModel> {
 public:
  explicit NetworkModel(QObject* parent = nullptr) : Model<NetworkModel>(parent) {}
};