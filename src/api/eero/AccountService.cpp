#include "AccountService.h"
#include "Application.h"

#include "api/eero/AuthenticatedRequest.h"

#include "ui/model/AccountModel.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>

void AccountService::sendRequest_impl()
{
  m_reply = m_networkManager->get(Eero::accountRequest());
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
  QString national_number = phoneObj.value("national_number").toString();
  QString phone = QStringLiteral("%1 (%2)-%3-%4")
                      .arg(phoneObj.value("country_code").toString())
                      .arg(national_number.left(3))
                      .arg(national_number.mid(3, 3))
                      .arg(national_number.mid(6));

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

  ModelData<AccountModel> modelData{.name = name, .phone = phone, .email = email};
  AccountModel::instance()->updateModel(modelData);

  // Update the login status
  Application::instance()->updateLoginStatus(Application::LoggedIn);

  return true;
}