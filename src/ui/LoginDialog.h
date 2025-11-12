#pragma once

#include <QDialog>

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog {
  Q_OBJECT

 public:
  explicit LoginDialog(QWidget* parent = nullptr);

  bool wasSuccessful() const { return m_wasSuccessful; }

  QString userToken() const { return m_userToken; }

 private slots:
  void sendVerificationCode();
  void verifyCode();

  void onUserLineEditChanged();
  void onPasscodeLineEditChanged();

 private:
  bool m_wasSuccessful = false;
  QString m_userToken;

  Ui::LoginDialog* ui;
};