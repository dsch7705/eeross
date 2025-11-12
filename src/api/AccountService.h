#pragma once

#include "../Singleton.h"
#include "Service.h"

#include "../ui/model/AccountModel.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QtNetwork/QNetworkReply>

class AccountService : public Service, public Singleton<AccountService> {
  Q_OBJECT

 public:
  explicit AccountService(QObject* parent = nullptr);

 public slots:
  void sendRequest() override;

 private:
  bool processReply_impl() override
  {
    QByteArray response = m_reply->readAll();
    QJsonDocument json = QJsonDocument::fromJson(response);

    if (json.isNull()) {
      qCritical() << "Failed to parse json document";
      return false;
    }

    if (!json.isObject()) {
      qCritical() << "Json is not a root object";
      return false;
    }

    QJsonObject rootObj = json.object();
    if (!rootObj.contains("data")) {
      qCritical() << "Json is absent of \"data\"";
      return false;
    }

    // Name
    auto dataObj = rootObj.value("data").toObject();
    if (!dataObj.contains("name")) {
      qCritical() << "Json is absent of \"name\"";
      return false;
    }
    QString name = dataObj.value("name").toString();

    // Phone
    if (!dataObj.contains("phone")) {
      qCritical() << "Json is absent of \"phone\"";
      return false;
    }
    auto phoneObj = dataObj.value("phone").toObject();

    if (!phoneObj.contains("value")) {
      qCritical() << "Json is absent of \"value\"";
      return false;
    }
    QString phone = phoneObj.value("value").toString();

    // Email
    if (!dataObj.contains("email")) {
      qCritical() << "Json is absent of \"email\"";
      return false;
    }
    auto emailObj = dataObj.value("email").toObject();

    if (!emailObj.contains("value")) {
      qCritical() << "Json is absent of \"value\"";
      return false;
    }
    QString email = emailObj.value("value").toString();

    AccountModel::instance()->updateModel(name, phone, email);
    return true;
  }
};