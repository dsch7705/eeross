#include "NetworkView.h"
#include "ui_NetworkView.h"

#include "ui/model/NetworkModel.h"

NetworkView::NetworkView(QWidget* parent) : View(parent), ui(new Ui::NetworkView)
{
  ui->setupUi(this);
}

void NetworkView::updateView()
{
  auto modelData = NetworkModel::instance()->data();
}