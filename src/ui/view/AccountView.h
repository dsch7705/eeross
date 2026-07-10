#pragma once

#include "View.h"

namespace Ui {
class AccountView;
}

class AccountView : public View<AccountView> {
  Q_OBJECT

 public:
  explicit AccountView(QWidget* parent = nullptr);

  void updateView_impl();

 private slots:
  void onLogoutPressed();

 private:
  Ui::AccountView* ui;
};