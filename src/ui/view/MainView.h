#pragma once

#include <QWidget>
#include "ui/view/View.h"

namespace Ui {
class MainView;
}

class MainView : public View {
  Q_OBJECT

 public:
  explicit MainView(QWidget* parent = nullptr);

  void updateView() override {}

 private:
  Ui::MainView* ui;
};