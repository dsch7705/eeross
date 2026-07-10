#pragma once

#include <QWidget>
#include "Singleton.h"

class ViewBase : public QWidget {
  Q_OBJECT

 public:
  explicit ViewBase(QWidget* parent = nullptr) : QWidget(parent) {}
};

template <typename T>
class View : public ViewBase, public Singleton<View<T>> {
 public:
  explicit View(QWidget* parent = nullptr) : ViewBase(parent) {}

  void updateView() { static_cast<T*>(this)->updateView_impl(); }
};