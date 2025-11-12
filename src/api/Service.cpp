#include "Service.h"

#include "../Application.h"

#include <QMetaEnum>
#include <QtNetwork/QNetworkReply>

Service::Service(QObject* parent) : QObject(parent)
{
  m_networkManager = Application::instance()->networkManager();
}

void Service::processReply()
{
  if (m_reply->error() != QNetworkReply::NoError) {
    QMetaEnum err = QMetaEnum::fromType<QNetworkReply::NetworkError>();
    QString key = err.valueToKey(static_cast<int>(m_reply->error()));

    qWarning() << "Failed to process network reply: " << key;
    return;
  }

  processReply_impl();
}
