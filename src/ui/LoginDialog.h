#pragma once

#include <QDialog>

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog {
  Q_OBJECT

 public:
  explicit LoginDialog(QWidget* parent = nullptr);

 signals:
  void loginSuccess();

 private slots:
  void showVerifyUI(bool status);
  void sendVerificationCode();
  void verifyCode();

  void onVerifyDone(bool status);

  void onUserLineEditChanged();
  void onPasscodeLineEditChanged();

 private:
  Ui::LoginDialog* ui;
};