#pragma once

#include <QWidget>

class View : public QWidget {
  Q_OBJECT

 public:
  explicit View(QWidget* parent = nullptr) : QWidget(parent) {}

  virtual void updateView() = 0;
};