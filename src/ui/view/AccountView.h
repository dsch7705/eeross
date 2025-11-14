#pragma once

#include "View.h"

namespace Ui {
class AccountView;
}

class AccountView : public View {
  Q_OBJECT

 public:
  explicit AccountView(QWidget* parent = nullptr);

 private:
  void updateView() override;

 private slots:
  void onLogoutPressed();

 private:
  Ui::AccountView* ui;
};