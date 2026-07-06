#pragma once

#include "Singleton.h"

#include <QJsonObject>
#include <QObject>
#include <QSharedPointer>

class QNetworkReply;
class QNetworkAccessManager;

class Service : public QObject {
  Q_OBJECT

 public:
  explicit Service(QObject* parent = nullptr);

 public slots:
  void sendRequest();

 signals:
  void requestSent();
  void processingDone(bool success);

 protected:
  QSharedPointer<QNetworkAccessManager> m_networkManager;
  QNetworkReply* m_reply = nullptr;
  QJsonObject m_replyJson;

  virtual bool processReply_impl() = 0;
  virtual void sendRequest_impl() = 0;

  bool checkJsonFor(const QJsonObject& obj, const QString& value) const;

 protected slots:
  void processReply();

 private slots:
  void onProcessingDone();
};