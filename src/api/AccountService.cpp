#include "AccountService.h"
#include "../Application.h"

#include "eero/AccountRequest.h"

#include "../ui/model/AccountModel.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>

void AccountService::sendRequest_impl()
{
  Eero::AccountRequest req;
  m_reply = m_networkManager->get(req);
}

bool AccountService::processReply_impl()
{
  if (!m_replyJson.contains("data")) {
    qCritical() << jsonAbsentOf("data");
    return false;
  }
  QJsonObject dataObj = m_replyJson.value("data").toObject();

  // Name
  if (!dataObj.contains("name")) {
    qCritical() << jsonAbsentOf("name");
    return false;
  }
  QString name = dataObj.value("name").toString();

  // Phone
  if (!dataObj.contains("phone")) {
    qCritical() << jsonAbsentOf("phone");
    return false;
  }
  QJsonObject phoneObj = dataObj.value("phone").toObject();

  if (!phoneObj.contains("value")) {
    qCritical() << jsonAbsentOf("value");
    return false;
  }
  QString phone = phoneObj.value("value").toString();

  // Email
  if (!dataObj.contains("email")) {
    qCritical() << jsonAbsentOf("email");
    return false;
  }
  QJsonObject emailObj = dataObj.value("email").toObject();

  if (!emailObj.contains("value")) {
    qCritical() << jsonAbsentOf("value");
    return false;
  }
  QString email = emailObj.value("value").toString();

  AccountModel::instance()->updateModel(name, phone, email);

  // Update the login status
  Application::instance()->updateLoginStatus(Application::LoggedIn);

  return true;
}