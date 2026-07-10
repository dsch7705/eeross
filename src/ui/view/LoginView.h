#pragma once

#include "ui/view/View.h"

namespace Ui {
class LoginView;
}

class LoginView : public View<LoginView> {
  Q_OBJECT

 public:
  explicit LoginView(QWidget* parent = nullptr);

  void updateView_impl() {}

 private slots:
  void onLoginButtonPressed();

  void onAccountServiceStarted();
  void onAccountServiceFinished();

 private:
  Ui::LoginView* ui;
};