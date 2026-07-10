#pragma once

#include "View.h"

namespace Ui {
class NetworkView;
}

class NetworkView : public View {
  Q_OBJECT

 public:
  explicit NetworkView(QWidget* parent = nullptr);

  void updateView() override;

 signals:
  void currentChanged(int idx);

 private:
  Ui::NetworkView* ui;
};