#include "AccountModel.h"

#include <QObject>

AccountModel::AccountModel(QObject* parent) : Model(parent) {}

void AccountModel::updateModel(const QString& name, const QString& phone, const QString& email)
{
  m_name = name;
  m_phone = phone;
  m_email = email;

  emit modelChanged();
}