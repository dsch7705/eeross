#pragma once

#include <QObject>

#include "Singleton.h"

class Keychain : public QObject {
  Q_OBJECT
 public:
  Keychain(QObject* parent = nullptr);

  void readKey(const QString& key);
  void writeKey(const QString& key, const QString& value);
  void deleteKey(const QString& key);

 Q_SIGNALS:
  void keyStored(const QString& key);
  void keyRestored(const QString& key, const QString& value);
  void keyDeleted(const QString& key);
  void error(const QString& errorText);

 private:
  const QString service_string = "eero-client";
};