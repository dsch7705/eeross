#pragma once

#include <QWidget>

namespace Ui {
class AccountView;
}

class AccountView : public QWidget {
  Q_OBJECT

 public:
  explicit AccountView(QWidget* parent = nullptr);

 private:
  Ui::AccountView* ui;
};