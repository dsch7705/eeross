#include "LogoutService.h"

#include "Application.h"
#include "Keychain.h"

#include "api/eero/AuthenticatedRequest.h"

#include <QSettings>
#include <QtNetwork/QNetworkAccessManager>

void LogoutService::sendRequest_impl()
{
  QJsonDocument json;
  QJsonObject body;
  body["device_uuid"] = Application::instance()->uuid();
  json.setObject(body);

  m_reply = m_networkManager->post(Eero::logoutRequest(), json.toJson());
}

bool LogoutService::processReply_impl()
{
  auto kc = new Keychain;
  connect(kc, &Keychain::keyDeleted,
          [] { Application::instance()->updateLoginStatus(Application::LoginStatus::LoggedOut); });
  kc->deleteKey("userToken");

  return true;
}