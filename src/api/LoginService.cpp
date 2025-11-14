#include "LoginService.h"

#include "eero/LoginRequest.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QSettings>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>

void LoginService::setLogin(const QString& login)
{
  m_login = login;
}

void LoginService::sendRequest_impl()
{
  Eero::LoginRequest req;

  QJsonDocument json;
  QJsonObject body;
  body["login"] = m_login;
  json.setObject(body);

  m_reply = m_networkManager->post(req, json.toJson());
}

bool LoginService::processReply_impl()
{
  if (!m_replyJson.contains("data")) {
    qCritical() << jsonAbsentOf("data");
    return false;
  }
  QJsonObject dataObj = m_replyJson.value("data").toObject();

  if (!dataObj.contains("user_token")) {
    qCritical() << jsonAbsentOf("user_token");
    return false;
  }
  QString userToken = dataObj.value("user_token").toString();

  QSettings settings;
  settings.setValue("eero/userToken", userToken);
  return true;
}