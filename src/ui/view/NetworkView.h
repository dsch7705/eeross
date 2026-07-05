#pragma once

#include <QWidget>

namespace Ui {
class NetworkView;
}

class NetworkView : public QWidget {
  Q_OBJECT

 public:
  explicit NetworkView(QWidget* parent = nullptr);

 private:
  Ui::NetworkView* ui;
};