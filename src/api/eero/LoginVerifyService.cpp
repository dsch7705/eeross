#include "LoginVerifyService.h"
#include "AccountService.h"

#include "api/eero/AuthenticatedRequest.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>

void LoginVerifyService::setPasscode(const QString& passcode)
{
  m_passcode = passcode;
}

void LoginVerifyService::sendRequest_impl()
{
  QJsonDocument json;
  QJsonObject body;
  body["code"] = m_passcode;
  json.setObject(body);

  m_reply = m_networkManager->post(Eero::loginVerifyRequest(), json.toJson());
}

bool LoginVerifyService::processReply_impl()
{
  AccountService::instance()->m_replyJson = m_replyJson;
  return AccountService::instance()->processReply_impl();
}