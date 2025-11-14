#include "LogoutService.h"
#include "../Application.h"

#include "eero/LogoutRequest.h"

#include <QSettings>
#include <QtNetwork/QNetworkAccessManager>

void LogoutService::sendRequest_impl()
{
  Eero::LogoutRequest req;

  QJsonDocument json;
  QJsonObject body;
  QSettings settings;
  body["device_uuid"] = settings.value("eero/uuid").toString();
  json.setObject(body);

  m_reply = m_networkManager->post(req, json.toJson());
}

bool LogoutService::processReply_impl()
{
  Application::instance()->updateLoginStatus(Application::LoginStatus::LoggedOut);
  return true;
}