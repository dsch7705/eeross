#include "Service.h"

#include "Application.h"

#include <QMetaEnum>
#include <QtNetwork/QNetworkReply>

Service::Service(QObject* parent) : QObject(parent)
{
  m_networkManager = Application::instance()->networkManager();
}

void Service::sendRequest()
{
  sendRequest_impl();

  emit requestSent();

  connect(m_reply, &QNetworkReply::finished, this, &Service::processReply);
}

void Service::processReply()
{
  if (m_reply->error() != QNetworkReply::NoError) {
    QMetaEnum err = QMetaEnum::fromType<QNetworkReply::NetworkError>();
    QString key = err.valueToKey(static_cast<int>(m_reply->error()));

    qWarning() << "Failed to process network reply: " << key;
    emit processingDone(false);
    return;
  }

  QByteArray response = m_reply->readAll();
  QJsonDocument jsonDoc = QJsonDocument::fromJson(response);

  if (jsonDoc.isNull()) {
    qCritical() << "Failed to parse json document";
    emit processingDone(false);
    return;
  }

  if (!jsonDoc.isObject()) {
    qCritical() << "JSON is not a root object";
    emit processingDone(false);
    return;
  }
  m_replyJson = jsonDoc.object();

  emit processingDone(processReply_impl());
}

void Service::onProcessingDone()
{
  m_reply->deleteLater();
}

bool Service::checkJsonFor(const QJsonObject& obj, const QString& value) const
{
  if (!obj.contains(value)) {
    qCritical() << QStringLiteral("JSON is absent of %1").arg(value);
    return false;
  }

  return true;
}
