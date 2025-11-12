#include "AccountService.h"

#include "eero/AccountRequest.h"

#include <QtNetwork/QNetworkAccessManager>

AccountService::AccountService(QObject* parent) : Service(parent) {}

void AccountService::sendRequest()
{
  Eero::AccountRequest req;
  m_reply = m_networkManager->get(req);

  connect(m_reply, &QNetworkReply::finished, this, &AccountService::processReply);
}