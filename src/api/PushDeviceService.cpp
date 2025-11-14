#include "PushDeviceService.h"

#include "eero/PushDeviceRequest.h"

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

  Eero::PushDeviceRequest req;

  QJsonDocument json;
  QJsonObject body;
  body["deviceUUID"] = uuid;
  body["fcmRegistrationToken"] = "#";  // This is used for push notifications on the mobile app. Not used.
  json.setObject(body);

  m_reply = m_networkManager->post(req, json.toJson());
}

bool PushDeviceService::processReply_impl()
{
  return true;
}