#include "NetworkView.h"
#include "ui_NetworkView.h"

#include "api/eero/NetworkService.h"
#include "ui/model/NetworkModel.h"

NetworkView::NetworkView(QWidget* parent) : View(parent), ui(new Ui::NetworkView)
{
  ui->setupUi(this);

  connect(NetworkModel::instance(), &NetworkModel::modelChanged, this, &NetworkView::updateView);

  connect(ui->currentNetworkComboBox, &QComboBox::currentIndexChanged, [] {
    //
  });
}

void NetworkView::updateView_impl()
{
  auto modelData = NetworkModel::instance()->data();
  ui->currentNetworkComboBox->clear();
  for (const auto& [name, url] : modelData.name_endpoint_pairs) {
    ui->currentNetworkComboBox->addItem(name, url);
    qDebug() << url;
  }
}