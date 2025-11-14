#pragma once

#include <QWidget>

namespace Ui {
class MainView;
}

class MainView : public QWidget {
  Q_OBJECT

 public:
  explicit MainView(QWidget* parent = nullptr);

 private:
  Ui::MainView* ui;
};