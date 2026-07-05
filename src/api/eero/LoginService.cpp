#include "LoginService.h"

#include "Keychain.h"

#include "api/eero/AuthenticatedRequest.h"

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
  QJsonDocument json;
  QJsonObject body;
  body["login"] = m_login;
  json.setObject(body);

  m_reply = m_networkManager->post(Eero::loginRequest(), json.toJson());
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

  auto kc = new Keychain;
  QObject::connect(kc, &Keychain::keyStored, [this, userToken] { emit loginChanged(userToken); });
  kc->writeKey("userToken", userToken);

  // QSettings settings;
  // settings.setValue("eero/userToken", userToken);
  return true;
}