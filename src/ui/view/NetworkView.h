#pragma once

#include "View.h"

namespace Ui {
class NetworkView;
}

class NetworkView : public View {
  Q_OBJECT

 public:
  explicit NetworkView(QWidget* parent = nullptr);

 signals:
  void currentChanged(int idx);

 private:
  void updateView() override;

 private:
  Ui::NetworkView* ui;
};