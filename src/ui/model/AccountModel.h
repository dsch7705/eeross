#pragma once

#include "Model.h"
#include "Singleton.h"

class AccountModel;

template <>
struct ModelData<AccountModel> {
  QString name;
  QString phone;
  QString email;
};

class AccountModel : public Model<AccountModel>, public Singleton<AccountModel> {
 public:
  explicit AccountModel(QObject* parent = nullptr) : Model<AccountModel>(parent) {}
};