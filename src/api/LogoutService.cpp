#include "LogoutService.h"
#include "../Application.h"

#include "eero/AuthenticatedRequest.h"

#include <QSettings>
#include <QtNetwork/QNetworkAccessManager>

void LogoutService::sendRequest_impl()
{
  QJsonDocument json;
  QJsonObject body;
  QSettings settings;
  body["device_uuid"] = settings.value("eero/uuid").toString();
  json.setObject(body);

  m_reply = m_networkManager->post(Eero::logoutRequest(), json.toJson());
}

bool LogoutService::processReply_impl()
{
  Application::instance()->updateLoginStatus(Application::LoginStatus::LoggedOut);
  return true;
}