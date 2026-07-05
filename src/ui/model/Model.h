#pragma once

#include <QObject>

class ModelBase : public QObject {
  Q_OBJECT

 public:
  explicit ModelBase(QObject* parent = nullptr) : QObject(parent) {}

 signals:
  void modelChanged();
};

template <typename T>
struct ModelData;

template <typename T>
class Model : public ModelBase {
 public:
  explicit Model(QObject* parent = nullptr) {}

  inline void updateModel(const ModelData<T>& data)
  {
    m_data = data;
    emit modelChanged();
  }
  const ModelData<T>& data() const { return m_data; }

 protected:
  ModelData<T> m_data;
};