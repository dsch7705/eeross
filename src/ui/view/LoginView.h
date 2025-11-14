#pragma once

#include <QWidget>

namespace Ui {
class LoginView;
}

class LoginView : public QWidget {
  Q_OBJECT

 public:
  explicit LoginView(QWidget* parent = nullptr);

 private slots:
  void onLoginButtonPressed();

  void onAccountServiceStarted();
  void onAccountServiceFinished();

 private:
  Ui::LoginView* ui;
};