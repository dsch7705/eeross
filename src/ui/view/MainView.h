#pragma once

#include <QWidget>
#include "ui/view/View.h"

namespace Ui {
class MainView;
}

class MainView : public View<MainView> {
  Q_OBJECT

 public:
  explicit MainView(QWidget* parent = nullptr);

  void updateView_impl() {}

 private:
  Ui::MainView* ui;
};