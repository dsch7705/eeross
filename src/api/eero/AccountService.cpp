#include "AccountService.h"
#include <qjsonobject.h>
#include "Application.h"

#include "api/eero/AuthenticatedRequest.h"

#include "ui/model/AccountModel.h"
#include "ui/model/NetworkModel.h"

#include <QJsonArray>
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
  if (!checkJsonFor(m_replyJson, "data")) {
    return false;
  }
  QJsonObject dataObj = m_replyJson.value("data").toObject();

  // Update AccountModel
  ModelData<AccountModel> accountModelData;
  // Name
  if (!checkJsonFor(dataObj, "name")) {
    return false;
  }
  accountModelData.name = dataObj.value("name").toString();

  // Phone
  if (!checkJsonFor(dataObj, "phone")) {
    return false;
  }
  QJsonObject phoneObj = dataObj.value("phone").toObject();
  QString national_number = phoneObj.value("national_number").toString();
  accountModelData.phone = QStringLiteral("%1 (%2)-%3-%4")
                               .arg(phoneObj.value("country_code").toString())
                               .arg(national_number.left(3))
                               .arg(national_number.mid(3, 3))
                               .arg(national_number.mid(6));

  // Email
  if (!checkJsonFor(dataObj, "email")) {
    return false;
  }
  QJsonObject emailObj = dataObj.value("email").toObject();
  accountModelData.email = emailObj.value("value").toString();

  AccountModel::instance()->updateModel(accountModelData);

  // Update NetworkModel
  ModelData<NetworkModel> networkModelData;

  if (!checkJsonFor(dataObj, "networks")) {
    return false;
  }
  QJsonObject networksObj = dataObj.value("networks").toObject();
  int networksCount = networksObj.value("count").toInt();
  QJsonArray networksArray = networksObj.value("data").toArray();

  networkModelData.name_endpoint_pairs.resize(networksCount);
  int i = 0;
  for (auto& [name, url] : networkModelData.name_endpoint_pairs) {
    QJsonObject networkObj = networksArray.at(i).toObject();
    name = networkObj.value("name").toString();
    url = networkObj.value("url").toString();
  }

  NetworkModel::instance()->updateModel(networkModelData);

  // Update the login status
  Application::instance()->updateLoginStatus(Application::LoggedIn);

  return true;
}