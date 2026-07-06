#include "NetworkService.h"

#include "api/eero/AuthenticatedRequest.h"
#include "ui/model/NetworkModel.h"

#include <QtNetwork/QNetworkAccessManager>

NetworkService::NetworkService(QObject* parent) : Service(parent) {}

void NetworkService::sendRequest_impl()
{
  auto modelData = NetworkModel::instance()->data();
  QString endpoint = modelData.name_endpoint_pairs.at(modelData.current_network).second;
  auto req = Eero::AuthenticatedRequest(endpoint);

  m_reply = m_networkManager->get(req);
}

bool NetworkService::processReply_impl()
{
  qDebug() << m_replyJson;
  return true;
}