#pragma once

#include <QObject>

class Model : public QObject {
  Q_OBJECT

 public:
  explicit Model(QObject* parent = nullptr) : QObject(parent) {}

 signals:
  void modelChanged();
};