#pragma once

#include "View.h"

namespace Ui {
class NetworkView;
}

class NetworkView : public View<NetworkView> {
  Q_OBJECT

 public:
  explicit NetworkView(QWidget* parent = nullptr);

  void updateView_impl();

 signals:
  void currentChanged(int idx);

 private:
  Ui::NetworkView* ui;
};