#include "PushDeviceService.h"

#include "eero/AuthenticatedRequest.h"

#include <QSettings>
#include <QtNetwork/QNetworkAccessManager>

void PushDeviceService::sendRequest_impl()
{
  QSettings settings;
  QString uuid = settings.value("eero/uuid").toString();
  if (uuid.isEmpty()) {
    qDebug() << "UUID is empty! not pushing device to server.";
    return;
  }

  QJsonDocument json;
  QJsonObject body;
  body["deviceUUID"] = uuid;
  body["fcmRegistrationToken"] = "#";
  json.setObject(body);

  m_reply = m_networkManager->post(Eero::pushDeviceRequest(), json.toJson());
}

bool PushDeviceService::processReply_impl()
{
  return true;
}