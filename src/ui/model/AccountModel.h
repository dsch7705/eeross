#pragma once

#include "../../Singleton.h"

#include "Model.h"

class AccountModel : public Model, public Singleton<AccountModel> {
  Q_OBJECT
  friend class Singleton<AccountModel>;

 public:
  explicit AccountModel(QObject* parent = nullptr);

  void updateModel(const QString& name, const QString& phone, const QString& email);

  QString name() const { return m_name; }
  QString phone() const { return m_phone; }
  QString email() const { return m_email; }

 private:
  QString m_name;
  QString m_phone;
  QString m_email;
};