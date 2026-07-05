#include "Keychain.h"

#include <qlogging.h>
#include <qt6keychain/keychain.h>
#include <QDebug>

Keychain::Keychain(QObject* parent) : QObject(parent) {}

void Keychain::readKey(const QString& key)
{
  auto readKeyJob = new QKeychain::ReadPasswordJob(service_string);
  readKeyJob->setAutoDelete(true);
  readKeyJob->setKey(key);

  QObject::connect(readKeyJob, &QKeychain::ReadPasswordJob::finished, this, [this, key](QKeychain::Job* job) {
    auto j = static_cast<QKeychain::ReadPasswordJob*>(job);
    if (j->error() == QKeychain::NoError) {
      qDebug() << QStringLiteral("Key restored: [%1, %2]").arg(key).arg(j->textData());
      emit keyRestored(key, j->textData());
    }
    else {
      auto msg = QStringLiteral("Key read failed (%1): %2").arg(key).arg(j->errorString());
      qWarning() << msg;
      emit error(msg);
    }

    this->deleteLater();
  });

  readKeyJob->start();
}

void Keychain::writeKey(const QString& key, const QString& value)
{
  auto writeKeyJob = new QKeychain::WritePasswordJob(service_string);
  writeKeyJob->setAutoDelete(true);
  writeKeyJob->setKey(key);
  writeKeyJob->setTextData(value);

  QObject::connect(writeKeyJob, &QKeychain::WritePasswordJob::finished, this, [this, key, value](QKeychain::Job* job) {
    auto j = static_cast<QKeychain::WritePasswordJob*>(job);
    if (j->error() == QKeychain::NoError) {
      qDebug() << QStringLiteral("Key stored: [%1, %2]").arg(key).arg(value);
      emit keyStored(key);
    }
    else {
      auto msg = QStringLiteral("Key write failed (%1): %2").arg(key).arg(j->errorString());
      qWarning() << msg;
      emit error(msg);
    }

    this->deleteLater();
  });

  writeKeyJob->start();
}

void Keychain::deleteKey(const QString& key)
{
  qDebug() << "Deleting key";
  auto deleteKeyJob = new QKeychain::DeletePasswordJob(service_string);
  deleteKeyJob->setAutoDelete(true);
  deleteKeyJob->setKey(key);

  connect(deleteKeyJob, &QKeychain::DeletePasswordJob::finished, this, [this, key](QKeychain::Job* job) {
    auto j = static_cast<QKeychain::DeletePasswordJob*>(job);
    if (j->error() == QKeychain::NoError) {
      qDebug() << QStringLiteral("Key deleted: [%1]").arg(key);
      emit keyDeleted(key);
    }
    else {
      auto msg = QStringLiteral("Key delete failed (%1): %2").arg(key);
      qWarning() << msg;
      emit error(msg);
    }

    this->deleteLater();
  });

  deleteKeyJob->start();
}