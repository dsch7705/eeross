#pragma once

#include <QObject>
#include <QSharedPointer>

class QNetworkReply;
class QNetworkAccessManager;

class Service : public QObject {
  Q_OBJECT

 public:
  explicit Service(QObject* parent = nullptr);

 public slots:
  virtual void sendRequest() = 0;

 protected:
  QSharedPointer<QNetworkAccessManager> m_networkManager;
  QNetworkReply* m_reply = nullptr;

  virtual bool processReply_impl() = 0;

 protected slots:
  void processReply();
};